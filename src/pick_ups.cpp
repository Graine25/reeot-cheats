#include <reeot/reeot.hpp>

namespace {

namespace function = reeot::function;

using reeot::At;
using reeot::BigU32;

constexpr uint32_t kMarks = 0x8840BCB4;
constexpr uint32_t kHasRadius = 1;

// mod.toml changes the radius, and this makes the game read it anew
REEOT_HOOK(UpdatePickUps, function::eot_PickableManager_UpdateActive, void, (void* manager)) {
  At<BigU32>(kMarks) &= ~kHasRadius;
  original.Continue();
}

REEOT_ON(kReeotEventEnabled) {
  At<BigU32>(kMarks) &= ~kHasRadius;
}

}  // namespace
