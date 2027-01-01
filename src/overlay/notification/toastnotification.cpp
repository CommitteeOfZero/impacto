#include "toastnotification.h"

#include "../overlay.h"
#include "../../inputsystem.h"
#include "../../profile/overlay/overlay.h"
#include "../../profile/game.h"

namespace Impacto::Overlay {

void BuildTextLine(std::vector<ProcessedTextGlyph>& appendBuffer,
                   const std::string_view text, float fontSize,
                   const float left, const float baselineY,
                   const float availableWidth, const uint32_t color) {
  float width = 0.0f;
  std::vector<ExternalFontShapedGlyph> glyphs =
      NotificationFont->ShapeLine(text, fontSize, width);
  if (glyphs.empty()) return;

  if (width > availableWidth && width > 0.0f) {
    fontSize *= availableWidth / width;
    glyphs = NotificationFont->ShapeLine(text, fontSize, width);
  }

  const DialogueColorPair colors{
      color,
      Profile::Overlay::ToastNotification::Get().TextColors.OutlineColor};

  appendBuffer.reserve(appendBuffer.size() + glyphs.size());
  glm::vec2 pen{left, baselineY};
  for (ExternalFontShapedGlyph const& glyph : glyphs) {
    const glm::vec2 glyphPos = pen + glyph.Offset;

    appendBuffer.push_back({
        .Colors = colors,
        .CharId = glyph.GlyphIndex,
        .Opacity = 1.0f,
        .DestRect = {glyphPos.x, glyphPos.y, glyph.Advance.x, fontSize},
        .Position = pen,
    });

    pen += glyph.Advance;
  }
}

RectF ToastNotificationInterface::GetNotificationRect() {
  const float scale = GetScale();
  const auto& bgSprite =
      Profile::Overlay::ToastNotification::Get().NotificationBackgroundSprite;

  const float width = bgSprite.ScaledWidth() * scale;
  const float height = bgSprite.ScaledHeight() * scale;
  return RectF(Profile::Game::Get().DesignWidth - width,
               Profile::Game::Get().DesignHeight - height, width, height);
}

ToastNotificationHandler::ToastNotificationHandler() {
  ShowAnimation.SetDuration(0.5f);
  ShowAnimation.LoopMode = AnimationLoopMode::Stop;
}

void ToastNotificationHandler::Init() {
  NotificationFont.emplace(Profile::Overlay::ToastNotification::Get().FontPath,
                           "overlay toast notification font");
}

void ToastNotificationHandler::Shutdown() {
  CurrentNotification.reset();
  PendingNotifications.clear();
  NotificationFont.reset();
}

void ToastNotificationHandler::Render() {
  if (CurrentNotification == nullptr) return;
  CurrentNotification->Render(ShowAnimation);
}

void ToastNotificationHandler::UpdateInput(const float dt) {
  if (OverlayShown || CurrentNotification == nullptr) return;

  CurrentNotification->UpdateInput(dt, ShowAnimation);
}

void ToastNotificationHandler::Update(const float dt) {
  if (OverlayShown) return;

  if (CurrentNotification == nullptr && !PendingNotifications.empty()) {
    assert(ShowAnimation.IsOut());

    CurrentNotification = std::move(PendingNotifications.front());
    PendingNotifications.pop_front();

    ShowAnimation.StartIn();
    TimeHeld = 0.0f;
  }

  if (CurrentNotification != nullptr) {
    ShowAnimation.Update(dt);

    if (ShowAnimation.IsIn()) {
      if (TimeHeld <=
          Profile::Overlay::ToastNotification::Get().DisplayDuration) {
        TimeHeld += dt;
      } else {
        ShowAnimation.StartOut();
      }
    } else if (ShowAnimation.IsOut()) {
      CurrentNotification.reset();
    }
  }
}

void ToastNotificationHandler::Push(
    std::unique_ptr<ToastNotificationInterface>&& notification) {
  PendingNotifications.emplace_back(std::move(notification));
}

TextToastNotification::TextToastNotification(
    const std::span<const std::string_view> lines,
    std::function<void()> onClick)
    : OnClick(onClick) {
  const auto& toastNotification = Profile::Overlay::ToastNotification::Get();
  const RectF rect = GetNotificationRect();
  ProcessedTextScale = GetScale();

  const float availableWidth =
      rect.Width - toastNotification.TextPadding * ProcessedTextScale * 2.0f;

  float baselineY = 0.0f;
  for (const std::string_view line : lines) {
    BuildTextLine(ProcessedText, line,
                  toastNotification.TextSize * ProcessedTextScale, 0.0f,
                  baselineY, availableWidth,
                  toastNotification.TextColors.TextColor);
    baselineY += (toastNotification.TextSize + toastNotification.TextLineGap) *
                 ProcessedTextScale;
  }
}

TextToastNotification::TextToastNotification(
    const std::span<const std::string_view> lines, OverlayTab openTabOnClick)
    : TextToastNotification(lines, [openTabOnClick]() {
        Overlay::OverlayShown = true;
        Overlay::RequestedTab = openTabOnClick;
      }) {}

void TextToastNotification::Render(const Animation& animation) {
  const auto& toastNotification = Profile::Overlay::ToastNotification::Get();
  RectF rect = GetNotificationRect();
  rect.Y += rect.Height * (1.0f - animation.Progress);

  Renderer->DrawSprite(toastNotification.NotificationBackgroundSprite, rect);

  if (!ProcessedText.empty()) {
    const float scale = GetScale();
    const glm::vec2 offset = {
        toastNotification.TextPadding * scale,
        (toastNotification.TextPadding + toastNotification.TextSize) * scale};
    const glm::mat4 transformation = TransformationMatrix(
        glm::vec2(0.0f), glm::vec2(GetScale() / ProcessedTextScale),
        glm::vec2(0.0f), 0.0f, rect.GetPos() + offset);

    NotificationFont->DrawProcessedText(ProcessedText, 1.0f,
                                        RendererOutlineMode::BottomRight,
                                        nullptr, transformation);
  }
}

void TextToastNotification::UpdateInput(float dt, const Animation& animation) {
  if (OnClick == nullptr) return;

  RectF rect = GetNotificationRect();
  rect.Y += rect.Height * (1.0f - animation.Progress);

  if (rect.ContainsPoint(Input::CurMousePos)) {
    RequestCursor(CursorType::Pointer);
    if (Input::MouseButtonWentDown[SDL_BUTTON_LEFT] ||
        Input::TouchTapCount == 1) {
      OnClick();
    }
  }
}

}  // namespace Impacto::Overlay
