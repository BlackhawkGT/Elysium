#ifndef MML2_PLAYER_DAMAGE_STATE_H
#define MML2_PLAYER_DAMAGE_STATE_H

#include "gameplay_state.h"

#define MOVEMENT_BUTTONS(p) (((p)->forwardButton | (p)->backButton) | ((p)->turnLeftButton | (p)->turnRightButton))

#define g_reputation (g_saveGameplayState.current.reputation)

#endif
