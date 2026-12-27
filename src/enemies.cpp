//--------------------------------------------------------------------------------------
// enemies.cpp
//
// One-Hit Kills. Every hit reaches an enemy as a record, before his block and the
// difficulty change what it does. The cheat raises the damage in there, and the game does
// the rest: a blocked hit still does nothing, and he falls as always.
//
// Cheats, a mod for EdgeOfTimeRecomp's 2.0 update.
//--------------------------------------------------------------------------------------

#include "cheats.h"

namespace cheats {

namespace {

// On hard only a part of a hit counts, so it gets more than the enemy has
constexpr uint32_t kReserve = 20;

//--------------------------------------------------------------------------------------
// Name: Strengthen()
// Desc: Raises the damage of a hit. It leaves those alone that take no health, because
//       the scenes of the story need them as they are.
//--------------------------------------------------------------------------------------
void Strengthen(hero::Hit* hit, uint32_t damage) {
  if (one_hit_kills.IsOn() && hit->damage > 0 && !(hit->flags & hero::Hit::kIsHarmless)) {
    hit->damage = reeot::Max(uint32_t(hit->damage), damage);
  }
}

}  // namespace

//--------------------------------------------------------------------------------------
// Name: HitEnemy
// Desc: A hit on any enemy who has no function of his own. Black Cat is one of them.
//--------------------------------------------------------------------------------------
REEOT_HOOK(HitEnemy, function::eot_BaseEnemy_HandleHit, void, (uint32_t enemy, hero::Hit* hit)) {
  Strengthen(hit, hero::GetFullEnemyHealth(enemy) * kReserve);
  original.Continue();
}

//--------------------------------------------------------------------------------------
// Name: HitAntiVenom, HitWalker, HitMonsterOck
// Desc: These three bosses each have a function of their own. A boss loses what he has in
//       this part of the fight, and the next part begins as always.
//--------------------------------------------------------------------------------------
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

}  // namespace cheats
