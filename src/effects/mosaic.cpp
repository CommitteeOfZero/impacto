#include "mosaic.h"

#include "../profile/game.h"
#include "../renderer/renderer.h"

namespace Impacto {
namespace Effects {

void MosaicEffect::Shutdown() {
  Renderer->FreeTexture(CaptureSprite.Sheet.Texture);
}

void MosaicEffect::Init() {
  if (CaptureSprite.Sheet.Texture != 0) return;

  const auto& game = Profile::Game::Get();
  CaptureSprite = Sprite(SpriteSheet(game.DesignWidth, game.DesignHeight), 0.0f,
                         0.0f, game.DesignWidth, game.DesignHeight);
  CaptureSprite.Sheet.IsScreenCap = true;

  Texture texture{};
  texture.LoadSolidColor(static_cast<int>(game.DesignWidth),
                         static_cast<int>(game.DesignHeight), 0);
  CaptureSprite.Sheet.Texture = texture.Submit();
}

void MosaicEffect::Render(float tileSize) {
  if (tileSize <= 1.0f) return;

  tileSize = std::min(tileSize, 20.0f);

  assert(CaptureSprite.Sheet.Texture != 0);
  Renderer->CaptureScreencap(CaptureSprite);
  Renderer->DrawMosaic(CaptureSprite,
                       RectF{0.0f, 0.0f, Profile::Game::Get().DesignWidth,
                             Profile::Game::Get().DesignHeight},
                       tileSize, glm::mat4(1.0f), glm::vec4(1.0f));
}

}  // namespace Effects
}  // namespace Impacto
