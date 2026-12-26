#pragma once

#include <minilua/minilua.h>
#include <optional>
#include <string>

namespace Impacto {
namespace Tester {

void Init();
void Update(float dt);

inline std::string TestScript;
inline std::optional<float> FixedDt;
}  // namespace Tester
}  // namespace Impacto