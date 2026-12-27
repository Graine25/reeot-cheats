//--------------------------------------------------------------------------------------
// upgrades.cpp
//
// Free Upgrades. The page for upgrades asks twice: whether the player has enough, and then
// it takes the points.
//
// Cheats, a mod for EdgeOfTimeRecomp's 2.0 update.
//--------------------------------------------------------------------------------------

#include "cheats.h"

namespace cheats {

//--------------------------------------------------------------------------------------
// Name: CanAfford
// Desc: Whether the player has enough points for a price. A hook can answer in place of
//       the game: when the first part is true, the function of the game does not run.
//--------------------------------------------------------------------------------------
REEOT_HOOK(CanAfford, function::eot_HUDUpgrade_CanAfford, bool, (void* page, uint32_t price)) {
  return free_upgrades.IsOn() || original.Continue();
}

//--------------------------------------------------------------------------------------
// Name: Pay
// Desc: Takes the points, and tells the page that the upgrade is bought. The second part
//       is needed, so the function still has to run, only with the price 0.
//
//       original(a, b, c) calls it with other arguments. It takes all of them, so the
//       list of parameters has to be complete.
//--------------------------------------------------------------------------------------
REEOT_HOOK(Pay, function::eot_HUDUpgrade_Pay, void,
           (void* page, uint32_t price, uint32_t currency)) {
  original(page, free_upgrades.IsOn() ? 0 : price, currency);
}

}  // namespace cheats
