#include "blitzkrieg_calls.h"
#include "blitzkrieg_work.h"
#include "blitzkrieg_spot_tables.h"
#include "struct_copies.h"
#include "audio_state.h"
#include "blitzkrieg.h"
#include "boss_functions.h"
#include "callbacks_entity.h"
#include "entity.h"
#include "entity_helpers.h"
#include "event_scene_views.h"
#include "fixed_point.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "geetz_wingtip_trail_work.h"
#include "player_position_words.h"
#include "player_record.h"
#include "player_views.h"
#include "random.h"
#include "scalar_types.h"
#include "sera.h"
#include "stage_data.h"
#include "state_tables.h"
#include "tanks.h"
#include "weapon_functions.h"
#include "world_functions.h"
#include "sound_names.h"
#include "entity_allocators.h"
#include "main_video_task.h"

/* 0x800F0DFC */
void Blitzkrieg_BurrowIntoGround(Actor *self)
{
    signed char frame;
    EntityPosition soundPosition;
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
            Blitzkrieg_ApplyMotionCues(self, g_blitzkriegBurrowCues);
            MoveEntityLocal((struct EntityBody *)self, 0, self->velocity.y, self->velocity.z);
            break;
        case 1:
            Blitzkrieg_ApplyMotionCues(self, g_blitzkriegBurrowCues);
            MoveEntityLocal((struct EntityBody *)self, 0, self->velocity.y, self->velocity.z);
            frame = self->animationFrame;
            if (frame == 15) {
                g_workPoint.parts = MakeHeadingVectorXZ(self->rotation.heading, 256);
                Blitzkrieg_SpawnShockwave(self, 0, &g_workPoint.point.x);
                soundPosition.x.value =
                    g_player.position.components.x.value + (uint32_t)(g_workPoint.parts.x * 0x10000);
                soundPosition.y.value = g_player.position.components.y.value;
                soundPosition.z.value =
                    g_player.position.components.z.value + (uint32_t)((uint16_t)g_workPoint.parts.z * 0x10000u);
                PlaySoundAt(SOUND_BLITZKRIEG_SLAM, &soundPosition);
            } else if (frame == 22) {
                g_workPoint.parts = MakeHeadingVectorXZ(self->rotation.heading, 160);
                Blitzkrieg_SpawnShockwave(self, 1, &g_workPoint.point.x);
            } else if (frame == 29) {
                g_workPoint.parts = MakeHeadingVectorXZ(self->rotation.heading, 140);
                Blitzkrieg_SpawnShockwave(self, 1, &g_workPoint.point.x);
            }
            if ((*(signed char *)&self->animationStatus & ANIMATION_FINISHED) != 0) {
                self->collisionShape = &g_blitzkriegSmallCollisionShape;
                self->position.components.y.value = (GetEntityFloorHeight(self) + 155) << 16;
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

/* 0x800F0A64 */
void Blitzkrieg_CollapseAndFadeOut(Actor *self)
{
    Model *puff;
    switch (self->phase) {
        case 0:
            self->animation = 0xb;
            PlaySoundAt(SOUND_BLITZKRIEG_DEFEAT, &self->position.coordinates);
            self->phase++;
            break;
        case 1:
            if ((*(signed char *)&self->animationStatus & ANIMATION_FINISHED) != 0) {
                self->animation = 0xc;
                self->phase++;
            }
            break;
        case 2:
            if ((*(signed char *)&self->animationStatus & ANIMATION_FINISHED) != 0) {
                g_blitzkriegData->extra.timer = 30;
                self->phase++;
            }
            break;
        case 3:
            g_blitzkriegData->extra.timer--;
            if (g_blitzkriegData->extra.timer == 0) {
                StartScreenFade(0x1a, 0);
                self->phase++;
            }
            break;
        case 4:
            if (g_screenFadeDirection == 0) {
                ENTITY_START_STATE(self, 3);
            }
            break;
    }
    if ((++self->spawn.settings.spawnSetting2 & 3) == 0) {
        puff = CreateCommonModel();
        if (puff != 0) {
            puff->flags = 1;
            puff->type = 7;
            puff->subtype = 0;
            puff->variant = 0;
            puff->statsRow = 0;
            NEXT_RANDOM2();
            puff->position.components.x.value =
                self->position.components.x.value + ((256 - (g_randomSeed & 0x1ff)) << 16);
            puff->position.components.y.value = self->position.components.y.value - ((g_randomSeed >> 9 & 0xff) << 16);
            puff->position.components.z.value =
                self->position.components.z.value + ((256 - (g_randomSeed >> 17 & 0x1ff)) << 16);
            puff->spawn.values.spawnValue = 256;
        }
    }
}

BlitzkriegCue g_blitzkriegBurrowCues[30] = {
    { 0, BLITZKRIEG_CUE_VELOCITY_Y, 0 },      { 0, BLITZKRIEG_CUE_VELOCITY_Z, 0 },
    { 5, BLITZKRIEG_CUE_VELOCITY_Z, -1114 },  { 6, BLITZKRIEG_CUE_VELOCITY_Z, -3473 },
    { 8, BLITZKRIEG_CUE_VELOCITY_Y, -1294 },  { 9, BLITZKRIEG_CUE_VELOCITY_Y, 770 },
    { 10, BLITZKRIEG_CUE_VELOCITY_Y, 417 },   { 10, BLITZKRIEG_CUE_VELOCITY_Z, -1916 },
    { 11, BLITZKRIEG_CUE_VELOCITY_Z, -212 },  { 19, BLITZKRIEG_CUE_VELOCITY_Z, -892 },
    { 20, BLITZKRIEG_CUE_VELOCITY_Z, -1449 }, { 23, BLITZKRIEG_CUE_HIDE_PART, 1 },
    { 24, BLITZKRIEG_CUE_HIDE_PART, 6 },      { 24, BLITZKRIEG_CUE_HIDE_PART, 7 },
    { 25, BLITZKRIEG_CUE_HIDE_PART, 4 },      { 25, BLITZKRIEG_CUE_HIDE_PART, 8 },
    { 25, BLITZKRIEG_CUE_HIDE_PART, 9 },      { 25, BLITZKRIEG_CUE_HIDE_PART, 10 },
    { 25, BLITZKRIEG_CUE_HIDE_PART, 11 },     { 26, BLITZKRIEG_CUE_HIDE_PART, 2 },
    { 26, BLITZKRIEG_CUE_HIDE_PART, 3 },      { 26, BLITZKRIEG_CUE_HIDE_PART, 12 },
    { 27, BLITZKRIEG_CUE_VELOCITY_Y, 0 },     { 27, BLITZKRIEG_CUE_HIDE_PART, 13 },
    { 27, BLITZKRIEG_CUE_HIDE_PART, 15 },     { 28, BLITZKRIEG_CUE_HIDE_PART, 0 },
    { 28, BLITZKRIEG_CUE_HIDE_PART, 5 },      { 30, BLITZKRIEG_CUE_VELOCITY_Z, 0 },
    { 30, BLITZKRIEG_CUE_HIDE_PART, 14 },     { 30, BLITZKRIEG_CUE_END, 0 },
};

CollisionShape g_blitzkriegSmallCollisionShape = { -128, 128, -315, -155, -128, 128 };

/* 0x800F360C */
void Blitzkrieg_ApplyMotionCues(Actor *self, BlitzkriegCue *cues)
{
    BlitzkriegCue *cue;
    uint8_t action;
    cue = cues + g_blitzkriegData->cueIndex;
    if (cue->time == g_blitzkriegData->cueTime) {
        do {
            action = cue->action;
            switch (action) {
                case BLITZKRIEG_CUE_VELOCITY_Y:
                    self->velocity.y = cue->value;
                    break;
                case BLITZKRIEG_CUE_VELOCITY_Z:
                    self->velocity.z = cue->value;
                    break;
                case BLITZKRIEG_CUE_ACCELERATION_Y:
                    self->acceleration.y = cue->value;
                    break;
                case BLITZKRIEG_CUE_SHOW_PART:
                    self->parts[cue->value].display &= ~PART_HIDDEN;
                    break;
                case BLITZKRIEG_CUE_HIDE_PART:
                    self->parts[cue->value].display |= PART_HIDDEN;
                    break;
                case BLITZKRIEG_CUE_END:
                default:
                    return;
            }
            cue++;
            g_blitzkriegData->cueIndex++;
        } while (cue->time == g_blitzkriegData->cueTime);
    }
    g_blitzkriegData->cueTime++;
}
