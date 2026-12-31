#include "battle.h"

#include <iostream>
#include <memory>
#include <string>
#include <utility>
#include <vector>

#include "army_manager.h"
#include "enemy.h"
#include "report.h"
#include "robot.h"
#include "stages.h"

namespace abyss {

class LegionBattle final : public BattleContext {
 public:
  LegionBattle(StageConfig config, bool blessed) : blessed_(blessed) {
    for (auto& unit : config.heroes) army_.AddHero(std::move(unit));
    for (auto& unit : config.enemies) {
      if (auto* mage = dynamic_cast<AbyssMage*>(unit.get())) mage_ = mage;
      if (auto* dragon = dynamic_cast<Dragon*>(unit.get())) dragon_ = dragon;
      army_.AddEnemy(std::move(unit));
    }
  }

  void SpawnEnemy(const std::string& id, const std::string& name,
                  int hp, int atk) override {
    SpawnEnemyUnit(std::make_shared<Enemy>(id, name, hp, atk));
  }

  void SpawnEnemyUnit(std::shared_ptr<Unit> unit) override {
    army_.AddEnemy(std::move(unit));
    army_.Enemies().back()->Announce();
  }

  std::vector<Unit*> AliveOf(bool hero_side) override {
    return army_.AliveOf(hero_side);
  }

  void Petrify(const std::string& unit_id, int turns) override {
    if (auto* hero = dynamic_cast<Hero*>(army_.Find(unit_id))) {
      hero->SetPetrified(turns);
    }
  }

  bool Run() {
    army_.AnnounceAll();

    for (int round = 1; round <= 200; ++round) {
      if (dragon_) dragon_->BeginRound(round, *this);
      // 回合开始时确定敌方行动名单，新召唤的龙灵下回合行动。
      std::vector<Unit*> enemies = army_.AliveOf(false);

      for (Unit* hero : army_.AliveOf(true)) {
        auto* unit = dynamic_cast<Hero*>(hero);
        if (unit && unit->PetrifiedTurns() > 0) continue;
        hero->OnTurn(*this);
        if (dragon_) dragon_->MaybeSpawnSoul(*this);

        if (army_.AliveOf(true).empty()) return false;
      }

      // 最后一击后仍完成我方本回合的剩余行动（例如艾琳的治疗）。
      if (army_.AliveOf(false).empty()) return true;

      for (Unit* enemy : enemies) {
        if (!enemy->Alive()) continue;
        enemy->OnTurn(*this);
        if (army_.AliveOf(true).empty()) return false;
      }

      // 龙灵出现后的祝福在敌方行动后治疗仍存活的队友。
      if (blessed_ && dragon_ && dragon_->SoulSummoned()) {
        for (Unit* hero : army_.AliveOf(true)) hero->Heal(12);
      }

      if (mage_ && mage_->Alive()) mage_->EndRound(*this);
      for (const auto& hero : army_.Heroes()) {
        if (auto* unit = dynamic_cast<Hero*>(hero.get())) unit->TickPetrified();
      }
    }
    return false;
  }

 private:
  ArmyManager army_;
  AbyssMage* mage_ = nullptr;
  Dragon* dragon_ = nullptr;
  bool blessed_ = false;
};

void RunAllStages() {
  static const char* kStageNames[] = {"腐化前哨", "深渊召唤", "深渊巨龙"};

  for (int stage = 1; stage <= 3; ++stage) {
    StageMark(stage, kStageNames[stage - 1]);
    StageConfig config = MakeStage(stage);
    Msg(config.intro);

    // 能进入第三关说明前两关均为满分，满足 180 分的祝福条件。
    LegionBattle battle(std::move(config), stage == 3);
    if (!battle.Run()) {
      std::cout << "LOSE\n";
      return;
    }
  }
  std::cout << "WIN\n";
}

}  // namespace abyss
