#include <reeot/reeot.hpp>

namespace {

namespace function = reeot::function;

const reeot::Setting free_upgrades("free_upgrades");

REEOT_HOOK(CanAfford, function::eot_HUDUpgrade_CanAfford, bool, (void* page, uint32_t price)) {
  return free_upgrades.IsOn() || original.Continue();
}

REEOT_HOOK(Pay, function::eot_HUDUpgrade_Pay, void,
           (void* page, uint32_t price, uint32_t currency)) {
  original(page, free_upgrades.IsOn() ? 0 : price, currency);
}

}  // namespace
