#include "handler_tables.h"
#include "sera_light_trail_work.h"
#include "state_tables.h"

void SeraLightTrail_Init(Model *self, SeraLightTrailWork *trail);
void SeraLightTrail_FollowBodyPart(Model *self, SeraLightTrailWork *trail);
void SeraLightTrail_Shrink(Model *self, SeraLightTrailWork *trail);

/* 0x800FB430 */
void (*g_seraLightTrailStates[])(Model *self, SeraLightTrailWork *trail) = {
    SeraLightTrail_Init,
    SeraLightTrail_FollowBodyPart,
    SeraLightTrail_Shrink,
};
