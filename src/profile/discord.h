#pragma once

#include <optional>
#include <string>

#include <ankerl/unordered_dense.h>
#include "../util.h"

namespace Impacto::Profile::Discord {

inline std::optional<std::string> ApplicationId;
inline std::optional<std::string> Image;
inline std::string MenuText;
inline std::string GameText;
inline ankerl::unordered_dense::map<std::string, std::string, string_hash,
                                    std::equal_to<>>
    SceneNames;

void Configure();

}  // namespace Impacto::Profile::Discord
