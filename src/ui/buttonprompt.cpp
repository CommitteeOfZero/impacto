#include "buttonprompt.h"

#include "../renderer/renderer.h"
#include "../inputsystem.h"
#include "../profile/patch.h"
#include "../profile/scriptinput.h"
#include "../profile/ui/buttonprompticons.h"
#include "../vm/interface/input.h"
#include "../profile/sprites.h"

namespace Impacto {
namespace UI {

static const Sprite* GetControllerIcon(ButtonPromptIcon::KeyType key) {
  struct {
    const Sprite* operator()(std::string const& key) const {
      static const auto& icons =
          Profile::ButtonPromptIcons::Get().ControllerSpecialIcons;
      auto icon = icons.find(key);
      return icon != icons.end() ? &icon->second : nullptr;
    }

    const Sprite* operator()(Vm::Interface::PADinput button) const {
      const auto& scriptInput = Profile::ScriptInput::Get();
      if (auto const controllerBtnMapping =
              scriptInput.PADToController.find(button);
          controllerBtnMapping != scriptInput.PADToController.end()) {
        static const auto& icons =
            Profile::ButtonPromptIcons::Get().ControllerButtonIcons;
        Input::ControllerButton controllerButton = controllerBtnMapping->second;
        if (Input::FaceButtonsFlipped()) {
          if (controllerButton == SDL_GAMEPAD_BUTTON_SOUTH)
            controllerButton = SDL_GAMEPAD_BUTTON_EAST;
          else if (controllerButton == SDL_GAMEPAD_BUTTON_EAST)
            controllerButton = SDL_GAMEPAD_BUTTON_SOUTH;
        }
        auto icon = icons.find(controllerButton);
        return icon != icons.end() ? &icon->second : nullptr;
      } else if (auto const controllerAxisMapping =
                     scriptInput.PADToControllerAxis.find(button);
                 controllerAxisMapping !=
                 scriptInput.PADToControllerAxis.end()) {
        static const auto& icons =
            Profile::ButtonPromptIcons::Get().ControllerAxisIcons;
        Input::ControllerAxis controllerAxis =
            controllerAxisMapping->second.first;
        auto icon = icons.find(controllerAxis);
        return icon != icons.end() ? &icon->second : nullptr;
      }

      return nullptr;
    }
  } visitor;

  return std::visit(visitor, key);
}

static const Sprite* GetKeyboardIcon(ButtonPromptIcon::KeyType key) {
  struct {
    const Sprite* operator()(std::string const& key) const {
      static const auto& icons =
          Profile::ButtonPromptIcons::Get().KeyboardSpecialIcons;
      auto icon = icons.find(key);
      return icon != icons.end() ? &icon->second : nullptr;
    }

    const Sprite* operator()(Vm::Interface::PADinput button) const {
      auto mapping = Profile::ScriptInput::Get().PADToKBcustom.find(button);
      if (mapping == Profile::ScriptInput::Get().PADToKBcustom.end())
        return nullptr;

      static const auto& icons =
          Profile::ButtonPromptIcons::Get().KeyboardKeyIcons;
      for (const auto& kbMapping : mapping->second) {
        auto keys = Vm::Interface::KBcustom.find(kbMapping.Id);
        if (keys == Vm::Interface::KBcustom.end()) continue;

        for (auto key : keys->second) {
          auto icon = icons.find(key);
          if (icon != icons.end()) return &icon->second;
        }
      }
      return nullptr;
    }
  } visitor;

  return std::visit(visitor, key);
}

void DrawButtonPromptIcons(const ButtonPrompt& prompt, glm::vec2 pos,
                           glm::vec4 tint, float maxWidth) {
  if (!Profile::Patch::Get().UniversalButtonIcons) return;

  const bool useControllerIcons =
      Input::CurrentInputDevice == Input::Device::Controller;
  for (const auto& icon : prompt.Icons) {
    const Sprite* iconSprite = useControllerIcons ? GetControllerIcon(icon.Key)
                                                  : GetKeyboardIcon(icon.Key);
    if (!iconSprite) continue;

    glm::vec2 iconPos = pos + icon.Position;
    if (iconPos.x + iconSprite->ScaledWidth() > pos.x + maxWidth) continue;

    Renderer->DrawSprite(*iconSprite, iconPos, tint);
  }
}

void DrawButtonPrompt(const ButtonPrompt& prompt, glm::vec2 pos,
                      glm::vec4 tint) {
  Renderer->DrawSprite(prompt.PromptSprite, pos, tint);
  DrawButtonPromptIcons(prompt, pos, tint);
}

}  // namespace UI
}  // namespace Impacto
