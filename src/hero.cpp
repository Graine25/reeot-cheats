#include <reeot/reeot.hpp>

namespace {

namespace function = reeot::function;
namespace hero = reeot::hero;

const reeot::Setting infinite_health("infinite_health");

REEOT_HOOK(TakeDamage, function::eot_HealthManager_TakeDamage, void,
           (void* health, hero::Damage* damage)) {
  if (infinite_health.IsOn()) {
    damage->amount = 0;
  }
  original.Continue();
}

const reeot::Setting infinite_ability("infinite_ability");

REEOT_HOOK(UpdateAbility, function::eot_SpecialAbilityManager_UpdateActive, void,
           (void* manager, float seconds)) {
  if (infinite_ability.IsOn()) {
    hero::FillEnergy();
  }
  original.Continue();
}

REEOT_HOOK(UseEnergy, function::eot_SpecialAbility_UseEnergy, void, (uint32_t amount)) {
  if (!infinite_ability.IsOn()) {
    original.Continue();
  }
}

}  // namespace
