#include "selectionmenu.h"

#include "../profile/ui/selectionmenu.h"
#include "../profile/dialogue.h"
#include "../profile/game.h"
#include "../renderer/renderer.h"

namespace Impacto {
namespace UI {

using namespace Impacto::UI::Widgets;

void SelectionMenu::ChoiceItemOnClick(Button* target) {
  SelectedChoiceId = target->Id;
  ChoiceMade = true;
}

void SelectionMenu::InitSelectionMenu(bool isPlain) {
  IsPlain = isPlain;
  ChoiceCount = 0;
  ChoiceMade = false;
  ChoiceHeight = 0.0f;
  ChoiceWidthMax = FLT_MIN;
  ChoiceXMin = FLT_MAX;

  FadeAnimation.DurationIn =
      Profile::SelectionMenu::Get().FadeAnimationDurationInOut;
  FadeAnimation.DurationOut =
      Profile::SelectionMenu::Get().FadeAnimationDurationInOut;
  FadeAnimation.Direction = AnimationDirection::In;
  FadeAnimation.LoopMode = AnimationLoopMode::Stop;
}

void SelectionMenu::AddChoice(Vm::BufferOffsetContext ctx) {
  Impacto::Vm::Sc3VmThread dummy;
  dummy.IpOffset = ctx.IpOffset;
  dummy.ScriptBufferId = ctx.BufferId;
  Choices[ChoiceCount] =
      TextLayoutPlainLine(&dummy, 255, *Profile::Dialogue::Get().DialogueFont,
                          Profile::Dialogue::Get().DefaultFontSize,
                          Profile::Dialogue::Get().ColorTable[0], 1.0f,
                          glm::vec2(0.0f, 0.0f), TextAlignment::Left);

  ChoiceWidths[ChoiceCount] = GetTextWidth(Choices[ChoiceCount]);
  ChoiceCount++;
}

void SelectionMenu::Show() {
  ChoiceItems = new Widgets::Group(this);

  Sprite nullSprite = Sprite();
  nullSprite.Bounds = RectF(0.0f, 0.0f, 0.0f, 0.0f);

  auto onClick = [this](auto* btn) { return ChoiceItemOnClick(btn); };

  const auto& selectionMenu = Profile::SelectionMenu::Get();
  if (IsPlain) {
    float diff = 0.0f;
    float choiceY = (Profile::Game::Get().DesignHeight -
                     (ChoiceCount * (Profile::Dialogue::Get().DefaultFontSize +
                                     selectionMenu.PlainSelectionYSpacing))) /
                    2.0f;

    for (int i = 0; i < ChoiceCount; i++) {
      if (ChoiceWidths[i] > ChoiceWidthMax) ChoiceWidthMax = ChoiceWidths[i];

      diff = (Profile::Game::Get().DesignWidth - ChoiceWidths[i]) / 2.0f;
      for (ProcessedTextGlyph& glyph : Choices[i]) {
        glyph.MoveTo({glyph.Position.x + diff, choiceY});
      }

      if (Choices[i][0].DestRect.X < ChoiceXMin)
        ChoiceXMin = Choices[i][0].DestRect.X;

      ChoiceHeight += Profile::Dialogue::Get().DefaultFontSize +
                      selectionMenu.PlainSelectionYSpacing;
      choiceY += Profile::Dialogue::Get().DefaultFontSize +
                 selectionMenu.PlainSelectionYSpacing;

      Button* choice = new Button(
          i, nullSprite, nullSprite, selectionMenu.SelectionHighlight,
          glm::vec2(Choices[i][0].DestRect.X, Choices[i][0].DestRect.Y));

      choice->SetText(Choices[i], ChoiceWidths[i],
                      Profile::Dialogue::Get().DefaultFontSize,
                      RendererOutlineMode::Full);
      choice->OnClickHandler = onClick;

      ChoiceItems->Add(choice, FDIR_DOWN);
    }
    ChoiceHeight -= selectionMenu.PlainSelectionYSpacing;
  } else {
    float diff = 0.0f;
    float choiceY = 0.0f;

    CurrentSelBackgroundY = selectionMenu.SelectionBackgroundY[ChoiceCount - 1];
    choiceY = selectionMenu.SelectionBackgroundY[ChoiceCount - 1] +
              (selectionMenu.SelectionBackground.Bounds.Height -
               Profile::Dialogue::Get().DefaultFontSize) /
                  2.0f;

    for (int i = 0; i < ChoiceCount; i++) {
      diff = (Profile::Game::Get().DesignWidth - ChoiceWidths[i]) / 2.0f;
      for (ProcessedTextGlyph& glyph : Choices[i]) {
        glyph.MoveTo({glyph.Position.x + diff, choiceY});
      }
      choiceY += selectionMenu.SelectionYSpacing;

      Button* choice = new Button(
          i, nullSprite, selectionMenu.SelectionFocused,
          selectionMenu.SelectionHighlight,
          glm::vec2(Choices[i][0].DestRect.X, Choices[i][0].DestRect.Y));

      choice->SetText(Choices[i], ChoiceWidths[i],
                      Profile::Dialogue::Get().DefaultFontSize,
                      RendererOutlineMode::Full);
      choice->OnClickHandler = onClick;
      if (!selectionMenu.HighlightTextOnly) {
        choice->Bounds =
            RectF(selectionMenu.SelectionBackgroundX,
                  CurrentSelBackgroundY + (i * selectionMenu.SelectionYSpacing),
                  selectionMenu.SelectionBackground.ScaledWidth(),
                  selectionMenu.SelectionBackground.ScaledHeight());
      }

      ChoiceItems->Add(choice, FDIR_DOWN);
    }
  }

  ChoiceItems->Show();
  FadeAnimation.StartIn();
  State = Showing;
  Menu::Show();
}

void SelectionMenu::Hide() {
  FadeAnimation.StartOut();
  State = Hiding;
  memset(FocusStart, 0, sizeof(FocusStart));
  if (CurrentlyFocusedElement) CurrentlyFocusedElement->HasFocus = false;
  CurrentlyFocusedElement = 0;
  Menu::Hide();
}

void SelectionMenu::Update(float dt) {
  UpdateInput(dt);
  FadeAnimation.Update(dt);
  if (State != Hidden) {
    if (FadeAnimation.IsIn()) State = Shown;
    if (FadeAnimation.IsOut()) State = Hidden;
    ChoiceItems->Update(dt);
    ChoiceItems->UpdateInput(dt);
  }
}
void SelectionMenu::Render() {
  if (State == Hidden) return;

  glm::vec4 col(1.0f, 1.0f, 1.0f, FadeAnimation.Progress);
  const auto& selectionMenu = Profile::SelectionMenu::Get();
  if (IsPlain) {
    Renderer->DrawSprite(
        selectionMenu.PlainSelectionFrameTopLeft,
        glm::vec2(
            ChoiceXMin - selectionMenu.PlainSelectionFrameTopLeft.Bounds.Width,
            Choices[0][0].DestRect.Y -
                selectionMenu.PlainSelectionFrameTopLeft.Bounds.Height),
        col);
    Renderer->DrawSprite(
        selectionMenu.PlainSelectionFrameTopSide,
        RectF(ChoiceXMin,
              Choices[0][0].DestRect.Y -
                  selectionMenu.PlainSelectionFrameTopLeft.Bounds.Height,
              ChoiceWidthMax,
              selectionMenu.PlainSelectionFrameTopLeft.Bounds.Height),
        col);
    Renderer->DrawSprite(
        selectionMenu.PlainSelectionFrameTopRight,
        glm::vec2(ChoiceXMin + ChoiceWidthMax,
                  Choices[0][0].DestRect.Y -
                      selectionMenu.PlainSelectionFrameTopLeft.Bounds.Height),
        col);
    Renderer->DrawSprite(
        selectionMenu.PlainSelectionFrameLeftSide,
        RectF(
            ChoiceXMin - selectionMenu.PlainSelectionFrameTopLeft.Bounds.Width,
            Choices[0][0].DestRect.Y,
            selectionMenu.PlainSelectionFrameTopLeft.Bounds.Width,
            ChoiceHeight),
        col);
    Renderer->DrawSprite(
        selectionMenu.PlainSelectionFrameRightSide,
        RectF(ChoiceXMin + ChoiceWidthMax, Choices[0][0].DestRect.Y,
              selectionMenu.PlainSelectionFrameTopLeft.Bounds.Width,
              ChoiceHeight),
        col);
    Renderer->DrawSprite(
        selectionMenu.PlainSelectionFrameBottomLeft,
        glm::vec2(
            ChoiceXMin - selectionMenu.PlainSelectionFrameTopLeft.Bounds.Width,
            Choices[0][0].DestRect.Y + ChoiceHeight),
        col);
    Renderer->DrawSprite(selectionMenu.PlainSelectionFrameBottomRight,
                         glm::vec2(ChoiceXMin + ChoiceWidthMax,
                                   Choices[0][0].DestRect.Y + ChoiceHeight),
                         col);
    Renderer->DrawSprite(
        selectionMenu.PlainSelectionFrameBottomSide,
        RectF(ChoiceXMin, Choices[0][0].DestRect.Y + ChoiceHeight,
              ChoiceWidthMax,
              selectionMenu.PlainSelectionFrameTopLeft.Bounds.Height),
        col);
    Renderer->DrawSprite(selectionMenu.PlainSelectionFrameMiddle,
                         RectF(ChoiceXMin, Choices[0][0].DestRect.Y,
                               ChoiceWidthMax, ChoiceHeight),
                         col);
  } else {
    for (int i = 0; i < ChoiceCount; i++) {
      Renderer->DrawSprite(selectionMenu.SelectionBackground,
                           glm::vec2(selectionMenu.SelectionBackgroundX,
                                     CurrentSelBackgroundY +
                                         (i * selectionMenu.SelectionYSpacing)),
                           col);
    }
  }

  ChoiceItems->Tint = col;
  ChoiceItems->Render();
}

}  // namespace UI
}  // namespace Impacto