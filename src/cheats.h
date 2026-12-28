//--------------------------------------------------------------------------------------
// cheats.h
//
// Cheats, each with a switch of its own on the page Options > Mods > Cheats. This file has
// what all the others share, and explains how to add a cheat.
//
// WHERE THINGS ARE
//      content/mod.toml  - The switches, and all cheats that take no code
//      settings.cpp      - Connects the switches with the code
//      hero.cpp          - Infinite Health, Endless Ability, Pick-Up Magnet
//      upgrades.cpp      - Free Upgrades
//      enemies.cpp       - One-Hit Kills
//      suits.cpp         - All Suits
//      buttons.cpp       - No QTE Fails
//      game_data.h       - Places and numbers of the game
//
// WHAT IT USES OF THE MODDING API
//      [tweaks], [values]  - Change numbers of the game without code. mod.toml
//      reeot::Setting      - Reads a [[setting]] of mod.toml. Below
//      REEOT_HOOK          - Runs code in place of a function of the game
//      reeot::hero         - What the game knows about health, hits, energy and points
//      reeot::At, BigU32   - Reads and writes the memory of the game. hero.cpp
//
//      All of it comes with one line: #include <reeot/reeot.hpp>
//
// HOW TO ADD A CHEAT WITHOUT CODE
//      When it is only a number, mod.toml is enough. A switch, and a tweak that needs it:
//
//              [[setting]]
//              name = "fast_runner"
//              label = "Fast Runner"
//              default = false
//              help = "The Amazing Spider-Man runs twice as fast along ledges"
//
//      This line goes below the [tweaks] that is there already:
//
//              "hero.amazing.run_speed" = { scale = 2.0, needs = "fast_runner" }
//
// HOW TO ADD A CHEAT WITH CODE
//      1) Make the switch in mod.toml, as above.
//      2) Name it below, and connect it in settings.cpp.
//      3) Find the function of the game that decides. <reeot/functions.h> has the names,
//         and <reeot/hero.hpp> says which ones are for health, hits and points.
//      4) Write a hook on it that asks for the switch each time:
//
//              // Half the damage
//              REEOT_HOOK(HalveDamage, function::eot_HealthManager_TakeDamage, void,
//                         (void* health, hero::Damage* damage)) {
//                if (half_damage.IsOn()) {
//                  damage->amount = damage->amount / 2;
//                }
//                original.Continue();  // the game's own code
//              }
//
//         Two hooks can be on one function, but each needs a name of its own.
//      5) When it is in a new file, add that one to CMakeLists.txt.
//
// RULES
//      With a cheat off, all is as the player has earned it. So no cheat writes into the
//      saved game. It only changes the answers that the game gets while the switch is on.
//
// Cheats, a mod for EdgeOfTimeRecomp's 2.0 update.
//--------------------------------------------------------------------------------------

#pragma once

#include <reeot/reeot.hpp>

namespace cheats {

namespace function = reeot::function;  // Functions of the game, by name
namespace hero = reeot::hero;          // Records of the game about the hero

//--------------------------------------------------------------------------------------
// The switches. IsOn() is always the newest value, also while the game is paused.
//--------------------------------------------------------------------------------------
extern const reeot::Setting infinite_health;
extern const reeot::Setting infinite_ability;
extern const reeot::Setting one_hit_kills;
extern const reeot::Setting easy_buttons;
extern const reeot::Setting free_upgrades;
extern const reeot::Setting all_suits;

}  // namespace cheats
