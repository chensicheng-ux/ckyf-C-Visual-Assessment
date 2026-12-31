// 三关配置的声明
#ifndef STAGES_H_
#define STAGES_H_

#include <memory>
#include <string>
#include <vector>

#include "army_manager.h"

namespace abyss {

struct StageConfig {
  std::string name;
  std::string intro;
  std::vector<std::shared_ptr<Unit>> heroes;
  std::vector<std::shared_ptr<Unit>> enemies;
};

// 每次调用都重新构造三个我方单位，因此血量不会跨关继承。
StageConfig MakeStage(int index);

}  // namespace abyss

#endif  // STAGES_H_
