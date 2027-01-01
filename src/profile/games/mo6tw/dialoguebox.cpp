#include "dialoguebox.h"
#include "../../profile_internal.h"

namespace Impacto {
namespace Profile {
namespace MO6TW {

void DialogueBox::ConfigureImpl() {
  ADVBoxPartLeft = EnsureGetMember<Sprite>("ADVBoxPartLeft");
  ADVBoxPartRight = EnsureGetMember<Sprite>("ADVBoxPartRight");
  ADVBoxDecoration = EnsureGetMember<Sprite>("ADVBoxDecoration");

  ADVBoxPartLeftPos = EnsureGetMember<glm::vec2>("ADVBoxPartLeftPos");
  ADVBoxPartRightPos = EnsureGetMember<glm::vec2>("ADVBoxPartRightPos");
  ADVBoxDecorationPos = EnsureGetMember<glm::vec2>("ADVBoxDecorationPos");
}

}  // namespace MO6TW
}  // namespace Profile
}  // namespace Impacto