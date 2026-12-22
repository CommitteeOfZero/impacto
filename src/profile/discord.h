#pragma once

#include <string>

#include <ankerl/unordered_dense.h>
#include "../util.h"

namespace Impacto::Profile::Discord {

inline ankerl::unordered_dense::map<std::string, std::string, string_hash,
                                    std::equal_to<>>
    SceneNames;
inline std::string MenuText = "In the menus";
inline std::string GameText = "In game";

void Configure();

}  // namespace Impacto::Profile::Discord
