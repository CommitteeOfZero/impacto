#pragma once

#include <cstdint>
#include <optional>
#include <string>
#include <vector>

#include "../../spritesheet.h"
#include "../profilebase.h"

namespace Impacto::Profile {

namespace Overlay {
class HelpMenu : public ProfileBase<HelpMenu> {
 public:
  bool UseOverlayHelp = false;
  std::optional<uint8_t> OverlayHelpKbCustomId;

  struct HelpAction {
    std::string Action;
    std::string KeyboardMouse;
    std::string Controller;
    std::string Touch;
  };

  struct HelpSection {
    std::string Name;
    std::vector<HelpAction> Actions;
  };
  std::vector<HelpSection> Sections;

  void ConfigureImpl();
};
}  // namespace Overlay

}  // namespace Impacto::Profile
