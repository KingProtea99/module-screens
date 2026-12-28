// Registers screens for module composition (docs/index.md "Designer surface"): a view system, so composition turns the
// screen flow on and gives its numbers; nothing of it is simulation state
#include "screens/app/ScreensSystem.h"

#include "mealkit/core/SystemRegistry.h"

namespace screens {

MEALKIT_SYSTEM(screens, "screens") {
    system.view = true;
    system.tuningType<Tuning>();
}

} // namespace screens
