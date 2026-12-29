#include <reeot/reeot.hpp>

namespace {

namespace function = reeot::function;
namespace hero = reeot::hero;

const reeot::Setting easy_buttons("easy_buttons");

// The bar fills by itself, whether the player presses or not
REEOT_HOOK(Hammer, function::eot_ButtonMash_Update, float,
           (hero::ButtonMash* mash, float seconds)) {
  constexpr float kFillTime = 0.6f;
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

}  // namespace
