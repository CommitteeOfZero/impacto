#include "overlay.h"

#include <imgui.h>
#include <algorithm>
#include <vector>
#include <magic_enum/magic_enum_containers.hpp>

#ifdef __ANDROID__
#include <jni.h>

#include "../profile/profile.h"
#endif

#include "utils.h"

#include "aboutpage.h"
#include "achievementspage.h"
#include "enhancementspage.h"
#include "helppage.h"
#include "settingspage.h"

#include "notification/toastnotification.h"

#include "../game.h"
#include "../log.h"
#include "../inputsystem.h"
#include "../profile/overlay/helpmenu.h"
#include "../profile/game.h"
#include "../profile/gamedefinitions.h"
#include "../profile/basepaths.h"
#include "../profile/data/achievementsystem.h"
#include "../userconfig.h"
#include "../io/physicalfilestream.h"
#include "../io/filemeta.h"
#include "../data/achievementsystem.h"
#include "../vm/interface/input.h"

namespace Impacto::Overlay {
constexpr static float OverlayUIScale = 1.3f;

static bool HasInit = false;
static std::optional<OverlayTab> ActiveTab;
static ImGuiStyle BaseStyle;

static void SetOverlayShown(bool shown) {
  if (OverlayShown && !shown) UserConfig::WriteUserConfig();
  OverlayShown = shown;
}

static ankerl::unordered_dense::map<std::string, uint32_t> iconTextureMap;

#ifdef __ANDROID__
static void ShowDirectoryPicker() {
  JNIEnv* env = (JNIEnv*)SDL_GetAndroidJNIEnv();
  jobject activity = (jobject)SDL_GetAndroidActivity();
  jclass clazz = env->GetObjectClass(activity);

  jmethodID chooseDir = env->GetMethodID(clazz, "chooseDirectory", "()V");
  if (chooseDir) {
    env->CallVoidMethod(activity, chooseDir);
  } else {
    env->ExceptionDescribe();
    env->ExceptionClear();
    throw std::runtime_error("Failed to call JNI method chooseDirectory");
  }

  env->DeleteLocalRef(activity);
  env->DeleteLocalRef(clazz);
}

static void ShowDirectoryPickerButton() {
  static std::string lastKnownDir;
  auto const& directory = Io::GetAndroidChosenDir();

  if (directory != lastKnownDir) {
    lastKnownDir = directory;
    Profile::Configure();
    UserConfig::CommonSettings.LogFile = GetDefaultLogFile();
    LogInitFile();

  } else if (lastKnownDir.empty()) {
    lastKnownDir = directory;
  }

  if (ImGui::Button("Default Directory")) {
    Io::ResetAndroidChosenDir();
  }
  ImGui::SameLine();
  if (ImGui::Button("Choose Directory")) {
    ShowDirectoryPicker();
  }
  ImGui::SameLine();
  ImGui::Text("%s", directory.c_str());

  ImGui::Separator();
  ImGui::Spacing();
}
#endif

static float GetImguiScale() {
  const float windowDPIScale = Window->DpiScale;
  const float fbScale = ImGui::GetIO().DisplayFramebufferScale.x;
  return windowDPIScale / fbScale * OverlayUIScale;
}

static ImVec4 GetAccentColor(std::string const& gameKey) {
  auto gameDefIt = Profile::GameDefinitions.find(gameKey);
  uint32_t theme = gameDefIt != Profile::GameDefinitions.end()
                       ? gameDefIt->second.LauncherTheme
                       : 0xFFFFFF;
  glm::vec4 rgb = RgbIntToFloat(theme);
  return ImVec4{rgb.r, rgb.g, rgb.b, rgb.a};
}

static int PushAccentColors(std::string const& gameKey) {
  static constexpr ImGuiCol_ accentSlots[] = {
      ImGuiCol_Border,
      ImGuiCol_CheckMark,
      ImGuiCol_SliderGrab,
      ImGuiCol_Separator,
      ImGuiCol_SeparatorHovered,
      ImGuiCol_SeparatorActive,
      ImGuiCol_ResizeGrip,
      ImGuiCol_ScrollbarGrab,
      ImGuiCol_InputTextCursor,
      ImGuiCol_TabSelectedOverline,
      ImGuiCol_PlotLines,
      ImGuiCol_PlotHistogram,
      ImGuiCol_TableBorderStrong,
      ImGuiCol_DragDropTarget,
      ImGuiCol_UnsavedMarker,
      ImGuiCol_NavCursor,
  };

  ImVec4 accent = GetAccentColor(gameKey);
  for (auto slot : accentSlots) ImGui::PushStyleColor(slot, accent);
  return std::size(accentSlots);
}

void SetupStyle() {
  ImGuiStyle& style = ImGui::GetStyle();

  style.WindowRounding = 0.0f;
  style.ChildRounding = 0.0f;
  style.PopupRounding = 0.0f;
  style.FrameRounding = 0.0f;
  style.ScrollbarRounding = 0.0f;
  style.GrabRounding = 0.0f;
  style.TabRounding = 0.0f;
  style.DragDropTargetRounding = 0.0f;

  style.WindowBorderSize = 0.0f;
  style.ChildBorderSize = 1.0f;
  style.PopupBorderSize = 1.0f;
  style.FrameBorderSize = 1.0f;
  style.TabBorderSize = 1.0f;
  style.SeparatorTextBorderSize = 1.0f;

  constexpr ImVec4 white{1.0f, 1.0f, 1.0f, 1.0f};
  constexpr ImVec4 black{0.0f, 0.0f, 0.0f, 1.0f};
  constexpr ImVec4 transparent{0.0f, 0.0f, 0.0f, 0.0f};
  constexpr ImVec4 blackTranslucent{0.0f, 0.0f, 0.0f, 0.85f};
  constexpr ImVec4 grayLow{0.16f, 0.16f, 0.16f, 1.0f};
  constexpr ImVec4 grayMid{0.32f, 0.32f, 0.32f, 1.0f};
  constexpr ImVec4 grayHigh{0.55f, 0.55f, 0.55f, 1.0f};
  constexpr ImVec4 whiteFaint{1.0f, 1.0f, 1.0f, 0.35f};

  ImVec4* colors = style.Colors;
  colors[ImGuiCol_Text] = white;
  colors[ImGuiCol_TextDisabled] = grayHigh;
  colors[ImGuiCol_TextLink] = white;
  colors[ImGuiCol_TextSelectedBg] = whiteFaint;
  colors[ImGuiCol_WindowBg] = blackTranslucent;
  colors[ImGuiCol_ChildBg] = transparent;
  colors[ImGuiCol_PopupBg] = blackTranslucent;
  colors[ImGuiCol_Border] = white;
  colors[ImGuiCol_BorderShadow] = transparent;
  colors[ImGuiCol_FrameBg] = black;
  colors[ImGuiCol_FrameBgHovered] = grayLow;
  colors[ImGuiCol_FrameBgActive] = grayMid;
  colors[ImGuiCol_TitleBg] = black;
  colors[ImGuiCol_TitleBgActive] = black;
  colors[ImGuiCol_TitleBgCollapsed] = black;
  colors[ImGuiCol_MenuBarBg] = black;
  colors[ImGuiCol_ScrollbarBg] = black;
  colors[ImGuiCol_ScrollbarGrab] = white;
  colors[ImGuiCol_ScrollbarGrabHovered] = grayHigh;
  colors[ImGuiCol_ScrollbarGrabActive] = grayMid;
  colors[ImGuiCol_CheckMark] = white;
  colors[ImGuiCol_CheckboxSelectedBg] = grayLow;
  colors[ImGuiCol_SliderGrab] = white;
  colors[ImGuiCol_SliderGrabActive] = grayHigh;
  colors[ImGuiCol_Button] = black;
  colors[ImGuiCol_ButtonHovered] = grayLow;
  colors[ImGuiCol_ButtonActive] = grayMid;
  colors[ImGuiCol_Header] = grayLow;
  colors[ImGuiCol_HeaderHovered] = grayMid;
  colors[ImGuiCol_HeaderActive] = grayHigh;
  colors[ImGuiCol_Separator] = white;
  colors[ImGuiCol_SeparatorHovered] = white;
  colors[ImGuiCol_SeparatorActive] = white;
  colors[ImGuiCol_ResizeGrip] = white;
  colors[ImGuiCol_ResizeGripHovered] = grayHigh;
  colors[ImGuiCol_ResizeGripActive] = grayMid;
  colors[ImGuiCol_InputTextCursor] = white;
  colors[ImGuiCol_Tab] = black;
  colors[ImGuiCol_TabHovered] = grayMid;
  colors[ImGuiCol_TabSelected] = grayLow;
  colors[ImGuiCol_TabSelectedOverline] = white;
  colors[ImGuiCol_TabDimmed] = black;
  colors[ImGuiCol_TabDimmedSelected] = grayLow;
  colors[ImGuiCol_TabDimmedSelectedOverline] = grayHigh;
  colors[ImGuiCol_DockingPreview] = whiteFaint;
  colors[ImGuiCol_DockingEmptyBg] = black;
  colors[ImGuiCol_PlotLines] = white;
  colors[ImGuiCol_PlotLinesHovered] = grayHigh;
  colors[ImGuiCol_PlotHistogram] = white;
  colors[ImGuiCol_PlotHistogramHovered] = grayHigh;
  colors[ImGuiCol_TableHeaderBg] = black;
  colors[ImGuiCol_TableBorderStrong] = white;
  colors[ImGuiCol_TableBorderLight] = grayHigh;
  colors[ImGuiCol_TableRowBg] = black;
  colors[ImGuiCol_TableRowBgAlt] = grayLow;
  colors[ImGuiCol_TreeLines] = grayHigh;
  colors[ImGuiCol_DragDropTarget] = white;
  colors[ImGuiCol_DragDropTargetBg] = grayLow;
  colors[ImGuiCol_UnsavedMarker] = white;
  colors[ImGuiCol_NavCursor] = white;
  colors[ImGuiCol_NavWindowingHighlight] = whiteFaint;
  colors[ImGuiCol_NavWindowingDimBg] = ImVec4{1.0f, 1.0f, 1.0f, 0.2f};
  colors[ImGuiCol_ModalWindowDimBg] = ImVec4{1.0f, 1.0f, 1.0f, 0.2f};
  BaseStyle = style;
}

void SetupFonts() {
  ImGuiIO& io = ImGui::GetIO();
  constexpr const char* fontPath =
      "resources/common/font/NotoSansCJKjp-Bold.otf";
  ImFont* font = io.Fonts->AddFontFromFileTTF(
      fontPath, 0.0f, nullptr, io.Fonts->GetGlyphRangesJapanese());
  if (font == nullptr) {
    ImpLog(LogLevel::Error, LogChannel::Overlay, "Failed to load font: {}",
           fontPath);
  }
}

void SetupIcons() {
  using std::filesystem::path;
  auto storeIcon = [](path iconPath) -> std::optional<uint32_t> {
    if (Io::PathExists(iconPath.string()) == IoError_NotFound)
      return std::nullopt;

    Io::Stream* stream;
    if (Io::PhysicalFileStream::Create(iconPath.string(), &stream) !=
        IoError_OK) {
      ImpLog(LogLevel::Error, LogChannel::Overlay, "Failed to open icon: {}",
             iconPath);
      return std::nullopt;
    };
    Texture t;
    t.Load(stream);
    uint32_t textureId = t.Submit();

    delete stream;
    return textureId;
  };

  for (auto&& [gameKey, gameDef] : Profile::GameDefinitions) {
    auto iconKey = gameDef.IconGameKey.value_or(gameKey);
    auto iconPath = (path("resources") / iconKey / "icondata" / "icon.png");
    if (auto txt = storeIcon(iconPath)) {
      iconTextureMap.try_emplace(gameKey, *txt);
    }
  }
  if (auto txt =
          storeIcon(path("resources") / "common" / "icons" / "icon.png")) {
    iconTextureMap.try_emplace("_coz", *txt);
  }
}

void Init() {
  if (HasInit) return;

  SetupStyle();
  SetupFonts();
  SetupIcons();

  HasInit = true;
}

static void ShowGamePicker(std::string& selectedGame) {
  const float comboWidth = 340.0f * GetImguiScale();
  const float iconSize = 36.0f * GetImguiScale();
  constexpr auto label = "Choose Game";

  std::vector<std::string> gameKeys;
  for (auto&& [key, def] : Profile::GameDefinitions) {
    using std::filesystem::path;
    if (def.Hidden) continue;
    if (Io::PathExists(
            (path(Profile::BasePaths::RootGamedataDir) / key).string()) ==
        IoError_NotFound)
      continue;
    gameKeys.push_back(key);
  }
  std::ranges::sort(gameKeys, std::ranges::less{}, [](auto const& key) {
    return Profile::GameDefinitions.at(key).LauncherOrderId;
  });

  if (ImGui::BeginTable("##ChooseGameTable", 3)) {
    ImGui::TableSetupColumn("##left", ImGuiTableColumnFlags_WidthStretch);
    ImGui::TableSetupColumn("##mid", ImGuiTableColumnFlags_WidthFixed,
                            ImGui::CalcTextSize(label).x +
                                ImGui::GetStyle().ItemSpacing.x + comboWidth +
                                iconSize);
    ImGui::TableSetupColumn("##right", ImGuiTableColumnFlags_WidthStretch);

    ImGui::TableNextRow();
    ImGui::TableSetColumnIndex(1);

    auto showIcon = [iconSize](std::string const& game) {
      if (auto iconTxtItr = iconTextureMap.find(game);
          iconTxtItr != iconTextureMap.end()) {
        auto const& img = iconTxtItr->second;
        ImGui::Image((ImTextureID)(intptr_t)img, ImVec2{iconSize, iconSize});
        ImGui::SameLine();
      }
    };
    showIcon(selectedGame);
    ImGui::SetNextItemWidth(comboWidth);
    std::string previewName =
        selectedGame.empty() ? std::string() : GetGameDisplayName(selectedGame);
    if (ImGui::BeginCombo("Choose Game", previewName.c_str())) {
      for (auto&& key : gameKeys) {
        const bool isSelected = selectedGame == key;
        showIcon(key);
        if (ImGui::Selectable(GetGameDisplayName(key).c_str(), isSelected, 0,
                              ImVec2{0, iconSize})) {
          selectedGame = key;
        }
        if (isSelected) ImGui::SetItemDefaultFocus();
      }
      ImGui::EndCombo();
    }

    ImGui::EndTable();
  }

  ImGui::Separator();
  ImGui::Spacing();
}

static void ShowCloseButtons() {
  const ImGuiStyle& style = ImGui::GetStyle();

  const bool showCloseButton = Profile::Game::IsConfigured();
  const ImVec2 closeButtonSize(ImGui::GetFrameHeight(),
                               ImGui::GetFrameHeight());

  constexpr const char* quitText = "Quit";
  const float quitButtonWidth =
      ImGui::CalcTextSize(quitText).x + style.ItemInnerSpacing.x * 2;

  ImGui::SetCursorPos(
      ImVec2(ImGui::GetContentRegionAvail().x -
                 (closeButtonSize.x + style.ItemSpacing.x) * showCloseButton -
                 quitButtonWidth,
             0.0f));
  if (ImGui::Button(quitText)) {
    ImGui::OpenPopup("QuitDialogue");
  }
  if (ImGui::BeginPopup("QuitDialogue")) {
    ImGui::SeparatorText("Quit Game?");
    ImGui::Text("All unsaved progress will be lost.");

    if (ImGui::Button("Quit")) {
      Game::ShouldQuit = true;
    }
    ImGui::SameLine();
    if (ImGui::Button("Cancel")) {
      ImGui::CloseCurrentPopup();
    }
    ImGui::SetItemDefaultFocus();

    ImGui::EndPopup();
  }

  if (showCloseButton) {
    ImGui::SetCursorPos(
        ImVec2(ImGui::GetContentRegionAvail().x - closeButtonSize.x, 0.0f));
    ImGui::PushStyleVar(ImGuiStyleVar_FramePadding, ImVec2(0.0f, 0.0f));
    if (ImGui::Button("×", closeButtonSize)) {
      SetOverlayShown(false);
    }
    ImGui::PopStyleVar();
  }
}

static bool AchievementsTabSelectable() {
  return !UserConfig::GetActiveGame().empty() &&
         Profile::AchievementSystem::IsConfigured() &&
         Profile::AchievementSystem::Get().Type !=
             AchievementSystem::AchievementDataType::None;
}

static bool HasGameInit() { return Profile::Game::IsConfigured(); }

static bool HelpTabSelectable() {
  return HasGameInit() && Profile::Overlay::HelpMenu::IsConfigured() &&
         !Profile::Overlay::HelpMenu::Get().Sections.empty();
}

void ShowOverlay() {
  if (!HasInit) return;
  constexpr ImGuiWindowFlags wrapperWindowFlags =
      ImGuiWindowFlags_NoMove | ImGuiWindowFlags_NoDecoration |
      ImGuiWindowFlags_NoNavFocus | ImGuiWindowFlags_NoSavedSettings;
  const ImGuiViewport* viewport = ImGui::GetMainViewport();
  ImGui::SetNextWindowPos(viewport->WorkPos);
  ImGui::SetNextWindowSize(viewport->WorkSize);
  ImGui::SetNextWindowViewport(viewport->ID);

  if (float scale = GetImguiScale(); scale >= 1.0f) {
    ImGuiStyle& style = ImGui::GetStyle();
    style = BaseStyle;
    style.FontScaleDpi = scale;
    style.ScaleAllSizes(scale);
  }

  ImGui::PushStyleVar(ImGuiStyleVar_WindowPadding, ImVec2(0.0f, 0.0f));
  if (ImGui::Begin("WindowWrapper", &OverlayShown, wrapperWindowFlags)) {
    constexpr ImGuiWindowFlags innerWindowFlags =
        ImGuiWindowFlags_NoTitleBar | ImGuiWindowFlags_NoMove |
        ImGuiWindowFlags_NoCollapse | ImGuiWindowFlags_NoResize |
        ImGuiWindowFlags_NoScrollbar | ImGuiWindowFlags_NoSavedSettings;

    ImVec2 windowPos = viewport->WorkPos;
    ImVec2 windowSize = viewport->WorkSize;

    if (SDL_Rect windowSafeBounds;
        SDL_GetWindowSafeArea(Window->SDLWindow, &windowSafeBounds)) {
      windowPos.x = static_cast<float>(windowSafeBounds.x);
      windowPos.y = static_cast<float>(windowSafeBounds.y);
      windowSize.x = static_cast<float>(windowSafeBounds.w);
      windowSize.y = static_cast<float>(windowSafeBounds.h);
    } else {
      ImpLog(LogLevel::Error, LogChannel::Overlay,
             "Failed to get window safe area, {}", SDL_GetError());
    }
    ImGui::SetCursorScreenPos(windowPos);

    ImGui::PushStyleVar(ImGuiStyleVar_WindowPadding,
                        ImVec2(8.0f * GetImguiScale(), 8.0f * GetImguiScale()));
    static std::string selectedGame;
    if (ImGui::BeginChild("Overlay##DockArea", windowSize,
                          ImGuiChildFlags_NavFlattened |
                              ImGuiChildFlags_AlwaysUseWindowPadding,
                          innerWindowFlags)) {
      ImGui::PopStyleVar();

      bool isReady = true;
#ifdef __ANDROID__
      if (!Profile::Game::IsConfigured()) ShowDirectoryPickerButton();
      isReady = !Io::GetAndroidChosenDir().empty();
#endif

      if (isReady) {
        if (!Profile::Game::IsConfigured()) {  // Game selection
          ShowGamePicker(selectedGame);
        } else {
          selectedGame = UserConfig::GetActiveGame();
        }
      }
      int accentColorCount = PushAccentColors(selectedGame);

      static float cachedFooterHeight = ImGui::GetStyle().ItemSpacing.y +
                                        ImGui::GetStyle().SeparatorSize +
                                        ImGui::GetFrameHeightWithSpacing();
      ImGui::BeginChild("TabRegion", ImVec2(0, -cachedFooterHeight),
                        ImGuiChildFlags_NavFlattened);
      ImGui::SetNextItemAllowOverlap();
      if (ImGui::BeginTabBar("MainTabs")) {
        magic_enum::containers::array<OverlayTab, ImGuiTabItemFlags> tabFlags{};

        if (RequestedTab.has_value() && RequestedTab != ActiveTab) {
          ActiveTab = RequestedTab;
          tabFlags[*ActiveTab] |= ImGuiTabItemFlags_SetSelected;
        }
        RequestedTab.reset();

        if (ImGui::BeginTabItem("Settings", nullptr,
                                tabFlags[OverlayTab::Settings])) {
          ActiveTab = OverlayTab::Settings;
          ShowSettingsPage(selectedGame);
          ImGui::EndTabItem();
        }

        if (ImGui::BeginTabItem("Enhancements", nullptr,
                                tabFlags[OverlayTab::Enhancements])) {
          ActiveTab = OverlayTab::Enhancements;
          ShowEnhancementsPage(selectedGame);
          ImGui::EndTabItem();
        }

        if (AchievementsTabSelectable() &&
            ImGui::BeginTabItem("Achievements", nullptr,
                                tabFlags[OverlayTab::Achievements])) {
          ActiveTab = OverlayTab::Achievements;
          ShowAchievementsPage();
          ImGui::EndTabItem();
        }

        if (HelpTabSelectable() &&
            ImGui::BeginTabItem("Input", nullptr, tabFlags[OverlayTab::Help])) {
          ActiveTab = OverlayTab::Help;
          ShowHelpPage();
          ImGui::EndTabItem();
        }

        if (ImGui::BeginTabItem("About", nullptr,
                                tabFlags[OverlayTab::About])) {
          ActiveTab = OverlayTab::About;
          ShowAboutPage(selectedGame, iconTextureMap, GetImguiScale());
          ImGui::EndTabItem();
        }
        ImGui::EndTabBar();
      }

      ShowCloseButtons();
      ImGui::EndChild();

      const float footerStartY = ImGui::GetCursorScreenPos().y;
      if (!Profile::Game::IsConfigured() && !selectedGame.empty()) {
        ImGui::Separator();
        float buttonWidth = 120.0f * GetImguiScale();
        if (ImGui::BeginTable("StartButtonCenterTable", 3)) {
          ImGui::TableSetupColumn("##left", ImGuiTableColumnFlags_WidthStretch);
          ImGui::TableSetupColumn("##mid", ImGuiTableColumnFlags_WidthFixed,
                                  buttonWidth);
          ImGui::TableSetupColumn("##right",
                                  ImGuiTableColumnFlags_WidthStretch);

          ImGui::TableNextRow();
          ImGui::TableSetColumnIndex(1);
          if (ImGui::Button("Start Game", ImVec2(buttonWidth, 0)) ||
              ImGui::IsKeyPressed(ImGuiKey_GamepadStart)) {
            UserConfig::SetActiveGame(selectedGame);
            SetOverlayShown(false);
          }

          ImGui::EndTable();
        }
      }

#ifndef NDEBUG
      static bool showDemo = false;
      if (ImGui::Button("Toggle Demo")) {
        showDemo = !showDemo;
      }
      if (showDemo) ImGui::ShowDemoWindow();
#endif
      const float footerEndY = ImGui::GetCursorScreenPos().y;
      cachedFooterHeight = footerEndY - footerStartY;

      ImVec2 mouseDelta = ImGui::GetIO().MouseDelta;
      if (ImGui::IsWindowHovered(ImGuiHoveredFlags_ChildWindows) &&
          (mouseDelta.x != 0.0f || mouseDelta.y != 0.0f)) {
        Input::CurrentInputDevice = Input::Device::Mouse;
      }

      if (ImGui::IsAnyItemHovered()) {
        RequestCursor(CursorType::Pointer);
      }

      ImGui::PopStyleColor(accentColorCount);
    } else {
      ImGui::PopStyleVar();
    }
    ImGui::EndChild();
  }
  ImGui::PopStyleVar();
  ImGui::End();
}

static void AdvanceTab(const bool reverse = false) {
  if (RequestedTab.has_value()) return;
  if (!ActiveTab.has_value()) {
    RequestedTab = OverlayTab::Settings;
    return;
  }

  using BooleanFunction = bool (*)();
  constexpr auto isSelectable = []() {
    using enum OverlayTab;
    constexpr auto always = []() { return true; };

    magic_enum::containers::array<OverlayTab, BooleanFunction> isSelectable;
    isSelectable.fill(always);

    isSelectable[Achievements] = AchievementsTabSelectable;
    isSelectable[Help] = HelpTabSelectable;

    return isSelectable;
  }();

  const int8_t delta = reverse ? -1 : +1;

  RequestedTab = *ActiveTab;
  do {
    RequestedTab = magic_enum::enum_value<OverlayTab>(
        (magic_enum::enum_underlying<OverlayTab>(*RequestedTab) + delta) %
        magic_enum::enum_count<OverlayTab>());
    if (*RequestedTab == *ActiveTab) break;  // Avoid infinite loop
  } while (!isSelectable[*RequestedTab]());
}

static void UpdateInput() {
  using namespace Impacto::Input;

  if (ImGui::IsKeyPressed(ImGuiKey_GamepadL1) ||
      ImGui::IsKeyPressed(ImGuiKey_Q)) {
    AdvanceTab(true);
  }
  if (ImGui::IsKeyPressed(ImGuiKey_GamepadR1) ||
      ImGui::IsKeyPressed(ImGuiKey_E)) {
    AdvanceTab();
  }

  const ImVec2 curMousePos = ImGui::GetMousePos();
  static ImVec2 prevMousePos = curMousePos;
  if (curMousePos != prevMousePos) {
    prevMousePos = curMousePos;
    Input::CursorStationaryTime = 0.0f;
  }
}

bool HandleToggleEvent(SDL_Event const& event) {
  if (!Profile::Game::IsConfigured()) return false;

  const bool togglePressed =
      (event.type == SDL_EVENT_KEY_DOWN &&
       event.key.scancode == SDL_SCANCODE_0 &&
       (event.key.mod & SDL_KMOD_SHIFT)) ||
      (event.type == SDL_EVENT_GAMEPAD_BUTTON_DOWN &&
       event.gbutton.button == SDL_GAMEPAD_BUTTON_LEFT_STICK);
  if (!togglePressed) return false;

  if (OverlayShown) {
    SetOverlayShown(false);
  } else {
    SetOverlayShown(true);
  }
  return true;
}

void CheckShowInputs() {
  if (!Profile::Game::IsConfigured() || OverlayShown) return;

  if (Input::TouchTapCount == 3) {
    OverlayShown = true;
  } else if (Profile::Overlay::HelpMenu::IsConfigured() &&
             Profile::Overlay::HelpMenu::Get()
                 .OverlayHelpKbCustomId.has_value() &&
             Vm::Interface::GetKbCustom(
                 *Profile::Overlay::HelpMenu::Get().OverlayHelpKbCustomId,
                 [](Input::KeyboardScanCode sc) {
                   return Input::KeyboardButtonWentDown[sc];
                 })) {
    OverlayShown = true;
    RequestedTab = OverlayTab::Help;
  }
}

void Show() {
  ImGui::GetIO().ConfigNavSwapGamepadButtons = Input::FaceButtonsFlipped();

  if (!Profile::Game::IsConfigured()) SetOverlayShown(true);

  if (OverlayShown) {
    UpdateInput();
    ShowOverlay();
  }
}

}  // namespace Impacto::Overlay
