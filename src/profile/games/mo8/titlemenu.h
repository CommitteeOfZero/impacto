#pragma once

#include "../../../spritesheet.h"
#include "../../../games/mo8/titlemenu.h"
#include "../../profilebase.h"

namespace Impacto {
namespace Profile {
namespace MO8 {
class TitleMenu : public ProfileBase<TitleMenu, ProfileId::MO8> {
 public:
  void ConfigureImpl();

  Sprite BackgroundSprite;
  Sprite LogoSprite;

  float LogoPositionX{};
  float LogoPositionY{};

  int NewGameSpriteIndex{};
  int ContinueSpriteIndex{};
  int OptionSpriteIndex{};
  int GallerySpriteIndex{};
  int AlbumSpriteIndex{};
  int MusicSpriteIndex{};
  int ClearListSpriteIndex{};
  int WarningSpriteIndex{};
  int AdditionalSpriteIndex{};
  int DLCSpriteIndex{};
  int LoadSpriteIndex{};
  int QuickLoadSpriteIndex{};

  float MenuEntriesX{};
  float MenuEntriesFirstY{};
  float MenuEntriesYPadding{};
  float MenuEntriesGalleryFirstY{};

  bool PressToStartAnimated{};
  bool HasAdditional{};

  float PrimaryFadeAnimDuration{};
  float ItemFadeAnimDuration{};
};
}  // namespace MO8
}  // namespace Profile
}  // namespace Impacto