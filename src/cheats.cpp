// The cheats that take code. The others are lines in mod.toml.
//
// None of them writes into the saved game: with a cheat off, all is as the player has earned it.

#include <reeot/reeot.hpp>

namespace {

namespace function = reeot::function;
namespace hero = reeot::hero;

const reeot::Setting infinite_health("infinite_health");
const reeot::Setting infinite_ability("infinite_ability");
const reeot::Setting free_upgrades("free_upgrades");
const reeot::Setting one_hit_kills("one_hit_kills");
const reeot::Setting all_suits("all_suits");
const reeot::Setting easy_buttons("easy_buttons");

/** Raises what a hit takes, but not of one that the game wants to do nothing. */
void Strengthen(hero::Hit* hit, uint32_t damage) {
  if (one_hit_kills.IsOn() && hit->damage > 0 && !(hit->flags & hero::Hit::kIsHarmless)) {
    hit->damage = reeot::Max(uint32_t(hit->damage), damage);
  }
}

// While the page of the suits asks. The game also counts the unlocked suits for an achievement, and
// there only those count that the player really has.
bool is_suits_page = false;

}  // namespace

// ---- Hero ---------------------------------------------------------------------------------------

// He still staggers and falls, a hit just takes nothing from him.
REEOT_HOOK(TakeDamage, function::eot_HealthManager_TakeDamage, void,
           (void* health, hero::Damage* damage)) {
  if (infinite_health.IsOn()) {
    damage->amount = 0;
  }
  original.Continue();
}

// Each frame. The ability ends when the player ends it.
REEOT_HOOK(UpdateAbility, function::eot_SpecialAbilityManager_UpdateActive, void,
           (void* manager, float seconds)) {
  if (infinite_ability.IsOn()) {
    hero::FillEnergy();
  }
  original.Continue();
}

// Special moves take their energy at once.
REEOT_HOOK(UseEnergy, function::eot_SpecialAbility_UseEnergy, void, (uint32_t amount)) {
  if (!infinite_ability.IsOn()) {
    original.Continue();
  }
}

// The radius of the magnet is a tweak in mod.toml. The game works with a copy of it that it makes
// once, so it is told that there is none yet. That way the switch counts at once.
REEOT_HOOK(UpdatePickUps, function::eot_PickableManager_UpdateActive, void, (void* manager)) {
  constexpr uint32_t kDoneOnce = 0x8840BCB4;
  constexpr uint32_t kHasRadius = 1;
  reeot::At<reeot::BigU32>(kDoneOnce) &= ~kHasRadius;
  original.Continue();
}

// ---- Upgrades -----------------------------------------------------------------------------------

REEOT_HOOK(CanAfford, function::eot_HUDUpgrade_CanAfford, bool, (void* page, uint32_t price)) {
  return free_upgrades.IsOn() || original.Continue();
}

// Paying nothing goes through the game's function, which also tells the page that it is done.
REEOT_HOOK(Pay, function::eot_HUDUpgrade_Pay, void,
           (void* page, uint32_t price, uint32_t currency)) {
  original(page, free_upgrades.IsOn() ? 0 : price, currency);
}

// ---- Enemies ------------------------------------------------------------------------------------

REEOT_HOOK(HitEnemy, function::eot_BaseEnemy_HandleHit, void, (uint32_t enemy, hero::Hit* hit)) {
  // On hard only a part of a hit counts.
  constexpr uint32_t kReserve = 20;
  Strengthen(hit, hero::GetFullEnemyHealth(enemy) * kReserve);
  original.Continue();
}

// A boss loses what he has in this part of the fight. The next part begins as always.
REEOT_HOOK(HitAntiVenom, function::eot_BaseAntiVenom_HandleHit, void,
           (uint32_t boss, hero::Hit* hit)) {
  Strengthen(hit, hero::GetFullEnemyHealth(boss));
  original.Continue();
}
REEOT_HOOK(HitWalker, function::eot_CEO_HandleHit, void, (uint32_t boss, hero::Hit* hit)) {
  Strengthen(hit, hero::GetFullEnemyHealth(boss));
  original.Continue();
}
REEOT_HOOK(HitMonsterOck, function::eot_MonsterOck_HandleHit, void,
           (uint32_t boss, hero::Hit* hit)) {
  Strengthen(hit, hero::GetFullEnemyHealth(boss));
  original.Continue();
}

// ---- Suits --------------------------------------------------------------------------------------

// What has to be done for a suit. Those without a condition are open to everyone.
REEOT_HOOK(GetSuitCondition, function::eot_Suits_GetUnlock, uint32_t, (uint32_t suit)) {
  constexpr uint32_t kNone = 175;
  return is_suits_page && all_suits.IsOn() ? kNone : original.Continue();
}

// These four functions of the page ask for it: for the pictures, the locks, the prompts and the
// button.
template <typename Original>
void RunSuitsPage(Original& original) {
  const bool was_suits_page = is_suits_page;
  is_suits_page = true;
  original.Continue();
  is_suits_page = was_suits_page;
}

REEOT_HOOK(LoadSuits, function::eot_HUDSuits_BeginLoad, void, (void* page)) {
  RunSuitsPage(original);
}
REEOT_HOOK(ShowSuits, function::eot_HUDCostumesOp_EnterIdle, void, (void* page)) {
  RunSuitsPage(original);
}
REEOT_HOOK(ShowSuitPrompts, function::eot_HUDSuits_UpdatePrompts, void, (void* page)) {
  RunSuitsPage(original);
}
REEOT_HOOK(ChooseSuit, function::eot_HUDSuits_HandleInput, void, (void* page)) {
  RunSuitsPage(original);
}

// ---- Buttons to hammer --------------------------------------------------------------------------

// The bar fills by itself, whether the player presses or not. Doors and arms follow it, so it takes
// a moment and does not jump.
REEOT_HOOK(Hammer, function::eot_ButtonMash_Update, float,
           (hero::ButtonMash* mash, float seconds)) {
  const float before = mash->shown;
  const float result = original.Continue();
  if (!easy_buttons.IsOn()) {
    return result;
  }
  constexpr float kTime = 0.6f;
  const float most = mash->most;
  const float progress = reeot::Min(most, before + (most - mash->least) * seconds / kTime);
  mash->progress = progress;
  mash->shown = progress;
  return progress;
}
