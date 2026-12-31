#include "army_manager.h"

#include <algorithm>
#include <utility>

#include "report.h"

namespace abyss {

void StrikeWithDamage(Unit& attacker, Unit& target, int damage) {
  const int actual = target.TakeDamage(damage);
  Attack(attacker.Id(), target.Id(), actual);
  if (!target.Alive()) Die(target.Id());
}

void Strike(Unit& attacker, Unit& target) {
  StrikeWithDamage(attacker, target, attacker.Power());
}

void ArmyManager::AddHero(std::shared_ptr<Unit> unit) {
  heroes_.push_back(std::move(unit));
}

void ArmyManager::AddEnemy(std::shared_ptr<Unit> unit) {
  enemies_.push_back(std::move(unit));
}

void ArmyManager::RemoveDead() {
  const auto dead = [](const std::shared_ptr<Unit>& unit) {
    return !unit->Alive();
  };
  heroes_.erase(std::remove_if(heroes_.begin(), heroes_.end(), dead),
                heroes_.end());
  enemies_.erase(std::remove_if(enemies_.begin(), enemies_.end(), dead),
                 enemies_.end());
}

Unit* ArmyManager::Find(const std::string& id) const {
  for (const auto* side : {&heroes_, &enemies_}) {
    const auto it = std::find_if(
        side->begin(), side->end(),
        [&id](const std::shared_ptr<Unit>& unit) { return unit->Id() == id; });
    if (it != side->end()) return it->get();
  }
  return nullptr;
}

std::vector<Unit*> ArmyManager::AliveOf(bool hero_side) const {
  const auto& side = hero_side ? heroes_ : enemies_;
  std::vector<Unit*> result;
  std::for_each(side.begin(), side.end(), [&result](const auto& unit) {
    if (unit->Alive()) result.push_back(unit.get());
  });
  return result;
}

void ArmyManager::AnnounceAll() const {
  for (const auto& unit : heroes_) unit->Announce();
  for (const auto& unit : enemies_) unit->Announce();
}

}  // namespace abyss
