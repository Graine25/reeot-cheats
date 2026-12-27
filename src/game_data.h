//--------------------------------------------------------------------------------------
// game_data.h
//
// Places and numbers of the game that the cheats need and the modding API has no name for.
//
// HOW TO USE A PLACE
//      reeot::At reads or writes the memory of the game. The game is big-endian and this
//      code is not, so the type has Big in front:
//
//              uint32_t marks = reeot::At<reeot::BigU32>(kPickUpMarks);
//              reeot::At<reeot::BigU32>(kPickUpMarks) = marks | 1;
//
// Cheats, a mod for EdgeOfTimeRecomp's 2.0 update.
//--------------------------------------------------------------------------------------

#pragma once

#include <reeot/reeot.hpp>

namespace cheats {

// Pick-ups
constexpr uint32_t kPickUpMarks = 0x8840BCB4;  // What the game has worked out already
constexpr uint32_t kHasPickUpRadius = 1;       // One of these marks

// Suits
constexpr uint32_t kNoSuitCondition = 175;     // A suit that is open to everyone

}  // namespace cheats
