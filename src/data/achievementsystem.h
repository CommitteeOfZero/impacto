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
      std::function<void()>& mainThreadCallback) = 0;
  virtual const Achievement* GetAchievement(size_t id) = 0;
  virtual size_t GetAchievementCount() const = 0;

  virtual void UpdateCGAchievements();
  virtual void UpdateTipsAchievements();
  virtual void UpdateBGMAchievements() {}
  virtual void UpdateGameSpecificAchievements() {}

  virtual bool IsAchievementUnlocked(size_t id) const;
  void UnlockAndShowAchievement(size_t id);
  virtual tm GetAchievementUnlockDate(size_t id) const;
  virtual void PostAchievementUnlock() = 0;

 protected:
  virtual bool UnlockAchievement(size_t id);
};

class NullAchievementSystem final : public AchievementSystemBase {
  AchievementError MountAchievementFile(std::function<void()>&) override {
    return AchievementError::Failed;
  }
  const Achievement* GetAchievement(size_t) override { return nullptr; }
  size_t GetAchievementCount() const override { return 0; }

  void UpdateCGAchievements() override {}
  void UpdateTipsAchievements() override {}
  void UpdateBGMAchievements() override {}

  bool IsAchievementUnlocked(size_t) const override { return false; }
  tm GetAchievementUnlockDate(size_t) const override { return tm{}; }
  void PostAchievementUnlock() override {}

  bool UnlockAchievement(size_t) override { return false; }
};

inline std::unique_ptr<AchievementSystemBase> Implementation = nullptr;

void MountAchievementFile();
LoadStatus GetLoadStatus();
void Init();

}  // namespace AchievementSystem
}  // namespace Impacto