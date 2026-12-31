#pragma once

#include <string_view>

namespace Impacto::Discord {

bool IsSupported();
void Init();
void OnScriptLoad(std::string_view fileName);
void Update();
void Shutdown();

}  // namespace Impacto::Discord
