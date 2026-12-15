#pragma once

namespace jumpscare {
    // Shows the jumpscare (image + sound) on top of everything.
    // `force` skips the enabled / chance checks (used by the Test button).
    void trigger(bool force = false);
}
