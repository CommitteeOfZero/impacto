#include "optionsmenu.h"

#include "../../ui/widgets/chlcc/optionsbutton.h"
#include "../../ui/widgets/chlcc/optionsslider.h"

#include "../../renderer/renderer.h"
#include "../../mem.h"
#include "../../profile/scriptvars.h"
#include "../../profile/ui/backlogmenu.h"
#include "../../profile/ui/optionsmenu.h"
#include "../../profile/games/chlcc/optionsmenu.h"
#include "../../profile/games/chlcc/commonmenu.h"
#include "../../data/tipssystem.h"
#include "../../vm/interface/input.h"
#include "../../inputsystem.h"
#include "../../profile/game.h"

#include "../../data/configsystem.h"
#include "../../profile/configsystem.h"
#include "../../audio/audiosystem.h"

namespace Impacto {
namespace UI {
namespace CHLCC {

using namespace Impacto::Profile::ScriptVars;
using namespace Impacto::ConfigSystem;

using namespace Impacto::Vm::Interface;

using namespace Impacto::UI::Widgets;
using namespace Impacto::UI::Widgets::CHLCC;

static std::unique_ptr<Widgets::Group> CreateTextPage(
    OptionsMenu* const menu,
    const std::function<void(OptionsEntry*)>& highlight) {
  std::unique_ptr<Group> textPage = std::make_unique<Group>(menu);
  const auto& optionsMenu = Profile::CHLCC::OptionsMenu::Get();
  RectF highlightBounds(0.0f, 0.0f,
                        optionsMenu.SelectedLabelSprite.ScaledWidth(),
                        optionsMenu.SelectedLabelSprite.ScaledHeight());

  const auto addButton =
      [&]<typename T>(
          size_t id, T& value, std::span<const T> values,
          std::span<const std::reference_wrapper<const Sprite>> sprites) {
        highlightBounds.X =
            Profile::CHLCC::OptionsMenu::Get().TextPageEntryPositions[id].x;
        highlightBounds.Y =
            Profile::CHLCC::OptionsMenu::Get().TextPageEntryPositions[id].y;
        textPage->Add(
            new OptionsButton<T>(value, values, sprites,
                                 highlightBounds.GetPos() +
                                     glm::vec2(highlightBounds.Width, 0.0f),
                                 highlightBounds, highlight),
            FDIR_DOWN);
      };

  // Basic settings
  {
    const std::array<std::reference_wrapper<const Sprite>, 2> sprites{
        optionsMenu.SettingDoSprite, optionsMenu.SettingDontSprite};
    addButton(0, TriggerStopSkip,
              std::span<const bool>(optionsMenu.TriggerStopSkipValues),
              sprites);
  }
  {
    const std::array<std::reference_wrapper<const Sprite>, 2> sprites{
        optionsMenu.SettingDoSprite, optionsMenu.SettingDontSprite};
    addButton(1, ShowTipsNotification,
              std::span<const bool>(optionsMenu.ShowTipsNotificationValues),
              sprites);
  }
  {
    const std::array<std::reference_wrapper<const Sprite>, 4> sprites{
        optionsMenu.SettingOnTriggerAndSceneSprite,
        optionsMenu.SettingDontSprite, optionsMenu.SettingOnTriggerSprite,
        optionsMenu.SettingOnSceneSprite};
    addButton(2, AutoQuickSave,
              std::span<const uint8_t>(optionsMenu.AutoQuickSaveValues),
              sprites);
  }
  {
    const std::array<std::reference_wrapper<const Sprite>, 2> sprites{
        optionsMenu.SettingTypeASprite, optionsMenu.SettingTypeBSprite};
    addButton(3, ControllerType,
              std::span<const uint8_t>(optionsMenu.ControllerTypeValues),
              sprites);
  }

  highlightBounds.X = optionsMenu.TextPageEntryPositions[4].x;
  highlightBounds.Y = optionsMenu.TextPageEntryPositions[4].y;
  textPage->Add(
      new OptionsSlider(
          ImageSize, 0.0f, 1.0f, optionsMenu.SliderBarBaseSprite,
          optionsMenu.SliderBarFillSprite,
          highlightBounds.GetPos() + glm::vec2(highlightBounds.Width, 0.0f),
          highlightBounds, highlight),
      FDIR_DOWN);

  // Text settings
  {
    const std::array<std::reference_wrapper<const Sprite>, 4> sprites{
        optionsMenu.SettingNormalSprite, optionsMenu.SettingFastSprite,
        optionsMenu.SettingInstantSprite, optionsMenu.SettingSlowSprite};
    addButton(5, TextSpeed, std::span<const float>(optionsMenu.TextSpeedValues),
              sprites);
  }
  {
    const std::array<std::reference_wrapper<const Sprite>, 3> sprites{
        optionsMenu.SettingNormalSprite, optionsMenu.SettingFastSprite,
        optionsMenu.SettingSlowSprite};
    addButton(6, AutoSpeed, std::span<const float>(optionsMenu.AutoSpeedValues),
              sprites);
  }
  {
    const std::array<std::reference_wrapper<const Sprite>, 2> sprites{
        optionsMenu.SettingReadSprite, optionsMenu.SettingAllSprite};
    addButton(7, SkipRead, std::span<const bool>(optionsMenu.SkipReadValues),
              sprites);
  }

  return textPage;
}

static std::unique_ptr<Widgets::Group> CreateSoundPage(
    OptionsMenu* const menu,
    const std::function<void(OptionsEntry*)>& highlight) {
  std::unique_ptr<Group> soundPage = std::make_unique<Group>(menu);
  const auto& optionsMenu = Profile::CHLCC::OptionsMenu::Get();
  RectF highlightBounds(0.0f, 0.0f,
                        optionsMenu.SelectedLabelSprite.ScaledWidth(),
                        optionsMenu.SelectedLabelSprite.ScaledHeight());

  const auto addButton =
      [&]<typename T>(
          size_t id, T& value, std::span<const T> values,
          std::span<const std::reference_wrapper<const Sprite>> sprites) {
        highlightBounds.X =
            Profile::CHLCC::OptionsMenu::Get().SoundPageEntryPositions[id].x;
        highlightBounds.Y =
            Profile::CHLCC::OptionsMenu::Get().SoundPageEntryPositions[id].y;
        const glm::vec2 topRight =
            highlightBounds.GetPos() + glm::vec2(highlightBounds.Width, 0.0f);
        soundPage->Add(new OptionsButton<T>(value, values, sprites, topRight,
                                            highlightBounds, highlight),
                       FDIR_DOWN);
      };
  const auto addSlider = [&](size_t id, float& value, float min, float max) {
    const auto& optionsMenu = Profile::CHLCC::OptionsMenu::Get();
    highlightBounds.X = optionsMenu.SoundPageEntryPositions[id].x;
    highlightBounds.Y = optionsMenu.SoundPageEntryPositions[id].y;
    const glm::vec2 topRight =
        highlightBounds.GetPos() + glm::vec2(highlightBounds.Width, 0.0f);
    soundPage->Add(
        new OptionsSlider(value, min, max, optionsMenu.SliderBarBaseSprite,
                          optionsMenu.SliderBarFillSprite, topRight,
                          highlightBounds, highlight),
        FDIR_DOWN);
  };

  addSlider(0, Audio::GroupVolumes[Audio::ACG_Voice], 0.0f, 1.0f);
  addSlider(1, Audio::GroupVolumes[Audio::ACG_BGM], 0.0f, 0.5f);
  addSlider(2, Audio::GroupVolumes[Audio::ACG_SE], 0.0f, 1.0f);
  addSlider(3, Audio::GroupVolumes[Audio::ACG_Movie], 0.0f, 1.0f);
  {
    const std::array<std::reference_wrapper<const Sprite>, 2> sprites{
        optionsMenu.SettingDoSprite, optionsMenu.SettingDontSprite};
    addButton(4, SyncVoice, std::span<const bool>(optionsMenu.SyncVoiceValues),
              sprites);
  }
  {
    const std::array<std::reference_wrapper<const Sprite>, 2> sprites{
        optionsMenu.SettingDontSprite, optionsMenu.SettingDoSprite};
    addButton(5, SkipVoice, std::span<const bool>(optionsMenu.SkipVoiceValues),
              sprites);
  }

  return soundPage;
}

static std::unique_ptr<Widgets::Group> CreateVoicePage(
    OptionsMenu* const menu,
    const std::function<void(OptionsEntry*)>& highlight) {
  std::unique_ptr<Group> voicePage = std::make_unique<Group>(menu);
  const auto& optionsMenu = Profile::CHLCC::OptionsMenu::Get();
  RectF highlightBounds(0.0f, 0.0f,
                        optionsMenu.SelectedLabelSprite.ScaledWidth(),
                        optionsMenu.SelectedLabelSprite.ScaledHeight());

  for (size_t i = 0; i < optionsMenu.VoicePageEntryPositions.size(); i++) {
    highlightBounds.X = optionsMenu.VoicePageEntryPositions[i].x;
    highlightBounds.Y = optionsMenu.VoicePageEntryPositions[i].y;
    const glm::vec2 topRight =
        highlightBounds.GetPos() + glm::vec2(highlightBounds.Width, 0.0f);

    voicePage->Add(new OptionsSlider(ConfigSystem::VoiceVolume[i], 0.0f, 1.0f,
                                     optionsMenu.SliderBarBaseSprite,
                                     optionsMenu.SliderBarFillSprite, topRight,
                                     highlightBounds, highlight,
                                     optionsMenu.VoiceMutedSprite),
                   FDIR_DOWN);
  }

  return voicePage;
}

OptionsMenu::OptionsMenu() : UI::OptionsMenu(), CommonMenu(true) {
  RememberLastPage = true;
  RememberHighlightedEntries = true;

  PageTransitionAnimation.SetDuration(
      Profile::CHLCC::OptionsMenu::Get().PageTransitionDuration);
  PageTransitionAnimation.SkipOnSkipMode = false;

  SelectedAnimation.DurationIn =
      Profile::CHLCC::OptionsMenu::Get().SelectedSlideDuration;
  SelectedAnimation.LoopMode = AnimationLoopMode::Loop;
  SelectedAnimation.SkipOnSkipMode = false;
  SelectedAnimation.StartIn();

  std::function<void(OptionsEntry*)> highlight = [this](auto* entry) {
    return Highlight(entry);
  };

  Pages.reserve(3);
  Pages.emplace_back(CreateTextPage(this, highlight));
  Pages.emplace_back(CreateSoundPage(this, highlight));
  Pages.emplace_back(CreateVoicePage(this, highlight));

  HighlightedEntriesPerPage.reserve(Pages.size());
  for (std::unique_ptr<Group>& page : Pages) {
    HighlightedEntriesPerPage.push_back(page->GetFirstFocusableChild());
  }

  SelectedLabelPos = HighlightedEntriesPerPage[CurrentPage]->Bounds.GetPos();
}

void OptionsMenu::Show() {
  if (State == Hidden) {
    MenuTransition.StartIn();
    FromSystemMenuTransition->StartIn();
  }

  UI::OptionsMenu::Show();
}

void OptionsMenu::Hide() {
  if (State == Shown) {
    SetFlag(SF_SUBMENUEXIT, true);
    MenuTransition.StartOut();
    FromSystemMenuTransition->StartOut();
  }

  UI::OptionsMenu::Hide();

  if (State == Hiding) {
    Pages[CurrentPage]->VisibilityState = Shown;
  }
}

void OptionsMenu::RenderPage(const size_t pageId, const glm::vec2 offset) {
  const auto& optionsMenu = Profile::CHLCC::OptionsMenu::Get();
  switch (pageId) {
    case static_cast<int>(PageType::Text):
      Renderer->DrawSprite(optionsMenu.BasicSettingsSprite,
                           optionsMenu.BasicSettingsPos + offset);
      Renderer->DrawSprite(optionsMenu.TextSettingsSprite,
                           optionsMenu.TextSettingsPos + offset);
      break;
    case static_cast<int>(PageType::Sound):
      Renderer->DrawSprite(optionsMenu.SoundSettingsSprite,
                           optionsMenu.SoundSettingsPos + offset);
      break;
    case static_cast<int>(PageType::Voice):
      Renderer->DrawSprite(optionsMenu.VoiceSettingsSprite,
                           optionsMenu.VoiceSettingsPos + offset);
      break;
    default:
      ImpLogSlow(LogLevel::Warning, LogChannel::General,
                 "Unexpected options menu page {:d}", pageId);
      break;
  }

  Pages[pageId]->Move(offset);
  Pages[pageId]->Render();
  Pages[pageId]->Move(-offset);
}

void OptionsMenu::Render() {
  if (State == Hidden) return;
  const auto& optionsMenu = Profile::CHLCC::OptionsMenu::Get();
  CommonMenu::DrawSubmenu(optionsMenu.BackgroundColor, optionsMenu.CircleSprite,
                          optionsMenu.MenuTitleText,
                          optionsMenu.MenuTitleTextAngle);
  if (FadeAnimation.Progress < 0.22f) return;

  DrawButtonPrompt(optionsMenu.ButtonPromptSprite,
                   optionsMenu.ButtonPromptPosition);

  glm::vec2 showPageOffset = MenuTransition.GetPageOffset();
  if ((CurrentlyFocusedElement != nullptr || !MenuTransition.IsIn()) &&
      PageTransitionAnimation.IsStopped()) {
    for (float x = optionsMenu.SelectedSprite.ScaledWidth() *
                   -SelectedAnimation.Progress;
         x < Profile::Game::Get().DesignWidth;
         x += optionsMenu.SelectedSprite.ScaledWidth()) {
      Renderer->DrawSprite(optionsMenu.SelectedSprite,
                           glm::vec2(x, SelectedLabelPos.y) + showPageOffset);
    }

    Renderer->DrawSprite(optionsMenu.SelectedLabelSprite,
                         SelectedLabelPos + showPageOffset);
    const glm::vec2 dotOffset =
        CurrentPage == static_cast<size_t>(PageType::Voice)
            ? optionsMenu.SelectedDotVoicesOffset
            : optionsMenu.SelectedDotOffset;
    Renderer->DrawSprite(optionsMenu.SelectedDotSprite,
                         SelectedLabelPos + dotOffset + showPageOffset);
  }

  if (PageTransitionAnimation.IsStopped()) {
    RenderPage(CurrentPage, showPageOffset);
  } else {
    Pages[PreviousPage]->VisibilityState = Shown;
    RenderPage(PreviousPage, PageTransitionGoingOffset + showPageOffset);
    RenderPage(CurrentPage, PageTransitionComingOffset + showPageOffset);
  }
}

void OptionsMenu::UpdatePageInput(float dt) {
  UI::OptionsMenu::UpdatePageInput(dt);

  if (PageTransitionAnimation.IsPlaying()) return;

  if (Input::MouseWheelDeltaY > 0.0f || Input::TouchFlickUp) {
    GoToPage((CurrentPage + Pages.size() - 1) % Pages.size());
  } else if (Input::MouseWheelDeltaY < 0.0f || Input::TouchFlickDown) {
    GoToPage((CurrentPage + 1) % Pages.size());
  }
}

void OptionsMenu::UpdateVisibility() {
  const int sysMenuCt = ScrWork[SW_SYSMENUCT];
  const int systemMenuCHG = ScrWork[SW_SYSTEMMENUCHG];

  if (ShouldHide(SF_OPTIONMENU, State, true)) {
    Hide();
  } else if (ShouldShow(SF_OPTIONMENU, State)) {
    Show();
  }

  if (FadeAnimation.IsOut() && !GetFlag(SF_OPTIONMENU) && systemMenuCHG == 0 &&
      (sysMenuCt == 0 || GetFlag(SF_SYSTEMMENU)) && State == Hiding) {
    State = Hidden;
  } else if (FadeAnimation.IsIn() && sysMenuCt == 10000 &&
             (systemMenuCHG == 0 || systemMenuCHG == 64) &&
             GetFlag(SF_OPTIONMENU) && State == Showing) {
    State = Shown;
  }
}

void OptionsMenu::UpdateSelectedLabel(float dt) {
  SelectedAnimation.Update(dt);

  if (CurrentlyFocusedElement == nullptr ||
      SelectedLabelPos.y == CurrentlyFocusedElement->Bounds.Y)
    return;

  const float currentY = SelectedLabelPos.y;
  const float targetY = CurrentlyFocusedElement->Bounds.Y;

  // Not exactly how the binary does it, but this is smoother
  const float entriesLeft =
      std::abs(currentY - targetY) /
      Profile::CHLCC::OptionsMenu::Get().SelectedLabelModalDistancePerEntry;
  const float speedMultiplier =
      1.0f + 3.0f * glm::smoothstep(0.0f, 4.0f, entriesLeft);
  const float pixelsMoved =
      Profile::CHLCC::OptionsMenu::Get().SelectedLabelBaseSpeed *
      speedMultiplier * dt;

  if (SelectedLabelPos.y < CurrentlyFocusedElement->Bounds.Y) {
    SelectedLabelPos.y = std::min(SelectedLabelPos.y + pixelsMoved,
                                  CurrentlyFocusedElement->Bounds.Y);
  } else {
    SelectedLabelPos.y = std::max(SelectedLabelPos.y - pixelsMoved,
                                  CurrentlyFocusedElement->Bounds.Y);
  }
}

void OptionsMenu::UpdatePageTransitionAnimation(float dt) {
  PageTransitionAnimation.Update(dt);

  if (PageTransitionAnimation.IsStopped()) return;

  constexpr glm::vec2 anchor = {1.0f, 0.0f};

  float angle = (1.0f - PageTransitionAnimation.Progress) *
                Profile::CHLCC::OptionsMenu::Get().PageRotationAngle;
  PageTransitionComingOffset =
      (glm::vec2(std::cos(angle), std::sin(angle)) - anchor) *
      Profile::Game::Get().DesignHeight;

  angle = -PageTransitionAnimation.Progress *
          Profile::CHLCC::OptionsMenu::Get().PageRotationAngle;
  PageTransitionGoingOffset =
      (glm::vec2(std::cos(angle), std::sin(angle)) - anchor) *
      Profile::Game::Get().DesignHeight;

  if (PageTransitionAnimation.Direction == AnimationDirection::Out) {
    std::swap(PageTransitionGoingOffset, PageTransitionComingOffset);
  }
}

void OptionsMenu::Update(float dt) {
  UI::OptionsMenu::Update(dt);

  if (State != Hidden) {
    FromSystemMenuTransition->Update(dt);
    if (FadeAnimation.Direction == AnimationDirection::Out &&
        FadeAnimation.Progress <= 0.72f) {
      TitleFade.StartOut();
      FromSystemMenuTransition->StartOut();
    } else if (FadeAnimation.IsIn() &&
               (TitleFade.Direction == AnimationDirection::In ||
                TitleFade.IsOut())) {
      TitleFade.StartIn();
      FromSystemMenuTransition->StartIn();
    }
    TitleFade.Update(dt);

    UpdateTitles(Profile::CHLCC::OptionsMenu::Get().MenuTitleTextRightPosition,
                 glm::vec2(0));
    MenuTransition.Update(dt);
    UpdatePageTransitionAnimation(dt);
    UpdateSelectedLabel(dt);
  }
}

void OptionsMenu::UpdateValues() {
  for (std::unique_ptr<Group>& page : Pages) {
    for (Widget* entry : page->Children) {
      static_cast<OptionsEntry*>(entry)->UpdateValue();
    }
  }
}

void OptionsMenu::UpdateInput(float dt) {
  if (State != Shown || PageTransitionAnimation.IsPlaying()) return;

  UI::OptionsMenu::UpdateInput(dt);
}

void OptionsMenu::GoToPage(size_t pageNumber) {
  if (pageNumber == CurrentPage || PageTransitionAnimation.IsPlaying()) return;

  PreviousPage = CurrentPage;
  UI::OptionsMenu::GoToPage(pageNumber);

  AnimationDirection direction = PreviousPage > CurrentPage
                                     ? AnimationDirection::In
                                     : AnimationDirection::Out;
  if (PreviousPage == Pages.size() - 1 && CurrentPage == 0)
    direction = AnimationDirection::Out;
  else if (PreviousPage == 0 && CurrentPage == Pages.size() - 1)
    direction = AnimationDirection::In;

  PageTransitionAnimation.Start(direction, true);
}

void OptionsMenu::ResetToDefault() {
  const auto& defaults = Profile::ConfigSystem::Get();
  switch (CurrentPage) {
    case static_cast<size_t>(PageType::Text): {
      TriggerStopSkip = defaults.TriggerStopSkip;
      ShowTipsNotification = defaults.ShowTipsNotification;
      AutoQuickSave = defaults.AutoQuickSave;
      ControllerType = defaults.ControllerType;
      ImageSize = defaults.ImageSize;

      TextSpeed = defaults.TextSpeed;
      AutoSpeed = defaults.AutoSpeed;
      SkipRead = defaults.SkipRead;
    } break;

    case static_cast<size_t>(PageType::Sound): {
      std::ranges::copy(defaults.GroupVolumes, Audio::GroupVolumes.begin());
      SyncVoice = defaults.SyncVoice;
      SkipVoice = defaults.SkipVoice;
    } break;

    case static_cast<size_t>(PageType::Voice): {
      std::ranges::copy(defaults.VoiceVolume, VoiceVolume.begin());
    } break;

    default:
      break;
  }

  UpdateValues();
}

}  // namespace CHLCC
}  // namespace UI
}  // namespace Impacto