#pragma once

#include <optional>
#include <string>

namespace Impacto {
namespace Tester {

void Init();
void Update(float dt);

inline std::string TestScript;
}  // namespace Tester
}  // namespace Impacto