#include "profilebase.h"

#include <vector>

namespace Impacto::Profile {
static ProfileId ActiveProfile = ProfileId::Common;
static std::pmr::monotonic_buffer_resource Arena;
static std::vector<void (*)()> ResetFunctions;

namespace detail {
std::pmr::memory_resource* GetProfileArena() { return &Arena; }

bool IsProfileCompatible(ProfileId owner) {
  if (owner == ProfileId::Common || ActiveProfile == owner) return true;
  if (ActiveProfile == ProfileId::CCLCC && owner == ProfileId::CC) return true;
  return false;
}

void RegisterReset(void (*resetFunc)()) { ResetFunctions.push_back(resetFunc); }
}  // namespace detail

void Init(ProfileId profileId) { ActiveProfile = profileId; }

void Shutdown() {
  for (auto resetFunc : ResetFunctions) {
    resetFunc();
  }
  ResetFunctions.clear();
  Arena.release();
  ActiveProfile = ProfileId::Common;
}
}  // namespace Impacto::Profile