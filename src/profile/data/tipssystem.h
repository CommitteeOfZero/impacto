#pragma once

#include "../../data/tipssystem.h"
#include "../profilebase.h"

namespace Impacto {
namespace Profile {
class TipsSystem : public ProfileBase<TipsSystem> {
 public:
  Impacto::TipsSystem::TipsSystemType Type =
      Impacto::TipsSystem::TipsSystemType::None;

  size_t MaxTipsCount{};

  std::optional<std::vector<int>> SortCategoryMapping;

  void ConfigureImpl();
};
}  // namespace Profile
}  // namespace Impacto