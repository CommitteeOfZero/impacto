#include "optionsmenu.h"

#include "../../profile/ui/optionsmenu.h"
#include "../../profile/games/mo6tw/optionsmenu.h"
#include "../../renderer/renderer.h"
#include "../../mem.h"
#include "../../profile/scriptvars.h"
#include "../../vm/interface/input.h"
#include "../../audio/audiosystem.h"

namespace Impacto {
namespace UI {
namespace MO6TW {

using namespace Impacto::Profile::ScriptVars;
using namespace Impacto::Vm::Interface;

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

void OptionsMenu::SyncTextSpeedToVoiceOnClick(Widgets::Toggle* target) {
  if (*target->Value) {
    memset(SyncTextSpeedToVoiceValues, false,
           sizeof(SyncTextSpeedToVoiceValues));
    SyncTextSpeedToVoiceValues[target->Id] = true;
  } else {
    *target->Value = true;
  }
}

void OptionsMenu::SkipVoiceAtNextLineOnClick(Widgets::Toggle* target) {
  if (*target->Value) {
    memset(SkipVoiceAtNextLineValues, false, sizeof(SkipVoiceAtNextLineValues));
    SkipVoiceAtNextLineValues[target->Id] = true;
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

void OptionsMenu::AutoSaveTriggerOnClick(Widgets::Toggle* target) {
  if (*target->Value) {
    memset(AutoSaveTriggerValues, false, sizeof(AutoSaveTriggerValues));
    AutoSaveTriggerValues[target->Id] = true;
  } else {
    *target->Value = true;
  }
}

void OptionsMenu::TipsNotificationsOnClick(Widgets::Toggle* target) {
  if (*target->Value) {
    memset(TipsNotificationsValues, false, sizeof(TipsNotificationsValues));
    TipsNotificationsValues[target->Id] = true;
  } else {
    *target->Value = true;
  }
}

OptionsMenu::OptionsMenu() : UI::OptionsMenu() {
  // First page
  auto firstPage = std::make_unique<Widgets::Group>(this);
  CharacterVoiceToggles = new Widgets::Group(this);
  CharacterVoiceToggles->FocusLock = false;
  CharacterVoiceToggles->WrapFocus = false;

  const auto& optionsMenu = Profile::MO6TW::OptionsMenu::Get();
  glm::vec2 sliderPos = optionsMenu.FirstPageSliderPos;
  VoiceVolumeSlider = new Widgets::Scrollbar(
      0, sliderPos, 0.0f, 1.0f, &Audio::GroupVolumes[Audio::ACG_Voice],
      Widgets::SBDIR_HORIZONTAL, optionsMenu.SliderTrackSprite,
      optionsMenu.SliderThumbSprite, optionsMenu.SliderFillSprite,
      optionsMenu.SliderThumbOffset);
  firstPage->Add(VoiceVolumeSlider, FDIR_DOWN);
  sliderPos.y += optionsMenu.FirstPageSliderMargin;

  BGMVolumeSlider = new Widgets::Scrollbar(
      0, sliderPos, 0.0f, 1.0f, &Audio::GroupVolumes[Audio::ACG_BGM],
      Widgets::SBDIR_HORIZONTAL, optionsMenu.SliderTrackSprite,
      optionsMenu.SliderThumbSprite, optionsMenu.SliderFillSprite,
      optionsMenu.SliderThumbOffset);
  firstPage->Add(BGMVolumeSlider, FDIR_DOWN);
  sliderPos.y += optionsMenu.FirstPageSliderMargin;

  SEVolumeSlider = new Widgets::Scrollbar(
      0, sliderPos, 0.0f, 1.0f, &Audio::GroupVolumes[Audio::ACG_SE],
      Widgets::SBDIR_HORIZONTAL, optionsMenu.SliderTrackSprite,
      optionsMenu.SliderThumbSprite, optionsMenu.SliderFillSprite,
      optionsMenu.SliderThumbOffset);
  firstPage->Add(SEVolumeSlider, FDIR_DOWN);
  sliderPos.y += optionsMenu.FirstPageSliderMargin;

  MovieVolumeSlider = new Widgets::Scrollbar(
      0, sliderPos, 0.0f, 1.0f, &Audio::GroupVolumes[Audio::ACG_Movie],
      Widgets::SBDIR_HORIZONTAL, optionsMenu.SliderTrackSprite,
      optionsMenu.SliderThumbSprite, optionsMenu.SliderFillSprite,
      optionsMenu.SliderThumbOffset);
  firstPage->Add(MovieVolumeSlider, FDIR_DOWN);

  auto pos = optionsMenu.VoiceToggleStart;
  int row = 1;
  int totalRows = Profile::MO6TW::OptionsMenu::VoiceToggleCount /
                      optionsMenu.VoiceTogglePerLine +
                  (Profile::MO6TW::OptionsMenu::VoiceToggleCount %
                       optionsMenu.VoiceTogglePerLine !=
                   0);
  for (int i = 0; i < Profile::MO6TW::OptionsMenu::VoiceToggleCount - 1; i++) {
    auto toggle = new Widgets::Toggle(
        1, &VoiceTest[i], optionsMenu.VoiceToggleEnabledSprites[i],
        optionsMenu.VoiceToggleDisabledSprites[i],
        optionsMenu.VoiceToggleHighlightSprite, pos, false);
    toggle->Enabled = true;
    CharacterVoiceToggles->Add(toggle, FDIR_RIGHT);
    if (row == 1) {
      toggle->SetFocus(MovieVolumeSlider, FDIR_UP);
    } else {
      toggle->SetFocus(CharacterVoiceToggles->Children.at(
                           i - optionsMenu.VoiceTogglePerLine),
                       FDIR_UP);
      if (row == totalRows) {
        toggle->SetFocus(VoiceVolumeSlider, FDIR_DOWN);
      }
    }

    if ((i + 1) % optionsMenu.VoiceTogglePerLine == 0) {
      pos.x = optionsMenu.VoiceToggleStart.x;
      pos.y += optionsMenu.VoiceTogglePadding.y;
      row += 1;
    } else {
      pos.x += optionsMenu.VoiceTogglePadding.x;
    }
  }
  row = 1;
  size_t idx = 0;
  for (const auto& el : CharacterVoiceToggles->Children) {
    if (row != totalRows) {
      Widget* focusTarget;
      if ((idx + optionsMenu.VoiceTogglePerLine) >
          CharacterVoiceToggles->Children.size() - 1)
        focusTarget = CharacterVoiceToggles->Children.back();
      else
        focusTarget = CharacterVoiceToggles->Children.at(
            idx + optionsMenu.VoiceTogglePerLine);
      el->SetFocus(focusTarget, FDIR_DOWN);
    }

    idx += 1;
    if (idx % optionsMenu.VoiceTogglePerLine == 0) {
      row += 1;
    }
  }
  firstPage->Add(CharacterVoiceToggles, FDIR_DOWN);

  Pages.push_back(std::move(firstPage));

  // Second page
  auto secondPage = std::make_unique<Widgets::Group>(this);
  int checkboxLabelIdx = 0;

  MessageSpeedToggles = new Widgets::Group(this);
  MessageSpeedToggles->FocusLock = false;
  AutoModeWaitTimeToggles = new Widgets::Group(this);
  AutoModeWaitTimeToggles->FocusLock = false;
  SyncTextSpeedToVoiceToggles = new Widgets::Group(this);
  SyncTextSpeedToVoiceToggles->FocusLock = false;
  SkipVoiceAtNextLineToggles = new Widgets::Group(this);
  SkipVoiceAtNextLineToggles->FocusLock = false;
  SkipModeToggles = new Widgets::Group(this);
  SkipModeToggles->FocusLock = false;
  AutoSaveTriggerToggles = new Widgets::Group(this);
  AutoSaveTriggerToggles->FocusLock = false;
  TipsNotificationsToggles = new Widgets::Group(this);
  TipsNotificationsToggles->FocusLock = false;

  glm::vec2 checkboxFirstPos = optionsMenu.CheckboxFirstPos;
  auto messageSpeedOnClick = [this](auto* btn) {
    return MessageSpeedToggleOnClick(btn);
  };
  for (int i = 0; i < 4; i++) {
    auto toggle = new Widgets::Toggle(
        i, &MessageSpeedValues[i], optionsMenu.CheckboxTickSprite,
        optionsMenu.CheckboxBoxSprite, optionsMenu.CheckboxTickSprite,
        glm::vec2(
            checkboxFirstPos.x + (i * optionsMenu.CheckboxFirstSectionPaddingX),
            checkboxFirstPos.y),
        true, optionsMenu.CheckboxLabelSprites[checkboxLabelIdx++],
        optionsMenu.CheckboxLabelOffset);
    toggle->Enabled = true;
    toggle->OnClickHandler = messageSpeedOnClick;
    toggle->SetFocus(AutoModeWaitTimeToggles, FDIR_DOWN);
    toggle->SetFocus(TipsNotificationsToggles, FDIR_UP);
    MessageSpeedToggles->Add(toggle, FDIR_RIGHT);
  }
  secondPage->Add(MessageSpeedToggles, FDIR_DOWN);

  checkboxFirstPos += optionsMenu.CheckboxMargin;
  auto autoModeWaitTimeOnClick = [this](auto* btn) {
    return AutoModeWaitTimeOnClick(btn);
  };
  for (int i = 0; i < 3; i++) {
    auto toggle = new Widgets::Toggle(
        i, &AutoModeWaitTimeValues[i], optionsMenu.CheckboxTickSprite,
        optionsMenu.CheckboxBoxSprite, optionsMenu.CheckboxTickSprite,
        glm::vec2(
            checkboxFirstPos.x + (i * optionsMenu.CheckboxFirstSectionPaddingX),
            checkboxFirstPos.y),
        true, optionsMenu.CheckboxLabelSprites[checkboxLabelIdx++],
        optionsMenu.CheckboxLabelOffset);
    toggle->Enabled = true;
    toggle->OnClickHandler = autoModeWaitTimeOnClick;
    toggle->SetFocus(SyncTextSpeedToVoiceToggles, FDIR_DOWN);
    toggle->SetFocus(MessageSpeedToggles, FDIR_UP);
    AutoModeWaitTimeToggles->Add(toggle, FDIR_RIGHT);
  }
  secondPage->Add(AutoModeWaitTimeToggles, FDIR_DOWN);

  checkboxFirstPos += optionsMenu.CheckboxMargin;
  auto syncTextSpeedToVoiceOnClick = [this](auto* btn) {
    return SyncTextSpeedToVoiceOnClick(btn);
  };
  for (int i = 0; i < 2; i++) {
    auto toggle = new Widgets::Toggle(
        i, &SyncTextSpeedToVoiceValues[i], optionsMenu.CheckboxTickSprite,
        optionsMenu.CheckboxBoxSprite, optionsMenu.CheckboxTickSprite,
        glm::vec2(
            checkboxFirstPos.x + (i * optionsMenu.CheckboxFirstSectionPaddingX),
            checkboxFirstPos.y),
        true, optionsMenu.CheckboxLabelSprites[checkboxLabelIdx++],
        optionsMenu.CheckboxLabelOffset);
    toggle->Enabled = true;
    toggle->OnClickHandler = syncTextSpeedToVoiceOnClick;
    toggle->SetFocus(SkipVoiceAtNextLineToggles, FDIR_DOWN);
    toggle->SetFocus(AutoModeWaitTimeToggles, FDIR_UP);
    SyncTextSpeedToVoiceToggles->Add(toggle, FDIR_RIGHT);
  }
  checkboxLabelIdx -= 2;
  secondPage->Add(SyncTextSpeedToVoiceToggles, FDIR_DOWN);

  checkboxFirstPos += optionsMenu.CheckboxMargin;
  auto skipVoiceAtNextLineOnClick = [this](auto* btn) {
    return SkipVoiceAtNextLineOnClick(btn);
  };
  for (int i = 0; i < 2; i++) {
    auto toggle = new Widgets::Toggle(
        i, &SkipVoiceAtNextLineValues[i], optionsMenu.CheckboxTickSprite,
        optionsMenu.CheckboxBoxSprite, optionsMenu.CheckboxTickSprite,
        glm::vec2(
            checkboxFirstPos.x + (i * optionsMenu.CheckboxFirstSectionPaddingX),
            checkboxFirstPos.y),
        true, optionsMenu.CheckboxLabelSprites[checkboxLabelIdx++],
        optionsMenu.CheckboxLabelOffset);
    toggle->Enabled = true;
    toggle->OnClickHandler = skipVoiceAtNextLineOnClick;
    toggle->SetFocus(SkipModeToggles, FDIR_DOWN);
    toggle->SetFocus(SyncTextSpeedToVoiceToggles, FDIR_UP);
    SkipVoiceAtNextLineToggles->Add(toggle, FDIR_RIGHT);
  }
  secondPage->Add(SkipVoiceAtNextLineToggles, FDIR_DOWN);

  glm::vec2 checkboxSecondPos = optionsMenu.CheckboxSecondPos;
  auto skipModeOnClick = [this](auto* btn) { return SkipModeOnClick(btn); };
  for (int i = 0; i < 2; i++) {
    auto toggle = new Widgets::Toggle(
        i, &SkipModeValues[i], optionsMenu.CheckboxTickSprite,
        optionsMenu.CheckboxBoxSprite, optionsMenu.CheckboxTickSprite,
        glm::vec2(checkboxSecondPos.x +
                      (i * optionsMenu.CheckboxSecondSectionFirstPaddingX),
                  checkboxSecondPos.y),
        true, optionsMenu.CheckboxLabelSprites[checkboxLabelIdx++],
        optionsMenu.CheckboxLabelOffset);
    toggle->Enabled = true;
    toggle->OnClickHandler = skipModeOnClick;
    toggle->SetFocus(AutoSaveTriggerToggles, FDIR_DOWN);
    toggle->SetFocus(SkipVoiceAtNextLineToggles, FDIR_UP);
    SkipModeToggles->Add(toggle, FDIR_RIGHT);
  }
  secondPage->Add(SkipModeToggles, FDIR_DOWN);

  float dummy = 0.0f;
  ScreenSizeSlider = new Widgets::Scrollbar(
      0, optionsMenu.ScreenSizeSliderPos, 0.0f, 1.0f, &dummy,
      Widgets::SBDIR_HORIZONTAL, optionsMenu.SliderTrackSprite,
      optionsMenu.SliderThumbSprite, optionsMenu.SliderFillSprite,
      optionsMenu.SliderThumbOffset);

  checkboxSecondPos += optionsMenu.CheckboxMargin;
  auto autoSaveTriggerOnClick = [this](auto* btn) {
    return AutoSaveTriggerOnClick(btn);
  };
  for (int i = 0; i < 4; i++) {
    auto toggle = new Widgets::Toggle(
        i, &AutoSaveTriggerValues[i], optionsMenu.CheckboxTickSprite,
        optionsMenu.CheckboxBoxSprite, optionsMenu.CheckboxTickSprite,
        glm::vec2(optionsMenu.AutoSaveTriggerXPos[i], checkboxSecondPos.y),
        true, optionsMenu.CheckboxLabelSprites[i == 3 ? 8 : checkboxLabelIdx++],
        optionsMenu.CheckboxLabelOffset);
    toggle->Enabled = true;
    toggle->OnClickHandler = autoSaveTriggerOnClick;
    toggle->SetFocus(ScreenSizeSlider, FDIR_DOWN);
    toggle->SetFocus(SkipModeToggles, FDIR_UP);
    AutoSaveTriggerToggles->Add(toggle, FDIR_RIGHT);
  }
  secondPage->Add(AutoSaveTriggerToggles, FDIR_DOWN);

  ScreenSizeSlider->SetFocus(TipsNotificationsToggles, FDIR_DOWN);
  secondPage->Add(ScreenSizeSlider, FDIR_DOWN);

  auto tipsNotificationsOnClick = [this](auto* btn) {
    return TipsNotificationsOnClick(btn);
  };
  checkboxLabelIdx = 7;
  for (int i = 0; i < 2; i++) {
    auto toggle = new Widgets::Toggle(
        i, &TipsNotificationsValues[i], optionsMenu.CheckboxTickSprite,
        optionsMenu.CheckboxBoxSprite, optionsMenu.CheckboxTickSprite,
        glm::vec2(optionsMenu.TipsPos.x +
                      (i * optionsMenu.CheckboxFirstSectionPaddingX),
                  optionsMenu.TipsPos.y),
        true, optionsMenu.CheckboxLabelSprites[checkboxLabelIdx++],
        optionsMenu.CheckboxLabelOffset);
    toggle->Enabled = true;
    toggle->OnClickHandler = tipsNotificationsOnClick;
    toggle->SetFocus(MessageSpeedToggles, FDIR_DOWN);
    toggle->SetFocus(ScreenSizeSlider, FDIR_UP);
    TipsNotificationsToggles->Add(toggle, FDIR_RIGHT);
  }
  secondPage->Add(TipsNotificationsToggles, FDIR_DOWN);

  Pages.push_back(std::move(secondPage));
}

void OptionsMenu::UpdateVisibility() {
  if (ScrWork[SW_OPTIONALPHA] < 256 && State == Shown) {
    Hide();
  } else if (ScrWork[SW_OPTIONALPHA] == 256 && State == Hidden) {
    Show();
  }

  if (ScrWork[SW_OPTIONALPHA] == 256 && FadeAnimation.IsIn())
    State = Shown;
  else if (ScrWork[SW_OPTIONALPHA] == 0 && FadeAnimation.IsOut())
    State = Hidden;
}

void OptionsMenu::Update(float dt) {
  UI::OptionsMenu::Update(dt);

  if (State == Shown) {
    if (PADinputButtonWentDown & PAD1X)
      GoToPage((CurrentPage + 1) % Pages.size());
  }

  if (GetControlState(ControlType::Back)) {
    SetFlag(SF_SUBMENUEXIT, true);
  }
}

void OptionsMenu::Render() {
  if (State == Hidden) return;

  glm::vec4 col(1.0f, 1.0f, 1.0f,
                glm::smoothstep(0.0f, 1.0f, FadeAnimation.Progress));
  const auto& optionsMenu = Profile::MO6TW::OptionsMenu::Get();
  Renderer->DrawSprite(optionsMenu.BackgroundSprite, glm::vec2(0.0f, 0.0f),
                       col);

  switch (CurrentPage) {
    case 0: {
      auto pos = optionsMenu.FirstPageSectionHeaderPos;
      Renderer->DrawSprite(
          optionsMenu.SectionHeaderSprites[0 + VoiceVolumeSlider->HasFocus],
          pos, col);
      pos.y += optionsMenu.FirstPageSliderMargin;
      Renderer->DrawSprite(
          optionsMenu.SectionHeaderSprites[2 + BGMVolumeSlider->HasFocus], pos,
          col);
      pos.y += optionsMenu.FirstPageSliderMargin;
      Renderer->DrawSprite(
          optionsMenu.SectionHeaderSprites[4 + SEVolumeSlider->HasFocus], pos,
          col);
      pos.y += optionsMenu.FirstPageSliderMargin;
      Renderer->DrawSprite(
          optionsMenu.SectionHeaderSprites[6 + MovieVolumeSlider->HasFocus],
          pos, col);
      pos.y += optionsMenu.FirstPageSliderMargin;
      Renderer->DrawSprite(
          optionsMenu.SectionHeaderSprites[8 + CharacterVoiceToggles->HasFocus],
          pos, col);

      break;
    }
    case 1: {
      auto pos = optionsMenu.SecondPageSectionHeaderPos;
      Renderer->DrawSprite(
          optionsMenu.SectionHeaderSprites[10 + MessageSpeedToggles->HasFocus],
          pos, col);
      pos += optionsMenu.CheckboxMargin;
      Renderer->DrawSprite(
          optionsMenu
              .SectionHeaderSprites[12 + AutoModeWaitTimeToggles->HasFocus],
          pos, col);
      pos += optionsMenu.CheckboxMargin;
      Renderer->DrawSprite(
          optionsMenu
              .SectionHeaderSprites[14 + SyncTextSpeedToVoiceToggles->HasFocus],
          pos, col);
      pos += optionsMenu.CheckboxMargin;
      Renderer->DrawSprite(
          optionsMenu
              .SectionHeaderSprites[16 + SkipVoiceAtNextLineToggles->HasFocus],
          pos, col);
      pos += optionsMenu.CheckboxMargin;
      pos.x = optionsMenu.SecondPageSectionHeaderPos.x;
      Renderer->DrawSprite(
          optionsMenu.SectionHeaderSprites[18 + SkipModeToggles->HasFocus], pos,
          col);
      pos += optionsMenu.CheckboxMargin;
      Renderer->DrawSprite(
          optionsMenu
              .SectionHeaderSprites[20 + AutoSaveTriggerToggles->HasFocus],
          pos, col);
      pos += optionsMenu.CheckboxMargin;
      Renderer->DrawSprite(
          optionsMenu.SectionHeaderSprites[22 + ScreenSizeSlider->HasFocus],
          pos, col);
      pos += optionsMenu.CheckboxMargin;
      Renderer->DrawSprite(
          optionsMenu
              .SectionHeaderSprites[24 + TipsNotificationsToggles->HasFocus],
          pos, col);

      break;
    }
  }

  Pages[CurrentPage]->Tint = col;
  Pages[CurrentPage]->Render();
}

}  // namespace MO6TW
}  // namespace UI
}  // namespace Impacto