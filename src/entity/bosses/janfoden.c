#include "attached_flame_work.h"
#include "audio_listener.h"
#include "boss_functions.h"
#include "callbacks_entity.h"
#include "common_unit_work.h"
#include "drache_ships.h"
#include "effects_small.h"
#include "entity.h"
#include "entity_allocators.h"
#include "entity_stats.h"
#include "fixed_point.h"
#include "flag_names.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "geetz_wingtip_trail_work.h"
#include "gemeinschaft_janfoden.h"
#include "hit_record.h"
#include "janfoden_combat.h"
#include "libgte.h"
#include "life_and_energy.h"
#include "map_render_state.h"
#include "menu_data.h"
#include "minimap_runtime_state.h"
#include "model_part_transform_views.h"
#include "player.h"
#include "player_position_words.h"
#include "player_record.h"
#include "player_struct.h"
#include "player_views.h"
#include "pose.h"
#include "random.h"
#include "rising_smoke_work_views.h"
#include "scalar_types.h"
#include "scene_data.h"
#include "scene_objects.h"
#include "sera.h"
#include "shop_menu.h"
#include "ps1_libc.h"
#include "sound_names.h"
#include "stage_data.h"
#include "state_tables.h"
#include "struct_copies.h"
#include "weapon_functions.h"
#include "world_functions.h"

/* 0x800F5084 */
void Janfoden_ChargeAtPlayer(Actor *self)
{
    JanfodenData *data = JANFODEN_DATA(self);
    int isPlayerNearJanfodenHome;
    uint32_t heading;
    if (self->phase == 0) {
        data->status = 0x20;
        self->phase++;
        self->animation = g_janfodenAnimations[self->variant][10];
    }
    heading = GetHeadingTo(&g_player.position.coordinates, &self->position.coordinates);
    TurnEntityToward((struct EntityBody *)self, heading, 32);
    MoveEntityLocal((struct EntityBody *)self, 0, 0, -560);
    data->targetHeading = self->rotation.heading;
    isPlayerNearJanfodenHome = IsPlayerNearJanfodenHome(self);
    if (isPlayerNearJanfodenHome == 0) {
        self->step = 0;
        ENTITY_RESET_PHASE(self);
    }
    if ((self->animationPose & 3) == 0) {
        PlaySoundAt(SOUND_JANFODEN_RUN_STEP, &self->position.coordinates);
    }
}

/* 0x800F4F64 */
void Janfoden_WalkTowardPlayer(Actor *self)
{
    JanfodenData *data = JANFODEN_DATA(self);
    EntityPosition *position;
    const EntityPosition *playerPosition;
    int isPlayerNearJanfodenHome;
    uint32_t heading;
    int distanceXZ;
    if (self->phase == 0) {
        data->status = 0;
        self->phase++;
        self->animation = g_janfodenAnimations[self->variant][9];
    }
    position = &self->position.coordinates;
    playerPosition = &g_player.position.coordinates;
    heading = GetHeadingTo(playerPosition, position);
    TurnEntityToward((struct EntityBody *)self, heading, 32);
    MoveEntityLocal((struct EntityBody *)self, 0, 0, -320);
    data->targetHeading = self->rotation.heading;
    isPlayerNearJanfodenHome = IsPlayerNearJanfodenHome(self);
    if (isPlayerNearJanfodenHome == 0) {
        self->step = 0;
        ENTITY_RESET_PHASE(self);
        return;
    }
    distanceXZ = GetDistanceXZ(position, playerPosition);
    if ((int)distanceXZ < 1000) {
        self->step = 4;
        ENTITY_RESET_PHASE(self);
    }
    if ((*(signed char *)&self->animationPose == 9) || (*(signed char *)&self->animationPose == 23)) {
        PlaySoundAt(SOUND_JANFODEN_STEP, position);
    }
}

/* GetDistanceXZ reads only the X and Z units. */
/* 0x800F4B28 */
int IsPlayerNearJanfodenHome(Actor *self)
{
    JanfodenData *data;
    int isNear;
    EntityPosition home = {0}; /* original stack */
    isNear = 0;
    data = JANFODEN_DATA(self);
    home.x.parts.units = data->homeX;
    home.z.parts.units = data->homeZ;
    if (GetDistanceXZ(&home, g_playerPos) < 1800)
        isNear = 1;
    return isNear;
}

/* 0x800F4B64 */
void Janfoden_AimAtPlayer(Actor *self)
{
    JanfodenData *data = (JanfodenData *)&self->data;
    switch (self->phase) {
        case 0:
            data->status = 0;
            self->phase++;
            self->animation = *g_janfodenAnimations[self->variant];
            data->timer = 35;
            break;
        case 1:
            break;
        default:
            return;
    }
    data->targetHeading = (short)(GetHeadingTo(&g_player.position.coordinates, &self->position.coordinates));
    data->timer--;
    if (data->timer == 0) {
        self->step = 2;
        ENTITY_RESET_PHASE(self);
    }
}

/* 0x800F4C24 */
void Janfoden_FireAtPlayer(Actor *self)
{
    PartPosition *part3;
    PartPosition *part4;
    SceneObject *spawnedObject;
    Unit *spawnedUnit;
    int distanceXZ;
    JanfodenData *data = (JanfodenData *)&self->data;
    switch (self->phase) {
        case 0:
            data->status = 0;
            self->phase++;
            distanceXZ = GetDistanceXZ(&self->position.coordinates, &g_player.position.coordinates);
            if (((int)distanceXZ < 1536 || 3584 < (int)distanceXZ) || (rand() & 0xff) < 85) {
                data->attackStep = 0;
                data->shotSound = 0x20b;
                data->shotKind = 0x1e;
            } else {
                data->attackStep = 3;
                data->shotSound = 0x20a;
                data->shotKind = 0x1b;
            }
            self->animation = g_janfodenAnimations[self->variant][g_janfodenAttackSteps[data->attackStep++]];
            data->timer = 10;
            return;
        case 1:
            data->timer--;
            if (data->timer == 0) {
                self->phase++;
                part3 = GetModelPartPosition(self, 3);
                part4 = GetModelPartPosition(self, 4);
                spawnedObject = CreateStageObject();
                if (spawnedObject != 0) {
                    spawnedObject->flags = 1;
                    spawnedObject->spawnFlags |= 2;
                    spawnedObject->type = data->shotKind;
                    spawnedObject->subtype = 0;
                    spawnedObject->variant = 0;
                    spawnedObject->position.components.x.parts.units = (short)((int)part3->x + (int)part4->x >> 1);
                    spawnedObject->position.components.y.parts.units = (short)((int)part3->y + (int)part4->y >> 1);
                    spawnedObject->position.components.z.parts.units = (short)((int)part3->z + (int)part4->z >> 1);
                    spawnedObject->rotation.pitch = 0;
                    spawnedObject->rotation.heading = data->headTurn + self->rotation.heading;
                    spawnedObject->rotation.roll = 0;
                    HOVER_GUSTAFF_LOCK_ON_DATA(spawnedObject)->owner = (EntityBody *)self;
                }
                PlaySoundAt((uint32_t)data->shotSound, &spawnedObject->position.coordinates);
                spawnedUnit = CreateCommonUnit();
                if (spawnedUnit != 0) {
                    spawnedUnit->type = 0;
                    spawnedUnit->flags = 1;
                    spawnedUnit->spawnFlags |= 5;
                    spawnedUnit->variant = 3;
                    spawnedUnit->position.x = (short)((int)part3->x + (int)part4->x >> 1);
                    spawnedUnit->position.y = (short)((int)part3->y + (int)part4->y >> 1);
                    spawnedUnit->position.z = (short)((int)part3->z + (int)part4->z >> 1);
                    spawnedUnit->spawn.values.spawnValue = (NEXT_RANDOM2() & 0xf) + 160;
                    return;
                }
            }
            break;
        case 2:
            if (*(signed char *)&self->animationStatus < 0) {
                self->phase++;
                self->animation = g_janfodenAnimations[self->variant][g_janfodenAttackSteps[data->attackStep++]];
                return;
            }
            break;
        case 3:
            if (*(signed char *)&self->animationStatus < 0) {
                self->phase++;
                self->animation = g_janfodenAnimations[self->variant][g_janfodenAttackSteps[data->attackStep++]];
                return;
            }
            break;
        case 4:
            if (*(signed char *)&self->animationStatus < 0) {
                self->step = 0;
                ENTITY_RESET_PHASE(self);
            }
    }
}

/* 0x800F4A68 */
void Janfoden_WaitForPlayer(Actor *self)
{
    /* Dead code - this stack space is never used. */
    uint8_t unused[16];
    int isPlayerNearJanfodenHome;
    int heading;
    int distanceXZ;
    int nextStep;
    JanfodenData *data = (JanfodenData *)&self->data;
    if (self->phase == 0) {
        data->status = 0;
        self->phase++;
        self->animation = *g_janfodenAnimations[self->variant];
        heading = GetHeadingTo(&g_player.position.coordinates, &self->position.coordinates);
        data->targetHeading = (short)heading;
    }
    if (self->variant == 0 && (isPlayerNearJanfodenHome = IsPlayerNearJanfodenHome(self)) != 0) {
        nextStep = 3;
    } else {
        distanceXZ = GetDistanceXZ(&self->position.coordinates, &g_player.position.coordinates);
        if ((int)distanceXZ >= 6500) {
            return;
        }
        nextStep = 1;
    }
    self->step = nextStep;
    ENTITY_RESET_PHASE(self);
}

/* 0x800F5174 */
void Janfoden_Die(Actor *self)
{
    JanfodenData *data = JANFODEN_DATA(self);
    Model *smoke;
    EntityStats *stats;
    /* Dead code - this stack space is never used. */
    uint8_t unused[8];
    self->tint = ENTITY_TINT_NORMAL;
    switch (self->step) {
        case 0:
            data->status = 2;
            self->step++;
            self->animation = g_janfodenAnimations[self->variant][7];
            return;
        case 1:
            if (*(signed char *)&self->animationStatus < 0) {
                self->step++;
                data->timer = 20;
                return;
            }
            break;
        case 2:
            self->tint = ENTITY_TINT_FLASH;
            if (((uint16_t)data->timer & 1) != 0) {
                self->tint = 0x4214;
            }
            data->timer--;
            if (data->timer == 0) {
                self->step++;
                self->animation = g_janfodenAnimations[self->variant][8];
                data->timer = 30;
                data->status &= 0x7f;
                smoke = CreateCommonModel();
                if (smoke != 0) {
                    smoke->flags = 1;
                    smoke->type = 8;
                    smoke->variant = 0;
                    smoke->spawnFlags |= 2;
                    smoke->position.components.x.parts.units = *(uint16_t *)&self->position.components.x.parts.units;
                    smoke->position.components.y.parts.units = (uint16_t)self->position.components.y.parts.units - 96;
                    smoke->position.components.z.parts.units = *(uint16_t *)&self->position.components.z.parts.units;
                    smoke->spawn.values.spawnValue = 192;
                    smoke->spawn.values.spawnValue2 = 30;
                    return;
                }
            }
            break;
        case 3:
            self->tint = ENTITY_TINT_FLASH;
            if (((uint16_t)data->timer & 1) != 0) {
                self->tint = 0x4214;
            }
            data->timer--;
            if (data->timer == 0) {
                stats = &g_entityStats[self->type][self->variant];
                DropPickups(&self->position.coordinates, stats->dropTable);
                CountEnemyDefeat();
                RemoveActor(self);
            }
    }
}

/* 0x800F4534 */
void UpdateJanfoden(Actor *self)
{
    JanfodenData *data;
    EntityStats *stats;
    int value;
    uint32_t radius;
    void *part2Point;
    SVECTOR localPoint;
    SVECTOR capsuleStart;
    SVECTOR capsuleEnd;

    WorldPoint *position = (WorldPoint *)&self->position;
    self->previousAnimation = self->animation;
    data = (JanfodenData *)&self->data;
    *(WorldPoint *)&self->previousPosition = (*position);
    *(PaddedShortVector *)&self->previousRotation = *(PaddedShortVector *)&self->rotation;
    self->wasAirborne = self->airborne;
    self->wasOnEntity = self->onEntity;
    g_janfodenStates[self->state](self);
    value = ShortestAngleDelta12(self->rotation.heading + *(uint16_t *)&data->headTurn, data->targetHeading);
    if (value >= 0) {
        if (value > 32) {
            value = 32;
        }
    } else if (value < -32) {
        value = -32;
    }
    data->headTurn += value;
    if ((self->flags & ENTITY_ACTIVE) != 0) {
        if (self->animation == self->previousAnimation) {
            AdvancePrimaryAnimationFrame(self);
        } else {
            SetPrimaryAnimationFrame(self, self->animation, 0);
        }
        g_poseParts[1].heading += data->headTurn;
        UpdateAnimationRootTransform(self);
        value = (signed char)data->status;
        stats = g_entityStats[self->type] + self->variant;
        data->hit.flags = 0;
        data->hit.x = self->previousPosition.x.parts.units;
        data->hit.z = self->previousPosition.z.parts.units;
        if ((value & JANFODEN_NO_HIT_CAPSULE) == 0) {
            localPoint.x = 0;
            localPoint.y = -48;
            localPoint.z = 352;
            TransformPointByModelPart(self, 2, &localPoint, &capsuleStart);
            localPoint.y = -24;
            localPoint.z = -544;
            TransformPointByModelPart(self, 2, &localPoint, &capsuleEnd);
            radius = stats->hitRadiusData.hitRadius >> 2;
            AddHitCapsule(&capsuleStart.x, radius, &capsuleEnd.x, radius, &data->hit,
                          (uint32_t)self->index << 24 | (HIT_NO_LOCK_ON | 0x403000), (HIT_BODY | 0x1e));
            localPoint.x = self->position.components.x.parts.units;
            localPoint.y = self->position.components.y.parts.units;
            localPoint.z = self->position.components.z.parts.units;
            AddHitSphere(&localPoint.x, &data->hit,
                         ((uint32_t)self->index << 24) |
                             ((((uint32_t)stats->hitStrength << 9) | ((HIT_BODY | HIT_FROM_PLAYER | HIT_ATTACK) << 2)) &
                              0x00FFFFFF) |
                             ((uint32_t)stats->stunDamage << 2),
                         stats->contactDamage | HIT_BODY);
            part2Point = GetModelPartPosition(self, 2);
            AddHitSphere(part2Point, &data->hit, (uint32_t)self->index << 24 | 0x400005, HIT_BODY);
        }
        AddShadow((struct EntityBody *)self, 384, 256, 0);
    }
}

/* 0x800F481C */
void Janfoden_Init(Actor *self)
{
    int life;
    /* Also counts the spot coordinates used for the units below. */
    uint32_t result;
    const EntityStats *stats;
    JanfodenData *data = (JanfodenData *)&self->data;
    Unit *unit;
    uint16_t *spot;
    result = AttachEntityModelVariant(self, 0);
    if (result == 0) {
        RemoveActor(self);
        return;
    }
    self->animation = *g_janfodenAnimations[self->variant];
    self->previousAnimation = ANIMATION_NONE;
    self->position.components.y.parts.units = GetEntityFloorHeight(self);
    stats = g_entityStats[self->type];
    life = stats[self->variant].life << 4;
    self->maxLife = life;
    self->life = life;
    self->collisionShape = &g_janfodenCollisionShape;
    self->airborne = 0;
    self->onEntity = 0;
    self->mediumDetailDistance = 1024;
    self->lowDetailDistance = 8192;
    ZeroWordRange(&self->data, &self->data.words[7]);
    data->hit.x = self->position.components.x.parts.units;
    data->hit.z = self->position.components.z.parts.units;
    data->hit.flags = 0;
    data->homeX = self->position.components.x.parts.units;
    data->homeZ = self->position.components.z.parts.units;
    switch (self->variant) {
        case 0:
            break;
        case 1:
            self->scale.x = 256;
            self->scale.y = 256;
            self->scale.z = 256;
            break;
    }
    result = 0;
    spot = (uint16_t *)g_janfodenUnitSpots;
    do {
        unit = CreateStageUnit();
        if (unit != 0) {
            unit->flags = 3;
            unit->type = 6;
            unit->spawnFlags |= 6;
            unit->variant = 0;
            unit->phase = 12;
            unit->subPhase = 7;
            unit->spawn.owner = (EntityBody *)self;
            result += 3;
            unit->position.x = *spot++;
            unit->position.y = *spot++;
            unit->position.z = *spot++;
            unit->extra.heading = 2;
        }
    } while (result < 6);
    ENTITY_START_STATE(self, 1);
}

/* 0x800F49EC */
void Janfoden_RunStep(Actor *self)
{
    uint16_t entityFloorHeight;
    JanfodenData *data = JANFODEN_DATA(self);
    self->tint = ENTITY_TINT_NORMAL;
    g_janfodenSteps[self->step](self);
    entityFloorHeight = GetEntityFloorHeight((EntityBody *)self);
    self->position.components.y.parts.units = entityFloorHeight;
    if ((data->status & 2) == 0) {
        Janfoden_TakeHit(self);
    }
}

/* 0x800F53C0 */
uint32_t Janfoden_TakeHit(Actor *self)
{
    int lifeLost;
    int died;
    uint32_t damage;
    damage = JANFODEN_DATA(self)->hit.flags & HIT_DAMAGE;
    if (damage != 0) {
        lifeLost = 0;
        if ((JANFODEN_DATA(self)->hit.flags & (HIT_FROM_PLAYER | HIT_KNOCKDOWN | HIT_ATTACK | HIT_STRENGTH_RESULT)) !=
            0) {
            self->tint = ENTITY_TINT_FLASH;
            lifeLost = damage;
        }
        died = AddEntityLife(self, -lifeLost);
        if (died != 0) {
            ENTITY_START_STATE(self, 2);
            return 0xffffffff;
        }
    }
    return 0;
}

/* 0x80106CD4 */
ActorFunc g_janfodenSteps[5] = {
    Janfoden_WaitForPlayer,    Janfoden_AimAtPlayer,    Janfoden_FireAtPlayer,
    Janfoden_WalkTowardPlayer, Janfoden_ChargeAtPlayer,
};
