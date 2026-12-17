#pragma once

#include <ctime>
#include <memory>
#include <magic_enum/magic_enum.hpp>
#include "../spritesheet.h"
#include "../loadable.h"

namespace Impacto {
namespace AchievementSystem {

enum class AchievementDataType : int {
  None,
  Common,
  CHLCC,
  CCLCC,
};
enum class AchievementError {
  OK = 0,
  InProgress = 1,
  OutOfDiskSpace = 4,
  Failed = 100,
};

class Achievement {
 public:
  Achievement(std::string name, std::string description, bool hidden,
              const Sprite& icon, const Sprite& lockedIcon)
      : name(std::move(name)),
        description(std::move(description)),
        hidden(hidden),
        icon(icon),
        lockedIcon(lockedIcon) {}

  std::string const& Name() const { return name; }
  std::string const& Description() const { return description; }
  bool Hidden() const { return hidden; }
  Sprite const& Icon() const { return icon; }
  Sprite const& LockedIcon() const { return lockedIcon; }

 protected:
  std::string name;
  std::string description;
  bool hidden;
  Sprite icon;
  Sprite lockedIcon;
};

class AchievementSystemBase {
 public:
  virtual ~AchievementSystemBase() = default;

  virtual AchievementError MountAchievementFile(
      std::function<void()>& mainThreadCallback);
  virtual const Achievement* GetAchievement(int id);
  virtual size_t GetAchievementCount() const;

  virtual void UpdateCGAchievements();
  virtual void UpdateTipsAchievements();
  virtual void UpdateBGMAchievements();
  virtual void UpdateGameSpecificAchievements();

  virtual bool IsAchievementUnlocked(int id) const;
  void UnlockAndShowAchievement(int id);
  virtual tm GetAchievementUnlockDate(int id) const;
  virtual void PostAchievementUnlock();

 protected:
  virtual bool UnlockAchievement(int id);
};

inline std::unique_ptr<AchievementSystemBase> Implementation =
    std::make_unique<AchievementSystemBase>();

void MountAchievementFile();
LoadStatus GetLoadStatus();
void Init();

}  // namespace AchievementSystem
}  // namespace Impacto