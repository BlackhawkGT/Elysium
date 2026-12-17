#include "blitzkrieg.h"
#include "boss_functions.h"
#include "entity.h"
#include "entity_helpers.h"
#include "fixed_point.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "player_views.h"
#include "scalar_types.h"
#include "world_functions.h"

/* 0x800F27E0 */
void Blitzkrieg_BurrowFromSurface(Actor *self)
{
    signed char frame;
    switch (self->phase) {
        case 0:
            g_blitzkriegData->cueIndex = 0;
            g_blitzkriegData->cueTime = 0;
            self->animation = 0xe;
            self->velocity.z = 0;
            self->velocity.y = 0;
            self->acceleration.z = 0;
            self->acceleration.y = 0;
            self->phase++;
            Blitzkrieg_ApplyMotionCues(self, g_blitzkriegBurrowFromSurfaceCues);
            MoveEntityLocal((struct EntityBody *)self, 0, self->velocity.y, self->velocity.z);
            break;
        case 1:
            Blitzkrieg_ApplyMotionCues(self, g_blitzkriegBurrowFromSurfaceCues);
            MoveEntityLocal((struct EntityBody *)self, 0, self->velocity.y, self->velocity.z);
            frame = self->animationFrame;
            if (frame == 7) {
                g_workPoint.parts = MakeHeadingVectorXZ(self->rotation.heading, 128);
                Blitzkrieg_SpawnShockwave(self, 0, &g_workPoint.point.x);
            } else if (frame == 14 || frame == 21) {
                g_workPoint.parts = MakeHeadingVectorXZ(self->rotation.heading, 128);
                Blitzkrieg_SpawnShockwave(self, 1, &g_workPoint.point.x);
            }
            if ((*(signed char *)&self->animationStatus & ANIMATION_FINISHED) != 0) {
                self->animation = 0xf;
                MoveEntityLocal((struct EntityBody *)self, 0, 0, -4898);
                g_blitzkriegData->motionKind = 2;
                self->velocity.z = 0;
                Blitzkrieg_ChooseStateFromPlayer(self);
                g_blitzkriegData->cloaking = 1;
                g_blitzkriegData->cloakLevel = 240;
            }
            break;
    }
}

BlitzkriegCue g_blitzkriegBurrowFromSurfaceCues[33] = {
    { 0, BLITZKRIEG_CUE_VELOCITY_Y, 0 },
    { 0, BLITZKRIEG_CUE_VELOCITY_Z, 0 },
    { 1, BLITZKRIEG_CUE_VELOCITY_Y, 0 },
    { 8, BLITZKRIEG_CUE_VELOCITY_Y, -860 },
    { 8, BLITZKRIEG_CUE_VELOCITY_Z, -589 },
    { 9, BLITZKRIEG_CUE_VELOCITY_Y, 434 },
    { 9, BLITZKRIEG_CUE_VELOCITY_Z, -1744 },
    { 10, BLITZKRIEG_CUE_HIDE_PART, 1 },
    { 11, BLITZKRIEG_CUE_HIDE_PART, 0 },
    { 11, BLITZKRIEG_CUE_HIDE_PART, 15 },
    { 11, BLITZKRIEG_CUE_VELOCITY_Z, -1318 },
    { 12, BLITZKRIEG_CUE_HIDE_PART, 4 },
    { 12, BLITZKRIEG_CUE_VELOCITY_Z, -393 },
    { 13, BLITZKRIEG_CUE_HIDE_PART, 2 },
    { 13, BLITZKRIEG_CUE_HIDE_PART, 3 },
    { 13, BLITZKRIEG_CUE_VELOCITY_Z, -106 },
    { 14, BLITZKRIEG_CUE_VELOCITY_Y, 262 },
    { 14, BLITZKRIEG_CUE_VELOCITY_Z, -65 },
    { 16, BLITZKRIEG_CUE_HIDE_PART, 5 },
    { 16, BLITZKRIEG_CUE_VELOCITY_Z, -229 },
    { 17, BLITZKRIEG_CUE_VELOCITY_Z, -532 },
    { 19, BLITZKRIEG_CUE_HIDE_PART, 6 },
    { 19, BLITZKRIEG_CUE_HIDE_PART, 7 },
    { 19, BLITZKRIEG_CUE_HIDE_PART, 8 },
    { 20, BLITZKRIEG_CUE_VELOCITY_Y, -40 },
    { 20, BLITZKRIEG_CUE_VELOCITY_Z, -1196 },
    { 21, BLITZKRIEG_CUE_HIDE_PART, 9 },
    { 23, BLITZKRIEG_CUE_HIDE_PART, 10 },
    { 24, BLITZKRIEG_CUE_HIDE_PART, 11 },
    { 25, BLITZKRIEG_CUE_HIDE_PART, 12 },
    { 27, BLITZKRIEG_CUE_HIDE_PART, 13 },
    { 30, BLITZKRIEG_CUE_HIDE_PART, 14 },
    { 30, BLITZKRIEG_CUE_END, 0 },
};
