//--------------------------------------------------------------------------------------
// suits.cpp
//
// All Suits. The game asks each time what has to be done for a suit, and the cheat
// answers: nothing.
//
// But the game also asks when it counts the open suits for an achievement, and there only
// those may count that the player really has. So the cheat only answers while the page of
// the suits asks.
//
// Cheats, a mod for EdgeOfTimeRecomp's 2.0 update.
//--------------------------------------------------------------------------------------

#include "cheats.h"
#include "game_data.h"

namespace cheats {

namespace {

bool is_suits_page = false;  // While a function of that page runs

//--------------------------------------------------------------------------------------
// Name: RunSuitsPage()
// Desc: Runs a function of the page, and notes that it is the page that asks.
//
//       Each hook has an `original` of its own type, so this is a template. That way
//       several hooks can share their code.
//--------------------------------------------------------------------------------------
template <typename Original>
void RunSuitsPage(Original& original) {
  const bool was_suits_page = is_suits_page;  // one of them can call another one
  is_suits_page = true;
  original.Continue();
  is_suits_page = was_suits_page;
}

}  // namespace

//--------------------------------------------------------------------------------------
// Name: GetSuitCondition
// Desc: Returns the number of what has to be done for a suit.
//--------------------------------------------------------------------------------------
REEOT_HOOK(GetSuitCondition, function::eot_Suits_GetUnlock, uint32_t, (uint32_t suit)) {
  return is_suits_page && all_suits.IsOn() ? kNoSuitCondition : original.Continue();
}

//--------------------------------------------------------------------------------------
// Name: LoadSuits, ShowSuits, ShowSuitPrompts, ChooseSuit
// Desc: The four functions of the page that ask: for the pictures, the locks, the prompts
//       and the button.
//--------------------------------------------------------------------------------------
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

}  // namespace cheats
