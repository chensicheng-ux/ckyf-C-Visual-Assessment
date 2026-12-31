// 军队管理类：所有单位的增删查改
#ifndef ARMY_MANAGER_H_
#define ARMY_MANAGER_H_

#include <memory>
#include <string>
#include <vector>

#include "unit.h"

namespace abyss {

// 统一输出攻击和阵亡事件，保证 dmg 是实际扣血量。
void StrikeWithDamage(Unit& attacker, Unit& target, int damage);
void Strike(Unit& attacker, Unit& target);

class ArmyManager {
 public:
  void AddHero(std::shared_ptr<Unit> unit);
  void AddEnemy(std::shared_ptr<Unit> unit);
  void RemoveDead();

  Unit* Find(const std::string& id) const;
  std::vector<Unit*> AliveOf(bool hero_side) const;
  void AnnounceAll() const;

  const std::vector<std::shared_ptr<Unit>>& Heroes() const { return heroes_; }
  const std::vector<std::shared_ptr<Unit>>& Enemies() const { return enemies_; }

 private:
  std::vector<std::shared_ptr<Unit>> heroes_;
  std::vector<std::shared_ptr<Unit>> enemies_;
};

}  // namespace abyss

#endif  // ARMY_MANAGER_H_
