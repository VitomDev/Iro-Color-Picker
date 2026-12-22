#pragma once

namespace iro {

// Closing the picker hands the keyboard back to the app behind it while the
// key that closed it may still be held. Its auto-repeat would then reach that
// app: a held Enter would send a message or press a button there. This
// swallows the picker's keys that are down right now until they are released.
void GuardHeldKeys();

}  // namespace iro
