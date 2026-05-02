#include "system.h"

// Global system state — shared between ISR and main loop
// volatile ensures compiler never caches this in a register
volatile SystemState g_state = {0, 0, 0, 0, 0};
