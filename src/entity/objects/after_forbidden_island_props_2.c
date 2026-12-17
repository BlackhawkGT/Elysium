#include "frame_counter.h"
#include "after_forbidden_props_functions.h"
#include "entity.h"
#include "game_globals.h"
#include "game_macros.h"
#include "models_props.h"

/* 0x800ED3F0 */
void AfterForbiddenIslandProps_SpinUp(Model *self)
{
    int bob;
    switch (g_eventSceneFrame) {
        case 0:
            self->turnSpeed = 0;
            break;
        case 120:
            AfterForbiddenIslandProps_SpawnSparkles(self);
            break;
    }
    if (g_eventSceneFrame >= 60) {
        self->turnSpeed -= 64;
        if (self->turnSpeed < -3840) {
            self->turnSpeed = -3840;
        }
        if ((g_frameCounter & 1) == 0) {
            SpawnTravelingPulseGlow(self);
        }
    }
    self->rotation.heading += self->turnSpeed >> 4;
    bob = g_sinTable64[g_frameCounter & 0x3f] << 9;
    self->position.components.y.value = bob;
    self->position.components.y.value = bob + ((short)g_afterForbiddenIslandPropsData->hit.x << 16);
}
