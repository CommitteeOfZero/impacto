#pragma once

#include <memory_resource>
#include <cassert>

namespace Impacto::Profile {
enum class ProfileId {
  Common,
  CC,
  CCLCC,
  CHLCC,
  RNE,
  Dash,
  Darling,
  MO6TW,
  MO8,
};

namespace detail {
void RegisterReset(void (*resetFunc)());
bool IsProfileCompatible(ProfileId owner);
std::pmr::memory_resource* GetProfileArena();
}  // namespace detail

template <typename Derived, ProfileId Profile = ProfileId::Common>
class ProfileBase {
 public:
  static void Configure() {
    assert(detail::IsProfileCompatible(Profile) && "Profile is not compatible");
    if (Instance) {
      Reset();
    } else {
      detail::RegisterReset(&Reset);
    }

    Instance = GetAllocator().new_object<Derived>();
    Instance->ConfigureImpl();
  }

  static const Derived& Get() {
    assert(detail::IsProfileCompatible(Profile) && "Profile is not compatible");
    assert(Instance != nullptr && "Profile not configured");

    return *Instance;
  }

  static bool IsConfigured() { return Instance != nullptr; }

 protected:
  static void Reset() {
    if (Instance) {
      GetAllocator().delete_object(Instance);
      Instance = nullptr;
    }
  }

 private:
  static std::pmr::polymorphic_allocator<> GetAllocator() {
    return detail::GetProfileArena();
  }

  inline static Derived* Instance = nullptr;
};

void Init(ProfileId profileId);
void Shutdown();

}  // namespace Impacto::Profile