#include <reeot/reeot.hpp>

namespace {

namespace function = reeot::function;
namespace hero = reeot::hero;

const reeot::Setting one_hit_kills("one_hit_kills");

// Harmless hits belong to scenes, which need them as they are
void Strengthen(hero::Hit* hit, uint32_t damage) {
  if (one_hit_kills.IsOn() && hit->damage > 0 && !(hit->flags & hero::Hit::kIsHarmless)) {
    hit->damage = reeot::Max(uint32_t(hit->damage), damage);
  }
}

REEOT_HOOK(HitEnemy, function::eot_BaseEnemy_HandleHit, void, (uint32_t enemy, hero::Hit* hit)) {
  constexpr uint32_t kReserve = 20;  // On hard only a part of a hit counts
  Strengthen(hit, hero::GetFullEnemyHealth(enemy) * kReserve);
  original.Continue();
}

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

}  // namespace
