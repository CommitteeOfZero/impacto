#include "nametagdisplay.h"

#include "../profile/dialogue.h"
#include "chlcc/nametagdisplay.h"
#include "cc/nametagdisplay.h"
#include "../log.h"

#include <numeric>

namespace Impacto {

std::unique_ptr<NametagDisplay> NametagDisplay::Create() {
  switch (Profile::Dialogue::Get().NametagCurrentType) {
    default:
      ImpLog(LogLevel::Warning, LogChannel::General,
             "Attempted to create unexpected nametag type {:d}; defaulting to "
             "Void",
             static_cast<int>(Profile::Dialogue::Get().NametagCurrentType));
      [[fallthrough]];
    case Profile::Dialogue::NametagType::None:
      return std::make_unique<VoidNametagDisplay>();

    case Profile::Dialogue::NametagType::Sprite:
      return std::make_unique<SpriteNametagDisplay>();

    case Profile::Dialogue::NametagType::TwoPiece:
    case Profile::Dialogue::NametagType::ThreePiece:
      return std::make_unique<ThreePieceNametagDisplay>();

    case Profile::Dialogue::NametagType::CHLCC:
      return std::make_unique<CHLCC::NametagDisplay>();

    case Profile::Dialogue::NametagType::CC:
      return std::make_unique<CC::NametagDisplay>();
  }
}

void VoidNametagDisplay::Render(const NameInfo& nameInfo,
                                const glm::vec4 tint) {
  if (Hidden || !nameInfo.RenderWindow || nameInfo.Name.empty()) return;

  Profile::Dialogue::Get().DialogueFont->DrawProcessedText(
      nameInfo.Name, tint.a, RendererOutlineMode::Full);
}

void SpriteNametagDisplay::Render(const NameInfo& nameInfo,
                                  const glm::vec4 tint) {
  if (Hidden || !nameInfo.RenderWindow || nameInfo.Name.empty()) return;

  Renderer->DrawSprite(Profile::Dialogue::Get().NametagSprite,
                       Profile::Dialogue::Get().NametagPosition, tint);

  Profile::Dialogue::Get().DialogueFont->DrawProcessedText(
      nameInfo.Name, tint.a, RendererOutlineMode::Full);
}

void ThreePieceNametagDisplay::Render(const NameInfo& nameInfo,
                                      const glm::vec4 tint) {
  if (Hidden || !nameInfo.RenderWindow || nameInfo.Name.empty()) return;

  const auto& dialogue = Profile::Dialogue::Get();
  Renderer->DrawSprite(dialogue.NametagLeftSprite, dialogue.NametagPosition,
                       tint);

  float rightX = dialogue.NametagPosition.x +
                 dialogue.NametagLeftSprite.ScaledWidth() +
                 GetTextWidth(nameInfo.Name);

  if (dialogue.NametagCurrentType ==
      Profile::Dialogue::NametagType::ThreePiece) {
    rightX -= dialogue.NametagMiddleBaseWidth;

    // Draw middle sprites
    const float middleBegin =
        dialogue.NametagPosition.x + dialogue.NametagLeftSprite.ScaledWidth();

    Sprite middleSprite = dialogue.NametagMiddleSprite;
    for (float x = middleBegin; x < rightX;
         x += dialogue.NametagMiddleSprite.ScaledWidth()) {
      middleSprite.SetScaledWidth(
          std::min(rightX - x, dialogue.NametagMiddleSprite.ScaledWidth()));
      Renderer->DrawSprite(middleSprite, {x, dialogue.NametagPosition.y}, tint);
    }
  }

  Renderer->DrawSprite(dialogue.NametagRightSprite,
                       {rightX, dialogue.NametagPosition.y}, tint);

  dialogue.DialogueFont->DrawProcessedText(nameInfo.Name, tint.a,
                                           RendererOutlineMode::Full);
}

}  // namespace Impacto
