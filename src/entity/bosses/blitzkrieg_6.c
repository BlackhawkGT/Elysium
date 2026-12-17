#include "player_struct.h"
#include "blitzkrieg_calls.h"
#include "struct_copies.h"
#include "blitzkrieg.h"
#include "boss_functions.h"
#include "callbacks_entity.h"
#include "drill_bon.h"
#include "entity.h"
#include "entity_helpers.h"
#include "fixed_point.h"
#include "flag_names.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "minimap_runtime_state.h"
#include "model_animation.h"
#include "player.h"
#include "player_position_words.h"
#include "player_record.h"
#include "player_views.h"
#include "random.h"
#include "scalar_types.h"
#include "scene_data.h"
#include "sera.h"
#include "stage_data.h"
#include "weapon_functions.h"
#include "world_functions.h"
#include "sound_names.h"
#include "entity_allocators.h"

/* 0x800F2114 */
void Blitzkrieg_LeapAndDive(Actor *self)
{
    EntityPosition *position;
    uint8_t currentPhase;
    EntityPosition soundPosition;

    switch (self->phase) {
        case 0:
            PlaySoundAt(SOUND_BLITZKRIEG_LEAP_AND_DIVE_START, &self->position.coordinates);
            g_blitzkriegData->motionKind = 3;
            g_blitzkriegData->cueIndex = 0;
            g_blitzkriegData->cueTime = 0;
            currentPhase = self->phase;
            self->flags |= ENTITY_VISIBLE;
            self->turnSpeed = 128;
            self->animation = 17;
            self->position.components.y.value = 0x1d00000;
            self->headPitchData.speedLimit = 0;
            self->velocity.z = 0;
            self->acceleration.z = 0;
            self->velocity.y = 0;
            self->acceleration.y = 0;
            self->phase = currentPhase + 1;
            Blitzkrieg_ApplyMotionCues(self, g_blitzkriegLeapAndDiveCues);
            MoveEntityLocal((struct EntityBody *)self, 0, self->velocity.y, self->velocity.z);
            Blitzkrieg_SpawnShockwave(self, 1, 0);
            PlaySoundAt(SOUND_BLITZKRIEG_SHOCKWAVE, &self->position.coordinates);
            break;
        case 1:
            Blitzkrieg_ApplyMotionCues(self, g_blitzkriegLeapAndDiveCues);
            MoveEntityLocal((struct EntityBody *)self, 0, self->velocity.y, self->velocity.z);
            if ((*(signed char *)&self->animationStatus & ANIMATION_FINISHED) != 0) {
                self->parts[16].display &= ~PART_HIDDEN;
                Blitzkrieg_ChooseStateFromPlayer(self);
                g_blitzkriegData->cloaking = 1;
                g_blitzkriegData->cloakLevel = 240;
                self->flags &= ~ENTITY_VISIBLE;
            }
            if (self->animationFrame == 24) {
                g_workPoint.parts = MakeHeadingVectorXZ(self->rotation.heading, 130);
                Blitzkrieg_SpawnShockwave(self, 0, &g_workPoint.point.x);
                position = &self->position.coordinates;
                StartCameraShakeAt(8192, 768, 256, 7168, position);
                StartVibrationFromPoint(0x201, 0x208b0, 256, 7168, position);
                soundPosition.x.value = position->x.value + (uint32_t)(int32_t)g_workPoint.parts.x * 0x10000;
                soundPosition.y.value = self->position.components.y.value;
                soundPosition.z.value =
                    self->position.components.z.value + (uint32_t)(uint16_t)g_workPoint.parts.z * 0x10000;
                PlaySoundAt(SOUND_BLITZKRIEG_SLAM, &soundPosition);
                return;
            }
            break;
    }
}

/* 0x800F3E54 */
void Blitzkrieg_ThrowAtPlayer(Actor *self)
{
    Model *thrown;
    EntityPosition target;
    PlaySoundAt(SOUND_BLITZKRIEG_THROW, &self->position.coordinates);
    thrown = CreateStageModel();
    if (thrown != 0) {
        thrown->flags = 1;
        thrown->type = 0x53;
        thrown->subtype = 0;
        thrown->variant = (uint8_t)(NEXT_RANDOM2() % 6);
        thrown->statsRow = 0;
        thrown->spawnFlags |= 2;
        thrown->spawn.settings.spawnSetting = g_entityStats[self->type][self->statsRow].shotDamage;
        thrown->position.components.x.value = self->position.components.x.value;
        thrown->position.components.y.value = self->position.components.y.value - 0x1000000;
        thrown->position.components.z.value = self->position.components.z.value;
        if ((self->engineFlags & ENGINE_OUT_OF_VIEW) != 0) {
            NEXT_RANDOM2();
            target.x.value = g_playerEntity.position.components.x.value + ((g_randomSeed & 0x1ff) - 256) * 0x10000;
            target.y.value = g_playerEntity.position.components.y.value + ((g_randomSeed >> 9 & 0x1ff) - 384) * 0x10000;
            target.z.value =
                g_playerEntity.position.components.z.value + ((g_randomSeed >> 18 & 0x1ff) - 256) * 0x10000;
        } else {
            NEXT_RANDOM2();
            target.x.value = g_playerEntity.position.components.x.value + ((g_randomSeed & 0x7f) - 64) * 0x10000;
            target.y.value = g_playerEntity.position.components.y.value + ((g_randomSeed >> 7 & 0x7f) - 192) * 0x10000;
            target.z.value = g_playerEntity.position.components.z.value + ((g_randomSeed >> 14 & 0x7f) - 64) * 0x10000;
        }
        thrown->velocity.y = CalcArcSpeedY(&thrown->position.coordinates, &target, 1040, 20, -1);
        thrown->velocity.z = -1040;
        thrown->acceleration.y = 20;
        thrown->rotation.heading = GetHeadingTo(&target, &self->position.coordinates);
    }
}

BlitzkriegCue g_blitzkriegLeapAndDiveCues[56] = {
    { 0, BLITZKRIEG_CUE_VELOCITY_Y, 0 },      { 0, BLITZKRIEG_CUE_VELOCITY_Z, 0 },
    { 0, BLITZKRIEG_CUE_HIDE_PART, 16 },      { 1, BLITZKRIEG_CUE_SHOW_PART, 0 },
    { 1, BLITZKRIEG_CUE_SHOW_PART, 1 },       { 1, BLITZKRIEG_CUE_SHOW_PART, 3 },
    { 1, BLITZKRIEG_CUE_VELOCITY_Y, -2244 },  { 1, BLITZKRIEG_CUE_VELOCITY_Z, -1236 },
    { 2, BLITZKRIEG_CUE_SHOW_PART, 15 },      { 3, BLITZKRIEG_CUE_VELOCITY_Z, -2252 },
    { 3, BLITZKRIEG_CUE_SHOW_PART, 2 },       { 3, BLITZKRIEG_CUE_SHOW_PART, 4 },
    { 3, BLITZKRIEG_CUE_SHOW_PART, 16 },      { 4, BLITZKRIEG_CUE_VELOCITY_Z, -1245 },
    { 4, BLITZKRIEG_CUE_SHOW_PART, 5 },       { 4, BLITZKRIEG_CUE_SHOW_PART, 7 },
    { 5, BLITZKRIEG_CUE_SHOW_PART, 6 },       { 5, BLITZKRIEG_CUE_SHOW_PART, 8 },
    { 5, BLITZKRIEG_CUE_SHOW_PART, 9 },       { 6, BLITZKRIEG_CUE_VELOCITY_Y, -933 },
    { 6, BLITZKRIEG_CUE_SHOW_PART, 10 },      { 7, BLITZKRIEG_CUE_SHOW_PART, 11 },
    { 8, BLITZKRIEG_CUE_VELOCITY_Y, -729 },   { 8, BLITZKRIEG_CUE_SHOW_PART, 12 },
    { 9, BLITZKRIEG_CUE_SHOW_PART, 13 },      { 10, BLITZKRIEG_CUE_VELOCITY_Y, -442 },
    { 10, BLITZKRIEG_CUE_SHOW_PART, 14 },     { 12, BLITZKRIEG_CUE_VELOCITY_Y, -155 },
    { 12, BLITZKRIEG_CUE_VELOCITY_Z, -917 },  { 15, BLITZKRIEG_CUE_VELOCITY_Y, 98 },
    { 18, BLITZKRIEG_CUE_VELOCITY_Y, 376 },   { 18, BLITZKRIEG_CUE_VELOCITY_Z, -1376 },
    { 20, BLITZKRIEG_CUE_VELOCITY_Y, 507 },   { 20, BLITZKRIEG_CUE_VELOCITY_Z, -1179 },
    { 22, BLITZKRIEG_CUE_VELOCITY_Y, 925 },   { 24, BLITZKRIEG_CUE_VELOCITY_Y, 2203 },
    { 24, BLITZKRIEG_CUE_VELOCITY_Z, -1875 }, { 25, BLITZKRIEG_CUE_VELOCITY_Z, -1236 },
    { 25, BLITZKRIEG_CUE_HIDE_PART, 1 },      { 25, BLITZKRIEG_CUE_HIDE_PART, 2 },
    { 26, BLITZKRIEG_CUE_HIDE_PART, 0 },      { 26, BLITZKRIEG_CUE_HIDE_PART, 15 },
    { 26, BLITZKRIEG_CUE_HIDE_PART, 16 },     { 27, BLITZKRIEG_CUE_HIDE_PART, 4 },
    { 27, BLITZKRIEG_CUE_HIDE_PART, 5 },      { 27, BLITZKRIEG_CUE_HIDE_PART, 6 },
    { 28, BLITZKRIEG_CUE_HIDE_PART, 3 },      { 28, BLITZKRIEG_CUE_HIDE_PART, 7 },
    { 28, BLITZKRIEG_CUE_HIDE_PART, 8 },      { 29, BLITZKRIEG_CUE_HIDE_PART, 9 },
    { 29, BLITZKRIEG_CUE_HIDE_PART, 10 },     { 30, BLITZKRIEG_CUE_HIDE_PART, 11 },
    { 31, BLITZKRIEG_CUE_HIDE_PART, 12 },     { 31, BLITZKRIEG_CUE_HIDE_PART, 13 },
    { 33, BLITZKRIEG_CUE_HIDE_PART, 14 },     { 33, BLITZKRIEG_CUE_END, 0 },
};
