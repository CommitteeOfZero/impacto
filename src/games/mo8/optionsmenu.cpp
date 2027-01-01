#include "optionsmenu.h"

#include "../../profile/ui/optionsmenu.h"
#include "../../profile/games/mo8/optionsmenu.h"
#include "../../renderer/renderer.h"
#include "../../mem.h"
#include "../../profile/scriptvars.h"
#include "../../vm/interface/input.h"
#include "../../audio/audiosystem.h"

namespace Impacto {
namespace UI {
namespace MO8 {

using namespace Impacto::Profile::ScriptVars;
using namespace Impacto::Vm::Interface;

using namespace Impacto::UI::Widgets;

static bool FalseValue = false;

void OptionsMenu::NextPageOnClick(Widgets::Button* target) {
  GoToPage((CurrentPage + 1) % Pages.size());
}

void OptionsMenu::PreviousPageOnClick(Widgets::Button* target) {
  GoToPage(static_cast<size_t>(
      (static_cast<int>(CurrentPage) - 1 + std::ssize(Pages)) %
      std::ssize(Pages)));
}

void OptionsMenu::MessageSpeedToggleOnClick(Widgets::Toggle* target) {
  if (*target->Value) {
    memset(MessageSpeedValues, false, sizeof(MessageSpeedValues));
    MessageSpeedValues[target->Id] = true;
  } else {
    *target->Value = true;
  }
}

void OptionsMenu::AutoModeWaitTimeOnClick(Widgets::Toggle* target) {
  if (*target->Value) {
    memset(AutoModeWaitTimeValues, false, sizeof(AutoModeWaitTimeValues));
    AutoModeWaitTimeValues[target->Id] = true;
  } else {
    *target->Value = true;
  }
}

void OptionsMenu::SkipModeOnClick(Widgets::Toggle* target) {
  if (*target->Value) {
    memset(SkipModeValues, false, sizeof(SkipModeValues));
    SkipModeValues[target->Id] = true;
  } else {
    *target->Value = true;
  }
}

OptionsMenu::OptionsMenu() : UI::OptionsMenu() {
  PageFadeAnimation.Direction = AnimationDirection::In;
  PageFadeAnimation.LoopMode = AnimationLoopMode::Stop;
  PageFadeAnimation.DurationIn = Profile::OptionsMenu::Get().FadeInDuration;
  PageFadeAnimation.DurationOut = Profile::OptionsMenu::Get().FadeOutDuration;

  auto nextPageOnClick = [this](auto* btn) { return NextPageOnClick(btn); };
  auto previousPageOnClick = [this](auto* btn) {
    return PreviousPageOnClick(btn);
  };

  PageControls = new Group(this);
  PageControls->FocusLock = false;
  Sprite nullSprite = Sprite();
  nullSprite.Bounds = RectF(0.0f, 0.0f, 0.0f, 0.0f);
  const auto& optionsMenu = Profile::MO8::OptionsMenu::Get();
  auto nextPage = new Button(0, optionsMenu.NextButtonSprite,
                             optionsMenu.NextButtonHighlightedSprite,
                             nullSprite, optionsMenu.NextButtonPosition);
  nextPage->OnClickHandler = nextPageOnClick;
  auto previousPage = new Button(0, optionsMenu.BackButtonSprite,
                                 optionsMenu.BackButtonHighlightedSprite,
                                 nullSprite, optionsMenu.BackButtonPosition);
  previousPage->OnClickHandler = previousPageOnClick;
  PageControls->Add(nextPage);
  PageControls->Add(previousPage);
  PageControls->VisibilityState = Shown;

  auto currentPos = optionsMenu.ListStartingPosition;

  // --- Text page ---
  auto textPage = std::make_unique<Group>(this);
  textPage->FocusLock = false;
  textPage->Add(
      new Label(optionsMenu.TextPageLabel, optionsMenu.PageLabelPosition));

  // Text speed
  auto textSpeedOnClick = [this](auto* btn) {
    return MessageSpeedToggleOnClick(btn);
  };
  auto textSpeedOptions = new OptionGroup(
      this, optionsMenu.TextSpeedOptionsLabel,
      optionsMenu.TextSpeedOptionsLabelH, optionsMenu.ButtonHighlight,
      currentPos, optionsMenu.OptionGroupItemsOffset);
  for (int i = 0; i < optionsMenu.TextSpeedOptionsNum; i++) {
    auto toggle = new Toggle(i, &MessageSpeedValues[i],
                             optionsMenu.TextSpeedOptionsHSprites[i],
                             optionsMenu.TextSpeedOptionsSprites[i], nullSprite,
                             glm::vec2(0.0f), false);
    toggle->OnClickHandler = textSpeedOnClick;
    textSpeedOptions->AddOption(toggle);
  }
  textPage->Add(textSpeedOptions, FDIR_DOWN);
  currentPos += optionsMenu.ListPadding;

  // Auto mode wait time
  auto autoModeWaitTimeOnClick = [this](auto* btn) {
    return AutoModeWaitTimeOnClick(btn);
  };
  auto autoModeOptions = new OptionGroup(
      this, optionsMenu.AutoModeOptionsLabel, optionsMenu.AutoModeOptionsLabelH,
      optionsMenu.ButtonHighlight, currentPos,
      optionsMenu.OptionGroupItemsOffset);
  for (int i = 0; i < optionsMenu.AutoModeOptionsNum; i++) {
    auto toggle = new Toggle(i, &AutoModeWaitTimeValues[i],
                             optionsMenu.AutoModeOptionsHSprites[i],
                             optionsMenu.AutoModeOptionsSprites[i], nullSprite,
                             glm::vec2(0.0f), false);
    toggle->OnClickHandler = autoModeWaitTimeOnClick;
    autoModeOptions->AddOption(toggle);
  }
  textPage->Add(autoModeOptions, FDIR_DOWN);
  currentPos += optionsMenu.ListPadding;

  // Skip mode
  auto skipModeOnClick = [this](auto* btn) { return SkipModeOnClick(btn); };
  auto skipModeOptions = new OptionGroup(
      this, optionsMenu.SkipModeOptionsLabel, optionsMenu.SkipModeOptionsLabelH,
      optionsMenu.ButtonHighlight, currentPos,
      optionsMenu.OptionGroupItemsOffset);
  for (int i = 0; i < optionsMenu.SkipModeOptionsNum; i++) {
    auto toggle = new Toggle(i, &SkipModeValues[i],
                             optionsMenu.SkipModeOptionsHSprites[i],
                             optionsMenu.SkipModeOptionsSprites[i], nullSprite,
                             glm::vec2(0.0f), false);
    toggle->OnClickHandler = skipModeOnClick;
    skipModeOptions->AddOption(toggle);
  }
  textPage->Add(skipModeOptions, FDIR_DOWN);
  Pages.push_back(std::move(textPage));
  currentPos = optionsMenu.ListStartingPosition;

  // --- Sound page 1 ---
  auto soundPage1 = std::make_unique<Group>(this);
  soundPage1->FocusLock = false;
  soundPage1->Add(
      new Label(optionsMenu.SoundPageLabel, optionsMenu.PageLabelPosition));

  // Voice sync options
  auto voiceSyncOptions = new OptionGroup(
      this, optionsMenu.VoiceSyncOptionsLabel,
      optionsMenu.VoiceSyncOptionsLabelH, optionsMenu.ButtonHighlight,
      currentPos, optionsMenu.OptionGroupItemsOffset);
  for (int i = 0; i < optionsMenu.SoundModeOptionsNum; i++) {
    voiceSyncOptions->AddOption(
        new Toggle(i, &FalseValue, optionsMenu.SoundModeOptionsHSprites[i],
                   optionsMenu.SoundModeOptionsSprites[i], nullSprite,
                   glm::vec2(0.0f), false));
  }
  soundPage1->Add(voiceSyncOptions, FDIR_DOWN);
  currentPos += optionsMenu.ListPadding;

  // Voice skip options
  auto voiceSkipOptions = new OptionGroup(
      this, optionsMenu.VoiceSkipOptionsLabel,
      optionsMenu.VoiceSkipOptionsLabelH, optionsMenu.ButtonHighlight,
      currentPos, optionsMenu.OptionGroupItemsOffset);
  for (int i = 0; i < optionsMenu.SoundModeOptionsNum; i++) {
    voiceSkipOptions->AddOption(
        new Toggle(i, &FalseValue, optionsMenu.SoundModeOptionsHSprites[i],
                   optionsMenu.SoundModeOptionsSprites[i], nullSprite,
                   glm::vec2(0.0f), false));
  }
  soundPage1->Add(voiceSkipOptions, FDIR_DOWN);
  currentPos += optionsMenu.ListPadding;

  // Voice highlight options
  auto voiceHighlightOptions = new OptionGroup(
      this, optionsMenu.VoiceHighlightOptionsLabel,
      optionsMenu.VoiceHighlightOptionsLabelH, optionsMenu.ButtonHighlight,
      currentPos, optionsMenu.OptionGroupItemsOffset);
  for (int i = 0; i < optionsMenu.SoundModeOptionsNum; i++) {
    voiceHighlightOptions->AddOption(
        new Toggle(i, &FalseValue, optionsMenu.SoundModeOptionsHSprites[i],
                   optionsMenu.SoundModeOptionsSprites[i], nullSprite,
                   glm::vec2(0.0f), false));
  }
  soundPage1->Add(voiceHighlightOptions, FDIR_DOWN);
  Pages.push_back(std::move(soundPage1));
  currentPos = optionsMenu.ListStartingPosition;

  // --- Sound page 2 ---
  auto soundPage2 = std::make_unique<Group>(this);
  soundPage2->FocusLock = false;
  soundPage2->Add(
      new Label(optionsMenu.SoundPageLabel, optionsMenu.PageLabelPosition));

  // BGM volume options
  auto bgmVolumeOptions = new OptionGroup(
      this, optionsMenu.BgmVolumeLabel, optionsMenu.BgmVolumeLabelH, nullSprite,
      currentPos, optionsMenu.OptionGroupSliderOffset);
  auto bgmVolumeSlider = new Scrollbar(
      0, glm::vec2(0.0f), 0.0f, 1.0f, &Audio::GroupVolumes[Audio::ACG_BGM],
      SBDIR_HORIZONTAL, optionsMenu.SliderTrackSprite, nullSprite,
      optionsMenu.SliderFillSprite);
  bgmVolumeOptions->AddOption(bgmVolumeSlider);
  bgmVolumeSlider->FillBeforeTrack = true;
  soundPage2->Add(bgmVolumeOptions, FDIR_DOWN);
  currentPos += optionsMenu.ListPadding;

  // Voice volume options
  auto voiceVolumeOptions = new OptionGroup(
      this, optionsMenu.VoiceVolumeLabel, optionsMenu.VoiceVolumeLabelH,
      nullSprite, currentPos, optionsMenu.OptionGroupSliderOffset);
  auto voiceVolumeSlider = new Scrollbar(
      0, glm::vec2(0.0f), 0.0f, 1.0f, &Audio::GroupVolumes[Audio::ACG_Voice],
      SBDIR_HORIZONTAL, optionsMenu.SliderTrackSprite, nullSprite,
      optionsMenu.SliderFillSprite);
  voiceVolumeOptions->AddOption(voiceVolumeSlider);
  voiceVolumeSlider->FillBeforeTrack = true;
  soundPage2->Add(voiceVolumeOptions, FDIR_DOWN);
  currentPos += optionsMenu.ListPadding;

  // SE volume options
  auto seVolumeOptions = new OptionGroup(
      this, optionsMenu.SeVolumeLabel, optionsMenu.SeVolumeLabelH, nullSprite,
      currentPos, optionsMenu.OptionGroupSliderOffset);
  auto seVolumeSlider = new Scrollbar(
      0, glm::vec2(0.0f), 0.0f, 1.0f, &Audio::GroupVolumes[Audio::ACG_SE],
      SBDIR_HORIZONTAL, optionsMenu.SliderTrackSprite, nullSprite,
      optionsMenu.SliderFillSprite);
  seVolumeOptions->AddOption(seVolumeSlider);
  seVolumeSlider->FillBeforeTrack = true;
  soundPage2->Add(seVolumeOptions, FDIR_DOWN);
  currentPos += optionsMenu.ListPadding;

  // SYSSE volume options
  auto systemSeVolumeOptions = new OptionGroup(
      this, optionsMenu.SystemSeVolumeLabel, optionsMenu.SystemSeVolumeLabelH,
      nullSprite, currentPos, optionsMenu.OptionGroupSliderOffset);
  auto systemSeVolumeSlider = new Scrollbar(
      0, glm::vec2(0.0f), 0.0f, 1.0f, &Audio::GroupVolumes[Audio::ACG_SE],
      SBDIR_HORIZONTAL, optionsMenu.SliderTrackSprite, nullSprite,
      optionsMenu.SliderFillSprite);
  systemSeVolumeOptions->AddOption(systemSeVolumeSlider);
  systemSeVolumeSlider->FillBeforeTrack = true;
  soundPage2->Add(systemSeVolumeOptions, FDIR_DOWN);
  currentPos += optionsMenu.ListPadding;
  auto characterVoiceButton = new Button(
      0, optionsMenu.CharacterVoiceVolumeLabel,
      optionsMenu.CharacterVoiceVolumeLabelH, nullSprite, currentPos);
  soundPage2->Add(characterVoiceButton, FDIR_DOWN);
  Pages.push_back(std::move(soundPage2));
  currentPos = optionsMenu.ListStartingPosition;

  // --- Other page ---
  auto otherPage = std::make_unique<Group>(this);
  otherPage->FocusLock = false;
  otherPage->Add(
      new Label(optionsMenu.OtherPageLabel, optionsMenu.PageLabelPosition));

  // Quick save options
  auto quickSaveOptions = new OptionGroup(
      this, optionsMenu.QuickSaveOptionsLabel,
      optionsMenu.QuickSaveOptionsLabelH, optionsMenu.ButtonHighlight,
      currentPos, optionsMenu.OptionGroupItemsOffset);
  for (int i = 0; i < optionsMenu.QuickSaveOptionsNum; i++) {
    quickSaveOptions->AddOption(
        new Toggle(i, &FalseValue, optionsMenu.QuickSaveOptionsHSprites[i],
                   optionsMenu.QuickSaveOptionsSprites[i], nullSprite,
                   glm::vec2(0.0f), false));
  }
  otherPage->Add(quickSaveOptions, FDIR_DOWN);
  Pages.push_back(std::move(otherPage));
}

void OptionsMenu::UpdatePageInput(float dt) {
  // Mouse controls
  PageControls->Update(dt);
  PageControls->UpdateInput(dt);

  UI::OptionsMenu::UpdatePageInput(dt);
}

void OptionsMenu::Show() {
  if (State != Showing) {
    PreviousPage.reset();
  }

  UI::OptionsMenu::Show();
}

void OptionsMenu::UpdateVisibility() {
  if (ScrWork[SW_SYSSUBMENUCT] < 16 && ScrWork[SW_SYSSUBMENUNO] == 5 &&
      State == Shown) {
    Hide();
  } else if (ScrWork[SW_SYSSUBMENUCT] > 0 && ScrWork[SW_SYSSUBMENUNO] == 5 &&
             State == Hidden) {
    Show();
  }

  if (FadeAnimation.IsIn()) {
    State = Shown;
  } else if (ScrWork[SW_SYSSUBMENUCT] == 0 && ScrWork[SW_SYSSUBMENUNO] == 5 &&
             FadeAnimation.IsOut()) {
    State = Hidden;
  }
}

void OptionsMenu::UpdateInput(float dt) {
  UI::OptionsMenu::UpdateInput(dt);

  if (GetControlState(ControlType::Back)) SetFlag(SF_SUBMENUEXIT, true);
}

void OptionsMenu::Update(float dt) {
  PageFadeAnimation.Update(dt);

  UI::OptionsMenu::Update(dt);

  if (State != Hidden) {
    if (PageFadeAnimation.State == AnimationState::Playing) {
      Pages[*PreviousPage]->Update(dt);
    } else if (PreviousPage.has_value() &&
               Pages[*PreviousPage]->VisibilityState != Hidden) {
      Pages[*PreviousPage]->Hide();
      Pages[CurrentPage]->Show();
    }
  }
}

void OptionsMenu::Render() {
  if (State == Hidden) return;

  glm::vec4 col(1.0f, 1.0f, 1.0f,
                glm::smoothstep(0.0f, 1.0f, FadeAnimation.Progress));
  Renderer->DrawSprite(Profile::MO8::OptionsMenu::Get().BackgroundSprite,
                       glm::vec2(0.0f, 0.0f), col);

  std::unique_ptr<Group>& currentPage = Pages[CurrentPage];
  if (PageFadeAnimation.State == AnimationState::Playing) {
    std::unique_ptr<Group>& previousPage = Pages[*PreviousPage];

    currentPage->Tint = col;
    previousPage->Tint = col;
    currentPage->Tint.a *=
        glm::smoothstep(0.0f, 1.0f, PageFadeAnimation.Progress);
    previousPage->Tint.a *=
        glm::smoothstep(1.0f, 0.0f, PageFadeAnimation.Progress);

    previousPage->Render();
    currentPage->Render();
  } else {
    currentPage->Tint = col;
    currentPage->Render();
  }

  PageControls->Tint = col;
  PageControls->Render();
}

void OptionsMenu::GoToPage(size_t pageNumber) {
  if (CurrentPage == pageNumber) return;

  PreviousPage = CurrentPage;
  UI::OptionsMenu::GoToPage(pageNumber);

  PageFadeAnimation.StartIn(true);
}

}  // namespace MO8
}  // namespace UI
}  // namespace Impacto