#include "clearlistmenu.h"
#include <fmt/format.h>
#include <string>

#include "../../profile/ui/extramenus.h"
#include "../../profile/games/mo6tw/clearlistmenu.h"
#include "../../profile/ui/backlogmenu.h"
#include "../../profile/dialogue.h"
#include "../../renderer/renderer.h"
#include "../../mem.h"
#include "../../profile/scriptvars.h"
#include "../../vm/vm.h"
#include "../../vm/interface/input.h"
#include "../../data/savesystem.h"
#include "../../ui/widgets/mo6tw/scenelistentry.h"

namespace Impacto {
namespace UI {
namespace MO6TW {

using namespace Impacto::Profile::ScriptVars;

using namespace Impacto::Vm::Interface;

using namespace Impacto::UI::Widgets;

void ClearListMenu::ArrowLeftOnClick(Button* target) { MainItems->Previous(); }

void ClearListMenu::ArrowRightOnClick(Button* target) { MainItems->Next(); }

ClearListMenu::ClearListMenu() {
  FadeAnimation.Direction = AnimationDirection::In;
  FadeAnimation.LoopMode = AnimationLoopMode::Stop;
  const auto& clearListMenu = Profile::MO6TW::ClearListMenu::Get();
  FadeAnimation.DurationIn = clearListMenu.FadeInDuration;
  FadeAnimation.DurationOut = clearListMenu.FadeOutDuration;

  ArrowsAnimation.Direction = AnimationDirection::In;
  ArrowsAnimation.LoopMode = AnimationLoopMode::ReverseDirection;
  ArrowsAnimation.SetDuration(clearListMenu.ArrowsAnimationDuration);
  ArrowsAnimation.StartIn();

  MainItems = new Carousel(
      CDIR_HORIZONTAL,
      [this](auto* curPage, auto* nextPage) {
        return OnAdvancePage(curPage, nextPage);
      },
      [this](auto* curPage, auto* nextPage) {
        return OnGoBackPage(curPage, nextPage);
      });

  Arrows = new Group(this);
  Arrows->FocusLock = false;
  Sprite nullSprite = Sprite();
  nullSprite.Bounds = RectF(0.0f, 0.0f, 0.0f, 0.0f);
  auto arrowLeft =
      new Button(0, clearListMenu.ArrowLeft, clearListMenu.ArrowLeft,
                 nullSprite, clearListMenu.ArrowLeftPosition);
  arrowLeft->OnClickHandler = [this](auto* btn) {
    return ArrowLeftOnClick(btn);
  };
  auto arrowRight =
      new Button(1, clearListMenu.ArrowRight, clearListMenu.ArrowRight,
                 nullSprite, clearListMenu.ArrowRightPosition);
  arrowRight->OnClickHandler = [this](auto* btn) {
    return ArrowRightOnClick(btn);
  };

  Arrows->Add(arrowLeft);
  Arrows->Add(arrowRight);
  Arrows->VisibilityState = Shown;
}

void ClearListMenu::Show() {
  if (!IsInit) {
    InitMainPage();
    InitSceneTitlePage();
    InitEndingListPage();
    IsInit = true;
  }

  if (State != Shown) {
    State = Showing;
    FadeAnimation.StartIn();
    MainItems->Show();
    UpdateEndingCount();
    UpdateSceneCount();
    UpdateAlbumCount();
    UpdateCompletionPercentage();
    UpdateEndingList();
    UpdateSceneList();
    if (UI::FocusedMenu != 0) {
      LastFocusedMenu = UI::FocusedMenu;
      LastFocusedMenu->IsFocused = false;
    }
    IsFocused = true;
    UI::FocusedMenu = this;
  }
}
void ClearListMenu::Hide() {
  if (State != Hidden) {
    State = Hiding;
    FadeAnimation.StartOut();
    MainItems->Hide();
    if (LastFocusedMenu != 0) {
      UI::FocusedMenu = LastFocusedMenu;
      LastFocusedMenu->IsFocused = true;
    } else {
      UI::FocusedMenu = 0;
    }
    IsFocused = false;
  }
}

void ClearListMenu::UpdateInput(float dt) {
  Menu::UpdateInput(dt);
  if (State == Shown) {
    MainItems->UpdateInput(dt);
    Arrows->UpdateInput(dt);
    if ((PADinputButtonWentDown & PAD1DOWN ||
         PADinputButtonWentDown & PAD1UP) &&
        SceneTitleItems->HasFocus) {
      auto focusedEl = CurrentlyFocusedElement;
      if (focusedEl->Bounds.Y < SceneTitleItems->RenderingBounds.Y) {
        SceneListY +=
            Profile::MO6TW::ClearListMenu::Get().SceneListTextMargin.y;
      } else if (focusedEl->Bounds.Y + focusedEl->Bounds.Height >
                 SceneTitleItems->RenderingBounds.Y +
                     SceneTitleItems->RenderingBounds.Height) {
        SceneListY -=
            Profile::MO6TW::ClearListMenu::Get().SceneListTextMargin.y;
      }
    }
  }
}

void ClearListMenu::Update(float dt) {
  UpdateInput(dt);

  FadeAnimation.Update(dt);
  if (ScrWork[SW_PLAYDATA_ALPHA] < 256 && State == Shown) {
    Hide();
  } else if (ScrWork[SW_PLAYDATA_ALPHA] == 256 && State == Hidden) {
    Show();
  }

  if (ScrWork[SW_PLAYDATA_ALPHA] == 256 && FadeAnimation.IsIn())
    State = Shown;
  else if (FadeAnimation.IsOut()) {
    State = Hidden;
  }

  if (State != Hidden) {
    ArrowsAnimation.Update(dt);
    UpdatePlayTime();
    MainItems->Update(dt);
    Arrows->Update(dt);
    SceneTitleItems->MoveTo(glm::vec2(SceneTitleItems->Bounds.X, SceneListY));

    if (PreviousPage && PreviousPage->MoveAnimation.IsIn()) {
      PreviousPage->Hide();
    }
  }
}

void ClearListMenu::Render() {
  if (State == Hidden) return;

  glm::vec4 col(1.0f, 1.0f, 1.0f, FadeAnimation.Progress);
  Renderer->DrawSprite(Profile::MO6TW::ClearListMenu::Get().BackgroundSprite,
                       glm::vec2(0.0f, 0.0f), col);
  MainItems->Tint = col;
  MainItems->Render();
  Arrows->Tint =
      glm::vec4(1.0f, 1.0f, 1.0f, glm::step(0.5f, ArrowsAnimation.Progress));
  Arrows->Render();
}

void ClearListMenu::InitMainPage() {
  MainPage = new Group(this);
  MainPage->FocusLock = false;

  const auto& clearListMenu = Profile::MO6TW::ClearListMenu::Get();
  MainPage->Add(
      new Label(clearListMenu.ClearListLabel, clearListMenu.LabelPosition));
  MainPage->Add(new Label(clearListMenu.EndingsLabel,
                          clearListMenu.EndingsLabelPosition));
  MainPage->Add(new Label(clearListMenu.ClearListTextBackground,
                          clearListMenu.EndingsLabelPosition +
                              clearListMenu.ClearListTextBGOffset));
  MainPage->Add(
      new Label(clearListMenu.ScenesLabel, clearListMenu.ScenesLabelPosition));
  MainPage->Add(new Label(
      clearListMenu.ClearListTextBackground,
      clearListMenu.ScenesLabelPosition + clearListMenu.ClearListTextBGOffset));
  MainPage->Add(new Label(clearListMenu.CompletionLabel,
                          clearListMenu.CompletionLabelPosition));
  MainPage->Add(new Label(clearListMenu.ClearListTextBackground,
                          clearListMenu.CompletionLabelPosition +
                              clearListMenu.ClearListTextBGOffset));
  MainPage->Add(
      new Label(clearListMenu.AlbumLabel, clearListMenu.AlbumLabelPosition));
  MainPage->Add(new Label(
      clearListMenu.ClearListTextBackground,
      clearListMenu.AlbumLabelPosition + clearListMenu.ClearListTextBGOffset));
  MainPage->Add(new Label(clearListMenu.PlayTimeLabel,
                          clearListMenu.PlayTimeLabelPosition));
  MainPage->Add(new Label(clearListMenu.ClearListTextBackground,
                          clearListMenu.PlayTimeLabelPosition +
                              clearListMenu.ClearListTextBGOffset));

  Vm::Sc3VmThread dummy;
  uint16_t sc3StringBuffer[10];
  Vm::Sc3Stream sc3StrStream(sc3StringBuffer);

  auto separator = Vm::ScriptGetTextTableStrAddress(
      clearListMenu.SeparatorTable, clearListMenu.SeparatorEntry);
  dummy.IpOffset = separator.IpOffset;
  dummy.ScriptBufferId = separator.BufferId;
  const auto& dialogue = Profile::Dialogue::Get();
  SeparatorWidth = TextGetPlainLineWidth(&dummy, *dialogue.DialogueFont,
                                         clearListMenu.FontSize);

  // Ending count
  TextGetSc3String(fmt::to_string(clearListMenu.EndingCount), sc3StringBuffer);
  EndingCountWidth = TextGetPlainLineWidth(sc3StrStream, *dialogue.DialogueFont,
                                           clearListMenu.FontSize);
  sc3StrStream = Vm::Sc3Stream(sc3StringBuffer);
  MainPage->Add(new Label(
      sc3StrStream,
      glm::vec2((clearListMenu.EndingsLabelPosition.x - EndingCountWidth) +
                    clearListMenu.EndingCountPosition.x,
                clearListMenu.EndingCountPosition.y),
      clearListMenu.FontSize, RendererOutlineMode::None,
      clearListMenu.ClearListColorIndex));

  MainPage->Add(new Label(separator,
                          glm::vec2((clearListMenu.EndingsLabelPosition.x -
                                     (EndingCountWidth + SeparatorWidth)) +
                                        clearListMenu.EndingCountPosition.x,
                                    clearListMenu.EndingCountPosition.y),
                          clearListMenu.FontSize, RendererOutlineMode::None,
                          clearListMenu.ClearListColorIndex));

  UnlockedEndingCount = new Label();
  MainPage->Add(UnlockedEndingCount);

  // Scene count
  TextGetSc3String(fmt::to_string(clearListMenu.SceneCount), sc3StringBuffer);
  SceneCountWidth = TextGetPlainLineWidth(sc3StrStream, *dialogue.DialogueFont,
                                          clearListMenu.FontSize);
  sc3StrStream = Vm::Sc3Stream(sc3StringBuffer);
  MainPage->Add(new Label(
      sc3StrStream,
      glm::vec2((clearListMenu.ScenesLabelPosition.x - SceneCountWidth) +
                    clearListMenu.SceneCountPosition.x,
                clearListMenu.SceneCountPosition.y),
      clearListMenu.FontSize, RendererOutlineMode::None,
      clearListMenu.ClearListColorIndex));
  MainPage->Add(new Label(separator,
                          glm::vec2((clearListMenu.ScenesLabelPosition.x -
                                     (SceneCountWidth + SeparatorWidth)) +
                                        clearListMenu.SceneCountPosition.x,
                                    clearListMenu.SceneCountPosition.y),
                          clearListMenu.FontSize, RendererOutlineMode::None,
                          clearListMenu.ClearListColorIndex));

  UnlockedSceneCount = new Label();
  MainPage->Add(UnlockedSceneCount);

  // Completion percentage
  CompletionPercentage = new Label();
  MainPage->Add(CompletionPercentage);

  // Album count
  int totalCount = 0, unlockedCount = 0;
  SaveSystem::GetViewedEVsCount(&totalCount, &unlockedCount);
  TextGetSc3String(fmt::to_string(totalCount), sc3StringBuffer);
  sc3StrStream = Vm::Sc3Stream(sc3StringBuffer);
  AlbumCountWidth = TextGetPlainLineWidth(sc3StrStream, *dialogue.DialogueFont,
                                          clearListMenu.FontSize);
  sc3StrStream = Vm::Sc3Stream(sc3StringBuffer);
  MainPage->Add(new Label(
      sc3StrStream,
      glm::vec2((clearListMenu.AlbumLabelPosition.x - AlbumCountWidth) +
                    clearListMenu.AlbumCountPosition.x,
                clearListMenu.AlbumCountPosition.y),
      clearListMenu.FontSize, RendererOutlineMode::None,
      clearListMenu.ClearListColorIndex));

  MainPage->Add(new Label(separator,
                          glm::vec2((clearListMenu.AlbumLabelPosition.x -
                                     (AlbumCountWidth + SeparatorWidth)) +
                                        clearListMenu.AlbumCountPosition.x,
                                    clearListMenu.AlbumCountPosition.y),
                          clearListMenu.FontSize, RendererOutlineMode::None,
                          clearListMenu.ClearListColorIndex));

  UnlockedAlbumCount = new Label();
  MainPage->Add(UnlockedAlbumCount);

  // Play time
  auto secondsText = Vm::ScriptGetTextTableStrAddress(
      clearListMenu.PlayTimeTextTable, clearListMenu.PlayTimeSecondsTextEntry);
  dummy.SetIp(secondsText);
  SecondsTextWidth = TextGetPlainLineWidth(&dummy, *dialogue.DialogueFont,
                                           clearListMenu.FontSize);
  MainPage->Add(new Label(
      secondsText,
      glm::vec2(clearListMenu.PlayTimeLabelPosition.x - SecondsTextWidth +
                    clearListMenu.PlayTimeSecondsTextPosition.x,
                clearListMenu.PlayTimeSecondsTextPosition.y),
      clearListMenu.FontSize, RendererOutlineMode::None,
      clearListMenu.ClearListColorIndex));

  auto minutesText = Vm::ScriptGetTextTableStrAddress(
      clearListMenu.PlayTimeTextTable, clearListMenu.PlayTimeMinutesTextEntry);
  dummy.SetIp(minutesText);
  MinutesTextWidth = TextGetPlainLineWidth(&dummy, *dialogue.DialogueFont,
                                           clearListMenu.FontSize);
  MainPage->Add(
      new Label(minutesText,
                glm::vec2(clearListMenu.PlayTimeLabelPosition.x -
                              SecondsTextWidth - MinutesTextWidth +
                              clearListMenu.PlayTimeMinutesTextPosition.x,
                          clearListMenu.PlayTimeMinutesTextPosition.y),
                clearListMenu.FontSize, RendererOutlineMode::None,
                clearListMenu.ClearListColorIndex));

  auto hoursText = Vm::ScriptGetTextTableStrAddress(
      clearListMenu.PlayTimeTextTable, clearListMenu.PlayTimeHoursTextEntry);
  dummy.SetIp(hoursText);
  HoursTextWidth = TextGetPlainLineWidth(&dummy, *dialogue.DialogueFont,
                                         clearListMenu.FontSize);
  HoursText = new Label(
      hoursText,
      glm::vec2(clearListMenu.PlayTimeLabelPosition.x - SecondsTextWidth -
                    MinutesTextWidth - HoursTextWidth +
                    clearListMenu.PlayTimeHoursTextPosition.x,
                clearListMenu.PlayTimeHoursTextPosition.y),
      clearListMenu.FontSize, RendererOutlineMode::None,
      clearListMenu.ClearListColorIndex);
  HoursText->Tint.a = 0.0f;
  MainPage->Add(HoursText);
  PlaySeconds = new Label();
  MainPage->Add(PlaySeconds);
  PlayMinutes = new Label();
  MainPage->Add(PlayMinutes);
  PlayHours = new Label();
  PlayHours->Tint.a = 0.0f;
  MainPage->Add(PlayHours);

  UpdatePlayTime();

  MainPage->Show();

  MainItems->Add(MainPage);
}

void ClearListMenu::UpdateEndingCount() {
  uint16_t sc3StringBuffer[10];
  Vm::Sc3Stream stream(sc3StringBuffer);

  int unlockedEndingCount = 0;
  const auto& clearListMenu = Profile::MO6TW::ClearListMenu::Get();
  for (int i = 0; i < clearListMenu.EndingCount; i++) {
    unlockedEndingCount += GetFlag(SF_CLR_END1 + i);
  }
  TextGetSc3String(fmt::format("{:2}", unlockedEndingCount), sc3StringBuffer);
  float unlockedEndingCountWidth = TextGetPlainLineWidth(
      stream, *Profile::Dialogue::Get().DialogueFont, clearListMenu.FontSize);
  stream = Vm::Sc3Stream(sc3StringBuffer);
  const glm::vec2 unlockedEndingCountPos = {
      (clearListMenu.EndingsLabelPosition.x -
       (EndingCountWidth + SeparatorWidth + unlockedEndingCountWidth)) +
          clearListMenu.EndingCountPosition.x,
      clearListMenu.EndingCountPosition.y};
  UnlockedEndingCount->SetText(
      stream, unlockedEndingCountPos, clearListMenu.FontSize,
      RendererOutlineMode::None, clearListMenu.ClearListColorIndex);
}

void ClearListMenu::UpdateSceneCount() {
  uint16_t sc3StringBuffer[10];
  Vm::Sc3Stream stream(sc3StringBuffer);
  int unlockedSceneCount = 0;
  const auto& clearListMenu = Profile::MO6TW::ClearListMenu::Get();
  for (int i = 0; i < clearListMenu.SceneCount; ++i) {
    unlockedSceneCount += GetFlag(SF_SCN_CLR1 + i);
  }
  TextGetSc3String(fmt::to_string(unlockedSceneCount), sc3StringBuffer);
  float unlockedSceneCountWidth = TextGetPlainLineWidth(
      stream, *Profile::Dialogue::Get().DialogueFont, clearListMenu.FontSize);
  stream = Vm::Sc3Stream(sc3StringBuffer);
  const glm::vec2 unlockedSceneCountPos = {
      (clearListMenu.ScenesLabelPosition.x -
       (SceneCountWidth + SeparatorWidth + unlockedSceneCountWidth)) +
          clearListMenu.SceneCountPosition.x,
      clearListMenu.SceneCountPosition.y};
  UnlockedSceneCount->SetText(stream, unlockedSceneCountPos,
                              clearListMenu.FontSize, RendererOutlineMode::None,
                              clearListMenu.ClearListColorIndex);
}

void ClearListMenu::UpdateAlbumCount() {
  uint16_t sc3StringBuffer[10];
  Vm::Sc3Stream stream(sc3StringBuffer);

  int totalCount = 0, unlockedCount = 0;
  SaveSystem::GetViewedEVsCount(&totalCount, &unlockedCount);
  TextGetSc3String(fmt::to_string(unlockedCount), sc3StringBuffer);
  const auto& clearListMenu = Profile::MO6TW::ClearListMenu::Get();
  float unlockedAlbumCountWidth = TextGetPlainLineWidth(
      stream, *Profile::Dialogue::Get().DialogueFont, clearListMenu.FontSize);
  stream = Vm::Sc3Stream(sc3StringBuffer);
  const glm::vec2 unlockedAlbumCountPos = {
      (clearListMenu.AlbumLabelPosition.x -
       (AlbumCountWidth + SeparatorWidth + unlockedAlbumCountWidth)) +
          clearListMenu.AlbumCountPosition.x,
      clearListMenu.AlbumCountPosition.y};
  UnlockedAlbumCount->SetText(stream, unlockedAlbumCountPos,
                              clearListMenu.FontSize, RendererOutlineMode::None,
                              clearListMenu.ClearListColorIndex);
}

void ClearListMenu::UpdateCompletionPercentage() {
  uint16_t sc3StringBuffer[10];
  Vm::Sc3Stream stream(sc3StringBuffer);

  int totalMessageCount = 0, readMessageCount = 0;

  SaveSystem::GetReadMessagesCount(&totalMessageCount, &readMessageCount);
  float readPercentage = readMessageCount / (float)totalMessageCount * 100.0f;
  TextGetSc3String(fmt::format("{:.2f}%", readPercentage), sc3StringBuffer);
  const auto& clearListMenu = Profile::MO6TW::ClearListMenu::Get();
  float percentageWidth = TextGetPlainLineWidth(
      stream, *Profile::Dialogue::Get().DialogueFont, clearListMenu.FontSize);
  stream = Vm::Sc3Stream(sc3StringBuffer);

  const glm::vec2 completionPercentagePos = {
      clearListMenu.CompletionLabelPosition.x - percentageWidth +
          clearListMenu.CompletionPosition.x,
      clearListMenu.CompletionPosition.y};
  CompletionPercentage->SetText(
      stream, completionPercentagePos, clearListMenu.FontSize,
      RendererOutlineMode::None, clearListMenu.ClearListColorIndex);
}

void ClearListMenu::UpdatePlayTime() {
  auto seconds = ScrWork[SW_TOTALPLAYTIME] % 3600 % 60;
  auto minutes = ScrWork[SW_TOTALPLAYTIME] % 3600 / 60;
  auto hours = ScrWork[SW_TOTALPLAYTIME] / 3600;

  uint16_t sc3StringBuffer[10];
  Vm::Sc3Stream stream(sc3StringBuffer);

  TextGetSc3String(fmt::format("{:2d}", seconds), sc3StringBuffer);
  const auto& clearListMenu = Profile::MO6TW::ClearListMenu::Get();
  float secondsWidth = TextGetPlainLineWidth(
      stream, *Profile::Dialogue::Get().DialogueFont, clearListMenu.FontSize);
  stream = Vm::Sc3Stream(sc3StringBuffer);
  const glm::vec2 playSecondsPos = {clearListMenu.PlayTimeLabelPosition.x -
                                        (SecondsTextWidth + secondsWidth) +
                                        clearListMenu.PlayTimeSecondsPosition.x,
                                    clearListMenu.PlayTimeSecondsPosition.y};
  PlaySeconds->SetText(stream, playSecondsPos, clearListMenu.FontSize,
                       RendererOutlineMode::None,
                       clearListMenu.ClearListColorIndex);
  TextGetSc3String(fmt::format("{:2d}", minutes), sc3StringBuffer);
  stream = Vm::Sc3Stream(sc3StringBuffer);
  float minutesWidth = TextGetPlainLineWidth(
      stream, *Profile::Dialogue::Get().DialogueFont, clearListMenu.FontSize);
  stream = Vm::Sc3Stream(sc3StringBuffer);
  const glm::vec2 playMinutesPos = {
      clearListMenu.PlayTimeLabelPosition.x -
          (SecondsTextWidth + MinutesTextWidth + minutesWidth) +
          clearListMenu.PlayTimeMinutesPosition.x,
      clearListMenu.PlayTimeMinutesPosition.y};
  PlayMinutes->SetText(stream, playMinutesPos, clearListMenu.FontSize,
                       RendererOutlineMode::None,
                       clearListMenu.ClearListColorIndex);

  if (hours != 0) {
    HoursText->Tint.a = FadeAnimation.Progress;
    PlayHours->Tint.a = FadeAnimation.Progress;
    TextGetSc3String(fmt::format("{:2d}", hours), sc3StringBuffer);
    stream = Vm::Sc3Stream(sc3StringBuffer);
    float hoursWidth = TextGetPlainLineWidth(
        stream, *Profile::Dialogue::Get().DialogueFont, clearListMenu.FontSize);
    stream = Vm::Sc3Stream(sc3StringBuffer);
    const glm::vec2 playHoursPos = {clearListMenu.PlayTimeLabelPosition.x -
                                        SecondsTextWidth - MinutesTextWidth -
                                        (HoursTextWidth + hoursWidth) +
                                        clearListMenu.PlayTimeHoursPosition.x,
                                    clearListMenu.PlayTimeHoursPosition.y};
    PlayHours->SetText(stream, playHoursPos, clearListMenu.FontSize,
                       RendererOutlineMode::None,
                       clearListMenu.ClearListColorIndex);
  } else {
    PlayHours->Tint.a = 0.0f;
    HoursText->Tint.a = 0.0f;
  }
}

void ClearListMenu::InitEndingListPage() {
  EndingListPage = new Group(this);
  EndingListPage->FocusLock = false;
  const auto& clearListMenu = Profile::MO6TW::ClearListMenu::Get();
  EndingNames = new Widget*[clearListMenu.EndingCount * 2];

  EndingListPage->Add(
      new Label(clearListMenu.EndingListLabel, clearListMenu.LabelPosition));
  EndingListPage->Add(
      new Label(clearListMenu.WindowSprite, clearListMenu.WindowPosition));

  auto numberLabelPos = clearListMenu.EndingsListNumberInitialPosition;
  auto textLabelPos = clearListMenu.EndingsListTextInitialPosition;
  int idx = 0;
  auto lockedText = Vm::ScriptGetTextTableStrAddress(
      clearListMenu.EndingsListTextLockedTable,
      clearListMenu.EndingsListTextLockedEntry);
  for (int i = 0; i < clearListMenu.EndingCount; i++) {
    auto numberLabel = new Label(fmt::format("{:2d}", i + 1), numberLabelPos,
                                 clearListMenu.EndingsListTextFontSize,
                                 RendererOutlineMode::None,
                                 clearListMenu.EndingsListTextColorIndex);
    numberLabelPos += clearListMenu.EndingsListTextMargin;

    auto lockedLabel = new Label(
        lockedText, textLabelPos, clearListMenu.EndingsListTextFontSize,
        RendererOutlineMode::None, clearListMenu.EndingsListTextColorIndex);
    auto unlockedLabel = new Label(
        Vm::ScriptGetTextTableStrAddress(clearListMenu.EndingsListTextTable, i),
        textLabelPos, clearListMenu.EndingsListTextFontSize,
        RendererOutlineMode::None, clearListMenu.EndingsListTextColorIndex);
    textLabelPos += clearListMenu.EndingsListTextMargin;

    EndingNames[idx] = unlockedLabel;
    idx += 1;
    EndingNames[idx] = lockedLabel;
    idx += 1;

    EndingListPage->Add(numberLabel);
    EndingListPage->Add(lockedLabel);
    EndingListPage->Add(unlockedLabel);
  }

  MainItems->Add(EndingListPage);
}

void ClearListMenu::UpdateEndingList() {
  int idx = 0;
  for (int i = 0; i < Profile::MO6TW::ClearListMenu::Get().EndingCount * 2;
       i += 2) {
    if (GetFlag(SF_CLR_END1 + idx)) {
      EndingNames[i]->Tint.a = 1.0f;
      EndingNames[i + 1]->Tint.a = 0.0f;
    } else {
      EndingNames[i + 1]->Tint.a = 1.0f;
      EndingNames[i]->Tint.a = 0.0f;
    }
    idx += 1;
  }
}

void ClearListMenu::InitSceneTitlePage() {
  SceneTitlePage = new Group(this);
  SceneTitlePage->FocusLock = false;
  const auto& clearListMenu = Profile::MO6TW::ClearListMenu::Get();
  SceneNames = new Widget*[clearListMenu.SceneCount * 2];

  SceneTitlePage->Add(
      new Label(clearListMenu.SceneTitleLabel, clearListMenu.LabelPosition));
  SceneTitlePage->Add(new Label(clearListMenu.WindowSpritePartLeft,
                                clearListMenu.WindowPosition));
  SceneTitlePage->Add(new Label(
      clearListMenu.WindowSpritePartRight,
      clearListMenu.WindowPosition +
          glm::vec2(clearListMenu.WindowSpritePartLeft.ScaledWidth(), 0.0f)));

  SceneTitleItems = new Group(this);
  SceneTitleItems->FocusLock = false;

  auto numberLabelPos = clearListMenu.SceneListNumberInitialPosition;
  auto textLabelPos = clearListMenu.SceneListTextInitialPosition;

  auto lockedText = Vm::ScriptGetTextTableStrAddress(
      clearListMenu.SceneTitleLockedTable, clearListMenu.SceneTitleLockedEntry);
  for (int i = 0; i < clearListMenu.SceneCount; i++) {
    auto numberLabel =
        new Label(fmt::format("{:2d}", i + 1), numberLabelPos,
                  clearListMenu.SceneListFontSize, RendererOutlineMode::None,
                  clearListMenu.SceneListColorIndex);
    numberLabelPos += clearListMenu.SceneListTextMargin;

    auto lockedLabel =
        new Label(lockedText, textLabelPos, clearListMenu.SceneListFontSize,
                  RendererOutlineMode::None, clearListMenu.SceneListColorIndex);
    auto unlockedLabel = new Label(
        Vm::ScriptGetTextTableStrAddress(clearListMenu.SceneListTextTable, i),
        textLabelPos, clearListMenu.SceneListFontSize,
        RendererOutlineMode::None, clearListMenu.SceneListColorIndex);
    textLabelPos += clearListMenu.SceneListTextMargin;
    SceneTitleItems->Add(new Widgets::MO6TW::SceneListEntry(
                             i, numberLabel, lockedLabel, unlockedLabel,
                             Profile::BacklogMenu::Get().EntryHighlight, true),
                         FDIR_DOWN);
  }

  float totalHeight =
      (clearListMenu.SceneListFontSize * clearListMenu.SceneCount) +
      ((clearListMenu.SceneListTextMargin.y - clearListMenu.SceneListFontSize) *
       (clearListMenu.SceneCount - 2));
  SceneTitleItems->RenderingBounds =
      clearListMenu.SceneTitleItemsRenderingBounds;
  SceneTitleItems->HoverBounds = clearListMenu.SceneTitleItemsRenderingBounds;
  SceneTitleItems->Bounds =
      RectF(clearListMenu.SceneListNumberInitialPosition.x,
            clearListMenu.SceneListNumberInitialPosition.y,
            clearListMenu.SceneTitleItemsWidth, totalHeight);
  SceneTitlePage->Add(SceneTitleItems);

  SceneListY = clearListMenu.ScrollbarStart;
  auto scrollbar = new Scrollbar(
      0, clearListMenu.ScrollbarPosition, clearListMenu.ScrollbarStart,
      clearListMenu.ScrollbarStart - totalHeight +
          clearListMenu.ScrollAreaHeight,
      &SceneListY, SBDIR_VERTICAL, clearListMenu.ScrollbarTrack,
      clearListMenu.ScrollbarThumb);
  scrollbar->SetScrollAreaBounds(SceneTitleItems->HoverBounds);
  SceneTitlePage->Add(scrollbar);

  MainItems->Add(SceneTitlePage);
}

void ClearListMenu::UpdateSceneList() {
  for (int i = 0; i < Profile::MO6TW::ClearListMenu::Get().SceneCount; i++) {
    auto entry = static_cast<Widgets::MO6TW::SceneListEntry*>(
        SceneTitleItems->Children.at(i));
    entry->IsLocked = !GetFlag(SF_SCN_CLR1 + i);
  }
}

// TEST
void ClearListMenu::OnAdvancePage(Widget* currentPage, Widget* nextPage) {
  currentPage->Move(glm::vec2(750.0f, 0.0f), 0.4f);
  nextPage->MoveTo(glm::vec2(-750.0f, 0.0f));
  nextPage->Move(glm::vec2(750.0f, 0.0f), 0.4f);
  nextPage->Show();
  CurrentPage = nextPage;
  PreviousPage = currentPage;
}

// TEST
void ClearListMenu::OnGoBackPage(Widget* currentPage, Widget* nextPage) {
  currentPage->Move(glm::vec2(-750.0f, 0.0f), 0.4f);
  nextPage->MoveTo(glm::vec2(750.0f, 0.0f));
  nextPage->Move(glm::vec2(-750.0f, 0.0f), 0.4f);
  nextPage->Show();
  CurrentPage = nextPage;
  PreviousPage = currentPage;
}

}  // namespace MO6TW
}  // namespace UI
}  // namespace Impacto