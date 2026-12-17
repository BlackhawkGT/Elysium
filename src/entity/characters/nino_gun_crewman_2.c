#include "callbacks_entity.h"
#include "common_unit_work.h"
#include "effects_small.h"
#include "entity.h"
#include "entity_stats.h"
#include "event_scene.h"
#include "fixed_point.h"
#include "flag_names.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "geetz_wingtip_trail_work.h"
#include "nino_gun_crewman.h"
#include "scalar_types.h"
#include "small_actors.h"
#include "state_tables.h"
#include "struct_copies.h"
#include "player.h"
#include "player_struct.h"
#include "hit_record.h"
#include "game_records.h"
#include "pose.h"
#include "sound_names.h"

/* 0x800EBAAC */
void NinoGunCrewman_JumpOutSmoking(Actor *self)
{
    NinoGunCrewmanData *data = NINO_GUN_CREWMAN_DATA(self);
    int landed;
    if (self->phase == 0) {
        data->status = 0x19;
        self->animation = 1;
        self->velocity.z = 0;
        self->velocity.y = -768;
        self->airborne = 1;
        ENTITY_START_PHASE(self, 1);
    }
    landed = BounceNinoGunCrewman(self, self->rotation.heading);
    if (landed != 0) {
        if (self->subPhase == 0) {
            MovePositionAtHeading(&self->position.coordinates, self->rotation.heading, 0, self->velocity.y, 0);
            self->airborne = 1;
            self->subPhase = 1;
        } else {
            self->airborne = 0;
            self->step = 6;
            ENTITY_RESET_PHASE(self);
        }
    }
    if ((data->downCount & 3) == 0) {
        NinoGunCrewman_SpawnRisingSmoke(self, 0, 8);
    }
    data->downCount++;
}

/* 0x800EC5C8 */
int NinoGunCrewman_TakeHit(Actor *self)
{
    uint32_t hit;
    NinoGunCrewmanData *data;
    EntityStats *stats;
    uint32_t damage;
    uint32_t staggered;
    staggered = 0;
    data = NINO_GUN_CREWMAN_DATA(self);
    hit = data->hit.flags;
    stats = g_entityStats[self->type];
    damage = hit & HIT_DAMAGE;
    if ((data->status & NINO_GUN_CREWMAN_IGNORES_HITS) != 0) {
        return 0;
    }
    if ((damage != 0) && ((hit & (HIT_BODY | HIT_FROM_PLAYER | HIT_KNOCKDOWN)) != 0)) {
        if ((int)(data->damageTaken + damage) >= 32) {
            staggered = 1;
            data->damageTaken = 0;
        } else {
            data->damageTaken += (char)damage;
        }
        PlaySoundAt(SOUND_ENEMY_HIT, &self->position.coordinates);
        if ((hit & HIT_FROM_PLAYER) != 0) {
            if ((hit & HIT_HEAVY) == 0) {
                AdjustReputation(-(uint32_t)stats->hitRadiusData.hitReputationCost);
            } else {
                AdjustReputation(-(uint32_t)stats->reputationCost);
                staggered = 1;
                data->damageTaken = 0;
            }
        }
    }
    return staggered;
}

/* 0x800EC760 */
void NinoGunCrewman_LowerReputation(Actor *self)
{
    SmallEntity *smallEntity;
    int hit = (signed char)self->spawn.settings.spawnSetting4 << 16;
    if (self->state == 2) {
        /* AdjustReputation never reads the second argument, the saved hit flags. */
        ((int (*)())AdjustReputation)(-g_entityStats[self->type]->stunDamage << 12, hit);
        smallEntity = CreateSmallEntity();
        if (smallEntity != 0) {
            smallEntity->flags = ENTITY_ACTIVE;
            smallEntity->type = 0x1b; /* a message trigger */
            smallEntity->variant = 0;
            smallEntity->spawn.values.spawnValue = 0x16;
            smallEntity->spawn.settings.spawnSetting3 = 0x7f;
            smallEntity->extra.gameFlag = -1;
        }
    }
}

/* 0x800EB654 */
void UpdateNinoGunCrewman(Actor *self)
{
    EntityPosition *position;
    NinoGunCrewmanData *data;
    EntityStats *stats;
    int distance3D;
    short sphereCenter[3];
    uint32_t sphereMode;
    self->previousAnimation = self->animation;
    data = NINO_GUN_CREWMAN_DATA(self);
    self->previousPosition = self->position.coordinates;
    SAVE_PREVIOUS_FACING(self);
    self->tint = ENTITY_TINT_NORMAL;
    position = &self->position.coordinates;
    self->wasAirborne = self->airborne;
    self->wasOnEntity = self->onEntity;
    g_ninoGunCrewmanStates[self->state](self);
    if ((self->flags & ENTITY_ACTIVE) != 0) {
        distance3D = GetDistance3D(position, &g_player.position.coordinates);
        if ((data->contact & 8) != 0) {
            if (distance3D > g_drawDistance * 4 || IsOffScreenAndFar(position, 0) != 0) {
                NinoGunCrewman_LowerReputation(self);
                RemoveActor(self);
                return;
            }
        }
        if (self->position.components.y.parts.units > g_drawDistance * 2) {
            NinoGunCrewman_LowerReputation(self);
            RemoveActor(self);
            return;
        }
        if (IsOffScreenAndFar(&self->position.coordinates, 512) != 0) {
            if (--data->offScreenTimer == 0) {
                NinoGunCrewman_LowerReputation(self);
                RemoveActor(self);
                return;
            }
        } else {
            data->offScreenTimer = 30;
        }
        if (self->animation == self->previousAnimation) {
            AdvancePrimaryAnimationFrame(self);
        } else {
            SetPrimaryAnimationFrame(self, self->animation, data->animationFrame);
            data->animationFrame = 0;
        }
        g_poseParts[1].pitch += self->headTurnData.aimPitch;
        g_poseParts[1].heading += self->moveHeading;
        SetOriginalStackRootTransformCaller(0x1F8003B8, ORIGINAL_EVENT_SCENE_ADDRESS, 0); /* original stack */
        UpdateAnimationRootTransform(self);
        data->hit.flags = 0;
        data->hit.x = self->previousPosition.x.parts.units;
        data->hit.z = self->previousPosition.z.parts.units;
        stats = g_entityStats[self->type];
        sphereMode = data->status;
        sphereCenter[0] = self->position.components.x.parts.units;
        sphereCenter[1] = self->position.components.y.parts.units - 100;
        sphereCenter[2] = self->position.components.z.parts.units;
        if ((sphereMode & 4) == 0) {
            if ((sphereMode & 2) == 0) {
                AddHitSphere(sphereCenter, &data->hit,
                             (uint32_t)self->index << 24 |
                                 (HIT_NO_LOCK_ON | HIT_RECORD_ATTACKER_DIRECTION | (HIT_CLASS_OBJECT | 0x10)),
                             HIT_BODY);
            } else {
                AddHitSphere(sphereCenter, &data->hit,
                             (uint32_t)self->index << 24 | (HIT_RECORD_ATTACKER_DIRECTION | 0x200010),
                             stats->contactDamage | HIT_FROM_PLAYER);
            }
        }
        if (*(uint16_t *)&self->state != 2) {
            WriteOriginalStackBeforeShadow(self, 64, 256, 0, 40); /* original stack */
            AddShadow((EntityBody *)self, 64, 256, 0);
            QueueCollisionProbe(self, 1, -1, 0);
            QueueCollisionBody(self);
            return;
        }
        QueueCollisionBody(self);
    }
}
