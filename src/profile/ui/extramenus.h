#pragma once

#include "../../ui/ui.h"
#include "../profilebase.h"

namespace Impacto {
namespace Profile {
class ExtraMenus : public ProfileBase<ExtraMenus> {
 public:
  Impacto::UI::LibraryMenuType LibraryMenuType =
      Impacto::UI::LibraryMenuType::None;
  Impacto::UI::ClearListMenuType ClearListType =
      Impacto::UI::ClearListMenuType::None;
  Impacto::UI::AlbumMenuType AlbumType = Impacto::UI::AlbumMenuType::None;
  Impacto::UI::MusicMenuType MusicType = Impacto::UI::MusicMenuType::None;
  Impacto::UI::MovieMenuType MovieType = Impacto::UI::MovieMenuType::None;
  Impacto::UI::ActorsVoiceMenuType ActorsVoiceType =
      Impacto::UI::ActorsVoiceMenuType::None;

  void ConfigureImpl();
};
}  // namespace Profile
}  // namespace Impacto