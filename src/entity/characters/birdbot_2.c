#include "frame_counter.h"
#include "birdbot_update_states.h"
#include "birdbot_movement.h"
#include "birdbot.h"
#include "callbacks_entity.h"
#include "character_functions.h"
#include "effects_small.h"
#include "entity.h"
#include "entity_stats.h"
#include "fixed_point.h"
#include "flag_names.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "menu_data.h"
#include "model_state_views.h"
#include "models_misc.h"
#include "player_views.h"
#include "random.h"
#include "scalar_types.h"
#include "scene_data.h"
#include "scene_entity_functions.h"
#include "state_tables.h"
#include "struct_copies.h"
#include "weapon_functions.h"
#include "world_functions.h"
#include "drache_ships.h"
#include "minimap_runtime_state.h"
#include "player.h"
#include "player_position_words.h"
#include "sera.h"
#include "stage_data.h"
#include "birdbot_actions.h"
#include "wrapped_weapon_updates.h"
#include "life_and_energy.h"
#include "stage_spawn_record_views.h"
#include "birdbot_roof_steps.h"
#include "sound_names.h"
#include "birdbot_dock_scene.h"
#include "entity_animation_functions.h"
#include "spawn_track.h"


/* JP 0x800EBB7C; US 0x800EBA54 */
void Birdbot_TogglePartPair(Actor *self, BirdbotData *data)
{
    uint16_t *parts;
    parts = &g_birdbotBlinkParts[self->variant * 2];
    if ((data->heldModelData.damage.partSet & BIRDBOT_BLINK_SHOW_FIRST) != 0) {
        self->parts[*parts++].display &= ~PART_HIDDEN;
        self->parts[*parts].display |= PART_HIDDEN;
    } else {
        self->parts[*parts++].display |= PART_HIDDEN;
        self->parts[*parts].display &= ~PART_HIDDEN;
    }
    data->heldModelData.damage.partSet ^= BIRDBOT_BLINK_SHOW_FIRST;
}

/* 0x800EB200 */
void Birdbot_DieAndSpawnPilot(Actor *self)
{
    Actor *pilot;
    if (self->step == 0) {
        CountEnemyDefeat();
        pilot = CreateActor();
        if (pilot != 0) {
            pilot->flags = 1;
            pilot->type = 0x2d;
            pilot->subtype = 0;
            pilot->variant = BIRDBOT_DATA(self)->hitReactionData.reaction.pilotSetting | 0x80;
            pilot->spawn.settings.spawnSetting = 0;
            pilot->position = self->position;
            pilot->rotation.heading = self->rotation.heading;
            if (*(signed char *)&self->spawn.settings.spawnSetting4 != 0) {
                UntrackSpawn(self);
                TrackCountingSpawn(pilot, (short)(signed char)self->spawn.settings.spawnSetting4);
            }
        }
        RemoveActor(self);
        return;
    }
    RemoveActor(self);
}

/* 0x800EA720 */
void Birdbot_WaitUntilFreed(Actor *self)
{
    uint32_t random;
    BirdbotData *data = BIRDBOT_DATA(self);
    switch (self->phase) {
        case 0:
            data->moveFlags = 0x4d;
            ENTITY_START_PHASE(self, 1);
        case 1:
            if (*(signed char *)&self->spawn.settings.spawnSetting3 == 0) {
                ENTITY_START_PHASE(self, 2);
                return;
            }
            break;
        case 2:
            self->animation = 26;
            self->acceleration.y = 24;
            g_randomSeed = ((g_randomSeed * 2 + (g_randomSeed >> 31) + 1) ^ RANDOM_SEED_XOR);
            random = g_randomSeed;
            self->velocity.z = -128;
            self->velocity.y = -384 - ((random & 3U) << 4);
            data->nextAction = 1;
            data->moveFlags = 9;
            self->airborne = 1;
            ENTITY_START_PHASE(self, 3);
        case 3:
            MoveEntityLocal((EntityBody *)self, 0, (int)self->velocity.y, (int)self->velocity.z);
            self->velocity.z += 8;
            if (0 <= self->velocity.z) {
                self->velocity.z = 0;
            }
            self->velocity.y += 64;
            if (512 <= self->velocity.y) {
                self->velocity.z = 0;
                self->velocity.y = 512;
                self->animation = 14;
                self->step = 11;
                ENTITY_START_PHASE(self, 2);
            }
    }
}

/* 0x800EB8D4 */
void Birdbot_DefensePlatformC_TakeHitOnCues(Actor *self)
{
    EventScene *scene = &g_eventScene;
    BirdbotData *data;
    data = BIRDBOT_DATA(self);
    BirdbotPilot_BlinkPartsDuringCue(self, data, 408, 440);
    BirdbotPilot_BlinkPartsDuringCue(self, data, 460, 495);
    switch (scene->cueTime) {
        case 215:
            BIRDBOT_DATA(self)->heldModelData.damage.damageTaken = 1;
            self->animation = 4;
            self->previousAnimation = ANIMATION_NONE;
            break;
        case 408:
            self->animation = 5;
            break;
        case 440:
        case 495:
            Birdbot_ShowSecondBlinkPart(self, BIRDBOT_DATA(self));
            break;
        case 514:
            self->animation = 8;
            Birdbot_ShowFirstBlinkPart(self, data);
            break;
    }
}

/* 0x800EA9AC */
int PlaceNextToParentModel(Actor *self, unsigned int reach, int angle)
{
    Model *parent;
    ResidualVector shift;
    parent = &g_models[(signed char)self->spawn.settings.spawnSetting3 - MODEL_FIRST_INDEX];
    if (!(parent->flags & ENTITY_ACTIVE)) {
        return 0;
    }
    if (parent->type != 0x21) {
        return 0;
    }
    if (!(parent->spawnFlags & SPAWN_STAGE_TYPE)) {
        return 0;
    }
    if (reach > 224) {
        reach = 224;
    }
    shift = MakeHeadingVectorXZ(parent->rotation.heading, 576);
    self->position.components.x.parts.units = parent->position.components.x.parts.units + shift.x;
    self->position.components.y.parts.units = parent->position.components.y.parts.units + shift.y;
    self->position.components.z.parts.units = parent->position.components.z.parts.units + shift.z;
    shift = MakeHeadingVectorXZ((short)(parent->rotation.heading + angle), reach);
    self->position.components.x.parts.units += shift.x;
    self->position.components.y.parts.units += (int)reach / 7 + 224;
    self->position.components.z.parts.units += shift.z;
    self->rotation.heading = parent->rotation.heading + angle;
    return 1;
}

/* Each overlay supplies its own part-visibility toggle. */
/* 0x800EDA50 */
void BirdbotPilot_BlinkPartsDuringCue(Actor *self, BirdbotData *data, int startTime, int endTime)
{
    if (g_eventSceneCueTime >= startTime && g_eventSceneCueTime <= endTime &&
        (g_eventSceneCueTime - startTime) % 3 == 0) {
        Birdbot_TogglePartPair(self, data);
    }
}

void BirdbotPilot_GlydesBaseA_BlinkPartsDuringCue(Actor *self, BirdbotData *data, int startTime, int endTime)
{
    if (g_eventSceneCueTime >= startTime && g_eventSceneCueTime <= endTime &&
        (g_eventSceneCueTime - startTime) % 3 == 0) {
        BirdbotPilot_TogglePartPair(self, data);
    }
}

/* 0x800ED294 */
int GlydesBaseEnemy_TakeDamage(Actor *self)
{
    int result = 0;
    GlydesBaseEnemyData *data = GLYDES_BASE_ENEMY_DATA(self);
    uint32_t hit = data->hit;
    int damage = hit & HIT_DAMAGE;
    if ((data->status & GLYDES_BASE_ENEMY_IGNORES_HITS) != 0) {
        return 0;
    }
    if (damage != 0 || (hit & (HIT_BODY | HIT_FROM_PLAYER | HIT_KNOCKDOWN)) != 0) {
        if (--data->hitsLeft == 0 || (hit & 0x4400000) != 0) {
            result = 1;
        }
        self->tint = ENTITY_TINT_FLASH;
        if (AddEntityLife(self, -damage) != 0) {
            result = 2;
            CountEnemyDefeat();
        }
    }
    return result;
}

/* 0x800EB50C */
int Birdbot_TakeDamage(Actor *self)
{
    int result = 0;
    uint32_t hit = BIRDBOT_DATA(self)->hitData.hit.flags;
    int damage = hit & HIT_DAMAGE;
    BirdbotData *data = BIRDBOT_DATA(self);
    if ((data->moveFlags & BIRDBOT_INVULNERABLE) != 0) {
        return 0;
    }
    data->hitReactionData.reaction.hitReaction = 0;
    if (damage != 0 || (hit & HIT_WATER) != 0) {
        PlaySoundAt(SOUND_ENEMY_HIT, &self->position.coordinates);
        if ((signed char)self->airborne == 0) {
            if (data->heldModelData.damage.damageTaken + (uint32_t)damage >= 56) {
                result = 1;
                data->heldModelData.damage.damageTaken = 0;
                data->hitReactionData.reaction.hitReaction = 1;
            } else {
                data->heldModelData.damage.damageTaken += damage;
            }
            if ((hit & 0x2082000) != 0) {
                result = 1;
                data->hitReactionData.reaction.hitReaction = 1;
            }
            if ((hit & 0x4400000) != 0) {
                result = 1;
                data->hitReactionData.reaction.hitReaction = 2;
            }
            if (result != 0 && ((*(signed char *)&self->spawn.settings.spawnSetting) & 0xf) >= 2 &&
                data->heldModelData.damage.partSet == 0) {
                data->heldModelData.damage.partSet = 0xf0;
            }
        }
        self->tint = ENTITY_TINT_FLASH;
        if (AddEntityLife(self, -damage) != 0) {
            result = 2;
        }
    }
    return result;
}

/* 0x800EB640 */
void Birdbot_Variant1_Carried(Actor *self)
{
    int release;
    LongVector velocity;
    EntityBody *player = &g_playerEntity;
    BirdbotData *data = BIRDBOT_DATA(self);
    if (self->phase == 0) {
        if (data->nextAction < 2) {
            self->animation = 22;
        } else {
            self->animation = 21;
            data->nextAction = 2;
        }
        NEXT_RANDOM2();
        data->timer = g_birdbotVariant1CryDelays[(g_randomSeed & 0xf) * 4];
        ENTITY_START_PHASE(self, 1);
    }
    if (--data->timer == 0) {
        PlaySoundAt(SOUND_BIRDBOT_CRY, 0);
        NEXT_RANDOM2();
        data->timer = g_birdbotVariant1CryDelays[(g_randomSeed & 0xf) * 4];
    }
    PlaceLiftedEntity((EntityBody *)self, 0, 0, 0);
    release = GetLiftedEntityRelease(self);
    if (release != 0) {
        if (release == 1) {
            BuildOrientationFromVector(&velocity, 0, -256, -1024);
            self->velocity.x = 0;
            self->velocity.y = (short)velocity.y;
            self->velocity.z = (short)velocity.z;
            data->moveFlags = 0x11;
            PlaySoundAt(0x196, &self->position.coordinates);
        } else {
            self->velocity.y = -512;
            self->velocity.z = -256;
            data->moveFlags = 1;
            PlaySoundAt(0x192, &self->position.coordinates);
        }
        self->acceleration.y = 64;
        self->rotation.heading = player->rotation.heading;
        self->airborne = 1;
        SetEntityPrevPositionToPlayer((EntityBody *)self);
        self->step = 1;
        ENTITY_RESET_PHASE(self);
        BirdbotPilot_FallAfterThrow(self);
    }
}

/* 0x800EA3D4 */
void UpdateBirdbot_NinoRoof_Variant1(Actor *self)
{
    BirdbotData *data;
    EntityStats *stats;
    int moveFlags;
    uint32_t lockOnFlag;
    short hitCenter[3];
    self->previousAnimation = self->animation;
    data = BIRDBOT_DATA(self);
    self->previousPosition = self->position.coordinates;
    SAVE_PREVIOUS_FACING(self);
    self->wasAirborne = self->airborne;
    if (self->life >= 0) {
        self->tint = ENTITY_TINT_NORMAL;
    } else {
        self->tint = 0x190c;
    }
    g_birdbotNinoRoofVariant1States[self->state](self);
    self->wasOnEntity = self->onEntity;
    lockOnFlag = 0;
    if ((self->flags & ENTITY_ACTIVE) != 0) {
        moveFlags = data->moveFlags;
        if ((g_frameCounter & 1) != 0 && data->hitReactionData.reaction.pilotSetting != 0) {
            data->hitReactionData.reaction.pilotSetting--;
        }
        if ((moveFlags & BIRDBOT_STAYS_OFF_SCREEN) == 0) {
            if (IsOffScreenAndFar(&self->position.coordinates, 512) != 0 ||
                self->position.components.y.parts.units > -1536) {
                RemoveActor(self);
                return;
            }
        }
        stats = &g_entityStats[self->type][2];
        if (self->animation == self->previousAnimation) {
            StepPrimaryAnimation(self);
        } else {
            SetPrimaryAnimationFrameAndUpdate(self, self->animation, data->turnSteps);
            data->turnSteps = 0;
        }
        data->hitData.hit.flags = 0;
        data->hitData.hit.x = self->previousPosition.x.parts.units;
        data->hitData.hit.z = self->previousPosition.z.parts.units;
        if ((moveFlags & BIRDBOT_KNOCKED_OVER) == 0) {
            if (moveFlags & BIRDBOT_NO_LOCK_ON) {
                lockOnFlag = HIT_NO_LOCK_ON;
            }
            hitCenter[0] = self->position.components.x.parts.units;
            hitCenter[1] = self->position.components.y.parts.units - 64;
            hitCenter[2] = self->position.components.z.parts.units;
            if ((moveFlags & BIRDBOT_HURTS_ON_TOUCH) == 0) {
                uint32_t hitFlags = lockOnFlag | HIT_CLASS_ENEMY;
                uint32_t hitSource = ((uint32_t)self->index << 24) | hitFlags;
                uint32_t hitStrength = stats->hitStrength << 9 | HIT_RECORD_CONTACT_POINT;
                AddHitSphere(hitCenter, &data->hitData.hit, hitSource | hitStrength | 0xc,
                             stats->contactDamage | HIT_BODY);
            } else {
                AddHitSphere(hitCenter, &data->hitData.hit, self->index << 24 | (HIT_RECORD_CONTACT_POINT | 0x20000c),
                             stats->stunDamage | (HIT_KNOCKDOWN | HIT_FROM_PLAYER));
            }
        }
        AddShadow((EntityBody *)self, 48, 256, 0);
    }
}

/* 0x800FA000, 0x801022D0, 0x80104A30, 0x801055FC, 0x801070A4, 0x801070C8 */
uint8_t g_birdbotVariant1CryDelays[64] = {
    45, 0, 0, 0, 30, 0, 0, 0, 60, 0, 0, 0, 90, 0, 0, 0, 30, 0, 0, 0, 60, 0, 0, 0, 90, 0, 0, 0, 60, 0, 0, 0,
    60, 0, 0, 0, 30, 0, 0, 0, 60, 0, 0, 0, 90, 0, 0, 0, 30, 0, 0, 0, 45, 0, 0, 0, 90, 0, 0, 0, 60, 0, 0, 0,
};

/* 0x8010740C */
ActorFunc g_birdbotNinoRoofVariant1States[3] = {
    Birdbot_NinoRoof_InitVariant1,
    Birdbot_NinoRoof_Variant1_RunStep,
    Birdbot_NinoRoof_DieAndSpawnPilot,
};
