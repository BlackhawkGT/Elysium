#include "blitzkrieg_calls.h"
#include "blitzkrieg_work.h"
#include "blitzkrieg_spot_tables.h"
#include "struct_copies.h"
#include "blitzkrieg.h"
#include "boss_functions.h"
#include "common_unit_work.h"
#include "effects_small.h"
#include "entity.h"
#include "entity_helpers.h"
#include "fixed_point.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "geetz_wingtip_trail_work.h"
#include "model_animation.h"
#include "player.h"
#include "player_position_words.h"
#include "random.h"
#include "scalar_types.h"
#include "state_tables.h"
#include "weapon_functions.h"
#include "world_functions.h"
#include "world_units.h"
#include "sound_names.h"

/* 0x800F2E48 */
void Blitzkrieg_ChooseNextMove(Actor *self)
{
    EntityPosition landingSpot;
    EntityPosition playerSpot;
    if ((g_blitzkriegData->statusData.status & BLITZKRIEG_PICKING_RANDOM_SPOTS) == 0) {
        if (g_blitzkriegSurfaceAttackChances[(g_randomSeed = NEXT_RANDOM_SEED2(g_randomSeed)) & 7] != 0 &&
            TestLineMapCollision(&self->position.coordinates, &self->previousPosition,
                                 &g_blitzkriegLandingCollisionShape, 2) == 0 &&
            IsInCellArea(&self->position.coordinates, &g_blitzkriegArenaCells) == 1) {
            self->step = 3;
            ENTITY_RESET_PHASE(self);
            return;
        }
    }
    g_blitzkriegData->spotDistance = g_blitzkriegDistancePicks.landing[NEXT_RANDOM2() & 7];
    if (g_blitzkriegData->statusData.status & BLITZKRIEG_PICKING_RANDOM_SPOTS) {
        g_blitzkriegData->moveHeading = NEXT_RANDOM2() & 0xfff;
        g_workVector = BuildScaledAngleVector(g_blitzkriegData->moveHeading,
                                              g_blitzkriegSpotDistances[g_blitzkriegData->spotDistance]);
        g_blitzkriegData->randomSpotTries++;
    } else {
        g_blitzkriegData->moveHeading = GetHeadingTo(&self->position.coordinates, &g_player.position.coordinates);
        g_workVector = BuildScaledAngleVector(g_blitzkriegData->moveHeading,
                                              g_blitzkriegSpotDistances[g_blitzkriegData->spotDistance]);
    }
    landingSpot.x.value = g_player.position.components.x.value + g_workVector.x;
    landingSpot.y.value = WORLD_UNITS(155);
    landingSpot.z.value = g_player.position.components.z.value + g_workVector.z;
    playerSpot.x.value = g_player.position.components.x.value;
    playerSpot.y.value = WORLD_UNITS(155);
    playerSpot.z.value = g_player.position.components.z.value;
    if (TestLineMapCollision(&landingSpot, &landingSpot, &g_blitzkriegLandingCollisionShape, 2) == 0 &&
        IsInCellArea(&landingSpot, &g_blitzkriegArenaCells) == 1 &&
        TestLineMapCollision(&playerSpot, &playerSpot, &g_blitzkriegLandingCollisionShape, 2) == 0 &&
        IsInCellArea(&playerSpot, &g_blitzkriegArenaCells) == 1) {
        g_blitzkriegData->targetX = landingSpot.x.parts.units;
        g_blitzkriegData->targetZ = landingSpot.z.parts.units;
        g_blitzkriegData->moveHeading += 2048;
        self->step = 6;
        ENTITY_RESET_PHASE(self);
    } else if (g_blitzkriegData->randomSpotTries >= 12) {
        Blitzkrieg_SetupSharedMotion(self, 0);
        self->step = 6;
        ENTITY_RESET_PHASE(self);
    }
    g_blitzkriegData->statusData.status |= BLITZKRIEG_PICKING_RANDOM_SPOTS;
}

/* 0x800F1EA0 */
void Blitzkrieg_LeapOntoSurface(Actor *self)
{
    EntityPosition soundSpot;

    switch (self->phase) {
        case 0:
            PlaySoundAt(SOUND_BLITZKRIEG_LEAP_ONTO_SURFACE_START, &self->position.coordinates);
            g_blitzkriegData->motionKind = 3;
            g_blitzkriegData->cueIndex = 0;
            g_blitzkriegData->cueTime = 0;
            self->flags |= ENTITY_VISIBLE;
            self->turnSpeed = 128;
            self->animation = 16;
            self->position.components.y.value = WORLD_UNITS(155);
            g_workPoint.parts = MakeHeadingVectorXZ(self->rotation.heading, -4898);
            self->position.components.x.value += g_workPoint.parts.x * 4096;
            self->position.components.z.value += g_workPoint.parts.z * 4096;
            self->headPitchData.speedLimit = 0;
            self->velocity.z = 0;
            self->acceleration.z = 0;
            self->velocity.y = 0;
            self->acceleration.y = 0;
            self->phase++;
            Blitzkrieg_ApplyMotionCues(self, g_blitzkriegLeapOntoSurfaceCues);
            MoveEntityLocal((struct EntityBody *)self, 0, self->velocity.y, self->velocity.z);
            Blitzkrieg_SpawnShockwave(self, 1, 0);
            PlaySoundAt(SOUND_BLITZKRIEG_SHOCKWAVE, &self->position.coordinates);
            break;
        case 1:
            Blitzkrieg_ApplyMotionCues(self, g_blitzkriegLeapOntoSurfaceCues);
            MoveEntityLocal((struct EntityBody *)self, 0, self->velocity.y, self->velocity.z);
            if ((*(signed char *)&self->animationStatus & ANIMATION_FINISHED) != 0) {
                self->step = 10;
                ENTITY_RESET_PHASE(self);
            }
            if (self->animationFrame == 21) {
                g_workPoint.parts = MakeHeadingVectorXZ(self->rotation.heading, 130);
                Blitzkrieg_SpawnShockwave(self, 0, &g_workPoint.point.x);
                StartCameraShakeAt(8192, 768, 256, 7168, &self->position.coordinates);
                StartVibrationFromPoint(0x201, 0x208b0, 256, 7168, &self->position.coordinates);
                soundSpot.x.value = self->position.components.x.value + g_workPoint.parts.x * 0x10000;
                soundSpot.y.value = self->position.components.y.value;
                soundSpot.z.value = self->position.components.z.value + g_workPoint.parts.z * 0x10000;
                PlaySoundAt(SOUND_BLITZKRIEG_LAND, &soundSpot);
            }
            break;
    }
}

/* 0x80100DA0 */
CellArea g_blitzkriegArenaCells = { -8, -7, 16, 14 };

BlitzkriegDistancePicks g_blitzkriegDistancePicks = {
    { 0, 1, 0, 0, 1, 1, 0, 2 },
    { 0, 0, 0, 0, 0, 2, 0, 0 },
};

uint8_t g_blitzkriegSurfaceAttackChances[8] = { 0, 0, 0, 0, 0, 1, 1, 1 };

/* 0x80100ECC */
BlitzkriegCue g_blitzkriegLeapOntoSurfaceCues[41] = {
    { 0, BLITZKRIEG_CUE_VELOCITY_Y, 98 },
    { 0, BLITZKRIEG_CUE_VELOCITY_Z, -2490 },
    { 1, BLITZKRIEG_CUE_VELOCITY_Z, -3784 },
    { 1, BLITZKRIEG_CUE_SHOW_PART, 0 },
    { 1, BLITZKRIEG_CUE_SHOW_PART, 1 },
    { 1, BLITZKRIEG_CUE_SHOW_PART, 16 },
    { 2, BLITZKRIEG_CUE_VELOCITY_Y, -884 },
    { 2, BLITZKRIEG_CUE_SHOW_PART, 2 },
    { 2, BLITZKRIEG_CUE_SHOW_PART, 3 },
    { 2, BLITZKRIEG_CUE_SHOW_PART, 15 },
    { 3, BLITZKRIEG_CUE_VELOCITY_Y, -2859 },
    { 3, BLITZKRIEG_CUE_VELOCITY_Z, -1556 },
    { 3, BLITZKRIEG_CUE_SHOW_PART, 4 },
    { 4, BLITZKRIEG_CUE_VELOCITY_Y, -1392 },
    { 4, BLITZKRIEG_CUE_VELOCITY_Z, -1073 },
    { 4, BLITZKRIEG_CUE_SHOW_PART, 5 },
    { 4, BLITZKRIEG_CUE_SHOW_PART, 6 },
    { 4, BLITZKRIEG_CUE_SHOW_PART, 7 },
    { 4, BLITZKRIEG_CUE_SHOW_PART, 8 },
    { 5, BLITZKRIEG_CUE_SHOW_PART, 9 },
    { 6, BLITZKRIEG_CUE_VELOCITY_Y, -1122 },
    { 6, BLITZKRIEG_CUE_SHOW_PART, 10 },
    { 7, BLITZKRIEG_CUE_SHOW_PART, 11 },
    { 8, BLITZKRIEG_CUE_VELOCITY_Y, -933 },
    { 8, BLITZKRIEG_CUE_VELOCITY_Z, -1531 },
    { 8, BLITZKRIEG_CUE_SHOW_PART, 12 },
    { 9, BLITZKRIEG_CUE_SHOW_PART, 13 },
    { 10, BLITZKRIEG_CUE_SHOW_PART, 14 },
    { 10, BLITZKRIEG_CUE_VELOCITY_Y, -598 },
    { 12, BLITZKRIEG_CUE_VELOCITY_Y, -303 },
    { 14, BLITZKRIEG_CUE_VELOCITY_Y, -8 },
    { 16, BLITZKRIEG_CUE_VELOCITY_Y, 335 },
    { 18, BLITZKRIEG_CUE_VELOCITY_Y, 581 },
    { 20, BLITZKRIEG_CUE_VELOCITY_Y, 1900 },
    { 20, BLITZKRIEG_CUE_VELOCITY_Z, -2842 },
    { 21, BLITZKRIEG_CUE_VELOCITY_Z, -1712 },
    { 23, BLITZKRIEG_CUE_VELOCITY_Z, -843 },
    { 24, BLITZKRIEG_CUE_VELOCITY_Y, 294 },
    { 25, BLITZKRIEG_CUE_VELOCITY_Y, 8 },
    { 28, BLITZKRIEG_CUE_VELOCITY_Z, 0 },
    { 34, BLITZKRIEG_CUE_END, 0 },
};
