#pragma once

#include <minilua/minilua.h>

namespace Impacto {
namespace Tester {

void Init();
void Update(float dt);

inline std::string TestScript;
}  // namespace Tester
}  // namespace Impacto