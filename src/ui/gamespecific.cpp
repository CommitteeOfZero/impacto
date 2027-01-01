#include "gamespecific.h"
#include "../profile/game.h"
#include "../profile/vm.h"
#include "../profile/scene3d.h"
#include "../profile/sprites.h"
#include "../profile/ui/gamespecific.h"
#include "../profile/games/cclcc/delusiontrigger.h"
#include "../profile/games/chlcc/delusiontrigger.h"

#include "../games/chlcc/delusiontrigger.h"
#include "../effects/chlcc/butterflyeffect.h"
#include "../effects/chlcc/bubbleseffect.h"
#include "../effects/chlcc/eyecatch.h"

#include "../games/cclcc/delusiontrigger.h"
#include "../games/cclcc/yesnotrigger.h"
#include "../games/cclcc/mapsystem.h"

#include "../background2d.h"
#include "../inputsystem.h"
#include "../audio/audiosystem.h"
#include "../vm/interface/input.h"

using namespace Impacto::Profile::ScriptVars;

namespace Impacto {
namespace UI {
namespace GameSpecific {

static float CHLCCScanlineOffsetY = 0.0f;
static void UpdateCCAtChanScrollbar();

void Init() {
  switch (Profile::GameSpecific::Get().GameSpecificType) {
    case GameSpecificType::CHLCC: {
      CHLCC::DelusionTrigger::GetInstance().Reset();
      CHLCC::ButterflyEffect::GetInstance().Init();
      CHLCC::BubblesEffect::GetInstance().Init();
    } break;
    case GameSpecificType::CC: {
    } break;
    case GameSpecificType::CCLCC: {
      CCLCC::DelusionTrigger::GetInstance();
      CCLCC::YesNoTrigger::GetInstance();
      CCLCC::MapSystem::GetInstance();
    } break;
    case GameSpecificType::RNE:
      break;
    case GameSpecificType::Dash:
      break;
    case GameSpecificType::None:
      break;
  }
}

// Update that is run before and independently of ScrWork[SW_GAMESTATE] & 5 &&
// !GetFlag(SF_GAMEPAUSE)
void NonGameplayUpdate(float dt) {
  switch (Profile::GameSpecific::Get().GameSpecificType) {
    case GameSpecificType::CHLCC: {
      if (UI ::TitleMenuPtr) UI::TitleMenuPtr->Update(dt);
    } break;
    case GameSpecificType::Dash:
    case GameSpecificType::RNE:
    case GameSpecificType::CC:
    case GameSpecificType::CCLCC:
    case GameSpecificType::None:
      break;
  }
  return;
}

void Update(float dt) {
  switch (Profile::GameSpecific::Get().GameSpecificType) {
    case GameSpecificType::CHLCC: {
      CHLCC::DelusionTrigger::GetInstance().Update(dt);
      CHLCC::ButterflyEffect::GetInstance().Update(dt);
      CHLCC::BubblesEffect::GetInstance().Update(dt);
      CHLCCScanlineOffsetY = fmod(dt * 60 + CHLCCScanlineOffsetY, 300.0f);
    } break;
    case GameSpecificType::CC: {
      UpdateCCButtonGuide(dt);
      UpdateCCAtChanScrollbar();
    } break;
    case GameSpecificType::CCLCC: {
      UpdateCCButtonGuide(dt);
      UpdateCCAtChanScrollbar();
      CCLCC::YesNoTrigger::GetInstance().Update(dt);
      CCLCC::DelusionTrigger::GetInstance().Update(dt);
      CCLCC::MapSystem::GetInstance().Update(dt);
    } break;
    case GameSpecificType::RNE:
      break;
    case GameSpecificType::Dash:
      break;
    case GameSpecificType::None:
      break;
  }
}

void RenderEarlyMain() {
  switch (Profile::GameSpecific::Get().GameSpecificType) {
    case GameSpecificType::CHLCC: {
      CHLCC::EyecatchEffect::GetInstance().RenderMain();
    } break;
    case GameSpecificType::Dash:
    case GameSpecificType::RNE:
    case GameSpecificType::CC:
    case GameSpecificType::CCLCC:
    case GameSpecificType::None:
      break;
  }
}

void RenderMain() {
  switch (Profile::GameSpecific::Get().GameSpecificType) {
    case GameSpecificType::CHLCC: {
      CHLCC::DelusionTrigger::GetInstance().Render();
    } break;
    case GameSpecificType::Dash: {
      /////////// DaSH hack kind of? ///////
      if (GetFlag(SF_Pokecon_Disable) || GetFlag(SF_Pokecon_Open) ||
          Renderer->Scene->MainCamera.CameraTransform.Position !=
              Profile::Scene3D::Get().DefaultCameraPosition)
        SetFlag(SF_DATEDISPLAY, 0);
      else
        SetFlag(SF_DATEDISPLAY, 1);
    }
      [[fallthrough]];
    case GameSpecificType::RNE: {
      if (GetFlag(SF_Pokecon_Open)) {
        SetFlag(SF_DATEDISPLAY, 0);
        // hack
        ScrWork[SW_POKECON_BOOTANIMECT] = 0;
        ScrWork[SW_POKECON_SHUTDOWNANIMECT] = 0;
        ScrWork[SW_POKECON_MENUSELANIMECT] = 0;
      }
    } break;
    case GameSpecificType::CC:
      break;
    case GameSpecificType::CCLCC:
      break;
    case GameSpecificType::None:
      break;
  }
}

void RenderLayer(uint32_t layer) {
  int layerInt = static_cast<int>(layer);
  switch (Profile::GameSpecific::Get().GameSpecificType) {
    case GameSpecificType::CHLCC: {
      CHLCC::EyecatchEffect::GetInstance().RenderLayer(layer);
      if (ScrWork[SW_MONITOR_SCANLINE_ENABLED] &&
          layerInt == ScrWork[SW_MONITOR_SCANLINE_PRI]) {
        Renderer->DrawSprite(Profile::GameSpecific::Get().MonitorScanline,
                             RectF{0.0f, 0.0f, Profile::Game::Get().DesignWidth,
                                   Profile::Game::Get().DesignHeight},
                             glm::vec4{glm::vec3{1.0f}, 26 / 255.0f});
        float y = (299 - CHLCCScanlineOffsetY) * 1000.0f / 300 - 200;
        Renderer->DrawQuad(
            RectF{0.0f, y, Profile::Game::Get().DesignWidth, 200},
            glm::vec4{glm::vec3{0.0f}, 88 / 255.0f});
      }
      if (ScrWork[SW_BUTTERFLY_ALPHA] &&
          layerInt == ScrWork[SW_BUTTERFLY_PRI]) {
        CHLCC::ButterflyEffect::GetInstance().Render();
      }
      if (ScrWork[SW_BUBBLES_ALPHA] && layerInt == ScrWork[SW_BUBBLES_PRI]) {
        CHLCC::BubblesEffect::GetInstance().Render();
      }

      if (GetFlag(SF_TITLEMODE) && ScrWork[SW_TITLE_PRI] == layerInt) {
        if (UI ::TitleMenuPtr) UI::TitleMenuPtr->Render();
      }

    } break;
    case GameSpecificType::CC: {
    } break;
    case GameSpecificType::CCLCC: {
      if (ScrWork[SW_MAP_PRI] == layerInt && ScrWork[SW_MAP_ALPHA]) {
        CCLCC::MapSystem::GetInstance().Render();
      }

      if (ScrWork[SW_DELUSION_PRI] == layerInt)
        CCLCC::DelusionTrigger::GetInstance().Render();
      if (ScrWork[SW_YESNO_PRI] == layerInt) {
        CCLCC::YesNoTrigger::GetInstance().Render();
      }
    } break;
    case GameSpecificType::RNE:
      break;
    case GameSpecificType::Dash:
      break;
    case GameSpecificType::None:
      break;
  }
}

void RenderCCButtonGuide() {
  if (!GetFlag(SF_UIHIDDEN) && !GetFlag(2487)) {
    if (ScrWork[SW_UI_BTNGUIDE_PROG] != 0) {
      const auto& gameSpecific = Profile::GameSpecific::Get();
      const ButtonPrompt& guidePrompt =
          (*gameSpecific
                .UIButtonGuideSprites)[ScrWork[SW_UI_BTNGUIDE_TYPE] - 1];
      Sprite guideSprite = guidePrompt.PromptSprite;
      float guideXWidth =
          (ScrWork[SW_UI_BTNGUIDE_PROG] * Profile::Game::Get().DesignWidth) /
          32.0f;
      guideSprite.Bounds.Width = guideXWidth;
      Renderer->DrawSprite(
          guideSprite, glm::vec2{0.0f, gameSpecific.UIButtonGuideEndDisp->Y});
      if (guideXWidth < Profile::Game::Get().DesignWidth) {
        Sprite guideSprite2 = guideSprite;
        std::array<glm::vec4, 4> tints = {
            glm::vec4{1.0f, 1.0f, 1.0f, 1.0f},
            glm::vec4{1.0f, 1.0f, 1.0f, 1.0f},
            glm::vec4{1.0f, 1.0f, 1.0f, 0.0f},
            glm::vec4{1.0f, 1.0f, 1.0f, 0.0f},
        };
        guideSprite2.Bounds.X = guideXWidth;
        guideSprite2.Bounds.Width = 60;

        CornersQuad dest = *gameSpecific.UIButtonGuideEndDisp;
        dest.Translate(glm::vec2{guideXWidth, 0});
        Renderer->DrawSprite(guideSprite2, dest, glm::mat4(1.0f), tints,
                             glm::vec3(0.0f), false);
      }
      DrawButtonPromptIcons(
          guidePrompt, glm::vec2{0.0f, gameSpecific.UIButtonGuideEndDisp->Y},
          glm::vec4(1.0f), guideXWidth);
    }
  }
}

void UpdateCCButtonGuide([[maybe_unused]] float dt) {
  if (ScrWork[SW_UI_BTNGUIDE_REQ] == 0) {
    if (ScrWork[SW_UI_BTNGUIDE_PROG] == 0) {
      ScrWork[SW_UI_BTNGUIDE_TYPE] = 0;
    } else {
      ScrWork[SW_UI_BTNGUIDE_PROG]--;
    }
  } else {
    ScrWork[SW_UI_BTNGUIDE_TYPE] = ScrWork[SW_UI_BTNGUIDE_REQ];
    if (ScrWork[SW_UI_BTNGUIDE_PROG] < 32) {
      ScrWork[SW_UI_BTNGUIDE_PROG]++;
    }
  }
}

static void UpdateCCAtChanScrollbar() {
  if (ScrWork[SW_UI_BTNGUIDE_TYPE] == 1) {
    static int dragOffset = 0;
    bool mouseHover = false;

    // From decompile
    const RectF thumbBounds{
        (float)-ScrWork[SW_BG1POSX +
                        Profile::Vm::Get().ScrWorkBgStructSize * 2] *
                1.5f -
            2.0f,
        (float)-ScrWork[SW_BG1POSY +
                        Profile::Vm::Get().ScrWorkBgStructSize * 2] *
                1.5f -
            2.0f,
        22.0f,
        112.0f,
    };
    const std::pair<int, int> bgYRange{-45, ScrWork[SW_ATCHAN_SCROLL_MAX]};

    // Empirical values
    const std::pair<float, float> mouseYRange{83.5f, 908.5f};

    const float slope = (bgYRange.second - bgYRange.first) /
                        (mouseYRange.second - mouseYRange.first);
    const float offset = bgYRange.first - (mouseYRange.first * slope);
    const int conversion = (int)(Input::CurMousePos.y * slope + offset);

    // Don't open backlog when scrolling
    if (Input::CurrentInputDevice == Input::Device::Mouse ||
        Input::CurrentInputDevice == Input::Device::Touch) {
      if (Input::MouseWheelDeltaY < 0 || Input::TouchFlickDown) {
        Vm::Interface::ForEachKbCustom(
            52, [](Input::KeyboardScanCode scancode) {
              Input::KeyboardButtonWentDown[scancode] = false;
            });
      }

      ScrWork[SW_BG1POSY] -= static_cast<int>(Input::MouseWheelDeltaY * 16.0f);
      mouseHover = thumbBounds.ContainsPoint(Input::CurMousePos);
      if (mouseHover) {
        if (Input::MouseButtonWentDown[SDL_BUTTON_LEFT]) {
          Audio::PlayInGroup(Audio::ACG_SE, "sysse", 2, false, 0.0f);

          dragOffset = conversion - ScrWork[SW_BG1POSY];
          Vm::Interface::PADinputMouseWentDown &= ~Vm::Interface::PAD1A;
        }
        RequestCursor(CursorType::Pointer);
      }

      if (ActiveCursorType == CursorType::Pointer) {
        if (Input::MouseButtonIsDown[SDL_BUTTON_LEFT]) {
          ScrWork[SW_BG1POSY] = conversion - dragOffset;
          RequestCursor(CursorType::Pointer);
        } else if (!mouseHover) {
          RequestCursor(CursorType::Default);
          dragOffset = 0;
        }
      }
    } else {
      RequestCursor(CursorType::Default);
      dragOffset = 0;
    }

    ScrWork[SW_BG1POSY] =
        std::clamp(ScrWork[SW_BG1POSY], bgYRange.first, bgYRange.second);
  }
}
}  // namespace GameSpecific
}  // namespace UI
}  // namespace Impacto
