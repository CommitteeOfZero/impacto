#include "optionsmenu.h"

#include "../../data/configsystem.h"
#include "../../profile/configsystem.h"
#include "../../profile/game.h"
#include "../../profile/ui/optionsmenu.h"
#include "../../profile/games/cclcc/optionsmenu.h"
#include "../../profile/games/cclcc/systemmenu.h"
#include "../../profile/scriptinput.h"
#include "../../vm/interface/input.h"
#include "../../ui/widgets/cclcc/optionsbinarybutton.h"
#include "../../ui/widgets/cclcc/optionsslider.h"
#include "../../ui/widgets/cclcc/optionsvoiceslider.h"
#include "../../audio/audiosystem.h"

namespace Impacto {
namespace UI {
namespace CCLCC {

using namespace Impacto::Profile::ScriptVars;
using namespace Impacto::ConfigSystem;
using namespace Impacto::UI::Widgets;
using namespace Impacto::UI::Widgets::CCLCC;
using namespace Impacto::Vm::Interface;

std::unique_ptr<Group> OptionsMenu::CreateBasicPage(
    const std::function<void(OptionsEntry*)>& select,
    const std::function<void(Widget*)>& highlight) {
  const auto& optionsMenu = Profile::CCLCC::OptionsMenu::Get();
  const glm::vec4 highlightTint(optionsMenu.HighlightColor, 1.0f);
  std::unique_ptr<Group> basicPage = std::make_unique<Group>(this);

  basicPage->Add(
      new OptionsBinaryButton(ShowTipsNotification, optionsMenu.BinaryBoxSprite,
                              optionsMenu.OnSprite, optionsMenu.OffSprite,
                              optionsMenu.LabelSprites[0],
                              optionsMenu.EntriesStartPosition, highlightTint,
                              select, highlight),
      FDIR_DOWN);
  basicPage->Add(new OptionsBinaryButton(
                     AdvanceTextOnDirectionalInput, optionsMenu.BinaryBoxSprite,
                     optionsMenu.OnSprite, optionsMenu.OffSprite,
                     optionsMenu.LabelSprites[1],
                     optionsMenu.EntriesStartPosition +
                         glm::vec2(0.0f, optionsMenu.EntriesVerticalOffset),
                     highlightTint, select, highlight),
                 FDIR_DOWN);
  basicPage->Add(new OptionsBinaryButton(
                     DirectionalInputForTrigger, optionsMenu.BinaryBoxSprite,
                     optionsMenu.OnSprite, optionsMenu.OffSprite,
                     optionsMenu.LabelSprites[2],
                     optionsMenu.EntriesStartPosition +
                         glm::vec2(0.0f, optionsMenu.EntriesVerticalOffset * 2),
                     highlightTint, select, highlight),
                 FDIR_DOWN);
  basicPage->Add(
      new OptionsBinaryButton(
          TriggerStopSkip, optionsMenu.BinaryBoxSprite, optionsMenu.OnSprite,
          optionsMenu.OffSprite, optionsMenu.LabelSprites[3],
          optionsMenu.EntriesStartPosition +
              glm::vec2(0.0f, optionsMenu.EntriesVerticalOffset * 3),
          highlightTint, select, highlight),
      FDIR_DOWN);

  return basicPage;
}

std::unique_ptr<Group> OptionsMenu::CreateTextPage(
    const std::function<void(OptionsEntry*)>& select,
    const std::function<void(Widget*)>& highlight) {
  const auto& optionsMenu = Profile::CCLCC::OptionsMenu::Get();
  const glm::vec4 highlightTint(optionsMenu.HighlightColor, 1.0f);
  std::unique_ptr<Group> textPage = std::make_unique<Group>(this);

  const auto& configDefaults = Profile::ConfigSystem::Get();
  textPage->Add(
      new OptionsSlider(
          TextSpeed, configDefaults.TextSpeedBounds[0],
          configDefaults.TextSpeedBounds[1], optionsMenu.SliderTrackSprite,
          optionsMenu.LabelSprites[4], optionsMenu.EntriesStartPosition,
          highlightTint, optionsMenu.SliderSpeed, select, highlight),
      FDIR_DOWN);
  textPage->Add(new OptionsSlider(
                    AutoSpeed, configDefaults.AutoSpeedBounds[0],
                    configDefaults.AutoSpeedBounds[1],
                    optionsMenu.SliderTrackSprite, optionsMenu.LabelSprites[5],
                    optionsMenu.EntriesStartPosition +
                        glm::vec2(0.0f, optionsMenu.EntriesVerticalOffset),
                    highlightTint, optionsMenu.SliderSpeed, select, highlight),
                FDIR_DOWN);
  textPage->Add(
      new OptionsBinaryButton(
          SkipRead, optionsMenu.BinaryBoxSprite, optionsMenu.SkipReadSprite,
          optionsMenu.SkipAllSprite, optionsMenu.LabelSprites[6],
          optionsMenu.EntriesStartPosition +
              glm::vec2(0.0f, optionsMenu.EntriesVerticalOffset * 2),
          highlightTint, select, highlight),
      FDIR_DOWN);

  return textPage;
}

std::unique_ptr<Group> OptionsMenu::CreateSoundPage(
    const std::function<void(OptionsEntry*)>& select,
    const std::function<void(Widget*)>& highlight) {
  const auto& optionsMenu = Profile::CCLCC::OptionsMenu::Get();
  const glm::vec4 highlightTint(optionsMenu.HighlightColor, 1.0f);
  std::unique_ptr<Group> soundPage = std::make_unique<Group>(this);

  soundPage->Add(new OptionsSlider(
                     Audio::GroupVolumes[Audio::ACG_Voice], 0.0f, 1.0f,
                     optionsMenu.SliderTrackSprite, optionsMenu.LabelSprites[7],
                     optionsMenu.SoundEntriesStartPosition, highlightTint,
                     optionsMenu.SliderSpeed, select, highlight),
                 FDIR_DOWN);
  soundPage->Add(
      new OptionsSlider(
          Audio::GroupVolumes[Audio::ACG_BGM], 0.0f, 0.5f,
          optionsMenu.SliderTrackSprite, optionsMenu.LabelSprites[8],
          optionsMenu.SoundEntriesStartPosition +
              glm::vec2(0.0f, optionsMenu.SoundEntriesVerticalOffset),
          highlightTint, optionsMenu.SliderSpeed, select, highlight),
      FDIR_DOWN);
  soundPage->Add(
      new OptionsSlider(
          Audio::GroupVolumes[Audio::ACG_SE], 0.0f, 1.0f,
          optionsMenu.SliderTrackSprite, optionsMenu.LabelSprites[9],
          optionsMenu.SoundEntriesStartPosition +
              glm::vec2(0.0f, optionsMenu.SoundEntriesVerticalOffset * 2),
          highlightTint, optionsMenu.SliderSpeed, select, highlight),
      FDIR_DOWN);
  soundPage->Add(
      new OptionsSlider(
          Audio::GroupVolumes[Audio::ACG_Movie], 0.0f, 1.0f,
          optionsMenu.SliderTrackSprite, optionsMenu.LabelSprites[10],
          optionsMenu.SoundEntriesStartPosition +
              glm::vec2(0.0f, optionsMenu.SoundEntriesVerticalOffset * 3),
          highlightTint, optionsMenu.SliderSpeed, select, highlight),
      FDIR_DOWN);
  soundPage->Add(
      new OptionsBinaryButton(
          SyncVoice, optionsMenu.BinaryBoxSprite, optionsMenu.YesSprite,
          optionsMenu.NoSprite, optionsMenu.LabelSprites[11],
          optionsMenu.SoundEntriesStartPosition +
              glm::vec2(0.0f, optionsMenu.SoundEntriesVerticalOffset * 4),
          highlightTint, select, highlight),
      FDIR_DOWN);
  soundPage->Add(
      new OptionsBinaryButton(
          SkipVoice, optionsMenu.BinaryBoxSprite, optionsMenu.YesSprite,
          optionsMenu.NoSprite, optionsMenu.LabelSprites[12],
          optionsMenu.SoundEntriesStartPosition +
              glm::vec2(0.0f, optionsMenu.SoundEntriesVerticalOffset * 5),
          highlightTint, select, highlight),
      FDIR_DOWN);

  return soundPage;
}

std::unique_ptr<Group> OptionsMenu::CreateVoicePage(
    const std::function<void(OptionsEntry*)>& select,
    const std::function<void(Widget*)>& highlight) {
  const auto& optionsMenu = Profile::CCLCC::OptionsMenu::Get();
  const glm::vec4 highlightTint(optionsMenu.HighlightColor, 1.0f);
  std::unique_ptr<Group> voicePage = std::make_unique<Group>(this);

  constexpr int columns = 3;
  constexpr int entries = 12;
  for (int i = 0; i < entries; i++) {
    const glm::vec2 pos =
        optionsMenu.VoicePosition +
        optionsMenu.VoiceEntriesOffset * glm::vec2(i % columns, i / columns);

    Widget* widget = new OptionsVoiceSlider(
        VoiceVolume[i], 0.0f, 1.0f, VoiceMuted[i],
        optionsMenu.VoiceSliderTrackSprite, optionsMenu.NametagSprites[i],
        optionsMenu.PortraitSprites[2 * i],
        optionsMenu.PortraitSprites[2 * i + 1], pos, highlightTint,
        optionsMenu.SliderSpeed, select, highlight);
    voicePage->Add(widget, FDIR_RIGHT);
  }

  // Loop separately to overwrite the direction set at initial adding
  // First entry won't set anything; skip
  for (int i = 1; i < entries; i++) {
    Widget* const widget = voicePage->Children[i];

    if (i % columns != 0) {  // Not on first column
      Widget* const leftWidget = voicePage->Children[i - 1];
      widget->SetFocus(leftWidget, FDIR_LEFT);
      leftWidget->SetFocus(widget, FDIR_RIGHT);

      if (i % columns == columns - 1) {  // On last column
        Widget* const rowStart = voicePage->Children[i - columns + 1];
        widget->SetFocus(rowStart, FDIR_RIGHT);
        rowStart->SetFocus(widget, FDIR_LEFT);
      }
    }
    if (i >= columns) {  // Not on first row
      Widget* const upWidget = voicePage->Children[i - columns];
      widget->SetFocus(upWidget, FDIR_UP);
      upWidget->SetFocus(widget, FDIR_DOWN);

      if (i >= entries - columns) {  // On last layer
        Widget* const columnStart = voicePage->Children[i % columns];
        widget->SetFocus(columnStart, FDIR_DOWN);
        columnStart->SetFocus(widget, FDIR_UP);
      }
    }
  }

  return voicePage;
}

OptionsMenu::OptionsMenu()
    : UI::OptionsMenu(),
      CommonMenu(FadeAnimation),
      PoleAnimation(
          Profile::CCLCC::OptionsMenu::Get().PoleAnimation.Instantiate()) {
  PageButtons.reserve(Profile::CCLCC::OptionsMenu::PageCount);
  for (int i = 0; i < Profile::CCLCC::OptionsMenu::PageCount; i++) {
    PageButtons.emplace_back(
        i, Profile::CCLCC::OptionsMenu::Get().PagePanelHoverBounds[i]);
  }

  std::function<void(OptionsEntry*)> select = [this](auto* btn) {
    return Select(btn);
  };
  std::function<void(Widget*)> highlight = [this](auto* btn) {
    return Highlight(btn);
  };

  Pages.reserve(Profile::CCLCC::OptionsMenu::PageCount);
  Pages.emplace_back(CreateBasicPage(select, highlight));
  Pages.emplace_back(CreateTextPage(select, highlight));
  Pages.emplace_back(CreateSoundPage(select, highlight));
  Pages.emplace_back(CreateVoicePage(select, highlight));

  Highlight(Pages[CurrentPage]->GetFirstFocusableChild());
}

void OptionsMenu::Show() {
  if (State != Shown) {
    CommonMenu::OnShow(Profile::OptionsMenu::Get().FadeInDuration,
                       Profile::OptionsMenu::Get().FadeOutDuration,
                       FadeAnimation);
  }

  UI::OptionsMenu::Show();

  if (State != Shown) {
    if (OpenedAsDirect) {
      PoleAnimation.Finish(AnimationDirection::In);
    } else {
      PoleAnimation.StartIn();
    }
  }
}

void OptionsMenu::Hide() {
  if (State != Hidden) {
    if (!OpenedAsDirect) {
      PoleAnimation.StartOut();
    }

    if (CurrentlyFocusedElement)
      static_cast<OptionsEntry*>(CurrentlyFocusedElement)->Selected = false;
  }

  UI::OptionsMenu::Hide();
}

void OptionsMenu::UpdateVisibility() {
  if (LastSubMenuCt > ScrWork[SW_SYSSUBMENUCT] &&
      ScrWork[SW_SYSSUBMENUCT] < 32 && State != Hidden && State != Hiding) {
    Hide();
  } else if (LastSubMenuCt < ScrWork[SW_SYSSUBMENUCT] &&
             ScrWork[SW_SYSSUBMENUCT] > 0 && ScrWork[SW_SYSSUBMENUNO] == 5 &&
             State != Shown && State != Showing) {
    Show();
  }

  if (FadeAnimation.IsIn() && ScrWork[SW_SYSSUBMENUCT] == 32) {
    State = Shown;
  } else if (State == Hiding && FadeAnimation.IsOut() &&
             ScrWork[SW_SYSSUBMENUCT] == 0) {
    State = Hidden;
    Pages[CurrentPage]->Hide();
    if (OpenedAsDirect) PoleAnimation.Finish(AnimationDirection::Out);
  }
  LastSubMenuCt = ScrWork[SW_SYSSUBMENUCT];
}

void OptionsMenu::Update(float dt) {
  UI::OptionsMenu::Update(dt);
  PoleAnimation.Update(dt);

  if (!FadeAnimation.IsIn() && !FadeAnimation.IsOut()) {
    const float bgPosY =
        OpenedAsDirect
            ? Profile::CCLCC::OptionsMenu::Get().BackgroundPosition.y
            : glm::mix(Profile::CCLCC::OptionsMenu::Get()
                           .BackgroundFadeStartPosition.y,
                       Profile::CCLCC::OptionsMenu::Get().BackgroundPosition.y,
                       FadeAnimation.Progress);

    const glm::vec2 backgroundPosition = glm::vec2(0.0f, bgPosY);
    for (std::unique_ptr<Group>& page : Pages) {
      page->MoveTo(backgroundPosition);
    }
  }

  AllowsScriptInput = !AnyEntrySelected();
}

void OptionsMenu::PageButtonOnHover(size_t pageNumber) {
  if (pageNumber != CurrentPage || !CurrentlyFocusedElement)
    Audio::PlayInGroup(Audio::ACG_SE, "sysse", 1, false, 0.0f);

  if (pageNumber == CurrentPage && CurrentlyFocusedElement) return;

  GoToPage(pageNumber);
  Highlight(Pages[CurrentPage]->GetFirstFocusableChild());
}

void OptionsMenu::UpdatePageInput(float dt) {
  // Mouse input
  for (ClickArea& button : PageButtons) {
    const bool wasHovered = button.Hovered;
    button.UpdateInput(dt);
    if (!wasHovered && button.Hovered) PageButtonOnHover(button.Id);
  }

  const size_t lastPage = CurrentPage;
  UI::OptionsMenu::UpdatePageInput(dt);

  if (CurrentPage != lastPage)
    Audio::PlayInGroup(Audio::ACG_SE, "sysse", 1, false, 0.0f);
}

void OptionsMenu::UpdateEntryMovementInput(float dt) {
  const Widget* const lastHighlight = CurrentlyFocusedElement;
  UI::OptionsMenu::UpdateEntryMovementInput(dt);

  if (CurrentlyFocusedElement != lastHighlight)
    Audio::PlayInGroup(Audio::ACG_SE, "sysse", 1, false, 0.0f);
}

void OptionsMenu::UpdateInput(float dt) {
  bool backBtnPressed =
      (PADinputMouseWentDown & PAD1B) ||
      (AllowsScriptInput && GetControlState(ControlType::Back));
  if (State == Shown && backBtnPressed) {
    if (!GetFlag(SF_SUBMENUEXIT))
      Audio::PlayInGroup(Audio::ACG_SE, "sysse", 3, false, 0.0f);
    SetFlag(SF_SUBMENUEXIT, 1);
    return;
  }

  UpdatePageInput(dt);

  // If something is selected, the option entry takes full control
  if (!AllowsScriptInput) return;

  UpdateEntryMovementInput(dt);
}

void OptionsMenu::Render() {
  if (State == Hidden) return;

  const float transitionProgress =
      OpenedAsDirect ? 1.0f : FadeAnimation.Progress;

  const glm::vec4 col(1.0f, 1.0f, 1.0f,
                      glm::smoothstep(0.0f, 1.0f, FadeAnimation.Progress));

  const auto& optionsMenu = Profile::CCLCC::OptionsMenu::Get();
  const glm::vec2 backgroundAnimationOffset =
      glm::vec2(0.0f, transitionProgress * optionsMenu.BackgroundPosition.y +
                          (1.0f - transitionProgress) *
                              optionsMenu.BackgroundFadeStartPosition.y);
  const glm::vec2 pagePanelPosition =
      optionsMenu.PagePanelPosition * transitionProgress +
      (1.0f - transitionProgress) * optionsMenu.PagePanelFadeStartPosition;
  const glm::vec2 guidePosition =
      optionsMenu.GuidePosition * transitionProgress +
      (1.0f - transitionProgress) * optionsMenu.GuideFadeStartPosition;

  if (OpenedAsDirect) CommonMenu::DrawBgSprite<false>(State, FadeAnimation);

  Renderer->DrawSprite(
      optionsMenu.BackgroundSprite,
      optionsMenu.BackgroundPosition + backgroundAnimationOffset, col);
  Renderer->DrawSprite(optionsMenu.HeaderSprite,
                       optionsMenu.HeaderPosition + backgroundAnimationOffset,
                       col);

  Renderer->DrawSprite(
      optionsMenu.PageHeaderSprites[CurrentPage],
      optionsMenu.PageHeaderPosition + backgroundAnimationOffset, col);
  Pages[CurrentPage]->Tint = col;
  Pages[CurrentPage]->Render();

  Renderer->DrawSprite(PoleAnimation.CurrentSprite(), pagePanelPosition, col);
  if (PoleAnimation.IsIn()) {
    Renderer->DrawSprite(optionsMenu.PagePanelSprites[2 * CurrentPage],
                         optionsMenu.PagePanelPosition +
                             optionsMenu.PagePanelIconOffsets[CurrentPage],
                         col);
  }

  if (ScrWork[SW_SYSSUBMENUNO] == 5) {
    CommonMenu::DrawOverlay();
    if (GetFlag(SF_TITLEMODE)) {
      CommonMenu::DrawSmoke(
          Profile::CCLCC::SystemMenu::Get().SmokeOpacityNormal *
          (1.0f - FadeAnimation.Progress));
    }
  }

  const ButtonPrompt& guidePrompt = CurrentPage == +PageType::Voice
                                        ? optionsMenu.VoiceGuideSprite
                                        : optionsMenu.GuideSprite;
  UI::DrawButtonPrompt(guidePrompt, guidePosition, col);
}

void OptionsMenu::Select(OptionsEntry* toSelect) {
  for (Widget* entry : Pages[CurrentPage]->Children) {
    static_cast<OptionsEntry*>(entry)->Selected = false;
    entry->HasFocus = false;
  }

  toSelect->Selected = true;
  toSelect->HasFocus = true;
  CurrentlyFocusedElement = toSelect;
}

void OptionsMenu::Highlight(Widget* toHighlight) {
  UI::OptionsMenu::Highlight(toHighlight);

  for (Widget* entry : Pages[CurrentPage]->Children) {
    static_cast<OptionsEntry*>(entry)->Selected = false;
  }
}

void OptionsMenu::ResetToDefault() {
  const auto& defaults = Profile::ConfigSystem::Get();
  switch (CurrentPage) {
    case +PageType::Basic: {
      ShowTipsNotification = defaults.ShowTipsNotification;
      AdvanceTextOnDirectionalInput = defaults.AdvanceTextOnDirectionalInput;
      DirectionalInputForTrigger = defaults.DirectionalInputForTrigger;
      TriggerStopSkip = defaults.TriggerStopSkip;
      break;
    }
    case +PageType::Text: {
      TextSpeed = defaults.TextSpeed;
      AutoSpeed = defaults.AutoSpeed;
      SkipRead = defaults.SkipRead;
      break;
    }
    case +PageType::Sound: {
      std::ranges::copy(defaults.GroupVolumes, Audio::GroupVolumes.begin());
      SyncVoice = defaults.SyncVoice;
      SkipVoice = defaults.SkipVoice;
      break;
    }
    case +PageType::Voice: {
      std::ranges::copy(defaults.VoiceMuted, VoiceMuted.begin());
      std::ranges::copy(defaults.VoiceVolume, VoiceVolume.begin());
      break;
    }
    default:
      break;
  }

  UpdateValues();
}

}  // namespace CCLCC
}  // namespace UI
}  // namespace Impacto