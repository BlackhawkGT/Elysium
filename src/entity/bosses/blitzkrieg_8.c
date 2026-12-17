#include "blitzkrieg_calls.h"
#include "blitzkrieg_work.h"
#include "blitzkrieg_spot_tables.h"
#include "struct_copies.h"
#include "blitzkrieg.h"
#include "boss_functions.h"
#include "callbacks_entity.h"
#include "effects_small.h"
#include "entity.h"
#include "entity_helpers.h"
#include "fixed_point.h"
#include "flag_names.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "minimap_runtime_state.h"
#include "player.h"
#include "player_position_words.h"
#include "player_record.h"
#include "player_views.h"
#include "random.h"
#include "scalar_types.h"
#include "scene_data.h"
#include "shop_menu.h"
#include "stage_data.h"
#include "weapon_functions.h"
#include "world_functions.h"
#include "entity_stats.h"
#include "sound_names.h"
#include "entity_allocators.h"
#include "main_video_task.h"
#include "math_macros.h"

/* ABS evaluates its argument twice, so the turn call runs twice. */
/* 0x800EFEA4 */
void Blitzkrieg_TurnTowardPlayer(Actor *self)
{
    uint8_t currentPhase;
    int playerNear;
    currentPhase = self->phase;
    switch (currentPhase) {
        case 0:
            PlaySoundAt(SOUND_BLITZKRIEG_TURN_START, &self->position.coordinates);
            self->animation = 0;
            g_blitzkriegData->statusData.status &= ~BLITZKRIEG_HIT;
            self->phase++;
        case 1:
            if (ABS(TurnEntityToward((struct EntityBody *)self, g_blitzkriegData->headingToPlayer, self->turnSpeed)) <=
                self->turnSpeed) {
                self->phase++;
            }
            break;
        case 2:
            self->rotation.heading = g_blitzkriegData->headingToPlayer;
            if (g_blitzkriegData->playerDistance >= 3584) {
                self->step = 2;
                ENTITY_RESET_PHASE(self);
            } else {
                self->step = 3;
                ENTITY_RESET_PHASE(self);
            }
            break;
    }
    if ((((g_blitzkriegData->statusData.status & BLITZKRIEG_HIT) != 0) ||
         (playerNear = Blitzkrieg_IsPlayerNearOrOffFloor(self), playerNear != 0)) &&
        (g_blitzkriegData->statusData.status = g_blitzkriegData->statusData.status & ~BLITZKRIEG_HIT,
         (g_blitzkriegData->statusData.status & 4) != 0)) {
        self->step = 4;
        ENTITY_RESET_PHASE(self);
    }
}

/* 0x800F2B28 */
void Blitzkrieg_ExplodeAndFadeToWhite(Actor *self)
{
    Model *model;
    SmallEntity *smallEntity;
    int32_t xOffset;
    int32_t zOffset;
    switch (self->phase) {
        case 0:
            self->flags &= ~ENTITY_VISIBLE;
            PlaySoundAt(SOUND_BLITZKRIEG_DEFEAT, &self->position.coordinates);
            smallEntity = CreateSmallEntity();
            if (smallEntity != 0) {
                smallEntity->flags = 1;
                smallEntity->type = 0x18;
                smallEntity->subtype = 0;
                smallEntity->variant = 0x7c;
                smallEntity->statsRow = 0;
                smallEntity->spawn.values.spawnValue = 0x7fff;
            }
            model = CreateCommonModel();
            if (model != 0) {
                model->flags = 1;
                model->type = 7;
                model->subtype = 0;
                model->variant = 0;
                model->statsRow = 0;
                model->position.components.x.value = self->position.components.x.value;
                model->position.components.y.value = 0;
                model->position.components.z.value = self->position.components.z.value;
                model->spawn.values.spawnValue = 256;
            }
            Blitzkrieg_SpawnShockwave(self, 2, 0);
            g_blitzkriegData->extra.timer = 60;
            self->phase++;
            break;
        case 1:
            g_blitzkriegData->extra.timer--;
            if (g_blitzkriegData->extra.timer == 0) {
                StartScreenFade(FADE_OUT_TO_WHITE, 0);
                self->phase++;
            }
            if ((g_blitzkriegData->extra.timer & 7) == 0) {
                model = CreateCommonModel();
                if (model != 0) {
                    model->flags = 1;
                    model->type = 7;
                    model->subtype = 0;
                    model->variant = 0;
                    model->statsRow = 0;
                    NEXT_RANDOM2();
                    xOffset = (g_randomSeed & 0xff) - 128;
                    model->position.components.x.value = self->position.components.x.value - xOffset;
                    model->position.components.y.value = 0;
                    zOffset = (int32_t)((g_randomSeed >> 8) & 0xffu) - 128;
                    model->position.components.z.value =
                        (int32_t)((uint32_t)self->position.components.z.value - (uint32_t)zOffset);
                    model->spawn.values.spawnValue = 256;
                }
                g_workPoint.parts = MakeHeadingVectorXZ(g_randomSeed >> 16 & 0xfff, 128);
                Blitzkrieg_SpawnShockwave(self, 2, &g_workPoint.point.x);
                return;
            }
            break;
        case 2:
            if (g_screenFadeDirection == 0) {
                ENTITY_START_STATE(self, 3);
                return;
            }
            break;
    }
}

/* 0x800F3748 */
uint32_t Blitzkrieg_TakeDamage(Actor *self)
{
    int damage;
    uint32_t allHits;
    int i;
    BlitzkriegData *data = g_blitzkriegData;
    damage = data->mainHit.flags & HIT_DAMAGE;
    data->statusData.status &= ~BLITZKRIEG_STAGGER_HIT;
    allHits = data->mainHit.flags | data->chainHits[0].flags | data->chainHits[1].flags | data->chainHits[2].flags;
    for (i = 0; i < 3; i++) {
        if ((uint32_t)damage < (data->chainHits[i].flags & HIT_DAMAGE)) {
            damage = data->chainHits[i].flags & HIT_DAMAGE;
        }
    }
    if ((allHits & 0x1d0000) != 0 && damage != 0) {
        self->tint = ENTITY_TINT_FLASH;
        PlaySoundAt(SOUND_ENEMY_HIT, &self->position.coordinates);
        if ((g_blitzkriegData->statusData.status & BLITZKRIEG_INVULNERABLE) == 0) {
            if (AddEntityLife(self, -damage) != 0) {
                return -1;
            }
            if (damage >= (g_entityStats[self->type] + self->statsRow)->typeValues.blitzkrieg.staggerDamage * 2) {
                if ((g_blitzkriegData->statusData.status & BLITZKRIEG_CANNOT_STAGGER) == 0) {
                    g_blitzkriegData->statusData.status |= BLITZKRIEG_STAGGER_HIT;
                }
            }
        }
        return 1;
    }
    return 0;
}
