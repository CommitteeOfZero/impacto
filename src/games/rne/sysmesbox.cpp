#include "sysmesbox.h"

#include "../../profile/ui/sysmesbox.h"
#include "../../profile/games/rne/sysmesbox.h"
#include "../../profile/dialogue.h"
#include "../../profile/vm.h"
#include "../../profile/scriptvars.h"
#include "../../mem.h"
#include "../../inputsystem.h"
#include "../../renderer/renderer.h"
#include "../../audio/audiochannel.h"
#include "../../audio/audiosystem.h"

namespace Impacto {
namespace UI {
namespace RNE {

using namespace Impacto::UI::Widgets;
using namespace Impacto::Profile::ScriptVars;
using namespace Impacto::Profile::RNE::SysMesBox;

void SysMesBox::AddMessageItems() {
  const TextModeInfo& textModeInfo = GetTextModeInfo();
  const float lineHeight =
      textModeInfo.LineSpacing + textModeInfo.TextGlyphSize.y;

  const float textBeginY = Profile::SysMesBox::Get().TextMiddleY -
                           (lineHeight * (4 + Messages.size()));
  for (size_t i = 0; i < Messages.size(); i++) {
    Label* const message =
        new Label(Messages[i].Glyphs, {0.0f, textBeginY + i * lineHeight},
                  RendererOutlineMode::None);

    MessageItems->Add(message, FDIR_DOWN);
  }
}

void SysMesBox::AddChoiceItems() {
  const Sprite nullSprite;
  const auto onClick = [this](auto* btn) { return ChoiceItemOnClick(btn); };

  if (Choices.size() == 1) {
    WidgetOK = new Button(0, ButtonOK, ButtonOKHighlighted, nullSprite,
                          glm::vec2(ButtonRightX, 0.0f));
    WidgetOK->OnClickHandler = onClick;
    ChoiceItems->Add(WidgetOK, FDIR_RIGHT);

  } else if (Choices.size() == 2) {
    WidgetYes = new Button(0, ButtonYes, ButtonYesHighlighted, nullSprite,
                           glm::vec2(ButtonYesX, 0.0f));
    WidgetYes->OnClickHandler = onClick;
    ChoiceItems->Add(WidgetYes, FDIR_RIGHT);
    WidgetNo = new Button(1, ButtonNo, ButtonNoHighlighted, nullSprite,
                          glm::vec2(ButtonRightX, 0.0f));
    WidgetNo->OnClickHandler = onClick;
    ChoiceItems->Add(WidgetNo, FDIR_LEFT);
  }
}

void SysMesBox::Show() {
  UI::SysMesBox::Show();

  if (Profile::Vm::Get().GameInstructionSet == Vm::InstructionSet::RNE) {
    if (!ScrWork[SW_SYSMESANIMCTCUR]) {
      Audio::PlayInGroup(Audio::ACG_SE, "sysse", 16, false, 0.0f);
    }
  }
}

void SysMesBox::Hide() {
  if (Profile::Vm::Get().GameInstructionSet == Vm::InstructionSet::RNE) {
    Audio::PlayInGroup(Audio::ACG_SE, "sysse", 29, false, 0.0f);
  }
  UI::SysMesBox::Hide();
}

void SysMesBox::Update(float dt) {
  UI::SysMesBox::Update(dt);

  if (State == Hiding) {
    BoxAnimCount -= Profile::SysMesBox::Get().AnimationSpeed * dt;
    if (BoxAnimCount <= 0.0f) {
      BoxAnimCount = 0.0f;
    }
  } else if (State == Showing) {
    BoxAnimCount += Profile::SysMesBox::Get().AnimationSpeed * dt;
    if (BoxAnimCount >= ScrWork[SW_SYSMESANIMCTF]) {
      BoxAnimCount = static_cast<float>(ScrWork[SW_SYSMESANIMCTF]);
    }
  }

  ScrWork[SW_SYSMESANIMCTCUR] = static_cast<int>(BoxAnimCount);

  if (State != Hidden) {
    float linePosX = LinePositionXFirst;
    LineLength = LineWidthFirst;
    if (ScrWork[SW_SYSMESANIMCTCUR] > 1) {
      LineLength = LineWidthMultiplier * BoxAnimCount + LineWidthBase;
      linePosX = LinePositionX - LinePositionMultiplier * BoxAnimCount;
    }
    Line1.Bounds = RectF(linePosX + 1.0f, Line1SpriteY, LineLength + 2.0f,
                         LineSpriteHeight);
    Line2.Bounds = RectF(linePosX + 1.0f, Line2SpriteY, LineLength + 2.0f,
                         LineSpriteHeight);

    BoxProgressCount = BoxAnimCount - BoxDisplayStartCount;
    TextStartCount = 2 * Messages.size() + 8;
    if (BoxProgressCount >= TextStartCount) {
      BoxHeight = BoxTextFontSize * Messages.size() + BoxHeightBase;
    } else {
      BoxHeight = BoxHeightMultiplier * BoxProgressCount;
    }

    BoxTopY = BoxTopYBase - (BoxHeight / 2.0f);
    BoxBottomY = BoxTopY + BoxHeight;

    const float labelButtonSpriteOffsetX =
        (MessageLabelSpriteMultiplier *
         (BoxProgressCount - 2 * Messages.size() - 8));

    MessageLabel.Bounds =
        RectF(MessageLabelSpriteXBase - labelButtonSpriteOffsetX + 1.0f,
              MessageLabelSpriteY, labelButtonSpriteOffsetX - 2.0f,
              MessageLabelSpriteHeight);

    if (BoxProgressCount > TextStartCount) {
      if (State == Showing && FadeAnimation.IsOut())
        FadeAnimation.StartIn();
      else if (State == Hiding && FadeAnimation.IsIn())
        FadeAnimation.StartOut();
    }

    if (Choices.size() == 2) {
      float buttonYesSpriteWidth = ButtonYWidthBase + labelButtonSpriteOffsetX;
      if (buttonYesSpriteWidth > ButtonWidth)
        buttonYesSpriteWidth = ButtonWidth;
      WidgetYes->NormalSprite.Bounds = RectF(
          WidgetYes->NormalSprite.Bounds.X, WidgetYes->NormalSprite.Bounds.Y,
          buttonYesSpriteWidth, WidgetYes->NormalSprite.Bounds.Height);
      WidgetYes->FocusedSprite.Bounds = RectF(
          WidgetYes->FocusedSprite.Bounds.X, WidgetYes->FocusedSprite.Bounds.Y,
          buttonYesSpriteWidth, WidgetYes->FocusedSprite.Bounds.Height);
      ButtonYesX = ButtonYesDisplayXBase - labelButtonSpriteOffsetX;
      WidgetYes->MoveTo(glm::vec2(ButtonYesX, BoxBottomY - ButtonYOffset));
    }
    if (!Choices.empty()) {
      float buttonRightSpriteWidth =
          ButtonRightWidthBase + labelButtonSpriteOffsetX;
      ButtonRightX = ButtonRightDisplayXBase - buttonRightSpriteWidth;
      if (buttonRightSpriteWidth > ButtonWidth)
        buttonRightSpriteWidth = ButtonWidth;
      if (WidgetNo) {
        WidgetNo->NormalSprite.Bounds = RectF(
            WidgetNo->NormalSprite.Bounds.X, WidgetNo->NormalSprite.Bounds.Y,
            buttonRightSpriteWidth, WidgetNo->NormalSprite.Bounds.Height);
        WidgetNo->FocusedSprite.Bounds = RectF(
            WidgetNo->FocusedSprite.Bounds.X, WidgetNo->FocusedSprite.Bounds.Y,
            buttonRightSpriteWidth, WidgetNo->FocusedSprite.Bounds.Height);
        WidgetNo->MoveTo(glm::vec2(ButtonRightX, BoxBottomY - ButtonYOffset));
      }
      if (WidgetOK) {
        WidgetOK->NormalSprite.Bounds = RectF(
            WidgetOK->NormalSprite.Bounds.X, WidgetOK->NormalSprite.Bounds.Y,
            buttonRightSpriteWidth, WidgetOK->NormalSprite.Bounds.Height);
        WidgetOK->FocusedSprite.Bounds = RectF(
            WidgetOK->FocusedSprite.Bounds.X, WidgetOK->FocusedSprite.Bounds.Y,
            buttonRightSpriteWidth, WidgetOK->FocusedSprite.Bounds.Height);
        WidgetOK->MoveTo(glm::vec2(ButtonRightX, BoxBottomY - ButtonYOffset));
      }
    }
  }
}

void SysMesBox::UpdateInput(float dt) {
  if (!IsFocused) return;

  const auto* const prevSelected = CurrentlyFocusedElement;
  UI::SysMesBox::UpdateInput(dt);
  if (CurrentlyFocusedElement && prevSelected != CurrentlyFocusedElement) {
    Audio::PlayInGroup(Audio::ACG_SE, "sysse", 1, false, 0.0f);
  }
}

void SysMesBox::Render() {
  if (State == Hidden) return;

  const glm::vec4 col(1.0f, 1.0f, 1.0f, 1.0f);

  if (BoxAnimCount > BoxDisplayStartCount) {
    Renderer->DrawQuad(
        RectF(BoxDisplayX, BoxTopY - 1.0f, BoxWidth, BoxHeight + 2.0f),
        glm::vec4(1.0f, 1.0f, 1.0f, 0.75f));
    Renderer->DrawSprite(BoxDecorationTop,
                         glm::vec2(BoxDisplayX, BoxTopY - 3.0f), col);
    if (Profile::SysMesBox::Get().Type == SysMesBoxType::Dash) {
      Renderer->DrawSprite(
          BoxDecorationBottom,
          glm::vec2(BoxDisplayX,
                    BoxBottomY - BoxDecorationBottom.Bounds.Height + 3.0f),
          col);
    } else {
      Renderer->DrawSprite(BoxDecorationBottom,
                           glm::vec2(BoxDisplayX, BoxBottomY - 3.0f), col);
    }

    if (BoxProgressCount > TextStartCount) {
      const glm::vec4 texCol(1.0f, 1.0f, 1.0f, FadeAnimation.Progress);
      if (BoxHeight > TextDecorationStart) {
        Renderer->DrawSprite(
            TextDecoration,
            glm::vec2(BoxDisplayX, BoxTopY + TextDecorationTopYOffset), texCol);
        Renderer->DrawSprite(
            TextDecoration,
            glm::vec2(BoxDisplayX, BoxBottomY - TextDecorationBottomYOffset),
            texCol);
      }
      Renderer->DrawSprite(MessageLabel, glm::vec2(BoxDisplayX, BoxTopY + 3.0f),
                           texCol);

      MessageItems->Tint.a = texCol.a;
      MessageItems->Render();
      ChoiceItems->Tint.a = texCol.a;
      ChoiceItems->Render();
    }

  } else {
    Renderer->DrawSprite(
        Line1, glm::vec2(LineDisplayXBase - (LineLength / 2.0f), Line1DisplayY),
        col);
    Renderer->DrawSprite(
        Line2, glm::vec2(LineDisplayXBase - (LineLength / 2.0f), Line2DisplayY),
        col);
  }
}

void SysMesBox::AddChoice(Vm::BufferOffsetContext ctx) {
  // No text based choices in R;NE
  Choices.emplace_back(TextPage());
}

}  // namespace RNE
}  // namespace UI
}  // namespace Impacto