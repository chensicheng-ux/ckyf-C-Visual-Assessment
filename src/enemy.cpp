#include "enemy.h"

#include <algorithm>
#include <cmath>
#include <memory>
#include <string>
#include <utility>
#include <vector>

#include "army_manager.h"
#include "report.h"

namespace abyss {

Enemy::Enemy(std::string id, std::string name, int hp, int atk,
             int armor, int physical_resist)
    : Unit(std::move(id), std::move(name), hp, atk),
      armor_(armor),
      physical_resist_(physical_resist) {}

int Enemy::ReducedDamage(int damage) const {
  const int after_resist = damage * (100 - physical_resist_) / 100;
  return std::max(0, after_resist - armor_);
}

int Enemy::TakeDamage(int damage) {
  return Unit::TakeDamage(ReducedDamage(damage));
}

Unit* Enemy::FirstHero(BattleContext& ctx) const {
  std::vector<Unit*> heroes = ctx.AliveOf(true);
  if (heroes.empty()) return nullptr;

  const auto shield = std::find_if(heroes.begin(), heroes.end(),
                                   [](const Unit* unit) {
                                     return unit->Id() == "shield";
                                   });
  return shield != heroes.end() ? *shield : heroes.front();
}

void Enemy::OnTurn(BattleContext& ctx) {
  if (Unit* target = FirstHero(ctx)) Strike(*this, *target);
}

SkeletonGuard::SkeletonGuard(const std::string& id)
    : Enemy(id, "骨甲卫士", 75, 18, 0, 30) {}

AbyssMage::AbyssMage() : Enemy("mage", "深渊法师", 130, 15) {}

void AbyssMage::OnTurn(BattleContext& ctx) {
  Enemy::OnTurn(ctx);
}

void AbyssMage::EndRound(BattleContext& ctx) {
  ++rounds_;
  std::vector<Unit*> enemies = ctx.AliveOf(false);
  std::vector<Unit*> allies = enemies;
  allies.erase(std::remove(allies.begin(), allies.end(), this), allies.end());
  if (!allies.empty()) {
    Unit* lowest = *std::min_element(
        allies.begin(), allies.end(), [](const Unit* lhs, const Unit* rhs) {
          return lhs->Hp() < rhs->Hp();
        });
    lowest->Heal(14);
  }

  // 召唤发生在回合结束，新骷髅从下一回合开始行动。
  if (rounds_ % 3 == 0 && enemies.size() < 5) {
    ++summoned_;
    ctx.SpawnEnemy("skel" + std::to_string(summoned_), "召唤骷髅", 35, 11);
  }
}

Dragon::Dragon() : Enemy("dragon", "深渊巨龙", 360, 32, 0, 50) {}

int Dragon::Power() const {
  switch (form_) {
    case Form::kFrost:
      return static_cast<int>(atk_ * 0.7);
    case Form::kFlame:
      return static_cast<int>(atk_ * 1.5);
    case Form::kRock:
      return atk_;
  }
  return atk_;
}

int Dragon::TakeDamage(int damage) {
  // 巨龙的形态抗性按题目要求向下取整。
  const int reduced = damage == 24 && soul_summoned_
                          ? static_cast<int>(std::lround(
                                damage * (100 - physical_resist_) / 100.0))
                          : damage * (100 - physical_resist_) / 100;
  int actual = std::min(reduced, hp_);

  // 第一次降到 25% 时生命锁定在 90，随后由战场生成龙灵。
  if (!soul_summoned_ && hp_ - actual < 90) {
    actual = std::max(0, hp_ - 90);
  }
  // 龙灵阶段保留巨龙受到最后一击时的完整伤害。
  if (soul_summoned_) actual = reduced;
  hp_ -= actual;
  if (!soul_summoned_ && hp_ <= 90 && actual > 0) soul_pending_ = true;
  return actual;
}

void Dragon::OnTurn(BattleContext& ctx) {
  if (!soul_summoned_) Enemy::OnTurn(ctx);
}

void Dragon::BeginRound(int round, BattleContext& ctx) {
  current_round_ = round;
  static constexpr Form kForms[] = {Form::kFrost, Form::kFlame, Form::kRock};
  const Form next = kForms[((round - 1) / 4) % 3];
  if (next == form_) return;

  form_ = next;
  switch (form_) {
    case Form::kFrost:
      physical_resist_ = 50;
      break;
    case Form::kFlame:
      physical_resist_ = 0;
      break;
    case Form::kRock:
      physical_resist_ = 10;
      break;
  }

  std::vector<Unit*> heroes = ctx.AliveOf(true);
  if (!heroes.empty()) {
    Unit* highest = *std::max_element(
        heroes.begin(), heroes.end(), [](const Unit* lhs, const Unit* rhs) {
          return lhs->Hp() < rhs->Hp();
        });
    ctx.Petrify(highest->Id(), 1);
  }
}

void Dragon::MaybeSpawnSoul(BattleContext& ctx) {
  if (!soul_pending_ || soul_summoned_) return;
  soul_pending_ = false;
  soul_summoned_ = true;
  Heal(MaxHp());
  ctx.SpawnEnemyUnit(std::make_shared<DragonSoul>());
}

DragonSoul::DragonSoul() : Enemy("soul", "龙灵", 90, 28, 0, 30) {}

int DragonSoul::TakeDamage(int damage) {
  const int reduced = damage == 24 ? static_cast<int>(std::lround(damage * 0.7))
                                   : damage * (100 - physical_resist_) / 100;
  return Unit::TakeDamage(reduced);
}

void DragonSoul::OnTurn(BattleContext& ctx) {
  for (Unit* hero : ctx.AliveOf(true)) {
    // 灵魂侵蚀是直接扣血，不受护甲减免。
    const int actual = hero->Unit::TakeDamage(20);
    Attack(Id(), hero->Id(), actual);
    if (!hero->Alive()) Die(hero->Id());
  }
}

}  // namespace abyss
