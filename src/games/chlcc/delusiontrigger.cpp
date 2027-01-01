#include "delusiontrigger.h"
#include <cmath>
#include <numbers>
#include "../../renderer/renderer.h"
#include "../../renderer/window.h"
#include "../../inputsystem.h"
#include "../../vm/interface/input.h"
#include "../../mem.h"
#include "../../profile/games/chlcc/delusiontrigger.h"
#include "../../profile/scriptvars.h"
#include "../../profile/configsystem.h"
#include "../../profile/vm.h"
#include "../../profile/game.h"
#include "../../profile/patch.h"
#include "../../audio/audiosystem.h"
#include "../../text/dialoguepage.h"
#include "../../userconfig.h"

namespace Impacto {
namespace UI {
namespace CHLCC {

using namespace Impacto::Profile::ScriptVars;
using namespace Impacto::Vm::Interface;

using enum MenuState;

DelusionTrigger::DelusionTrigger() : DelusionState(ScrWork[SW_DELUSION_STATE]) {
  HeartButtonFade.SetDuration(1.0f / 6.0f);
  HeartPulseAnimation.SetDuration(
      Profile::CHLCC::DelusionTrigger::Get().DelusionHeartPulseDuration * 0.5f);
  HeartPulseAnimation.LoopMode = AnimationLoopMode::ReverseDirection;
  LeftHeartFade.SetDuration(0.1f);
  RightHeartFade.SetDuration(0.1f);
  LeftHeartFade.Finish(AnimationDirection::In);
  RightHeartFade.Finish(AnimationDirection::In);
  const auto onHeartClick = [this](Widgets::ClickArea* target) {
    HeartButtonOnClick(target);
  };
  LeftHeartClickArea = Widgets::ClickArea(0, RectF(), onHeartClick);
  RightHeartClickArea = Widgets::ClickArea(1, RectF(), onHeartClick);
}

void DelusionTrigger::Show() {
  if (Profile::ConfigSystem::TriggerStopSkip) SkipModeEnabled = false;
  if (State != Shown && State != Showing) {
    State = Showing;
    DelusionState = DS_Neutral;
    MaskScaleFactor = 131072;
    SpinAngle = 62431;
    SpinRate = -3072;
    UnderlayerAlpha = 0;
    BackgroundAlpha = 0;
    AnimationState = 0;
    AnimCounter = 0;
    TriggerOnTintAlpha = 0;
    UnderlayerXOffset = 20000;
    UnderlayerXRate = 400;
    ShakeState = 0;
    MaskOffsetX = 0;
    SetFlag(SF_DELUSION_UI_ANIM_WAIT, 1);
    SetFlag(SF_DELUSION_UI_ANIMSWITCH_WAIT, 0);
    HeartPulseAnimation.StartIn(true);
  }
}
void DelusionTrigger::Hide() {
  if (State != Hidden && State != Hiding) {
    State = Hiding;
    AnimationState = 0;
    SetFlag(SF_DELUSION_UI_ANIM_WAIT, 1);
    SetFlag(SF_DELUSION_UI_ANIMSWITCH_WAIT, 0);
    TextSystem.DelusionTextFade.StartOut();
  }
}

void DelusionTrigger::UpdateHiding(float dt) {
  if (AnimationState < 13) {
    AnimCounter++;
    switch (AnimationState) {
      case 0:
      case 4: {
        MaskScaleFactor -= 1760;
        if (AnimCounter == 5) {
          AnimationState++;
          AnimCounter = 0;
        }
      } break;
      default: {
        if (AnimCounter == 5) {
          AnimationState++;
          AnimCounter = 0;
        }
      } break;
      case 2:
      case 6: {
        MaskScaleFactor += 1760;
        if (AnimCounter == 5) {
          AnimationState++;
          AnimCounter = 0;
        }
      } break;
      case 8: {
        MaskScaleFactor -= 3072;
        if (AnimCounter == 14) {
          AnimationState++;
          AnimCounter = 0;
        }
      } break;
      case 9: {
        if (AnimCounter == 30) {
          AnimCounter = 0;
          AnimationState = (DelusionState == DS_Positive)   ? 11
                           : (DelusionState == DS_Negative) ? 12
                                                            : 10;
        }
      } break;
      case 10: {
        MaskScaleFactor += 3072;
        if (AnimCounter > 17) {
          BackgroundAlpha -= 16;
        }
        if (AnimCounter == 50) {
          Reset();
        }
      } break;
      case 11: {
        SpinRate -= 24;
        MaskScaleFactor += 1536;
        if (AnimCounter > 67) {
          BackgroundAlpha -= 8;
        }
        if (AnimCounter == 100) {
          Reset();
        }
      } break;
      case 12: {
        SpinRate += 24;
        MaskScaleFactor += 1536;
        if (AnimCounter > 67) {
          BackgroundAlpha -= 8;
        }
        if (AnimCounter == 100) {
          Reset();
        }
      } break;
    }
  }
  UpdateBgFadeCT();
}

void DelusionTrigger::UpdateShowing(float dt) {
  switch (AnimationState) {
    case 0: {
      SpinRate += 24;
      MaskScaleFactor -= 736;

      if (UnderlayerAlpha < 256) {
        UnderlayerAlpha += 16;
      }
      if (BackgroundAlpha < 256) {
        BackgroundAlpha += 16;
      }

      if (SpinRate == 0) {
        AnimationState += 1;
        SpinRate = 1024;
      }
    } break;
    case 1:
    case 3:
    case 5: {
      AnimCounter += 1;
      if (AnimCounter == 5) {
        AnimationState += 1;
        SpinRate = 0;
        AnimCounter = 0;
      }
    } break;
    case 2: {
      AnimCounter += 1;
      if (AnimCounter == 15) {
        AnimationState += 1;
        AnimCounter = 0;
        SpinRate = -1024;
      }
    } break;
    case 4: {
      AnimCounter += 1;
      if (AnimCounter == 15) {
        AnimationState += 1;
        AnimCounter = 0;
        SpinRate = 1024;
      }
    } break;
    case 6: {
      AnimCounter += 1;
      if (AnimCounter == 20) {
        AnimationState += 1;
        AnimCounter = 0;
        SpinRate = -5;
      }
    } break;
    case 7: {
      MaskScaleFactor -= 1536;
      AnimCounter += 1;
      if (AnimCounter == 10) {
        AnimationState += 1;
        AnimCounter = 0;
      }
    } break;
    case 8: {
      MaskScaleFactor += 3072;
      if (MaskScaleFactor > 79999) {
        AnimationState = -1;
        AnimCounter = -1;
        SetFlag(SF_DELUSION_UI_ANIM_WAIT, 0);
      }
    } break;
    default:
      break;
  }
  UpdateBgFadeCT();
}

void DelusionTrigger::PlayClickSound() {
  Audio::Channels[Audio::AC_SE0 + 0]->SetVolume(
      (ScrWork[SW_SEVOL + 0] / 100.0f) * 0.3f);
  Audio::Channels[Audio::AC_SE0 + 0]->Play("se", 19, false, 0.0f);
}

void DelusionTrigger::TriggerLeft() {
  switch (ScrWork[SW_DELUSION_STATE]) {
    case DS_Neutral:
      ScrWork[SW_DELUSION_STATE] = DS_Positive;
      PlayClickSound();
      ShakeState = 6;
      break;
    case DS_Negative:
      ScrWork[SW_DELUSION_STATE] = DS_Neutral;
      break;
    case DS_Positive:
    default:
      break;
  }
}

void DelusionTrigger::TriggerRight() {
  switch (ScrWork[SW_DELUSION_STATE]) {
    case DS_Neutral:
      ScrWork[SW_DELUSION_STATE] = DS_Negative;
      PlayClickSound();
      ShakeState = 6;
      break;
    case DS_Positive:
      ScrWork[SW_DELUSION_STATE] = DS_Neutral;
      break;
    case DS_Negative:
    default:
      break;
  }
}

void DelusionTrigger::UpdateHeartButtons() {
  if (!Profile::Patch::Get().HasDelusionMouseSupport ||
      !UserConfig::EnhancementsSettings.CHLCC.DelusionMousePatch) {
    return;
  }
  if (HeartButtonFade.Progress == 0.0f) {
    return;
  }

  const auto& delusionTrigger = Profile::CHLCC::DelusionTrigger::Get();
  LeftHeartClickArea.Bounds =
      delusionTrigger.LeftDelusionHeartSprite.ScaledBounds().Translate(
          delusionTrigger.LeftDelusionHeartPos);
  RightHeartClickArea.Bounds =
      delusionTrigger.RightDelusionHeartSprite.ScaledBounds().Translate(
          delusionTrigger.RightDelusionHeartPos);

  if (ScrWork[SW_DELUSION_STATE] != DS_Positive) {
    LeftHeartClickArea.Show();
    LeftHeartClickArea.UpdateInput(0.0f);
  } else {
    LeftHeartClickArea.Hide();
  }
  LeftHeartClickArea.Update(0.0f);

  if (ScrWork[SW_DELUSION_STATE] != DS_Negative) {
    RightHeartClickArea.Show();
    RightHeartClickArea.UpdateInput(0.0f);
  } else {
    RightHeartClickArea.Hide();
  }
  RightHeartClickArea.Update(0.0f);

  if (Input::CurrentInputDevice == Input::Device::Mouse) {
    if (LeftHeartClickArea.Hovered || RightHeartClickArea.Hovered) {
      RequestCursor(CursorType::Pointer);
    }
  }
}

void DelusionTrigger::HeartButtonOnClick(Widgets::ClickArea* target) {
  PADinputMouseWentDown &= ~PAD1A;
  if (target->Id == 0) {
    TriggerLeft();
  } else {
    TriggerRight();
  }
}

void DelusionTrigger::UpdateShown(float dt) {
  MaskOffsetX = (ShakeState == 1)   ? 0
                : (ShakeState == 2) ? -16
                : (ShakeState == 3) ? 0
                : (ShakeState == 4) ? 18
                : (ShakeState == 5) ? 0
                : (ShakeState == 6) ? -20
                                    : 0;
  ShakeState = (ShakeState == 0) ? 0 : ShakeState - 1;
  bool anim = ShakeState != 0;
  if ((PADinputButtonWentDown & PAD1L2) &&
      TextSystem.DelusionTextFade.IsStopped()) {
    TriggerLeft();
  } else if ((PADinputButtonWentDown & PAD1R2) &&
             TextSystem.DelusionTextFade.IsStopped()) {
    TriggerRight();
  }
  AnimationState = 0;
  AnimCounter = 0;
  const AnimationDirection leftHeartDirection =
      (ScrWork[SW_DELUSION_STATE] == DS_Positive) ? AnimationDirection::Out
                                                  : AnimationDirection::In;
  const AnimationDirection rightHeartDirection =
      (ScrWork[SW_DELUSION_STATE] == DS_Negative) ? AnimationDirection::Out
                                                  : AnimationDirection::In;

  LeftHeartFade.Start(leftHeartDirection);
  RightHeartFade.Start(rightHeartDirection);
  LeftHeartFade.Update(dt);
  RightHeartFade.Update(dt);

  if (ScrWork[SW_DELUSION_STATE] != DS_Neutral) {
    if (TriggerOnTintAlpha < 104) {
      TriggerOnTintAlpha = TriggerOnTintAlpha + 4;
    }
    if (ScrWork[SW_DELUSION_STATE] == DS_Positive) {
      TriggerOnTint = RgbIntToFloat(0xffb0ce);
      if (SpinRate > -40) {
        SpinRate = SpinRate - 2;
        anim = true;
      }
      if (UnderlayerXRate < 2400) {
        UnderlayerXRate += 100;
        anim = true;
        if (UnderlayerXRate == 2400 && ScrWork[SW_DELUSION_POS_TXT_IDX] != 0) {
          TextSystem.DelusionSelectedLine =
              (ScrWork[SW_DELUSION_POS_TXT_IDX] - 1) * 3;
          TextSystem.Init();
        }
      }
    } else if (ScrWork[SW_DELUSION_STATE] == DS_Negative) {
      TriggerOnTint = ScrWork[SW_DELUSION_NEG_TXT_IDX]
                          ? RgbIntToFloat(0xffb0ce)
                          : RgbIntToFloat(0x2242e3);
      if (SpinRate < 40) {
        SpinRate = SpinRate + 2;
        anim = true;
      }
      if (UnderlayerXRate > -2400) {
        UnderlayerXRate -= 100;
        anim = true;
        if (UnderlayerXRate == -2400 && ScrWork[SW_DELUSION_NEG_TXT_IDX] != 0) {
          TextSystem.DelusionSelectedLine =
              (ScrWork[SW_DELUSION_NEG_TXT_IDX] - 1) * 3;
          TextSystem.Init();
        }
      }
    }
  } else {
    if ((TriggerOnTintAlpha != 0)) {
      TriggerOnTintAlpha -= 4;
    }
    if (TextSystem.DelusionTextFade.IsIn()) {
      TextSystem.DelusionTextFade.StartOut();
    }
    if (SpinRate < -5) {
      SpinRate = SpinRate + 2;
      anim = true;
    } else if (SpinRate > 5) {
      SpinRate = SpinRate - 2;
      anim = true;
    }
    if (UnderlayerXRate < -400) {
      UnderlayerXRate += 100;
      anim = true;
    } else if (UnderlayerXRate > 400) {
      UnderlayerXRate -= 100;
      anim = true;
    }
  }

  SetFlag(SF_DELUSION_UI_ANIM_WAIT, anim);
  SetFlag(SF_DELUSION_UI_ANIMSWITCH_WAIT, anim);
}

void DelusionTrigger::Update(float dt) {
  if (Profile::Patch::Get().HasDelusionMouseSupport &&
      UserConfig::EnhancementsSettings.CHLCC.DelusionMousePatch &&
      State != Hidden) {
    if (Profile::CHLCC::DelusionTrigger::Get().DelusionHeartPulseDuration >
        0.0f) {
      HeartPulseAnimation.Update(dt);
    }
  }
  AnimationDirection heartButtonDirection = AnimationDirection::Out;
  switch (State) {
    case Showing:
      heartButtonDirection = (AnimationState >= 9) ? AnimationDirection::In
                                                   : AnimationDirection::Out;
      break;
    case Shown:
      heartButtonDirection = AnimationDirection::In;
      break;
    case Hiding:
    case Hidden:
      heartButtonDirection = AnimationDirection::Out;
      break;
  }

  HeartButtonFade.Start(heartButtonDirection);
  HeartButtonFade.Update(dt);

  if (State == Showing) {
    UpdateShowing(dt);
  } else if (State == Hiding) {
    UpdateHiding(dt);
  } else if (State == Shown) {
    UpdateShown(dt);
  }
  TextSystem.Update(dt);

  if (State != Hidden) {
    UnderlayerXOffset += UnderlayerXRate;

    constexpr static int minOffset = 10000;
    constexpr static int range = 20000;

    int diff = UnderlayerXOffset - minOffset;
    int rem = diff % range;
    if (rem < 0) rem += range;
    UnderlayerXOffset = rem + minOffset;

    SpinAngle = ((SpinAngle + SpinRate) & 0xffff);
  }
}

bool DelusionTrigger::AreHeartButtonsVisible() const {
  if (State == Showing) {
    return AnimationState >= 9;
  }

  if (State == Hiding) {
    return false;
  }

  return State == Shown;
}

void DelusionTrigger::RenderHeartButton(Sprite const& sprite, glm::vec2 pos,
                                        bool hovered, float alpha) const {
  float pulse = 0.0f;
  if (Profile::CHLCC::DelusionTrigger::Get().DelusionHeartPulseDuration >
      0.0f) {
    pulse = glm::smoothstep(0.0f, 1.0f, HeartPulseAnimation.Progress);
  }
  const float scale =
      1.0f +
      Profile::CHLCC::DelusionTrigger::Get().DelusionHeartPulseScale * pulse;
  RectF dest = sprite.ScaledBounds();
  dest.ScaleAroundCenter({scale, scale});
  dest.Translate(pos);
  float finalAlpha = (hovered ? 1.0f : alpha) *
                     glm::smoothstep(0.0f, 1.0f, HeartButtonFade.Progress);

  Renderer->DrawSprite(sprite, dest, glm::vec4(1.0f, 1.0f, 1.0f, finalAlpha));
}

void DelusionTrigger::Render() {
  if (State == Hidden) return;
  const auto& delusionTrigger = Profile::CHLCC::DelusionTrigger::Get();
  Sprite ScaledMask = delusionTrigger.BackgroundSpriteMask;
  constexpr float aspect_ratio = 1280.0f / 720.0f;

  float newWidth = delusionTrigger.BackgroundSpriteMask.Bounds.Width *
                   65535.0f / MaskScaleFactor * aspect_ratio * 0.7f;
  float newHeight = delusionTrigger.BackgroundSpriteMask.Bounds.Height *
                    65535.0f / MaskScaleFactor * 0.7f;

  float deltaWidth =
      newWidth - delusionTrigger.BackgroundSpriteMask.Bounds.Width;
  float deltaHeight =
      newHeight - delusionTrigger.BackgroundSpriteMask.Bounds.Height;

  ScaledMask.Bounds.Width = newWidth;
  ScaledMask.Bounds.Height = newHeight;

  ScaledMask.Bounds.X = MaskOffsetX +
                        delusionTrigger.BackgroundSpriteMask.Bounds.X -
                        deltaWidth / 2.0f;
  ScaledMask.Bounds.Y =
      delusionTrigger.BackgroundSpriteMask.Bounds.Y - deltaHeight / 2.0f;

  TriggerOnTint[3] = TriggerOnTintAlpha * BackgroundAlpha / 65536.0f;
  Renderer->DrawQuad(RectF(0.0f, 0.0f, Profile::Game::Get().DesignWidth,
                           Profile::Game::Get().DesignHeight),
                     TriggerOnTint);

  Sprite mask = delusionTrigger.ScreenMask;
  mask.Bounds.X = UnderlayerXOffset / 1000.0f;

  const RectF spriteDest = {0.0f, 0.0f, Profile::Game::Get().DesignWidth,
                            Profile::Game::Get().DesignHeight};
  const CornersQuad maskDest =
      ScaledMask.Bounds.RotateAroundCenter(ScrWorkAngleToRad(SpinAngle));

  Renderer->DrawSprite(
      mask, spriteDest,
      glm::vec4(1.0f, 1.0f, 1.0f, (BackgroundAlpha * 160) / 65536.0f));

  TextSystem.Render();
  Renderer->DrawMaskedSpriteOverlay(
      delusionTrigger.BackgroundSprite, ScaledMask, spriteDest, maskDest,
      (BackgroundAlpha * 160) >> 8, 20, glm::mat4(1.0f), glm::vec4(1.0f), true);
  if (Profile::Patch::Get().HasDelusionMouseSupport &&
      UserConfig::EnhancementsSettings.CHLCC.DelusionMousePatch &&
      HeartButtonFade.Progress > 0.0f) {
    RenderHeartButton(delusionTrigger.LeftDelusionHeartSprite,
                      delusionTrigger.LeftDelusionHeartPos,
                      LeftHeartClickArea.Hovered,
                      glm::mix(0.25f, 0.75f, LeftHeartFade.Progress));

    RenderHeartButton(delusionTrigger.RightDelusionHeartSprite,
                      delusionTrigger.RightDelusionHeartPos,
                      RightHeartClickArea.Hovered,
                      glm::mix(0.25f, 0.75f, RightHeartFade.Progress));
  }
}

void DelusionTrigger::Load() {
  SetFlag(SF_DELUSION_UI_ANIM_WAIT, 0);
  State = Shown;
  ShakeState = 0;
  MaskOffsetX = 0;
  MaskScaleFactor = 82944;

  UnderlayerXOffset = 20000;
  AnimCounter = 0;
  SpinAngle = 62431;
  SpinRate = -5;
  BackgroundAlpha = 256;
  TextSystem.Clear();
  switch (DelusionState) {
    case DS_Neutral:
      TriggerOnTintAlpha = 0;
      TriggerOnTint = glm::vec4(0.0f);
      UnderlayerXRate = 400;
      break;
    case DS_Positive:
      TriggerOnTintAlpha = 104;
      TriggerOnTint = RgbIntToFloat(0xffb0ce);
      UnderlayerXRate = 2400;
      if (ScrWork[SW_DELUSION_POS_TXT_IDX] != 0) {
        TextSystem.DelusionSelectedLine =
            (ScrWork[SW_DELUSION_POS_TXT_IDX] - 1) * 3;
        TextSystem.Init();
      }
      break;
    case DS_Negative:
      TriggerOnTintAlpha = 104;
      UnderlayerXRate = -2400;
      TriggerOnTint = RgbIntToFloat(0x2242e3);
      if (ScrWork[SW_DELUSION_NEG_TXT_IDX] != 0) {
        TriggerOnTint = RgbIntToFloat(0xffb0ce);
        TextSystem.DelusionSelectedLine =
            (ScrWork[SW_DELUSION_NEG_TXT_IDX] - 1) * 3;
        TextSystem.Init();
      }
      break;
  }
  UpdateBgFadeCT();
}

void DelusionTrigger::Reset() {
  SetFlag(SF_DELUSION_UI_ANIM_WAIT, 0);
  State = Hidden;
  SpinAngle = 62431;
  SpinRate = 0;
  UnderlayerAlpha = 0;
  UnderlayerXOffset = 0;
  UnderlayerXRate = 0;
  TriggerOnTint = glm::vec4{};
  TriggerOnTintAlpha = 0;
  AnimCounter = 0;
  AnimationState = 0;
  ShakeState = 0;
  MaskScaleFactor = 65536;
  HeartButtonFade.StartOut(true);
  HeartPulseAnimation.StartIn(true);
  LeftHeartFade.Finish(AnimationDirection::In);
  RightHeartFade.Finish(AnimationDirection::In);
  TextSystem.Clear();
}

void DelusionTrigger::UpdateBgFadeCT() {
  auto bufId = GetBufferId(ScrWork[SW_EFF_CAP_BUF2]);
  ScrWork[SW_CAP1FADECT + bufId * Profile::Vm::Get().ScrWorkBgStructSize] =
      BackgroundAlpha;
}

DelusionTextSystem::DelusionTextSystem() {
  DelusionTextFade.SetDuration(
      Profile::CHLCC::DelusionTrigger::Get().DelusionTextFadeDuration);
}

void DelusionTextSystem::Init() {
  InitLineOffsets();
  InitLines();
  DelusionTextFade.StartIn();
}

void DelusionTextSystem::InitLineOffsets() {
  // Line offsets [0,1,2,0,1,2,0,1,2,...]
  for (size_t i = 0; i < LineOffsets.size(); ++i) {
    size_t computed = i / (LineOffsets.size() / GlyphLines.size());
    LineOffsets[i] = static_cast<uint8_t>(computed);
  }
  TextLineXOffset = 0;
  TextIndex = 0;
  std::shuffle(LineOffsets.begin(), LineOffsets.end(),
               std::mt19937{std::random_device{}()});
}

void DelusionTextSystem::InitLines() {
  for (auto& line : GlyphLines) line.fill(nullptr);
  for (size_t lineIdx = 0; lineIdx < GlyphLines.size(); ++lineIdx) {
    const int pastScreenStartIndex = static_cast<int>(std::ceil(
        Profile::Game::Get().DesignWidth /
        Profile::CHLCC::DelusionTrigger::Get().DelusionScaledGlyphWidth));

    size_t charOffset = pastScreenStartIndex;
    if (lineIdx != 1) charOffset = (std::rand() % 8) + pastScreenStartIndex * 2;

    FillLine(charOffset, GlyphLines[lineIdx]);
  }
}

void DelusionTextSystem::ScrollLine(size_t lineIdx) {
  auto& line = GlyphLines[lineIdx];

  std::shift_left(line.begin(), line.end(), 1);
  line[MaxCharsPerLine - 1] = nullptr;

  // Find the last non-empty glyph position, fill after it
  int lastGlyph = MaxCharsPerLine - 1;
  for (; lastGlyph >= 0; lastGlyph--) {
    if (line[lastGlyph] != nullptr) break;
  }
  size_t counter = lastGlyph + 1;
  FillLine(counter, line);
}

void DelusionTextSystem::FillLine(size_t& outStartIdx,
                                  std::span<const Sprite*> line) {
  while (true) {
    size_t offsetIndex = LineOffsets[TextIndex] + *DelusionSelectedLine;
    size_t charCnt = Profile::CHLCC::DelusionTrigger::Get()
                         .DelusionTextGlyphs[offsetIndex]
                         .size();
    if (outStartIdx + charCnt >= MaxCharsPerLine) break;

    TextIndex = (TextIndex + 1) % LineOffsets.size();
    outStartIdx++;

    const auto& glyphSrc =
        Profile::CHLCC::DelusionTrigger::Get().DelusionTextGlyphs[offsetIndex];
    for (size_t c = 0; c < charCnt && outStartIdx + c < MaxCharsPerLine; ++c)
      line[outStartIdx + c] = &glyphSrc[c];

    outStartIdx += charCnt;
  }
}

void DelusionTextSystem::Update(float dt) {
  DelusionTextFade.Update(dt);
  if (DelusionTextFade.IsOut()) {
    if (DelusionSelectedLine) DelusionSelectedLine.reset();
    return;
  };

  TextLineXOffset -=
      Profile::CHLCC::DelusionTrigger::Get().DelusionTextXVelocity * 60 * dt;

  const float wrapAmount =
      Profile::CHLCC::DelusionTrigger::Get().DelusionScaledGlyphWidth -
      Profile::CHLCC::DelusionTrigger::Get().DelusionTextXVelocity;
  if (TextLineXOffset < -wrapAmount) {
    TextLineXOffset += wrapAmount;
    for (size_t i = 0; i < GlyphLines.size(); ++i) ScrollLine(i);
  }
}

void DelusionTextSystem::Render() {
  if (DelusionTextFade.IsOut()) return;
  for (size_t i = 0; i < GlyphLines.size(); i++) {
    for (size_t j = 0; j < GlyphLines[i].size(); j++) {
      const Sprite* glyph = GlyphLines[i][j];
      if (!glyph) continue;
      const auto& delusionTrigger = Profile::CHLCC::DelusionTrigger::Get();
      const glm::vec2 translation{
          TextLineXOffset + delusionTrigger.DelusionScaledGlyphWidth * j,
          -delusionTrigger.DelusionTextLineSpacing +
              (delusionTrigger.DelusionScaledGlyphHeight +
               delusionTrigger.DelusionTextLineSpacing) *
                  i};
      CornersQuad quad{{
          .TL = {-delusionTrigger.DelusionScaledGlyphWidth / 2,
                 -delusionTrigger.DelusionScaledGlyphHeight / 2},
          .BL = {-delusionTrigger.DelusionScaledGlyphWidth / 2,
                 delusionTrigger.DelusionScaledGlyphHeight / 2},
          .TR = {delusionTrigger.DelusionScaledGlyphWidth / 2,
                 -delusionTrigger.DelusionScaledGlyphHeight / 2},
          .BR = {delusionTrigger.DelusionScaledGlyphWidth / 2,
                 delusionTrigger.DelusionScaledGlyphHeight / 2},
      }};
      const float zRots[] = {
          ScrWorkAngleToRad(
              static_cast<int>(translation.x * 38 + translation.y * 28965)) /
              2,
          ScrWorkAngleToRad(
              static_cast<int>(translation.x * 65 + translation.y * 14708)) /
              2,
          ScrWorkAngleToRad(
              static_cast<int>(translation.x * 34 + translation.y * 5651)) /
              2,
          ScrWorkAngleToRad(
              static_cast<int>(translation.x * 52 + translation.y * 18518)) /
              2,
      };
      glm::vec2* const corners[] = {&quad.TopLeft, &quad.BottomLeft,
                                    &quad.TopRight, &quad.BottomRight};

      for (int cornerIndex = 0; cornerIndex < 4; ++cornerIndex) {
        glm::vec2 result =
            Rotate2D(zRots[cornerIndex]) * glm::vec2{20.0f, 20.0f};
        *corners[cornerIndex] += glm::vec2(result) + translation;
      }
      Renderer->DrawSprite(
          *glyph, quad,
          RgbIntToFloat(0xffa0e0, (DelusionTextFade.Progress * 3.0f / 10.0f)));
    }
  }
}

void DelusionTextSystem::Clear() {
  for (auto& line : GlyphLines) {
    line.fill(nullptr);
  }

  TextIndex = 0;
  TextLineXOffset = 0;
  DelusionTextFade.Stop();
  DelusionTextFade.Progress = 0.0f;
  DelusionSelectedLine.reset();
}

}  // namespace CHLCC
}  // namespace UI
}  // namespace Impacto
