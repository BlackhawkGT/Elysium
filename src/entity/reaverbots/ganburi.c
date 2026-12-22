#include "callbacks_entity.h"
#include "drache_ships.h"
#include "effects_small.h"
#include "entity.h"
#include "entity_allocators.h"
#include "entity_animation_functions.h"
#include "entity_model_parts.h"
#include "entity_stats.h"
#include "fixed_point.h"
#include "flag_names.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "ganburi.h"
#include "ganburi_callbacks.h"
#include "hit_record.h"
#include "life_and_energy.h"
#include "menu_data.h"
#include "minimap_runtime_state.h"
#include "model_state_views.h"
#include "models_props.h"
#include "player.h"
#include "player_hit_views.h"
#include "player_position_words.h"
#include "player_record.h"
#include "player_views.h"
#include "reaverbot_functions.h"
#include "reaverbots_small.h"
#include "scalar_types.h"
#include "scene_data.h"
#include "scene_spawn_helpers.h"
#include "sera.h"
#include "shop_menu.h"
#include "sound_names.h"
#include "stage_data.h"
#include "stage_spawn_record_views.h"
#include "struct_copies.h"
#include "weapon_functions.h"
#include "world_functions.h"
#include "wrapped_weapon_updates.h"

/* 0x800EFD9C */
void Ganburi_Init(Actor *self)
{
    unsigned int i;
    Unit *unit;
    uint8_t *unitRecord;
    uint16_t *positions;
    GanburiData *data;
    data = GANBURI_DATA(self);
    if (AttachEntityModelDefault(self) == 0) {
        ENTITY_START_STATE(self, 3);
        return;
    }
    self->animation = 0;
    self->previousAnimation = ANIMATION_NONE;
    self->mediumDetailDistance = 768;
    self->collisionShape = &g_ganburiCollisionShape;
    self->airborne = 0;
    self->onEntity = 0;
    ZeroWordRange(&self->data.words[1], &self->data.words[7]);
    data->hit.x = self->position.components.x.parts.units;
    data->hit.z = self->position.components.z.parts.units;
    data->hit.flags = 0;
    data->restY = self->position.components.y.parts.units - 256;
    data->limbs = 0xf;
    ENTITY_START_STATE(self, 1);
    i = (signed char)self->spawn.settings.spawnSetting;
    if ((i & 0x80) != 0) {
        SetGameFlag(g_ganburiAliveFlags[i & 0x7f]);
    }
    i = 0;
    unitRecord = (uint8_t *)data;
    positions = (uint16_t *)g_ganburiUnitPositions;
    do {
        unit = CreateStageUnit();
        if (unit != 0) {
            unit->flags = 1;
            unit->type = 6;
            unit->spawnFlags |= 6;
            unit->variant = 2;
            unit->phase = 8;
            unit->subPhase = 3;
            unit->spawn.owner = (EntityBody *)self;
            unit->position.x = *positions++;
            unit->position.y = *positions++;
            unit->position.z = *positions++;
            unit->extra.part = 0;
            *(Unit **)(unitRecord + offsetof(GanburiData, units)) = unit;
        }
        unitRecord += sizeof(Unit *);
    } while (++i < 2);
}

/* 0x800EFF9C */
void Ganburi_WaitForPlayer(Actor *self)
{
    int distance;
    GanburiData *data = GANBURI_DATA(self);
    switch (self->phase) {
        case 0:
            data->flags = 0;
            ENTITY_START_PHASE(self, 1);
            self->animation = 0;
        case 1:
            distance = GetDistanceXZ(&self->position.coordinates, &g_player.position.coordinates);
            if (distance < 512) {
                self->step = 1;
                ENTITY_RESET_PHASE(self);
            }
    }
}

/* 0x800F01BC */
void Ganburi_FinishTakingBackLimbs(Actor *self)
{
    GanburiData *data = GANBURI_DATA(self);
    switch (self->phase) {
        case 0:
            data->flags = 0;
            ENTITY_START_PHASE(self, 1);
        case 1:
            if ((signed char)self->animationStatus < 0) {
                self->step = 0;
                ENTITY_RESET_PHASE(self);
            }
    }
}

/* 0x800F020C */
void Ganburi_Die(Actor *self)
{
    int step;
    Model *deathEffect;
    GanburiData *data = GANBURI_DATA(self);
    step = self->step;
    self->tint = ENTITY_TINT_FLASH;
    switch (step) {
        case 0:
            data->flags = 1;
            self->animation = 3;
            self->step++;
            data->units[0]->step = 1;
            break;
        case 1:
            self->step = step + 1;
            self->velocity.x = 0;
            self->velocity.y = 0;
            self->velocity.z = 0;
            data->deathTimerData.deathTimer = 40;
            deathEffect = CreateCommonModel();
            if (deathEffect != 0) {
                deathEffect->flags = 1;
                deathEffect->type = 8;
                deathEffect->variant = 0;
                deathEffect->spawnFlags |= 2;
                deathEffect->position.components.x.parts.units = self->position.components.x.parts.units;
                deathEffect->position.components.y.parts.units = self->position.components.y.parts.units - 256;
                deathEffect->position.components.z.parts.units = self->position.components.z.parts.units;
                deathEffect->spawn.values.spawnValue = 0x80;
                deathEffect->spawn.values.spawnValue2 = data->deathTimerData.deathTimer;
            }
        case 2:
            if ((data->deathTimerData.deathTimer & 1) != 0) {
                self->tint = 0x4214;
            }
            data->deathTimerData.deathTimer--;
            if (data->deathTimerData.deathTimer == 0) {
                CountEnemyDefeat();
                DropPickups(&self->position.coordinates, (uint32_t)g_entityStats[self->type]->dropTable);
                ENTITY_START_STATE(self, 3);
                return;
            }
            break;
    }
}

/* 0x800EFC18 */
void UpdateGanburi(Actor *self)
{
    GanburiData *data = GANBURI_DATA(self);
    /* Dead code - this stack space is never used. */
    uint8_t unused[24];
    EntityStats *stats;
    PartPosition *partPosition;
    uint32_t hitFlags;
    uint32_t strengthFlags;
    self->previousAnimation = self->animation;
    self->previousPosition = self->position.coordinates;
    SAVE_PREVIOUS_FACING(self);
    self->wasAirborne = self->airborne;
    self->wasOnEntity = self->onEntity;
    g_ganburiStates[self->state](self);
    if ((self->flags & ENTITY_ACTIVE) != 0) {
        if (self->animation == self->previousAnimation) {
            StepPrimaryAnimation(self);
        } else {
            SetPrimaryAnimationFrameAndUpdate(self, (uint32_t)self->animation, 0);
        }
        stats = g_entityStats[self->type];
        data->hit.flags = 0;
        data->hit.x = self->previousPosition.x.parts.units;
        data->hit.z = self->previousPosition.z.parts.units;
        if ((data->flags & 1) == 0) {
            partPosition = GetModelPartPosition(self, 0);
            hitFlags = (uint32_t)self->index << 24;
            strengthFlags = (uint32_t)stats->hitStrength << 9;
            strengthFlags |= HIT_COMPARE_STRENGTH | HIT_NO_LOCK_ON | HIT_CLASS_ENEMY;
            hitFlags |= strengthFlags;
            hitFlags |= 0x25;
            AddHitSphere(&partPosition->x, &data->hit, hitFlags, stats->contactDamage | HIT_ARMOR);
        }
        AddShadow((struct EntityBody *)self, 120, 256, 0);
    }
}

/* 0x800EFF14 */
void Ganburi_RunStep(Actor *self)
{
    GanburiData *data = GANBURI_DATA(self);
    int bob;
    self->tint = ENTITY_TINT_NORMAL;
    bob = (uint8_t)(data->bobAngle += 4);
    bob = (short)*(rcossin_tbl + bob * 32 + 1) * 0x14 >> 12;
    self->position.components.y.parts.units = bob + data->restY;
    g_ganburiSteps[self->step](self);
}

/* 0x800F0014 */
void Ganburi_LaunchLimbs(Actor *self)
{
    Model *limb;
    GanburiData *data = GANBURI_DATA(self);
    int i;
    switch (self->phase) {
        case 0:
            data->flags = 0;
            ENTITY_START_PHASE(self, 1);
            self->animation = 1;
        case 1:
            if ((signed char)self->animationStatus < 0) {
                ENTITY_START_PHASE(self, 2);
                data->limbsReadyToReturn = 0;
                data->limbsSeen = 0;
                for (i = 0; i < 4; i++) {
                    if ((data->limbs & (1 << i)) != 0) {
                        self->parts[i + 1].display = (signed char)self->parts[i + 1].display | PART_HIDDEN;
                        limb = CreateStageModel();
                        if (limb != 0) {
                            limb->flags = 1;
                            limb->type = 0x4f;
                            limb->subtype = 0;
                            limb->variant = i;
                            GANBURI_LIMB_DATA(limb)->body = self;
                        }
                    }
                }
                PlaySoundAt(SOUND_GANBURI_LAUNCH_LIMBS, &self->position.coordinates);
            }
            break;
        case 2:
            i = data->limbs;
            if (i == 0) {
                ENTITY_START_STATE(self, 2);
                return;
            }
            if (i == data->limbsSeen) {
                self->step = 2;
                ENTITY_RESET_PHASE(self);
                self->animation = 2;
                PlaySoundAt(SOUND_GANBURI_LIMBS_RETURN, &self->position.coordinates);
                for (i = 0; i < 4; i++) {
                    if ((data->limbs & (1 << i)) != 0) {
                        self->parts[i + 1].display &= ~PART_HIDDEN;
                    }
                }
            }
            break;
    }
}

/* 0x800F038C */
void Ganburi_Despawn(Actor *self)
{
    int spawnFlag = (signed char)self->spawn.settings.spawnSetting;
    if ((spawnFlag & 0x80) != 0) {
        ClearGameFlag(g_ganburiAliveFlags[spawnFlag & 0x7f]);
    }
    RemoveActor(self);
}
