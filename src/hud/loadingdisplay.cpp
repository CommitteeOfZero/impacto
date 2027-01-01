#include "loadingdisplay.h"

#include "../impacto.h"
#include "../renderer/renderer.h"
#include "../game.h"
#include "../mem.h"
#include "../profile/scriptvars.h"
#include "../spriteanimation.h"
#include "../profile/hud/loadingdisplay.h"

namespace Impacto {
namespace LoadingDisplay {

using namespace Impacto::Profile::ScriptVars;

static bool IsResourceLoad = false;

static std::optional<SpriteAnimation> ResourceLoadBg;
static std::optional<SpriteAnimation> SaveLoadBg;
static std::optional<SpriteAnimation> LoadingIcon;
static std::optional<SpriteAnimation> LoadingText;
static Animation FadeAnimation;

void Init() {
  Profile::LoadingDisplay::Configure();
  const auto& loadingDisplay = Profile::LoadingDisplay::Get();
  FadeAnimation.DurationIn = loadingDisplay.FadeInDuration;
  FadeAnimation.DurationOut = loadingDisplay.FadeOutDuration;

  SaveLoadBg.emplace(loadingDisplay.SaveLoadBgAnim.Instantiate());
  SaveLoadBg->LoopMode = AnimationLoopMode::Loop;
  ResourceLoadBg.emplace(loadingDisplay.ResourceLoadBgAnim.Instantiate());
  ResourceLoadBg->LoopMode = AnimationLoopMode::Loop;
  LoadingIcon.emplace(loadingDisplay.LoadingIconAnim.Instantiate());
  LoadingIcon->LoopMode = AnimationLoopMode::Loop;
  LoadingText.emplace(loadingDisplay.LoadingTextAnim.Instantiate());
  LoadingText->LoopMode = AnimationLoopMode::Loop;
}

void Update(float dt) {
  FadeAnimation.Update(dt);

  if (FadeAnimation.IsOut()) {
    if (GetFlag(SF_LOADINGFROMSAVE)) {
      FadeAnimation.StartIn();
      IsResourceLoad = false;

      SaveLoadBg->StartIn(true);
      LoadingIcon->StartIn(true);
      LoadingText->StartIn(true);
    } else if (GetFlag(SF_LOADING)) {
      FadeAnimation.StartIn();
      IsResourceLoad = true;

      ResourceLoadBg->StartIn(true);
      LoadingIcon->StartIn(true);
      LoadingText->StartIn(true);
    }
  } else if (FadeAnimation.IsIn() && !GetFlag(SF_LOADINGFROMSAVE) &&
             !GetFlag(SF_LOADING)) {
    FadeAnimation.StartOut();
  }

  if (!FadeAnimation.IsOut()) {
    LoadingIcon->Update(dt);
    LoadingText->Update(dt);
    if (IsResourceLoad) {
      ResourceLoadBg->Update(dt);
    } else {
      SaveLoadBg->Update(dt);
    }
  }
}

void Render() {
  if (FadeAnimation.IsOut()) return;

  glm::vec4 col(1.0f);
  col.a = glm::smoothstep(0.0f, 1.0f, FadeAnimation.Progress);

  if (IsResourceLoad) {
    Renderer->DrawSprite(ResourceLoadBg->CurrentSprite(),
                         Profile::LoadingDisplay::Get().ResourceBgPos, col);
  } else {
    Renderer->DrawSprite(SaveLoadBg->CurrentSprite(),
                         Profile::LoadingDisplay::Get().SaveBgPos, col);
  }

  Renderer->DrawSprite(LoadingIcon->CurrentSprite(),
                       Profile::LoadingDisplay::Get().IconPos, col);
  Renderer->DrawSprite(LoadingText->CurrentSprite(),
                       Profile::LoadingDisplay::Get().TextPos, col);
}

}  // namespace LoadingDisplay
}  // namespace Impacto