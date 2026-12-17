#include "effect_functions.h"
#include "entity.h"
#include "player_status_trail_work.h"

void PlayerStatusTrails_Init(Model *self, PlayerStatusTrailWork *trail);
void PlayerStatusTrails_FollowWhileActive(Model *self, PlayerStatusTrailWork *trail);
void PlayerStatusTrails_FadeOut(Model *self, PlayerStatusTrailWork *trail);

/* 0x800DD1C8 */
PlayerStatusTrailFunc g_playerStatusTrailsStates[] = {
    PlayerStatusTrails_Init,
    PlayerStatusTrails_FollowWhileActive,
    PlayerStatusTrails_FadeOut,
};
