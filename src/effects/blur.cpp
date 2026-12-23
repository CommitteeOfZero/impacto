#include "blur.h"
#include "../texture/texture.h"
#include "../profile/game.h"
#include "../profile/vm.h"
#include "../renderer/renderer.h"
#include "../vm/vm.h"
#include "../profile/scriptvars.h"

namespace Impacto {
namespace Effects {

using namespace Impacto::Profile::ScriptVars;

BlurEffect::BlurEffect()
    : BlurSprite(
          SpriteSheet(Profile::Game::DesignWidth, Profile::Game::DesignHeight),
          0.0f, 0.0f, Profile::Game::DesignWidth, Profile::Game::DesignHeight) {
  BlurSprite.Sheet.IsScreenCap = true;
}

void BlurEffect::Init() {
  if (BlurSprite.Sheet.Texture) {
    Renderer->FreeTexture(BlurSprite.Sheet.Texture);
  }

  Texture texture{};
  texture.LoadSolidColor(static_cast<int>(Profile::Game::DesignWidth),
                         static_cast<int>(Profile::Game::DesignHeight), 0);
  BlurSprite.Sheet.Texture = texture.Submit();
}

BlurEffect::~BlurEffect() {
  if (Renderer) Renderer->FreeTexture(BlurSprite.Sheet.Texture);
}

void BlurEffect::Render(int iterations) {
  assert(iterations > 0);
  if (Profile::Vm::GameInstructionSet == Vm::InstructionSet::CHLCC) {
    iterations = std::min(iterations / 2, 8);
  } else {
    iterations = std::min(iterations, 32);
  }

  const RectF rect = {0.0f, 0.0f, Profile::Game::DesignWidth,
                      Profile::Game::DesignHeight};

  Renderer->CaptureScreencap(BlurSprite);
  Renderer->SetFramebuffer(1);
  Renderer->DrawBlurredSprite(BlurSprite, rect, glm::mat4(1.0f),
                              RendererBlurDirection::Vertical, glm::vec4(1.0f));

  const RectF viewport = Window->GetViewport();
  SpriteSheet frameBufferSheet(viewport.Width, viewport.Height);
  frameBufferSheet.IsScreenCap = true;
  Sprite frameBufferSprite(
      frameBufferSheet, 0.0f, 0.0f, viewport.Width, viewport.Height,
      glm::vec2(Profile::Game::DesignWidth, Profile::Game::DesignHeight) /
          viewport.GetSize());

  for (int i = 1; i < iterations; i++) {
    const bool even = i % 2 == 0;
    RendererBlurDirection direction = even ? RendererBlurDirection::Vertical
                                           : RendererBlurDirection::Horizontal;

    Renderer->SetFramebuffer(i == iterations - 1 ? 0 : (even ? 1 : 2));
    frameBufferSprite.Sheet.Texture =
        Renderer->GetFramebufferTexture(even ? 2 : 1);

    Renderer->DrawBlurredSprite(frameBufferSprite, rect, glm::mat4(1.0f),
                                direction, glm::vec4(1.0f));
  }
}

}  // namespace Effects
}  // namespace Impacto