#pragma once

#include "../../spriteanimation.h"
#include "../../ui/menu.h"

namespace Impacto {
namespace UI {
namespace CCLCC {

class DelusionTrigger {
 public:
  enum DelusionStateType { DS_Neutral, DS_Positive, DS_Negative };
  enum DelusionsShown {
    Delusion_Both = 0,
    Delusion_PosOnly = 1,
    Delusion_NegOnly = 2
  };

  DelusionTrigger();

  void Hide();
  void Update(float dt);
  void UpdateDragging(float dt);
  void Render();
  bool Show(int bgOverlayBgBufferId, int circlesBgBufferId,
            int availableDelusions);
  bool CheckTransitionAnimationComplete();
  bool CheckStartTransitionComplete();

  void HandleAchievements(size_t triggerId);

  static DelusionTrigger& GetInstance() {
    static DelusionTrigger impl;
    return impl;
  };

  void LoadSaveState();

 private:
  enum class DragHitbox { None, Positive, Negative };

  int MtrgAlphaCt = 0;
  int MtrgAng = 0;
  int& DelusionState;
  int LastDelusionState = 0xFF;
  DragHitbox ActiveDragHitbox = DragHitbox::None;
  float DragHoldTime = 0.0f;
  bool DragPressPending = false;
  bool DragHoldActive = false;
  Sprite PositiveDelusionSprite;
  Sprite NegativeDelusionSprite;
  Sprite BgOverlaySprite;

  size_t PositiveTriggersAcquired = 0;
  size_t NegativeTriggersAcquired = 0;

  void TriggerLeft();
  void TriggerRight();
  void ResetDraggingPress();
  std::pair<bool, bool> UpdateDraggingTriggers(bool updateInputBlocking,
                                               float dt);
  bool CanUpdateDragging() const;
  void RenderPositiveToNeutralTransition(float spinAngle, int spinAlpha);
  void RenderNegativeToNeutralTransition(float spinAngle, int spinAlpha);
  void RenderNeutralToNegativeTransition(float spinAngle, int spinAlpha);
  void RenderNeutralToPositiveTransition(float spinAngle, int spinAlpha);
  void RenderStartTransition(float spinAngle, int spinAlpha);
  void RenderEndNeutralTransition(float spinAngle, int spinAlpha);
  void RenderStable(float spinAngle, int spinAlpha);
};

}  // namespace CCLCC
}  // namespace UI
}  // namespace Impacto
