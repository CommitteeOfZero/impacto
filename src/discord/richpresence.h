#pragma once

#include <string_view>

namespace Impacto::Discord {

void Init();
void OnScriptLoad(std::string_view fileName);
void Update();
void Shutdown();

}  // namespace Impacto::Discord
