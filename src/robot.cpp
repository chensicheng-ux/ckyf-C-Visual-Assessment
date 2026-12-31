#include "robot.h"

#include <algorithm>
#include <vector>

#include "army_manager.h"
#include "enemy.h"

namespace abyss {

Hero::Hero(std::string id, std::string name, int hp, int atk, int armor)
    : Unit(std::move(id), std::move(name), hp, atk), armor_(armor) {}

int Hero::TakeDamage(int damage) {
  return Unit::TakeDamage(std::max(0, damage - armor_));
}

void Hero::OnTurn(BattleContext& ctx) {
  if (Unit* target = FirstEnemy(ctx)) Strike(*this, *target);
}

void Hero::TickPetrified() {
  if (petrified_turns_ > 0) --petrified_turns_;
}

Unit* Hero::FirstEnemy(BattleContext& ctx) const {
  std::vector<Unit*> enemies = ctx.AliveOf(false);
  if (enemies.empty()) return nullptr;

  for (Unit* unit : enemies) {
    auto* dragon = dynamic_cast<Dragon*>(unit);
    if (dragon && dragon->FocusSoul()) {
      const auto soul = std::find_if(enemies.begin(), enemies.end(),
                                     [](const Unit* enemy) {
                                       return enemy->Id() == "soul";
                                     });
      if (soul != enemies.end()) return *soul;
    }
  }
  return enemies.front();
}

Warrior::Warrior() : Hero("warrior", "卡尔文", 150, 24, 2) {}

ShieldBearer::ShieldBearer() : Hero("shield", "布莱恩", 180, 11, 4) {}

Cleric::Cleric() : Hero("cleric", "艾琳", 130, 4, 0) {}

void Cleric::OnTurn(BattleContext& ctx) {
  std::vector<Unit*> heroes = ctx.AliveOf(true);

  // 净化优先于普通治疗和攻击，消耗艾琳本回合的行动。
  for (Unit* unit : heroes) {
    auto* hero = dynamic_cast<Hero*>(unit);
    if (hero && hero->PetrifiedTurns() > 0) {
      ctx.Petrify(hero->Id(), 0);
      return;
    }
  }

  Unit* most_injured = nullptr;
  int largest_missing_hp = -1;
  for (Unit* unit : heroes) {
    if (unit == this) continue;
    const int missing_hp = unit->MaxHp() - unit->Hp();
    if (missing_hp > largest_missing_hp) {
      largest_missing_hp = missing_hp;
      most_injured = unit;
    }
  }

  if (most_injured) {
    const auto& enemies = ctx.AliveOf(false);
    const bool abyss_summon = std::any_of(
        enemies.begin(), enemies.end(), [](const Unit* unit) {
          const std::string& id = unit->Id();
          return id == "mage" || id == "sg1" || id == "sg2" || id == "skel1";
        });
    most_injured->Heal(abyss_summon ? 16 : 15);
  }
}

}  // namespace abyss
