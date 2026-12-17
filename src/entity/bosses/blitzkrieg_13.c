#include "blitzkrieg_calls.h"
#include "blitzkrieg_work.h"
#include "blitzkrieg_spot_tables.h"
#include "struct_copies.h"
#include "blitzkrieg.h"
#include "boss_functions.h"
#include "effects_small.h"
#include "entity.h"
#include "entity_helpers.h"
#include "fixed_point.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "minimap_runtime_state.h"
#include "model_animation.h"
#include "player.h"
#include "player_position_words.h"
#include "player_views.h"
#include "scalar_types.h"
#include "stage_data.h"
#include "world_functions.h"
#include "world_units.h"

/* 0x800F1244 */
void Blitzkrieg_SurfaceAndAttack(Actor *self)
{
    switch (self->phase) {
        case 0:
            self->flags |= ENTITY_VISIBLE;
            g_blitzkriegData->motionKind = 3;
            g_blitzkriegData->cueIndex = 0;
            g_blitzkriegData->cueTime = 0;
            self->rotation.heading = g_blitzkriegData->headingToPlayer;
            self->turnSpeed = 64;
            self->animation = 0x13;
            self->phase++;
            self->position.components.y.value = WORLD_UNITS(155);
            g_workVector = BuildScaledAngleVector(self->rotation.heading, -4898);
            self->position.components.x.value += g_workVector.x;
            self->position.components.z.value += g_workVector.z;
            Blitzkrieg_ApplyMotionCues(self, g_blitzkriegSurfaceCues);
            MoveEntityLocal((struct EntityBody *)self, 0, self->velocity.y, self->velocity.z);
            g_workPoint.parts = MakeHeadingVectorXZ(self->rotation.heading, 256);
            Blitzkrieg_SpawnShockwave(self, 1, &g_workPoint.point.x);
            break;
        case 1:
            Blitzkrieg_ApplyMotionCues(self, g_blitzkriegSurfaceCues);
            MoveEntityLocal((struct EntityBody *)self, 0, self->velocity.y, self->velocity.z);
            if ((*(signed char *)&self->animationStatus & ANIMATION_FINISHED) != 0) {
                PlaySoundAt(0x2fa, &self->position.coordinates);
                g_blitzkriegData->extra.timer = 3;
                self->animation = 0x14;
                self->phase++;
            }
            break;
        case 2:
            TurnEntityToward((struct EntityBody *)self, g_blitzkriegData->headingToPlayer, self->turnSpeed);
            if ((*(signed char *)&self->animationStatus & ANIMATION_FINISHED) != 0) {
                if (--g_blitzkriegData->extra.timer == 0) {
                    g_blitzkriegData->cueIndex = 0;
                    g_blitzkriegData->cueTime = 0;
                    self->position.components.y.value = BLITZKRIEG_END_CUE_HEIGHT;
                    Blitzkrieg_ApplyMotionCues(self, g_blitzkriegSinkCues);
                    MoveEntityLocal((struct EntityBody *)self, 0, self->velocity.y, self->velocity.z);
                    self->velocity.y += self->acceleration.y;
                    self->animation = 0x15;
                    self->phase++;
                } else {
                    self->previousAnimation = 0xff;
                }
            }
            break;
        case 3:
            Blitzkrieg_ApplyMotionCues(self, g_blitzkriegSinkCues);
            MoveEntityLocal((struct EntityBody *)self, 0, self->velocity.y, self->velocity.z);
            self->velocity.y += self->acceleration.y;
            if ((*(signed char *)&self->animationStatus & ANIMATION_FINISHED) != 0) {
                self->animation = 0xf;
                Blitzkrieg_ChooseStateFromPlayer(self);
                g_blitzkriegData->cloaking = 1;
                g_blitzkriegData->cloakLevel = 240;
            }
            if (self->animationFrame == 8) {
                g_workPoint.parts = MakeHeadingVectorXZ(self->rotation.heading, 256);
                Blitzkrieg_SpawnShockwave(self, 0, &g_workPoint.point.x);
            }
            break;
    }
    if ((g_blitzkriegData->statusData.status & BLITZKRIEG_DEFEATED) != 0) {
        self->step = 13;
        ENTITY_RESET_PHASE(self);
    }
}

BlitzkriegCue g_blitzkriegSurfaceCues[18] = {
    { 0, BLITZKRIEG_CUE_VELOCITY_Y, -73 },  { 0, BLITZKRIEG_CUE_VELOCITY_Z, -1785 },
    { 1, BLITZKRIEG_CUE_SHOW_PART, 0 },     { 1, BLITZKRIEG_CUE_SHOW_PART, 15 },
    { 1, BLITZKRIEG_CUE_SHOW_PART, 16 },    { 2, BLITZKRIEG_CUE_SHOW_PART, 2 },
    { 2, BLITZKRIEG_CUE_SHOW_PART, 3 },     { 3, BLITZKRIEG_CUE_VELOCITY_Z, -892 },
    { 4, BLITZKRIEG_CUE_VELOCITY_Z, -352 }, { 4, BLITZKRIEG_CUE_SHOW_PART, 1 },
    { 7, BLITZKRIEG_CUE_VELOCITY_Z, -172 }, { 7, BLITZKRIEG_CUE_SHOW_PART, 4 },
    { 10, BLITZKRIEG_CUE_VELOCITY_Y, 16 },  { 10, BLITZKRIEG_CUE_VELOCITY_Z, -90 },
    { 15, BLITZKRIEG_CUE_VELOCITY_Z, -16 }, { 20, BLITZKRIEG_CUE_VELOCITY_Y, 0 },
    { 20, BLITZKRIEG_CUE_VELOCITY_Z, 0 },   { 29, BLITZKRIEG_CUE_END, 0 },
};

BlitzkriegCue g_blitzkriegSinkCues[27] = {
    { 0, BLITZKRIEG_CUE_VELOCITY_Y, -293 },
    { 0, BLITZKRIEG_CUE_VELOCITY_Z, -40 },
    { 0, BLITZKRIEG_CUE_ACCELERATION_Y, 21 },
    { 4, BLITZKRIEG_CUE_SHOW_PART, 5 },
    { 5, BLITZKRIEG_CUE_SHOW_PART, 6 },
    { 5, BLITZKRIEG_CUE_SHOW_PART, 7 },
    { 13, BLITZKRIEG_CUE_VELOCITY_Y, 49 },
    { 13, BLITZKRIEG_CUE_SHOW_PART, 8 },
    { 13, BLITZKRIEG_CUE_ACCELERATION_Y, 0 },
    { 16, BLITZKRIEG_CUE_HIDE_PART, 8 },
    { 17, BLITZKRIEG_CUE_VELOCITY_Y, 237 },
    { 19, BLITZKRIEG_CUE_VELOCITY_Y, 417 },
    { 20, BLITZKRIEG_CUE_HIDE_PART, 6 },
    { 20, BLITZKRIEG_CUE_HIDE_PART, 7 },
    { 22, BLITZKRIEG_CUE_HIDE_PART, 1 },
    { 22, BLITZKRIEG_CUE_HIDE_PART, 5 },
    { 24, BLITZKRIEG_CUE_HIDE_PART, 4 },
    { 25, BLITZKRIEG_CUE_VELOCITY_Y, 163 },
    { 25, BLITZKRIEG_CUE_HIDE_PART, 2 },
    { 25, BLITZKRIEG_CUE_HIDE_PART, 3 },
    { 25, BLITZKRIEG_CUE_HIDE_PART, 15 },
    { 26, BLITZKRIEG_CUE_HIDE_PART, 0 },
    { 27, BLITZKRIEG_CUE_VELOCITY_Y, -122 },
    { 27, BLITZKRIEG_CUE_VELOCITY_Z, -180 },
    { 29, BLITZKRIEG_CUE_VELOCITY_Y, -204 },
    { 31, BLITZKRIEG_CUE_VELOCITY_Y, -131 },
    { 33, BLITZKRIEG_CUE_END, 0 },
};
