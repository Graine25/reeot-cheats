//--------------------------------------------------------------------------------------
// buttons.cpp
//
// No QTE Fails, for the buttons that have to be hammered to open a door or to get free.
//
// Cheats, a mod for EdgeOfTimeRecomp's 2.0 update.
//--------------------------------------------------------------------------------------

#include "cheats.h"

namespace cheats {

namespace {

constexpr float kFillTime = 0.6f;  // Seconds from an empty bar to a full one

}  // namespace

//--------------------------------------------------------------------------------------
// Name: Hammer
// Desc: Runs in each frame while a bar is there, and returns how full it is. The bar fills
//       by itself, whether the player presses or not:
//       1) Remembers how full it was
//       2) Lets the game do its step
//       3) Puts the bar a bit further than it was. Doors and arms follow it, so it takes
//          a moment and does not jump
//
//       It counts with the seconds that have passed and not with frames, so it is the same
//       at 30 and at 144 frames a second.
//--------------------------------------------------------------------------------------
REEOT_HOOK(Hammer, function::eot_ButtonMash_Update, float,
           (hero::ButtonMash* mash, float seconds)) {
  const float before = mash->shown;
  const float result = original.Continue();
  if (!easy_buttons.IsOn()) {
    return result;
  }

  const float most = mash->most;
  const float progress = reeot::Min(most, before + (most - mash->least) * seconds / kFillTime);
  mash->progress = progress;
  mash->shown = progress;
  return progress;
}

}  // namespace cheats
