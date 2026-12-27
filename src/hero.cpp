//--------------------------------------------------------------------------------------
// hero.cpp
//
// Infinite Health, Endless Ability, and the part of the Pick-Up Magnet that takes code.
//
// Cheats, a mod for EdgeOfTimeRecomp's 2.0 update.
//--------------------------------------------------------------------------------------

#include "cheats.h"
#include "game_data.h"

namespace cheats {

//--------------------------------------------------------------------------------------
// Name: TakeDamage
// Desc: Everything that takes health from the hero goes through this function. The cheat
//       sets the amount to 0 and lets the game go on. So he still staggers and falls, a
//       hit just takes nothing from him.
//--------------------------------------------------------------------------------------
REEOT_HOOK(TakeDamage, function::eot_HealthManager_TakeDamage, void,
           (void* health, hero::Damage* damage)) {
  if (infinite_health.IsOn()) {
    damage->amount = 0;
  }
  original.Continue();
}

//--------------------------------------------------------------------------------------
// Name: UpdateAbility
// Desc: Runs in each frame. The cheat fills the energy before the game takes some of it,
//       so the ability only ends when the player ends it.
//--------------------------------------------------------------------------------------
REEOT_HOOK(UpdateAbility, function::eot_SpecialAbilityManager_UpdateActive, void,
           (void* manager, float seconds)) {
  if (infinite_ability.IsOn()) {
    hero::FillEnergy();
  }
  original.Continue();
}

//--------------------------------------------------------------------------------------
// Name: UseEnergy
// Desc: Special moves take their energy at once. This hook shows how to leave a function
//       of the game out: without original.Continue() it does not run.
//--------------------------------------------------------------------------------------
REEOT_HOOK(UseEnergy, function::eot_SpecialAbility_UseEnergy, void, (uint32_t amount)) {
  if (!infinite_ability.IsOn()) {
    original.Continue();
  }
}

//--------------------------------------------------------------------------------------
// Name: UpdatePickUps
// Desc: The radius of the magnet is a tweak in mod.toml, but the game only looks at it
//       once and then works with a copy. This takes the mark away that says the copy is
//       there, so the game makes it again and the switch counts at once.
//--------------------------------------------------------------------------------------
REEOT_HOOK(UpdatePickUps, function::eot_PickableManager_UpdateActive, void, (void* manager)) {
  reeot::At<reeot::BigU32>(kPickUpMarks) &= ~kHasPickUpRadius;
  original.Continue();
}

}  // namespace cheats
