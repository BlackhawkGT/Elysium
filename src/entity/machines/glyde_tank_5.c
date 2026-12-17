#include "frame_counter.h"
#include "drill_bon.h"
#include "effects_small.h"
#include "entity.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "machine_functions.h"
#include "menu_data.h"
#include "model_state_views.h"
#include "player_views.h"
#include "random.h"
#include "scalar_types.h"
#include "tanks.h"
#include "weapon_functions.h"
#include "world_functions.h"
#include "glyde_tank_player_target.h"

/* 0x800EDDA4 */
void GlydeTank_ChaseNearestTarget(Actor *self)
{
    GlydeTankData *data;
    uint32_t random;
    int distance;
    EntityBody *target;
    data = GLYDE_TANK_DATA(self);
    GlydeTank_FindNearestTarget(self, &target);
    distance = GetDistanceXZ(&target->position.coordinates, &self->position.coordinates);
    GlydeTank_CheckTargetAhead(self, distance);
    if (distance < 5000 || data->attackStage != 0) {
        GlydeTank_CountDownRandomTimer(self);
    }
    if (distance > 5200) {
        random = NEXT_RANDOM2();
        data->fireTimer = g_glydeTankCooldownTimes[random & 7];
        self->step = 1;
        ENTITY_RESET_PHASE(self);
    }
    if ((g_frameCounter & 3) == 0 && self->velocity.z <= -224) {
        GlydeTank_SpawnSmokePuffRing(self);
    }
    GlydeTank_PlayMoveSound(self, data);
}
