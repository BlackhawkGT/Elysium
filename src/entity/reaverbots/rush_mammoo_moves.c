#include "actor_animation_status.h"
#include "audio_state.h"
#include "callbacks_entity.h"
#include "effects_small.h"
#include "entity.h"
#include "entity_allocators.h"
#include "entity_animation_functions.h"
#include "entity_model_parts.h"
#include "entity_stats.h"
#include "event_scene.h"
#include "fading_flicker_burst.h"
#include "fixed_point.h"
#include "flag_names.h"
#include "frame_counter.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "geetz_wingtip_trail_work.h"
#include "mammoo.h"
#include "mammoo_combat.h"
#include "model_animation.h"
#include "model_part_group.h"
#include "model_part_transform_views.h"
#include "models_misc.h"
#include "player.h"
#include "player_position_words.h"
#include "player_views.h"
#include "random.h"
#include "reaverbot_functions.h"
#include "rush_mammoo_collision.h"
#include "rush_mammoo_debris_spots.h"
#include "rush_mammoo_reactions.h"
#include "scalar_types.h"
#include "sera.h"
#include "sound_names.h"
#include "state_tables.h"
#include "weapon_functions.h"
#include "world_functions.h"
#include "world_units.h"
#include "wrapped_weapon_updates.h"
#include "zimmerman_variant1_steps.h"

void RushMammoo_PickRandomStep(Actor *self);

/* 0x800FCD64 */
EntityPosition g_rushMammooArenaCenter = {
    { WORLD_UNITS(512) },
    { -WORLD_UNITS(401) },
    { WORLD_UNITS(4608) },
};

/* 0x800F3828 */
int RushMammoo_TakeDamage(Actor *self)
{
    RushMammooData *data = RUSH_MAMMOO_DATA(self);
    uint32_t flags;
    uint32_t bodyDamage;
    uint32_t weakSpotDamage;
    short partTint;
    flags = data->status & ~8u;
    data->status = flags;
    bodyDamage = data->hit.flags & HIT_DAMAGE;
    weakSpotDamage = data->weakSpotHits->hit.flags & HIT_DAMAGE;
    if (((data->hit.flags | data->weakSpotHits->hit.flags) & (HIT_FROM_PLAYER | HIT_KNOCKDOWN)) != 0 &&
        (bodyDamage != 0 || weakSpotDamage != 0)) {
        data->status = flags | 0x20;
        if (weakSpotDamage != 0) {
            self->tint = 0;
            GetModelPartPosition(self, 1)->blend = 0x1f;
            GetModelPartPosition(self, 2)->blend = 0x1f;
            GetModelPartPosition(self, 3)->blend = 0x1f;
            GetModelPartPosition(self, 12)->blend = 0x1f;
            GetModelPartPosition(self, 13)->blend = 0x1f;
            partTint = bodyDamage != 0 ? ENTITY_TINT_FLASH : ENTITY_TINT_NORMAL;
            GetModelPartPosition(self, 0)->blend = partTint;
            GetModelPartPosition(self, 4)->blend = partTint;
            GetModelPartPosition(self, 5)->blend = partTint;
            GetModelPartPosition(self, 6)->blend = partTint;
            GetModelPartPosition(self, 7)->blend = partTint;
            GetModelPartPosition(self, 8)->blend = partTint;
            GetModelPartPosition(self, 9)->blend = partTint;
            GetModelPartPosition(self, 10)->blend = partTint;
            GetModelPartPosition(self, 11)->blend = partTint;
        } else {
            self->tint = ENTITY_TINT_FLASH;
        }
        PlaySoundAt(SOUND_ENEMY_HIT, &self->position.coordinates);
        if ((data->status & RUSH_MAMMOO_KNOCKED_DOWN) == 0) {
            if ((data->status & RUSH_MAMMOO_STUNNED) == 0) {
                data->weakSpotHits->staggerBuildup += (short)((bodyDamage + weakSpotDamage) * 16);
            }
            if (AddEntityLife(self, -(int)(bodyDamage + (weakSpotDamage << 1))) != 0) {
                return -1;
            }
        }
        return 1;
    }
    return 0;
}

/* 0x800F1D2C */
void RushMammoo_Wander(Actor *self)
{
    signed char choices[32] = { 0, 0, 0, 0, 0, 0, 0, 0, 1, 1, 1, 1, 1, 1, 1, 2,
                                2, 2, 2, 2, 2, 2, 3, 3, 4, 4, 4, 4, 4, 4, 4, 4 };
    uint32_t random;
    uint32_t flags;
    RushMammooData *data = (RushMammooData *)&self->data;
    switch (self->phase) {
        case 0:
            data->timer = 0;
            self->velocity.z = -256;
            self->animation = 15;
            self->turnSpeed = (NEXT_RANDOM2() & 1) != 0 ? 24 : -24;
            self->phase++;
        case 1:
            if (++data->timer == 15) {
                data->timer = 0;
                random = NEXT_RANDOM2();
                if ((random & 1) == 0) {
                    switch (choices[random >> 1 & 0x1f]) {
                        case 0:
                            self->turnSpeed = 0;
                            break;
                        case 1:
                            self->turnSpeed = 24;
                            break;
                        case 2:
                            self->turnSpeed = -24;
                            break;
                        case 3:
                            self->step = 0;
                            ENTITY_RESET_PHASE(self);
                            break;
                        case 4:
                            self->step = 1;
                            ENTITY_RESET_PHASE(self);
                            break;
                    }
                }
            }
            flags = data->status;
            if ((flags & RUSH_MAMMOO_OUTSIDE_ARENA) != 0) {
                self->turnSpeed = 24;
                self->velocity.z = 0;
                data->goalHeading = (short)GetHeadingTo(&g_rushMammooArenaCenter, &self->position.coordinates);
                self->animation = 8;
                self->step = 5;
                ENTITY_RESET_PHASE(self);
            } else if ((flags & RUSH_MAMMOO_PLAYER_AHEAD) != 0 && data->playerDistanceData.playerDistance < 2048) {
                self->step = 1;
                ENTITY_RESET_PHASE(self);
            }
            self->rotation.heading += self->pitchSpeed;
            break;
    }
    MoveEntityLocal((struct EntityBody *)self, 0, self->velocity.y, self->velocity.z);
    RushMammoo_StickToFloor(self, 2);
}

/* 0x800F23BC */
void RushMammoo_ShortCharge(Actor *self)
{
    RushMammooData *data = (RushMammooData *)&self->data;
    switch ((uint8_t)self->phase) {
        case 0:
            data->timer = 0;
            self->animation = 28;
            self->velocity.z = -1440;
            self->phase++;
            break;
        case 1:
            data->timer++;
            if (data->timer >= 4) {
                self->animation = 3;
                self->phase++;
            }
            break;
        case 2:
            if ((ACTOR_ANIMATION_STATUS(self) & ANIMATION_FINISHED) != 0) {
                self->animation = 4;
                self->velocity.z = 0;
                self->phase++;
            }
            break;
        case 3:
            if ((ACTOR_ANIMATION_STATUS(self) & ANIMATION_FINISHED) != 0) {
                self->animation = 0;
                self->phase++;
            }
            break;
        case 4:
            if ((ACTOR_ANIMATION_STATUS(self) & ANIMATION_FINISHED) != 0) {
                data->status &= ~0x30u;
                self->velocity.z = 0;
                self->step = 5;
                ENTITY_RESET_PHASE(self);
            }
    }
    MoveEntityLocal((struct EntityBody *)self, 0, (int)self->velocity.y, (int)self->velocity.z);
    RushMammoo_StickToFloor(self, 2);
}

/* 0x800F17E8 */
void RushMammoo_WaitRandomTime(Actor *self)
{
    RushMammooData *data = RUSH_MAMMOO_DATA(self);
    switch (self->phase) {
        case 0:
            data->timer = (NEXT_RANDOM2() & 0x3f) + 16;
            self->animation = 0;
            self->phase++;
            break;
        case 1:
            if (--data->timer == 0) {
                if ((data->status & RUSH_MAMMOO_PLAYER_AHEAD) != 0) {
                    self->step = 1;
                } else {
                    self->step = 4;
                }
                ENTITY_RESET_PHASE(self);
            }
            break;
    }
}

/* 0x800F257C */
void RushMammoo_ChooseAttackByDistance(Actor *self)
{
    if (RUSH_MAMMOO_DATA(self)->playerDistanceData.playerDistance > 2560) {
        self->step = 6;
        ENTITY_RESET_PHASE(self);
        return;
    }
    NEXT_RANDOM2();
    if ((g_randomSeed & 1) != 0) {
        self->step = 12;
        ENTITY_RESET_PHASE(self);
        return;
    }
    self->step = 11;
    ENTITY_RESET_PHASE(self);
}

/* 0x800F4278 */
void RushMammoo_SpawnBeam(Actor *self)
{
    SceneObject *beam;
    beam = CreateStageObject();
    if (beam != 0) {
        beam->flags = 1;
        beam->type = 0x14;
        beam->subtype = 1;
        beam->variant = 0;
        beam->statsRow = 0;
        beam->spawnFlags |= 2;
        beam->position.components.x.value = self->position.components.x.value;
        beam->position.components.y.value = self->position.components.y.value;
        beam->position.components.z.value = self->position.components.z.value;
    }
}

/* 0x800F22A4 */
void RushMammoo_RecoilFromWall(Actor *self)
{
    uint8_t currentPhase;
    currentPhase = self->phase;
    switch (currentPhase) {
        case 0:
            self->animation = 5;
            self->velocity.z = 512;
        case 1:
            if ((signed char)self->animationPose < 4) {
                MoveEntityLocal((struct EntityBody *)self, 0, (int)self->velocity.y, (int)self->velocity.z);
            }
            if (((signed char)self->animationStatus & ANIMATION_FINISHED) != 0) {
                self->animation = 0;
                self->velocity.z = 0;
                self->phase++;
            }
            break;
        case 2:
            if (((signed char)self->animationStatus & ANIMATION_FINISHED) != 0) {
                NEXT_RANDOM2();
                if ((g_randomSeed & 3) == 0) {
                    self->step = 5;
                } else {
                    self->step = 2;
                }
                ENTITY_RESET_PHASE(self);
                break;
            }
            break;
    }
    RushMammoo_StickToFloor(self, 2);
}

/* 0x800F2C48 */
void RushMammoo_Stagger(Actor *self)
{
    RushMammooData *data = RUSH_MAMMOO_DATA(self);
    if ((g_frameCounter & 1) != 0) {
        self->tint = ENTITY_TINT_FLASH;
    } else {
        self->tint = ENTITY_TINT_NORMAL;
    }
    if (((signed char)self->animationStatus & ANIMATION_FINISHED) != 0) {
        data->weakSpotHits->staggerBuildup = 0;
        if ((data->status & RUSH_MAMMOO_ANGRY) != 0) {
            self->step = 17;
            ENTITY_RESET_PHASE(self);
            return;
        }
        self->step = 12;
        ENTITY_RESET_PHASE(self);
    }
}

/* 0x800F41C8 */
void RushMammoo_SpawnFadingFlickerBurstAtPart(Actor *self)
{
    Unit *unit;
    PaddedShortVector *spawnPoint;
    g_workPoint.parts.z = 0;
    g_workPoint.parts.x = 0;
    g_workPoint.parts.y = 256;
    TransformPointByModelPart(self, 0, &g_workPoint.parts, &g_workPoint2);
    unit = CreateStageUnit();
    if (unit != 0) {
        spawnPoint = &g_workPoint2;
        unit->flags = 1;
        unit->type = 0x11;
        unit->variant = 0;
        unit->spawnFlags |= SPAWN_LATE_UPDATE;
        unit->position.x = spawnPoint->x;
        unit->position.y = spawnPoint->y;
        unit->position.z = spawnPoint->z;
        FADING_FLICKER_BURST_DATA(unit)->size = 512;
        FADING_FLICKER_BURST_DATA(unit)->decay = 32;
    }
}

/* 0x800F1FB8 */
void RushMammoo_ReturnToArenaCenter(Actor *self)
{
    RushMammooData *data = RUSH_MAMMOO_DATA(self);
    int centerHeading;
    int centerDistance;
    switch (self->phase) {
        case 0:
            self->turnSpeed = 24;
            self->velocity.z = -256;
            self->animation = 15;
            centerHeading = GetHeadingTo(&g_rushMammooArenaCenter, &self->position.coordinates);
            data->goalHeading = (short)centerHeading;
            self->phase++;
        case 1:
            TurnEntityToward((struct EntityBody *)self, (uint32_t)(uint16_t)data->goalHeading, (int)self->turnSpeed);
            centerDistance = GetDistanceXZ(&g_rushMammooArenaCenter, &self->position.coordinates);
            if ((uint32_t)centerDistance < 1536) {
                if ((data->status & RUSH_MAMMOO_ANGRY) != 0) {
                    self->step = 17;
                } else {
                    self->step = 0;
                }
                ENTITY_RESET_PHASE(self);
            }
            break;
    }
    MoveEntityLocal((struct EntityBody *)self, 0, (int)self->velocity.y, (int)self->velocity.z);
    RushMammoo_StickToFloor(self, 2);
}

/* 0x800F1C54 */
void RushMammoo_PauseThenChooseReaction(Actor *self)
{
    RushMammooData *data = RUSH_MAMMOO_DATA(self);
    switch (self->phase) {
        case 0:
            if (self->subPhase == 0) {
                self->animation = 6;
                self->subPhase++;
                break;
            }
            if (((signed char)self->animationStatus & ANIMATION_FINISHED) != 0) {
                self->animation = 13;
                ENTITY_START_PHASE(self, 1);
            }
            break;
        case 1:
            if (((signed char)self->animationStatus & ANIMATION_FINISHED) != 0) {
                if ((data->status & RUSH_MAMMOO_PLAYER_IN_ARENA) != 0) {
                    RushMammoo_ChooseReaction(self);
                } else {
                    self->step = 13;
                    ENTITY_RESET_PHASE(self);
                }
                break;
            }
            break;
    }
    RushMammoo_StickToFloor(self, 2);
}

/* 0x800F42F0 */
void RushMammoo_ChooseReaction(Actor *self)
{
    if ((RUSH_MAMMOO_DATA(self)->status & RUSH_MAMMOO_OUTSIDE_ARENA) != 0) {
        self->step = 5;
        ENTITY_RESET_PHASE(self);
        return;
    }
    if ((RUSH_MAMMOO_DATA(self)->status & RUSH_MAMMOO_PLAYER_IN_ARENA) != 0) {
        NEXT_RANDOM2();
        if ((g_randomSeed & 1) != 0) {
            self->step = 6;
            ENTITY_RESET_PHASE(self);
            return;
        }
        RushMammoo_PickRandomStep(self);
        ENTITY_RESET_PHASE(self);
        return;
    }
    self->step = 10;
    ENTITY_RESET_PHASE(self);
}

/* 0x800F44A0 */
short RushMammoo_IsLifeLow(Actor *self)
{
    uint32_t flags;
    flags = RUSH_MAMMOO_DATA(self)->status;
    if ((flags & RUSH_MAMMOO_ANGRY) != 0) {
        return 0;
    }
    if ((flags & RUSH_MAMMOO_LIFE_LOW) != 0) {
        if (self->life < (short)self->maxLife / 3) {
            return 1;
        }
    } else {
        if (self->life < ((short)self->maxLife / 3) * 2) {
            return 1;
        }
    }
    return 0;
}

/* 0x800F43F0 */
short RushMammoo_RollAttackChance(Actor *self)
{
    uint32_t playerDistance;
    RushMammooData *data = RUSH_MAMMOO_DATA(self);
    if ((data->status & RUSH_MAMMOO_PLAYER_AHEAD) != 0) {
        playerDistance = data->playerDistanceData.playerDistance;
        if (playerDistance < 1536) {
            NEXT_RANDOM2();
            if ((g_randomSeed & 1) == 0)
                return 1;
        } else if (playerDistance < 2560) {
            return 1;
        } else {
            NEXT_RANDOM2();
            if ((g_randomSeed & 1) == 0)
                return 1;
        }
    }
    return 0;
}

/* 0x800F2508 */
void RushMammoo_StopCharge(Actor *self)
{
    RushMammooData *data = RUSH_MAMMOO_DATA(self);
    switch (self->phase) {
        case 0:
            self->animation = 0;
            self->velocity.z = 0;
            self->phase++;
            break;
        case 1:
            if (((signed char)self->animationStatus & ANIMATION_FINISHED) != 0) {
                data->status &= ~0x30u;
                self->step = 2;
                ENTITY_RESET_PHASE(self);
                return;
            }
            break;
    }
}

/* 0x800F1208 */
void RushMammoo_Init(Actor *self)
{
    EntityStats *stats;
    void *partBlock;
    Model *debris;
    DebrisCellSpot *spot;
    RushMammooData *data;
    int life;
    int i;
    uint8_t modelVariant;
    data = RUSH_MAMMOO_DATA(self);
    modelVariant = 1;
    if (AttachEntityModelVariant(self, &modelVariant) == 0) {
        RemoveActor(self);
        return;
    }
    self->flags |= ENTITY_VISIBLE;
    self->previousAnimation = 0;
    self->animation = 0;
    stats = g_entityStats[self->type];
    life = stats[self->statsRow].life;
    self->rotation.roll = 0;
    self->rotation.pitch = 0;
    *(uint32_t *)&self->velocity.z = 0;
    *(uint32_t *)&self->velocity = 0;
    self->acceleration.y = 96;
    self->pitchSpeed = 0;
    self->turnSpeed = 0;
    self->collisionShape = g_rushMammooCollisionShape;
    self->entityCollision = 0;
    self->groundEntity = 0;
    self->maxLife = life << 4;
    self->life = life << 4;
    ZeroWordRange(data, &data->defeatData.defeats.defeatCount);
    ReserveModelPartGroups(self, 1);
    partBlock = &((ModelPartGroup *)GetModelPartGroup(self, 3))->matrices[2];
    data->weakSpotHits = partBlock;
    ZeroWordRange(partBlock, (uint8_t *)&((struct RushMammooWeakSpot *)partBlock)->unused[12]);
    SetPrimaryAnimationFrameAndUpdate(self, (uint32_t)self->animation, 0);
    for (i = 0, spot = g_rushMammooDebrisSpots.spots; i < 8; i++, spot++) {
        debris = CreateStageModel();
        if (debris != 0) {
            debris->flags = 1;
            debris->type = 0x20;
            debris->subtype = 1;
            debris->variant = 0;
            debris->spawnFlags |= 2;
            debris->position.components.x.value = ((uint32_t)((int)spot->x * 0x200 - 0x8000) << 16) + 0x1000000;
            debris->position.components.y.value = 0;
            debris->position.components.z.value = ((uint32_t)((int)spot->z * 0x200 - 0x8000) << 16) + 0x1000000;
            debris->position.components.y.value =
                (uint32_t)(FindFloorHeightAt(&debris->position.coordinates, 0, 1, 0x20) + 256) << 16;
        }
    }
    data->defeatData.defeats.defeatAreaSignal = (uint8_t)FindAreaSignalForEntity(self, 1);
    ShowTopLifeGauge((struct EntityBody *)self, 1, 4, 0xffffff);
    ENTITY_START_STATE(self, 1);
}

/* 0x800F1424 */
void RushMammoo_Fight(Actor *self)
{
    RushMammooData *data = RUSH_MAMMOO_DATA(self);
    int result;
    int groundPitch;
    int groundRoll;
    short extraPitch;
    RaiseAreaSignal(data->defeatData.defeats.defeatAreaSignal, 1);
    data->weakSpotHits->pitchOffset = 0;
    if ((data->status & 2) == 0) {
        result = RushMammoo_TakeDamage(self);
        if (self->airborne == 0) {
            if (result == -1) {
                self->step = 18;
                ENTITY_RESET_PHASE(self);
                self->velocity.z = 0;
                data->defeatData.defeats.defeatCount++;
                data->timer = 0;
            } else if (result != 0 && RushMammoo_IsLifeLow(self) != 0) {
                if ((data->status & RUSH_MAMMOO_STUNNED) == 0) {
                    if ((data->status & RUSH_MAMMOO_LIFE_LOW) != 0) {
                        data->status |= RUSH_MAMMOO_ANGRY;
                        *(signed char *)&self->parts[1].display |= PART_HIDDEN;
                        *(signed char *)&self->parts[13].display |= PART_HIDDEN;
                        self->parts[12].display &= ~PART_HIDDEN;
                    } else {
                        data->status |= RUSH_MAMMOO_LIFE_LOW;
                        *(signed char *)&self->parts[3].display |= PART_HIDDEN;
                        *(signed char *)&self->parts[2].display |= PART_HIDDEN;
                        self->parts[13].display &= ~PART_HIDDEN;
                    }
                    self->step = 15;
                    ENTITY_RESET_PHASE(self);
                    data->status |= RUSH_MAMMOO_STUNNED;
                }
            } else if (data->weakSpotHits->staggerBuildup >= 2048 && (data->status & RUSH_MAMMOO_STUNNED) == 0 &&
                       result != 0) {
                self->step = 14;
                ENTITY_RESET_PHASE(self);
                data->status |= RUSH_MAMMOO_STUNNED | RUSH_MAMMOO_KNOCKED_DOWN;
                self->animation = 24;
                self->previousAnimation = ANIMATION_NONE;
                self->velocity.z = 0;
                data->timer = 0;
            }
        }
    }
    if (data->weakSpotHits->staggerBuildup != 0) {
        data->weakSpotHits->staggerBuildup -= 4;
        if (data->weakSpotHits->staggerBuildup < 0) {
            data->weakSpotHits->staggerBuildup = 0;
        }
    }
    g_rushMammooFightSteps[self->step](self);
    groundPitch = RushMammoo_GetGroundPitch(self, 1);
    groundRoll = RushMammoo_GetGroundRoll(self, 1);
    result = ShortestAngleDelta12(self->rotation.pitch, groundPitch);
    if ((uint32_t)(result + 16) > 32) {
        if (result < 0) {
            self->rotation.pitch -= 16;
        } else {
            self->rotation.pitch += 16;
        }
    } else {
        self->rotation.pitch = (short)groundPitch;
    }
    result = ShortestAngleDelta12(self->rotation.roll, groundRoll);
    if ((uint32_t)(result + 16) > 32) {
        if (result < 0) {
            self->rotation.roll -= 16;
        } else {
            self->rotation.roll += 16;
        }
    } else {
        self->rotation.roll = (short)groundRoll;
    }
    extraPitch = data->weakSpotHits->pitchOffset;
    self->rotation.pitch = (short)groundPitch + extraPitch;
    self->rotation.roll = (short)groundRoll;
    if ((data->status & 2) == 0) {
        RushMammoo_SetHitCapsules(self, data->defeatData.defeats.defeatCount);
    }
    if (self->animation == self->previousAnimation) {
        StepPrimaryAnimation(self);
    } else {
        SetPrimaryAnimationFrameAndUpdate(self, self->animation, 0);
    }
    if (self->animation == 1 || self->animation == 2) {
        if ((signed char)self->animationFrame == 3 || (signed char)self->animationFrame == 9) {
            PlaySoundAt(SOUND_RUSH_MAMMOO_STEP, &self->position.coordinates);
        }
    } else if (self->animation == 15) {
        if ((signed char)self->animationFrame == 3 || (signed char)self->animationFrame == 25) {
            PlaySoundAt(SOUND_RUSH_MAMMOO_STEP, &self->position.coordinates);
        }
    }
}

/* 0x800F437C */
void RushMammoo_PickRandomStep(Actor *self)
{
    RushMammooData *data = RUSH_MAMMOO_DATA(self);
    NEXT_RANDOM2();
    if ((g_randomSeed & 1) != 0) {
        if (data->playerDistanceData.playerDistance > 1536) {
            self->step = 11;
        } else {
            self->step = 12;
        }
    } else if (((g_randomSeed >> 1) & 1) != 0) {
        self->step = 12;
    } else {
        self->step = 11;
    }
}
