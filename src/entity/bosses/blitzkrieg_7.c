#include "blitzkrieg.h"
#include "blitzkrieg_motion_tables.h"
#include "entity.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "entity_helpers.h"
#include "random.h"
#include "bola_kon.h"
#include "bola_attack_tables.h"
#include "sound_names.h"
#include "machine_functions.h"
#include "drache_ships.h"
#include "glyde_drache_drops.h"
#include "angles.h"
#include "struct_copies.h"
#include "scene_actors.h"
#include "flag_names.h"
#include "machines_small.h"
#include "servbot_mole.h"
#include "blitzkrieg_calls.h"
#include "blitzkrieg_work.h"
#include "blitzkrieg_spot_tables.h"
#include "player.h"
#include "world_units.h"
#include "entity_allocators.h"
#include "entity_model_parts.h"
#include "boss_functions.h"

/* 0x800F31C8 */
void Blitzkrieg_SetupSharedMotion(Actor *self, uint32_t direction)
{
    uint32_t seed;
    g_blitzkriegData->spotDistance = 2;
    switch (direction) {
        case 0:
            if (self->position.components.x.value < 0) {
                g_blitzkriegData->targetZ = -(g_blitzkriegSideDistance >> 5);
                g_blitzkriegData->moveHeading = 2048;
            } else {
                g_blitzkriegData->targetZ = g_blitzkriegSideDistance >> 5;
                g_blitzkriegData->moveHeading = 0;
            }
            seed = NEXT_RANDOM2();
            g_blitzkriegData->targetX = (seed & 0x7ff) - 1024;
            break;
        case 1:
            g_blitzkriegData->targetZ = g_blitzkriegSideDistance >> 5;
            g_blitzkriegData->moveHeading = 0;
            seed = NEXT_RANDOM2();
            g_blitzkriegData->targetX = (seed & 0x7ff) - 1024;
            break;
        case 2:
            g_blitzkriegData->targetZ = -(g_blitzkriegSideDistance >> 5);
            g_blitzkriegData->moveHeading = 2048;
            seed = NEXT_RANDOM2();
            g_blitzkriegData->targetX = (seed & 0x7ff) - 1024;
            break;
        case 3:
            seed = NEXT_RANDOM2();
            if (g_randomSeed & 1) {
                g_blitzkriegData->targetZ = -(g_blitzkriegSideDistance >> 5);
                g_blitzkriegData->moveHeading = 2048;
            } else {
                g_blitzkriegData->targetZ = g_blitzkriegSideDistance >> 5;
                g_blitzkriegData->moveHeading = 0;
            }
            g_blitzkriegData->targetX = ((g_randomSeed >> 1) & 0x7ff) - 1024;
        default:
            break;
    }
    seed = NEXT_RANDOM2();
    if (g_blitzkriegRandomFlagTable[seed & 7] == 0) {
        g_blitzkriegData->statusData.status &= ~BLITZKRIEG_SURFACE_AT_SPOT;
    } else {
        g_blitzkriegData->statusData.status |= BLITZKRIEG_SURFACE_AT_SPOT;
    }
}

/* 0x800F235C */
void Blitzkrieg_LeapAndFireMissile(Actor *self)
{
    EntityPosition soundPosition;
    ResidualVector startOffset;
    ResidualVector shockwaveOffset;
    PartPosition *partPosition;
    SceneObject *object;

    switch (self->phase) {
        case 0: {
            EntityPosition *position;
            position = &self->position.coordinates;
            PlaySoundAt(SOUND_BLITZKRIEG_LEAP_AND_MISSILE_START, position);
            g_blitzkriegData->motionKind = 3;
            g_blitzkriegData->cueIndex = 0;
            g_blitzkriegData->cueTime = 0;
            self->flags |= ENTITY_VISIBLE;
            self->turnSpeed = 128;
            self->animation = 0x12;
            self->position.components.y.value = WORLD_UNITS(155);
            startOffset = MakeHeadingVectorXZ(self->rotation.heading, -4898);
            g_workPoint.parts = startOffset;
            self->position.components.x.value += g_workPoint.parts.x << 12;
            self->position.components.z.value += g_workPoint.parts.z << 12;
            self->headPitchData.speedLimit = 0;
            self->velocity.z = 0;
            self->acceleration.z = 0;
            self->velocity.y = 0;
            self->acceleration.y = 0;
            self->phase++;
            Blitzkrieg_ApplyMotionCues(self, g_blitzkriegMissileLeapCues);
            MoveEntityLocal((struct EntityBody *)self, 0, self->velocity.y, self->velocity.z);
            Blitzkrieg_SpawnShockwave(self, 1, 0);
            PlaySoundAt(SOUND_BLITZKRIEG_SHOCKWAVE, position);
            break;
        }
        case 1:
            Blitzkrieg_ApplyMotionCues(self, g_blitzkriegMissileLeapCues);
            MoveEntityLocal((struct EntityBody *)self, 0, self->velocity.y, self->velocity.z);
            if ((*(signed char *)&self->animationStatus & ANIMATION_FINISHED) != 0) {
                self->parts[16].display &= ~PART_HIDDEN;
                Blitzkrieg_ChooseStateFromPlayer(self);
                g_blitzkriegData->cloaking = 1;
                g_blitzkriegData->cloakLevel = 240;
                self->flags &= ~ENTITY_VISIBLE;
            }
            if (self->animationFrame == 25) {
                EntityPosition *position;
                shockwaveOffset = MakeHeadingVectorXZ(self->rotation.heading, 130);
                g_workPoint.parts = shockwaveOffset;
                Blitzkrieg_SpawnShockwave(self, 0, &g_workPoint.point.x);
                position = &self->position.coordinates;
                StartCameraShakeAt(8192, 768, 256, 7168, position);
                StartVibrationFromPoint(0x201, 0x208b0, 256, 7168, position);
                /* The sound plays at the body, so this position is never used. */
                soundPosition.x.value = self->position.components.x.value + (uint32_t)(g_workPoint.parts.x * 0x10000);
                soundPosition.y.value = self->position.components.y.value;
                soundPosition.z.value =
                    self->position.components.z.value + (uint32_t)((uint16_t)g_workPoint.parts.z * 0x10000u);
                PlaySoundAt(SOUND_BLITZKRIEG_SLAM, position);
            }
            if (self->animationFrame == 28) {
                partPosition = GetModelPartPosition(self, 0xe);
                object = CreateStageObject();
                if (object != 0) {
                    object->flags = 1;
                    object->type = 0x1f;
                    object->subtype = 0;
                    object->variant = 0;
                    object->statsRow = 0;
                    object->spawnFlags |= 2;
                    object->position.components.x.value = partPosition->x << 16;
                    object->position.components.y.value = partPosition->y << 16;
                    object->position.components.z.value = partPosition->z << 16;
                    object->spawn.settings.spawnSetting = g_entityStats[self->type][self->statsRow].stunDamage;
                    object->spawn.settings.spawnSetting2 =
                        g_entityStats[self->type][self->statsRow].typeValues.blitzkrieg.missileExplosionDamage;
                    PlaySoundAt(SOUND_BLITZKRIEG_MISSILE_LAUNCH, &object->position.coordinates);
                }
            }
            break;
    }
}

uint8_t g_blitzkriegRandomFlagTable[8] = {
    0, 0, 0, 0, 0, 1, 1, 1,
};

/* 0x80101050 */
BlitzkriegCue g_blitzkriegMissileLeapCues[57] = {
    { 0, BLITZKRIEG_CUE_VELOCITY_Y, 1294 },
    { 0, BLITZKRIEG_CUE_VELOCITY_Z, -3883 },
    { 1, BLITZKRIEG_CUE_VELOCITY_Y, -663 },
    { 1, BLITZKRIEG_CUE_SHOW_PART, 0 },
    { 1, BLITZKRIEG_CUE_SHOW_PART, 1 },
    { 1, BLITZKRIEG_CUE_SHOW_PART, 2 },
    { 1, BLITZKRIEG_CUE_SHOW_PART, 3 },
    { 1, BLITZKRIEG_CUE_SHOW_PART, 15 },
    { 1, BLITZKRIEG_CUE_SHOW_PART, 16 },
    { 2, BLITZKRIEG_CUE_VELOCITY_Y, -1179 },
    { 2, BLITZKRIEG_CUE_VELOCITY_Z, -2932 },
    { 3, BLITZKRIEG_CUE_VELOCITY_Y, -3629 },
    { 3, BLITZKRIEG_CUE_VELOCITY_Z, -1941 },
    { 4, BLITZKRIEG_CUE_VELOCITY_Z, -2711 },
    { 4, BLITZKRIEG_CUE_SHOW_PART, 4 },
    { 4, BLITZKRIEG_CUE_SHOW_PART, 5 },
    { 4, BLITZKRIEG_CUE_SHOW_PART, 6 },
    { 4, BLITZKRIEG_CUE_SHOW_PART, 7 },
    { 5, BLITZKRIEG_CUE_SHOW_PART, 8 },
    { 5, BLITZKRIEG_CUE_SHOW_PART, 9 },
    { 5, BLITZKRIEG_CUE_SHOW_PART, 10 },
    { 6, BLITZKRIEG_CUE_VELOCITY_Y, -1392 },
    { 6, BLITZKRIEG_CUE_VELOCITY_Z, -1728 },
    { 6, BLITZKRIEG_CUE_SHOW_PART, 11 },
    { 6, BLITZKRIEG_CUE_SHOW_PART, 12 },
    { 6, BLITZKRIEG_CUE_SHOW_PART, 13 },
    { 7, BLITZKRIEG_CUE_SHOW_PART, 14 },
    { 8, BLITZKRIEG_CUE_VELOCITY_Y, -1122 },
    { 8, BLITZKRIEG_CUE_VELOCITY_Z, -2097 },
    { 10, BLITZKRIEG_CUE_VELOCITY_Y, -745 },
    { 12, BLITZKRIEG_CUE_VELOCITY_Y, -491 },
    { 14, BLITZKRIEG_CUE_VELOCITY_Y, -49 },
    { 16, BLITZKRIEG_CUE_VELOCITY_Y, 229 },
    { 18, BLITZKRIEG_CUE_VELOCITY_Y, 565 },
    { 20, BLITZKRIEG_CUE_VELOCITY_Y, 917 },
    { 22, BLITZKRIEG_CUE_VELOCITY_Y, 2490 },
    { 22, BLITZKRIEG_CUE_VELOCITY_Z, -3432 },
    { 23, BLITZKRIEG_CUE_VELOCITY_Y, 3530 },
    { 24, BLITZKRIEG_CUE_VELOCITY_Z, -2244 },
    { 25, BLITZKRIEG_CUE_HIDE_PART, 1 },
    { 26, BLITZKRIEG_CUE_HIDE_PART, 0 },
    { 26, BLITZKRIEG_CUE_HIDE_PART, 2 },
    { 26, BLITZKRIEG_CUE_HIDE_PART, 3 },
    { 26, BLITZKRIEG_CUE_HIDE_PART, 4 },
    { 26, BLITZKRIEG_CUE_HIDE_PART, 6 },
    { 26, BLITZKRIEG_CUE_HIDE_PART, 7 },
    { 26, BLITZKRIEG_CUE_HIDE_PART, 15 },
    { 26, BLITZKRIEG_CUE_HIDE_PART, 16 },
    { 27, BLITZKRIEG_CUE_HIDE_PART, 5 },
    { 27, BLITZKRIEG_CUE_HIDE_PART, 8 },
    { 27, BLITZKRIEG_CUE_HIDE_PART, 9 },
    { 28, BLITZKRIEG_CUE_HIDE_PART, 10 },
    { 28, BLITZKRIEG_CUE_HIDE_PART, 11 },
    { 28, BLITZKRIEG_CUE_HIDE_PART, 14 },
    { 29, BLITZKRIEG_CUE_HIDE_PART, 12 },
    { 29, BLITZKRIEG_CUE_HIDE_PART, 13 },
    { 30, BLITZKRIEG_CUE_END, 0 },
};
