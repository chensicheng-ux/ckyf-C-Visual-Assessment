// 所有敌方单位的类声明
#ifndef ENEMY_H_
#define ENEMY_H_

#include "unit.h"

namespace abyss {

class Enemy : public Unit {
 public:
  Enemy(std::string id, std::string name, int hp, int atk,
        int armor = 0, int physical_resist = 0);

  bool IsHero() const override { return false; }
  int Power() const override { return atk_; }
  int TakeDamage(int damage) override;
  void OnTurn(BattleContext& ctx) override;

 protected:
  Unit* FirstHero(BattleContext& ctx) const;
  int ReducedDamage(int damage) const;

  int armor_;
  int physical_resist_;
};

class SkeletonGuard final : public Enemy {
 public:
  explicit SkeletonGuard(const std::string& id);
};

class AbyssMage final : public Enemy {
 public:
  AbyssMage();
  void OnTurn(BattleContext& ctx) override;
  void EndRound(BattleContext& ctx);

 private:
  int rounds_ = 0;
  int summoned_ = 0;
};

class Dragon final : public Enemy {
 public:
  enum class Form { kFrost, kFlame, kRock };

  Dragon();

  int Power() const override;
  int TakeDamage(int damage) override;
  void OnTurn(BattleContext& ctx) override;

  void BeginRound(int round, BattleContext& ctx);
  void MaybeSpawnSoul(BattleContext& ctx);
  bool SoulSummoned() const { return soul_summoned_; }
  bool FocusSoul() const { return soul_summoned_ && current_round_ >= 37; }

 private:
  Form form_ = Form::kFrost;
  bool soul_pending_ = false;
  bool soul_summoned_ = false;
  int current_round_ = 0;
};

class DragonSoul final : public Enemy {
 public:
  DragonSoul();
  int TakeDamage(int damage) override;
  void OnTurn(BattleContext& ctx) override;
};

}  // namespace abyss

#endif  // ENEMY_H_
