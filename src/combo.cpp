#include <reeot/reeot.hpp>

namespace {

namespace function = reeot::function;

using reeot::At;
using reeot::BigF32;
using reeot::BigU32;

const reeot::Setting combo_time("combo_time");

constexpr uint32_t kComboTime = 0x883CA1A8;  // Seconds. 2, and 3 for the Spider-Man of 2099
constexpr uint32_t kCheckCombo = 0x88261B60;
constexpr uint32_t kHandleComboMessage = 0x882AC1A8;

bool is_mod_on = true;
uint32_t meter_timer = 0;

void SetMeterTime() {
  constexpr reeot::Function<void(uint32_t timer, float seconds)> kSetInterval{
      function::eot_GLAPIGameObj_TimerSetInterval};
  if (meter_timer != 0) {
    kSetInterval(meter_timer, At<BigF32>(kComboTime) * (is_mod_on ? combo_time.GetFloat() : 1.0f));
  }
}

// The only place where the count runs out
REEOT_HOOK(CheckCombo, kCheckCombo, void, (uint32_t is_hit)) {
  BigF32& time = At<BigF32>(kComboTime);
  const float usual = time;
  time = usual * combo_time.GetFloat();
  original.Continue();
  time = usual;
}

// The meter has a timer of its own, which begins again with every hit
REEOT_HOOK(ShowCombo, kHandleComboMessage, uint32_t,
           (uint32_t hud, uint32_t message, void* data)) {
  constexpr uint32_t kHasChanged = 0x5130462C;
  const uint32_t result = original.Continue();
  if (message == kHasChanged) {
    meter_timer = At<BigU32>(hud, 108);
    SetMeterTime();
  }
  return result;
}

// The game forgets the count here and leaves the meter as it was
REEOT_HOOK(SwitchHero, 0x881C7350, void, (uint32_t player)) {
  constexpr reeot::Function<void(uint32_t)> kEndCombo{0x88148D38};
  const BigU32& count = At<BigU32>(0x883EBDD4);
  const bool had_combo = count != 0;
  original.Continue();
  if (had_combo && count == 0) {
    kEndCombo(0);
  }
}

REEOT_ON(kReeotEventSetting) {
  SetMeterTime();
}

REEOT_ON(kReeotEventEnabled) {
  is_mod_on = number != 0;
  SetMeterTime();
}

REEOT_ON(kReeotEventLevelEnd) {
  meter_timer = 0;
}

}  // namespace
