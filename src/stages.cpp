// 三关的敌人配置
#include "stages.h"

#include <memory>
#include <utility>

#include "enemy.h"
#include "robot.h"

namespace abyss {
namespace {

std::vector<std::shared_ptr<Unit>> FreshHeroes() {
  return {std::make_shared<Warrior>(), std::make_shared<ShieldBearer>(),
          std::make_shared<Cleric>()};
}

}  // namespace

StageConfig MakeStage(int index) {
  StageConfig config;
  config.heroes = FreshHeroes();

  if (index == 1) {
    config.name = "腐化前哨";
    config.intro = "腐化前哨，敌影逼近。";
    config.enemies = {
        std::make_shared<Enemy>("gob1", "哥布林", 55, 16),
        std::make_shared<Enemy>("gob2", "哥布林", 55, 16),
        std::make_shared<Enemy>("a1", "骷髅弓箭手", 40, 12),
        std::make_shared<Enemy>("a2", "骷髅弓箭手", 40, 12),
        std::make_shared<Enemy>("a3", "骷髅弓箭手", 40, 12)};
  } else if (index == 2) {
    config.name = "深渊召唤";
    config.intro = "深渊法师在裂缝里念咒。";
    config.enemies = {std::make_shared<AbyssMage>(),
                      std::make_shared<SkeletonGuard>("sg1"),
                      std::make_shared<SkeletonGuard>("sg2")};
  } else {
    config.name = "深渊巨龙";
    config.intro = "巨龙盘踞在深处。";
    config.enemies = {std::make_shared<Dragon>()};
  }
  return config;
}

}  // namespace abyss
