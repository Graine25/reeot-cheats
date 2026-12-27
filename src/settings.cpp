//--------------------------------------------------------------------------------------
// settings.cpp
//
// Connects the switches with their names in content/mod.toml. When a name is not there,
// the mod stops while it loads, and the log says which one it was.
//
// Pick-Up Magnet, Quick Paradox and Game Speed are not here: mod.toml uses them itself.
//
// Cheats, a mod for EdgeOfTimeRecomp's 2.0 update.
//--------------------------------------------------------------------------------------

#include "cheats.h"

namespace cheats {

const reeot::Setting infinite_health("infinite_health");
const reeot::Setting infinite_ability("infinite_ability");
const reeot::Setting one_hit_kills("one_hit_kills");
const reeot::Setting easy_buttons("easy_buttons");
const reeot::Setting free_upgrades("free_upgrades");
const reeot::Setting all_suits("all_suits");

}  // namespace cheats
