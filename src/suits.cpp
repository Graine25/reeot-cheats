#include <reeot/reeot.hpp>

namespace {

namespace function = reeot::function;

const reeot::Setting all_suits("all_suits");

// The game also counts the open suits for an achievement, so only their page gets the answer
bool is_suits_page = false;

template <typename Original>
void RunSuitsPage(Original& original) {
  const bool before = is_suits_page;
  is_suits_page = true;
  original.Continue();
  is_suits_page = before;
}

REEOT_HOOK(GetSuitCondition, function::eot_Suits_GetUnlock, uint32_t, (uint32_t suit)) {
  constexpr uint32_t kOpenToAll = 175;
  return is_suits_page && all_suits.IsOn() ? kOpenToAll : original.Continue();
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

}  // namespace
