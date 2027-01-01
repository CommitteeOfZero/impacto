#include "introsequence.h"
#include "../../renderer/renderer.h"
#include "../../profile/game.h"
#include "../../profile/games/chlcc/titlemenu.h"
#include "../../background2d.h"
#include "../../audio/audiosystem.h"

using namespace Impacto::Profile;
using namespace Impacto::Audio;

namespace Impacto {
namespace CHLCC {

IntroSequence::IntroSequence() {
  ResetFallingStarsMask();
  const float designScaleX = Profile::Game::Get().DesignWidth / 1280.0f;
  const float designScaleY = Profile::Game::Get().DesignHeight / 720.0f;

  // Randomize falling stars
  for (size_t i = 0; i < FallingStarSeeds.size(); i++) {
    auto& [origin, angle] = FallingStarSeeds[i];

    int random = CALCrnd(100);
    origin.x = (float)(-120 + i * 110 + (random + 10) * 10) * designScaleX;
    origin.y = float((random + 10) * -10) * designScaleY;

    angle = (float)CALCrnd(8192) / 8192.0f * std::numbers::pi_v<float> * 2.0f;
  }

  const auto& titleMenu = Profile::CHLCC::TitleMenu::Get();
  PanningAnimation.SetDuration(titleMenu.IntroPanningAnimationDuration);
  IntroAnimation.AddAnimation(PanningAnimation);

  float starBounceTime =
      IntroAnimation.DurationIn + titleMenu.IntroAfterPanningWaitDuration;
  StarBounceAnimation.SetDuration(titleMenu.IntroStarBounceAnimationDuration);
  IntroAnimation.AddAnimation(StarBounceAnimation, starBounceTime);

  float explodingStarAnimationTime = IntroAnimation.DurationIn;
  ExplodingStarAnimation.SetDuration(
      titleMenu.IntroExplodingStarAnimationDuration);
  IntroAnimation.AddAnimation(ExplodingStarAnimation);

  ExplodingStarRotationAnimation.LoopMode = AnimationLoopMode::Loop;
  ExplodingStarRotationAnimation.SetDuration(
      titleMenu.IntroExplodingStarRotationAnimationDuration);
  IntroAnimation.AddAnimation(ExplodingStarRotationAnimation,
                              explodingStarAnimationTime,
                              ExplodingStarAnimation.DurationIn);

  float fallingStarAnimationTime = IntroAnimation.DurationIn;
  FallingStarsAnimation.SetDuration(
      titleMenu.IntroFallingStarsAnimationDuration);
  IntroAnimation.AddAnimation(FallingStarsAnimation);

  FallingStarsRotationAnimation.LoopMode = AnimationLoopMode::Loop;
  FallingStarsRotationAnimation.SetDuration(
      titleMenu.IntroFallingStarsRotationAnimationDuration);
  IntroAnimation.AddAnimation(FallingStarsRotationAnimation,
                              fallingStarAnimationTime,
                              FallingStarsAnimation.DurationIn);

  LogoFadeAnimation.SetDuration(titleMenu.IntroLogoFadeAnimationDuration);
  IntroAnimation.AddAnimation(LogoFadeAnimation);

  float lccLogoAnimationTime = IntroAnimation.DurationIn;
  LCCLogoAnimation.SetDuration(titleMenu.IntroLCCLogoAnimationDuration);
  IntroAnimation.AddAnimation(LCCLogoAnimation);

  DelusionADVAnimation.SetDuration(titleMenu.IntroDelusionADVAnimationDuration);
  IntroAnimation.AddAnimation(DelusionADVAnimation, lccLogoAnimationTime,
                              DelusionADVAnimation.DurationIn);

  LogoStarHighlightAnimation.SetDuration(
      titleMenu.IntroLogoStarHighlightAnimationDuration);
  IntroAnimation.AddAnimation(LogoStarHighlightAnimation);

  float seiraAnimationTime = IntroAnimation.DurationIn;
  SeiraAnimation.SetDuration(titleMenu.IntroSeiraAnimationDuration);
  IntroAnimation.AddAnimation(SeiraAnimation);

  DelusionADVHighlightAnimation.SetDuration(
      titleMenu.IntroDelusionADVHighlightAnimationDuration);
  IntroAnimation.AddAnimation(DelusionADVHighlightAnimation, seiraAnimationTime,
                              DelusionADVHighlightAnimation.DurationIn);

  LogoPopOutAnimation.SetDuration(titleMenu.IntroLogoPopOutAnimationDuration);
  IntroAnimation.AddAnimation(
      LogoPopOutAnimation,
      seiraAnimationTime + titleMenu.IntroLogoPopOutAnimationDelay,
      LogoPopOutAnimation.DurationIn);

  CopyrightAnimation.SetDuration(titleMenu.IntroCopyrightAnimationDuration);
  IntroAnimation.AddAnimation(CopyrightAnimation);
}

IntroSequence::~IntroSequence() {
  Renderer->FreeTexture(FallingStarsMask.Sheet.Texture);
}

void IntroSequence::ResetFallingStarsMask() {
  const RectF viewport = Window->GetViewport();
  if (FallingStarsMask.Sheet.Texture != 0) {
    Renderer->FreeTexture(FallingStarsMask.Sheet.Texture);
  }

  Texture fallingStarsMaskTexture{};
  fallingStarsMaskTexture.LoadSolidColor(static_cast<int>(viewport.Width),
                                         static_cast<int>(viewport.Height), 0);
  SpriteSheet fallingStarsMaskSheet(viewport.Width, viewport.Height);
  fallingStarsMaskSheet.Texture = fallingStarsMaskTexture.Submit();
  fallingStarsMaskSheet.IsScreenCap = true;
  FallingStarsMask =
      Sprite(fallingStarsMaskSheet, 0, 0, viewport.Width, viewport.Height);
}

void IntroSequence::Reset() {
  IntroAnimation.Reset();
  ResetFallingStarsMask();
}

void IntroSequence::Update(float dt) {
  if (StarBounceAnimation.Progress >= 0.357f &&
      Audio::Channels[Audio::AC_SE0]->GetState() == ACS_Paused &&
      !IntroAnimation.IsIn()) {
    // Should still skip ahead playback in case of desync
    Audio::Channels[Audio::AC_SE0]->Resume();
  }

  IntroAnimation.Update(dt);
}

void IntroSequence::Render() {
  if (FallingStarsAnimation.IsOut()) {
    DrawBackground();
  }

  if (StarBounceAnimation.State == AnimationState::Playing) {
    DrawBouncingStar();
  } else if (ExplodingStarAnimation.State == AnimationState::Playing) {
    DrawExplodingStars();
  } else if (FallingStarsAnimation.State == AnimationState::Playing) {
    // Make sure the mask is the only thing in the color buffer
    Renderer->Clear(glm::vec4(0.0f));
    const auto& game = Profile::Game::Get();
    Renderer->DrawSprite(FallingStarsMask, RectF{0.0f, 0.0f, game.DesignWidth,
                                                 game.DesignHeight});

    // Draw the stars over the mask
    // effectively obtaining the union
    DrawFallingStars();

    // Update the mask by rendering to the texture
    Renderer->CaptureScreencap(FallingStarsMask);

    // Draw the original background
    // this will be visible through the holes in the mask
    DrawBackground();

    // Draw the new background with the mask
    Renderer->DrawMaskedSprite(
        Profile::CHLCC::TitleMenu::Get().BackgroundSprite, FallingStarsMask,
        RectF{0.0f, 0.0f, game.DesignWidth, game.DesignHeight}, 255, 256);

    // Draw the stars again, not to the mask this time
    DrawFallingStars();
  } else if (FallingStarsAnimation.IsIn()) {
    if (!LogoFadeAnimation.IsOut()) {
      DrawCHLogo();
    }

    if (!LCCLogoAnimation.IsOut()) {
      DrawLCCLogo();
    }

    if (!DelusionADVAnimation.IsOut()) {
      DrawDelusionADVText();
    }

    if (!SeiraAnimation.IsOut()) {
      DrawSeira();
    }

    if (!CopyrightAnimation.IsOut()) {
      float alpha = CopyrightAnimation.Progress;
      Renderer->DrawSprite(
          Profile::CHLCC::TitleMenu::Get().CopyrightTextSprite,
          Profile::CHLCC::TitleMenu::Get().CopyrightTextPosition,
          {1.0f, 1.0f, 1.0f, alpha});
    }
  }
}

void IntroSequence::DrawBackground() const {
  float progress =
      std::sin(PanningAnimation.Progress * std::numbers::pi_v<float> / 2.0f);
  const auto& game = Profile::Game::Get();
  glm::vec2 designDimensions(game.DesignWidth, game.DesignHeight);

  Renderer->DrawQuad(RectF{0, 0, game.DesignWidth, game.DesignHeight},
                     glm::vec4(1.0f));
  Renderer->DrawSprite(Profile::CHLCC::TitleMenu::Get().IntroBackgroundSprite,
                       glm::vec2(0.0f),
                       {1.0f, 1.0f, 1.0f, PanningAnimation.Progress});

  glm::vec2 zoomFactor =
      designDimensions / 16.0f + designDimensions / 16.0f * 7.0f * progress;

  Renderer->SetBlendMode(RendererBlendMode::Additive);

  for (size_t i = 0; i < Profile::CHLCC::TitleMenu::IntroHighlightCount; i++) {
    constexpr float scale = 1.5f;
    const Sprite& sprite =
        Profile::CHLCC::TitleMenu::Get().IntroHighlightSprites[i];
    float offset = Profile::CHLCC::TitleMenu::Get().IntroHighlightPositions[i];
    glm::vec2 position = (offset + 1.0f) * zoomFactor -
                         (sprite.ScaledBounds().GetSize() / 2.0f) * scale;

    RectF dest = sprite.ScaledBounds()
                     .Scale(glm::vec2(scale), glm::vec2(0.0f))
                     .Translate(position);

    Renderer->DrawSprite(sprite, dest, glm::vec4(1.0f));
  }

  Renderer->SetBlendMode(RendererBlendMode::Normal);

  Renderer->CaptureScreencap(ShaderScreencapture.BgSprite);

  // Cross-fade from black
  Renderer->DrawQuad(RectF{0.0f, 0.0f, game.DesignWidth, game.DesignHeight},
                     {0.0f, 0.0f, 0.0f, 1.0f});

  const float scale = 4 / (progress * 3 + 1);
  RectF dest = ShaderScreencapture.BgSprite.ScaledBounds().Scale(
      glm::vec2(scale), glm::vec2(0.0f));

  Renderer->DrawSprite(ShaderScreencapture.BgSprite, dest,
                       {1.0f, 1.0f, 1.0f, progress});
}

void IntroSequence::DrawBouncingStar() const {
  // These are the normalized frame timings & positions
  const auto& game = Profile::Game::Get();
  float x =
      game.DesignWidth / 2.0f -
      Profile::CHLCC::TitleMenu::Get().IntroBouncingStarSprite.Bounds.Width /
          2.0f +
      (1.0f - StarBounceAnimation.Progress) * 0.61f * game.DesignWidth;

  float y = game.DesignHeight / 2 +
            Profile::CHLCC::TitleMenu::Get().IntroBouncingStarBaseYOffset;
  if (StarBounceAnimation.Progress < 0.357f) {
    float progress = StarBounceAnimation.Progress / 0.357f;
    y -= std::sin(progress * std::numbers::pi_v<float>) * 0.664f *
         game.DesignHeight;
  } else if (StarBounceAnimation.Progress < 0.536f) {
    float progress =
        (StarBounceAnimation.Progress - 0.357f) / (0.536f - 0.357f);
    y -= std::sin(progress * std::numbers::pi_v<float>) * 0.094f *
         game.DesignHeight;
  } else if (StarBounceAnimation.Progress < 0.714f) {
    float progress =
        (StarBounceAnimation.Progress - 0.536f) / (0.714f - 0.536f);
    y -= std::sin(progress * std::numbers::pi_v<float>) * 0.094f *
         game.DesignHeight;
  } else {
    float progress = (StarBounceAnimation.Progress - 0.714f) / (1.0f - 0.714f);
    y -= std::sin(progress * 0.8f * std::numbers::pi_v<float>) * 0.475f *
         game.DesignHeight;
  }

  Renderer->DrawSprite(Profile::CHLCC::TitleMenu::Get().StarLogoSprite,
                       glm::vec2(x, y));
}

void IntroSequence::DrawExplodingStars() const {
  Renderer->SetBlendMode(RendererBlendMode::Additive);

  const auto& titleMenu = Profile::CHLCC::TitleMenu::Get();
  glm::vec2 origin = glm::vec2(Profile::Game::Get().DesignWidth,
                               Profile::Game::Get().DesignHeight) /
                         2.0f -
                     titleMenu.IntroExplodingStarSprite.Bounds.GetSize() / 2.0f;

  constexpr size_t numStars = 5;
  for (size_t i = 0; i < numStars; i++) {
    float rayAngle = std::numbers::pi_v<float> / 2.0f -
                     (std::numbers::pi_v<float> * 2.0f / numStars) * i;
    glm::vec2 directionVector(std::cos(rayAngle), -std::sin(rayAngle));
    glm::vec2 displacement = directionVector * ExplodingStarAnimation.Progress *
                             titleMenu.IntroExplodingStarAnimationDistance;
    glm::vec2 position = origin + displacement;

    float opacity =
        std::min(2.0f - ExplodingStarAnimation.Progress * 2.0f, 1.0f);
    float angle = std::numbers::pi_v<float> * 2.0f *
                  ExplodingStarRotationAnimation.Progress;
    if (i >= 3) angle = -angle;

    CornersQuad dest = titleMenu.IntroExplodingStarSprite.ScaledBounds()
                           .Translate(position)
                           .RotateAroundCenter(angle);

    Renderer->DrawSprite(titleMenu.IntroExplodingStarSprite, dest,
                         {1.0f, 1.0f, 1.0f, opacity});
  }

  Renderer->SetBlendMode(RendererBlendMode::Normal);
}

void IntroSequence::DrawFallingStars() const {
  for (auto [origin, initialAngle] : FallingStarSeeds) {
    const auto& titleMenu = Profile::CHLCC::TitleMenu::Get();
    glm::vec2 displacement = titleMenu.IntroFallingStarsAnimationDirection *
                             titleMenu.IntroFallingStarsAnimationDistance *
                             FallingStarsAnimation.Progress;

    glm::vec2 position = origin + displacement;
    float angle = initialAngle + std::numbers::pi_v<float> * 2.0f *
                                     FallingStarsRotationAnimation.Progress;

    CornersQuad dest = titleMenu.IntroFallingStarSprite.ScaledBounds()
                           .RotateAroundCenter(angle)
                           .Translate(position);

    Renderer->DrawSprite(titleMenu.IntroFallingStarSprite, dest);
  }
}

void IntroSequence::DrawCHLogo() const {
  const auto& titleMenu = Profile::CHLCC::TitleMenu::Get();
  if (LogoFadeAnimation.IsIn()) {
    Renderer->DrawSprite(titleMenu.CHLogoSprite, titleMenu.CHLogoPosition);
    return;
  }

  float dy =
      titleMenu.IntroCHLogoFadeAnimationStartY - titleMenu.CHLogoPosition.y;

  float y = titleMenu.IntroCHLogoFadeAnimationStartY -
            dy * LogoFadeAnimation.Progress;
  float opacity = LogoFadeAnimation.Progress;
  Renderer->DrawSprite(titleMenu.CHLogoSprite, {titleMenu.CHLogoPosition.x, y},
                       {1.0f, 1.0f, 1.0f, opacity});

  y = titleMenu.CHLogoPosition.y + dy * LogoFadeAnimation.Progress;
  opacity =
      std::sin(LogoFadeAnimation.Progress * std::numbers::pi_v<float>) / 2.0f;
  Renderer->DrawSprite(titleMenu.CHLogoSprite, {titleMenu.CHLogoPosition.x, y},
                       {1.0f, 1.0f, 1.0f, opacity});
}

void IntroSequence::DrawLCCLogo() const {
  const auto& titleMenu = Profile::CHLCC::TitleMenu::Get();
  if (LogoStarHighlightAnimation.IsIn()) {
    Renderer->DrawSprite(titleMenu.LCCLogoUnderSprite,
                         titleMenu.LCCLogoUnderPosition);
  }

  glm::vec2 popOutOffset =
      (1 - LogoPopOutAnimation.Progress) * -titleMenu.IntroLogoPopOutOffset;

  float animationStep;
  float progress = std::modf(
      LCCLogoAnimation.Progress * Profile::CHLCC::TitleMenu::LCCLogoSpriteCount,
      &animationStep);

  for (size_t index : Profile::CHLCC::TitleMenu::LCCLogoDrawOrder) {
    if (index > animationStep) continue;

    float opacity = index < animationStep ? 1.0f : progress;
    float scale = index < animationStep ? 1.0f : 2 - progress;

    const Sprite& sprite = titleMenu.LCCLogoSprites[index];
    glm::vec2 position = titleMenu.LCCLogoPositions[index] + popOutOffset -
                         sprite.Bounds.GetSize() * (scale - 1) / 2.0f;

    RectF dest = sprite.ScaledBounds();
    dest.Scale(glm::vec2(scale), glm::vec2(0.0f)).Translate(position);
    Renderer->DrawSprite(sprite, dest, {1.0f, 1.0f, 1.0f, opacity});
  }

  if (LogoStarHighlightAnimation.Progress > 0.5f) {
    Renderer->DrawSprite(titleMenu.StarLogoSprite,
                         titleMenu.StarLogoPosition + popOutOffset);
  }

  if (LogoStarHighlightAnimation.State == AnimationState::Playing) {
    float opacity = 1 - std::abs(1 - 2 * LogoStarHighlightAnimation.Progress);
    Renderer->DrawSprite(titleMenu.IntroLogoStarHighlightSprite,
                         titleMenu.IntroLogoStarHighlightPosition,
                         {1.0f, 1.0f, 1.0f, opacity});
  }
}

void IntroSequence::DrawDelusionADVText() const {
  const auto& titleMenu = Profile::CHLCC::TitleMenu::Get();
  if (SeiraAnimation.IsOut()) {
    float animationStep;
    float progress = std::modf(
        DelusionADVAnimation.Progress * titleMenu.IntroDelusionADVSpriteCount,
        &animationStep);

    size_t lastVisibleStep =
        std::min((size_t)titleMenu.IntroDelusionADVSpriteCount,
                 (size_t)(animationStep + 1));
    for (size_t index = 0; index < lastVisibleStep; index++) {
      if (index > animationStep) continue;

      float opacity = index < animationStep ? 1.0f : progress;
      float scale = index < animationStep ? 1.0f : 2 - progress;

      const Sprite& sprite = titleMenu.IntroDelusionADVSprites[index];
      glm::vec2 position = titleMenu.IntroDelusionADVPositions[index] -
                           sprite.Bounds.GetSize() * (scale - 1) / 2.0f;

      RectF dest = sprite.ScaledBounds();
      dest.Scale(glm::vec2(scale), glm::vec2(0.0f)).Translate(position);
      Renderer->DrawSprite(sprite, dest, {1.0f, 1.0f, 1.0f, opacity});
    }
  } else if (DelusionADVHighlightAnimation.State == AnimationState::Playing) {
    float intensity =
        1 - std::abs(1 - 2 * DelusionADVHighlightAnimation.Progress);
    glm::vec3 colorShift(intensity);
    glm::vec2 position =
        titleMenu.DelusionADVPosition - titleMenu.DelusionADVPopoutOffset;
    RectF dest{position.x, position.y, titleMenu.DelusionADVSprite.Bounds.Width,
               titleMenu.DelusionADVSprite.Bounds.Height};

    Renderer->DrawSprite(titleMenu.DelusionADVSprite, dest, glm::vec4(1.0f),
                         colorShift);
  } else if (DelusionADVAnimation.IsIn()) {
    Renderer->DrawSprite(
        titleMenu.DelusionADVUnderSprite,
        titleMenu.DelusionADVPosition - titleMenu.DelusionADVPopoutOffset);

    glm::vec2 offset =
        -titleMenu.DelusionADVPopoutOffset * (1 - LogoPopOutAnimation.Progress);
    Renderer->DrawSprite(titleMenu.DelusionADVSprite,
                         titleMenu.DelusionADVPosition + offset);
  }
}

void IntroSequence::DrawSeira() const {
  float progress = SeiraAnimation.Progress;
  glm::vec4 tint = {1.0f, 1.0f, 1.0f, progress};

  const auto& titleMenu = Profile::CHLCC::TitleMenu::Get();
  glm::vec2 seiraPosition =
      titleMenu.SeiraPosition - (1 - progress) * titleMenu.SeiraPopoutOffset;
  glm::vec2 seiraUnderPosition = titleMenu.SeiraUnderPosition +
                                 (1 - progress) * titleMenu.SeiraPopoutOffset;

  Renderer->DrawSprite(titleMenu.SeiraUnderSprite, seiraUnderPosition, tint);
  Renderer->DrawSprite(titleMenu.SeiraSprite, seiraPosition, tint);
}

}  // namespace CHLCC
}  // namespace Impacto
