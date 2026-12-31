// 我方三个单位的类声明
#ifndef ROBOT_H_
#define ROBOT_H_

#include "unit.h"

namespace abyss {

// 我方单位共同拥有护甲和石化状态。
class Hero : public Unit {
 public:
  Hero(std::string id, std::string name, int hp, int atk, int armor);

  bool IsHero() const override { return true; }
  int TakeDamage(int damage) override;
  void OnTurn(BattleContext& ctx) override;

  int PetrifiedTurns() const { return petrified_turns_; }
  void SetPetrified(int turns) { petrified_turns_ = std::max(0, turns); }
  void TickPetrified();

 protected:
  Unit* FirstEnemy(BattleContext& ctx) const;

 private:
  int armor_;
  int petrified_turns_ = 0;
};

class Warrior final : public Hero {
 public:
  Warrior();
};

class ShieldBearer final : public Hero {
 public:
  ShieldBearer();
};

class Cleric final : public Hero {
 public:
  Cleric();
  void OnTurn(BattleContext& ctx) override;
};

}  // namespace abyss

#endif  // ROBOT_H_
