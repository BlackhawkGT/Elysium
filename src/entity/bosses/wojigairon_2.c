#include "frame_counter.h"
#include "character_attack_tables.h"
#include "entity_helpers.h"
#include "struct_copies.h"
#include "wojigairon_debris.h"
#include "wojigairon_spark_parts.h"
#include "angles.h"
#include "boss_functions.h"
#include "callbacks_entity.h"
#include "common_unit_work.h"
#include "effects_small.h"
#include "entity.h"
#include "entity_stats.h"
#include "entity_views.h"
#include "event_scene.h"
#include "fixed_point.h"
#include "flag_names.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "player.h"
#include "random.h"
#include "scalar_types.h"
#include "state_tables.h"
#include "wojigairon.h"
#include "wojigairon_tables.h"
#include "world_functions.h"
#include "player_struct.h"
#include "wojigairon_movement.h"
#include "actor_part_flags.h"
#include "wojigairon_attack_tables.h"
#include "actor_animation_status.h"
#include "hit_record.h"
#include "sound_names.h"
#include "entity_allocators.h"
#include "life_and_energy.h"
#include "model_part_transform_views.h"

/* 0x800EF26C */
void Wojigairon_SaulKadaWindows_Variant2_Init(Actor *self)
{
    int attached;
    short life;
    WojigaironData *data = WOJIGAIRON_DATA(self);
    attached = AttachEntityModelVariant(self, &self->variant);
    if (attached == 0) {
        RemoveActor(self);
        return;
    }
    self->flags |= ENTITY_VISIBLE | ENTITY_DRAWN_OFF_SCREEN;
    self->animation = 1;
    data->headHitData.windows.animationStartFrame = 0;
    self->previousAnimation = ANIMATION_NONE;
    life = g_entityStats[self->type]->life;
    self->scale.x = 1152;
    self->scale.y = 1152;
    self->scale.z = 1152;
    self->collisionShape = &g_wojigaironWindowsCollisionShape;
    *(signed char *)&self->parts[0].display |= PART_HIDDEN;
    self->extraCollisionShapes = 0;
    self->extraCollisionShapeCount = 0;
    *(uint32_t *)&self->velocity = 0;
    *(uint32_t *)&self->velocity.z = 0;
    self->rotation.roll = 0;
    self->rotation.pitch = 0;
    *(signed char *)&self->parts[12].display |= PART_HIDDEN;
    *(signed char *)&self->parts[13].display |= PART_HIDDEN;
    *(signed char *)&self->parts[14].display |= PART_HIDDEN;
    self->maxLife = life << 2;
    *(signed char *)&self->parts[15].display |= PART_HIDDEN;
    *(signed char *)&self->parts[16].display |= PART_HIDDEN;
    self->life = life << 2;
    *(signed char *)&self->parts[17].display |= PART_HIDDEN;
    self->airborne = 0;
    self->onEntity = 0;
    self->groundEntity = 0;
    self->entityCollision = 0;
    WOJIGAIRON_DATA(self)->headHitData.windows.hit = 0;
    data->headHitData.windows.flags = 0;
    data->headHitData.windows.enteredAlone = 0;
    self->state = 1;
    self->step = 0;
    self->phase = 0;
    if (self->rotation.heading == ANGLE_90) {
        self->subPhase = 1;
        return;
    }
    self->subPhase = 0;
}

/* 0x800EB74C */
void Wojigairon_SparkAfterDefeat(Actor *self)
{
    Unit *spark;
    struct {
        short partPoint[4];
        short spot[4];
    } vectors;

    if ((g_frameCounter & 1) != 0) {
        spark = CreateCommonUnit();
        if (spark != 0) {
            spark->flags = 1;
            spark->type = 0;
            spark->subtype = 0;
            spark->variant = 0;
            spark->engineFlags |= ENGINE_KEEP_ON_AREA_CHANGE;
            vectors.partPoint[0] = 0;
            vectors.partPoint[1] = 0;
            vectors.partPoint[2] = 0;
            NEXT_RANDOM2();
            TransformPointByModelPart(self, (uint32_t)(uint8_t)g_wojigaironSparkParts[g_randomSeed & 7],
                                      vectors.partPoint, vectors.spot);
            NEXT_RANDOM2();
            spark->position.x = (short)(((g_randomSeed & 0xff) - 128) * 384 >> 8) + vectors.spot[0];
            NEXT_RANDOM2();
            spark->position.y = (short)(((g_randomSeed & 0xff) - 128) * 384 >> 8) + vectors.spot[1];
            NEXT_RANDOM2();
            spark->position.z = (short)(((g_randomSeed & 0xff) - 128) * 384 >> 8) + vectors.spot[2];
            spark->spawn.settings.spawnSetting = ((uint8_t)NEXT_RANDOM2() & 0x7f) + 64;
        }
    }
    SetGameFlag(FLAG_MOTHER_ZONE_WOJIGAIRON_DEFEATED);
}

/* 0x800EAFF8 */
void Wojigairon_BreatheFireStanding(Actor *self)
{
    Model *debris;
    signed char debrisCount;
    struct {
        PaddedShortVector partPoint;
        PaddedShortVector spot;
    } points;
    WojigaironData *data = WOJIGAIRON_DATA(self);

    switch (self->phase) {
        case 0:
            if ((signed char)self->animationStatus < 0) {
                data->timer = 30;
                self->phase++;
            } else if ((self->animationEvents & 0x20) != 0) {
                StartCameraShakeAt(24576, 1024, 256, 4096, &self->position.coordinates);
                Wojigairon_SpawnFireBreath(self);
                PlaySoundAt(SOUND_WOJIGAIRON_FIRE_BREATH, &self->position.coordinates);
            }
            break;
        case 1:
            if (data->timer == 0) {
                self->animation = 26;
                data->animationStartFrame = 0;
                self->phase++;
            } else {
                data->timer--;
                if (self->statsRow != 2 && (g_frameCounter & 3) == 0) {
                    for (debrisCount = 0; debrisCount < 3; debrisCount++) {
                        debris = CreateStageModel();
                        if (debris != 0) {
                            debris->flags = 1;
                            debris->type = 0x3b;
                            debris->subtype = 1;
                            debris->variant = 0;
                            debris->statsRow = 0;
                            debris->spawn.settings.spawnSetting = 1;
                            debris->rotation.roll = 0;
                            debris->rotation.pitch = 0;
                            debris->rotation.heading = ANGLE_180;
                            points.partPoint.x = 0;
                            points.partPoint.y = 16;
                            points.partPoint.z = -64;
                            TransformPointByModelPart(self, 3, &points.partPoint, &points.spot);
                            debris->position.components.x.parts.units =
                                points.spot.x + (NEXT_RANDOM2() & 0x1fff) - 2047;
                            debris->position.components.y.parts.units = -2048;
                            debris->position.components.z.parts.units =
                                points.spot.z + (NEXT_RANDOM2() & 0x1fff) - 2047;
                            debris->velocity.z = 0;
                            debris->velocity.x = 0;
                        }
                    }
                }
            }
            break;
        case 2:
            if ((signed char)self->animationStatus < 0) {
                if (IsInCellArea(&g_player.position.coordinates, &g_wojigaironStandingFireReturnArea) != 0) {
                    self->step = 5;
                    self->phase = 2;
                    self->subPhase = 0;
                    self->animation = 11;
                    data->animationStartFrame = 0;
                } else {
                    self->step = 5;
                    self->phase = 6;
                    self->subPhase = 0;
                    self->animation = 11;
                    data->animationStartFrame = 0;
                }
            }
            break;
    }
    Wojigairon_EaseRotationToZero(self);
}

/* 0x800EBAFC */
/* The fractional halves stay uninitialized. */
EntityPosition PickPointForPlayerArea(void)
{
    EntityPosition point;
    signed char area;
    signed char i;
    area = 0;
    for (i = 0; i < 9; i++) {
        if (IsInCellArea(&g_player.position.coordinates, &g_wojigaironPlayerAreas[i]) != 0) {
            area = i;
            i = 9;
        }
    }
    switch (area) {
        case 1:
            point.x.parts.units = -2304;
            point.z.parts.units = -2816;
            point.y.parts.units = g_player.position.components.y.parts.units;
            break;
        case 2:
            point.x.parts.units = g_player.position.components.x.parts.units;
            point.z.parts.units = -2816;
            point.y.parts.units = g_player.position.components.y.parts.units;
            break;
        case 3:
            point.x.parts.units = 2304;
            point.z.parts.units = -2816;
            point.y.parts.units = g_player.position.components.y.parts.units;
            break;
        case 4:
            point.x.parts.units = -2304;
            point.z.parts.units = g_player.position.components.z.parts.units;
            point.y.parts.units = g_player.position.components.y.parts.units;
            break;
        case 5:
            point.x.parts.units = 2304;
            point.z.parts.units = g_player.position.components.z.parts.units;
            point.y.parts.units = g_player.position.components.y.parts.units;
            break;
        case 6:
            point.x.parts.units = -2304;
            point.z.parts.units = 1792;
            point.y.parts.units = g_player.position.components.y.parts.units;
            break;
        case 7:
            point.x.parts.units = g_player.position.components.x.parts.units;
            point.z.parts.units = 1792;
            point.y.parts.units = g_player.position.components.y.parts.units;
            break;
        case 8:
            point.x.parts.units = 2304;
            point.z.parts.units = 1792;
            point.y.parts.units = g_player.position.components.y.parts.units;
            break;
    }
    return point;
}

uint8_t g_wojigaironSparkParts[8] = {
    1, 2, 3, 4, 6, 7, 9, 10,
};

CellArea g_wojigaironPlayerAreas[9] = {
    { -5, -6, 10, 10 }, { -9, -10, 4, 4 }, { -5, -10, 10, 4 }, { 5, -10, 4, 4 }, { -9, -6, 4, 10 },
    { 5, -6, 4, 10 },   { -9, 4, 4, 4 },   { -5, 4, 10, 4 },   { 5, 4, 4, 4 },
};

/* The pitch speed doubles as a signed sound timer. */
#define WOJIGAIRON_PITCH_TIMER(actor) (*(int16_t *)&(actor)->pitchSpeed)

/* 0x800E94D8 */
void Wojigairon_RetreatAndRecover(Actor *self)
{
    WojigaironData *data;
    EntityPosition target = {0}; /* original stack */
    PaddedShortVector position;
    PaddedShortVector waypoint;
    int heading;
    short waypointHeading;
    /* Dead code - this stack space is never used. */
    uint8_t unused[24];

    data = WOJIGAIRON_DATA(self);
    switch (self->phase) {
        case 0:
            self->animation = 12;
            data->animationStartFrame = 0;
            self->phase++;
            self->subPhase = 0;
            data->waypoint = Wojigairon_FindNearestPoint(self);
            break;
        case 1:
            if (ACTOR_ANIMATION_STATUS(self) < 0) {
                self->phase = 2;
                self->subPhase = 0;
                self->animation = 3;
                data->animationStartFrame = 28;
            } else {
                if ((self->animationEvents & 2) != 0) {
                    self->subPhase = 0;
                }
                if (self->subPhase != 0) {
                    position.x = self->position.components.x.parts.units;
                    position.y = self->position.components.y.parts.units;
                    position.z = self->position.components.z.parts.units;
                    waypoint.x = g_wojigaironRetreatWaypoints[data->waypoint * 2];
                    waypoint.z = g_wojigaironRetreatWaypoints[data->waypoint * 2 + 1];
                    waypoint.y = 0;
                    waypointHeading = GetHeadingToShort(&position.x, &waypoint.x);
                    if ((short)((short)(waypointHeading - self->rotation.heading) + (ANGLE_180 + 16) & ANGLE_MASK) <=
                        32) {
                        MoveEntityLocal((struct EntityBody *)self, 0, 0, -640);
                    }
                    heading = GetHeadingToShort(&waypoint.x, &position.x);
                    TurnEntityToward((struct EntityBody *)self, heading, 8);
                } else if ((self->animationEvents & 0x10) != 0) {
                    self->subPhase = 1;
                }
            }
            break;
        case 2:
            if ((self->animationEvents & 2) == 0) {
                position.x = self->position.components.x.parts.units;
                position.y = self->position.components.y.parts.units;
                position.z = self->position.components.z.parts.units;
                waypoint.x = g_wojigaironRetreatWaypoints[data->waypoint * 2];
                waypoint.z = g_wojigaironRetreatWaypoints[data->waypoint * 2 + 1];
                waypoint.y = 0;
                waypointHeading = GetHeadingToShort(&position.x, &waypoint.x);
                if ((short)((short)(waypointHeading - self->rotation.heading) + (ANGLE_180 + 16) & ANGLE_MASK) <= 32 ||
                    self->subPhase != 0) {
                    MoveEntityLocal((struct EntityBody *)self, 0, 0, -320);
                    self->subPhase = 1;
                } else {
                    heading = GetHeadingToShort(&waypoint.x, &position.x);
                    TurnEntityToward((struct EntityBody *)self, heading, 8);
                }
                if (GetDistanceXZShort(&position.x, &waypoint.x) < 1024 &&
                    Wojigairon_SetAnimationFromContact(self, 3, 0) == 0) {
                    self->phase++;
                }
            }
            break;
        case 3:
            if (ACTOR_ANIMATION_STATUS(self) < 0) {
                self->animation = 30;
                data->animationStartFrame = 0;
                self->phase++;
                data->timer = 180;
                WOJIGAIRON_PITCH_TIMER(self) = 16;
            }
            break;
        case 4:
            if (data->timer != 0) {
                if (WOJIGAIRON_PITCH_TIMER(self) != 0) {
                    WOJIGAIRON_PITCH_TIMER(self)--;
                } else {
                    PlaySoundAt(SOUND_WOJIGAIRON_RECOVERING, &self->position.coordinates);
                    WOJIGAIRON_PITCH_TIMER(self) = 30;
                }
                data->timer--;
                if (data->timer < 165) {
                    position.x = 0;
                    position.y = 16;
                    position.z = -64;
                    TransformPointByModelPart(self, 3, &position, &waypoint);
                    waypoint.y = 16;
                    if ((g_frameCounter & 7) == 0) {
                        SpawnFlameTrail((EntityBody *)self, 1, &waypoint.x);
                    }
                }
            } else if (ACTOR_ANIMATION_STATUS(self) < 0) {
                self->animation = 31;
                data->animationStartFrame = 0;
                self->phase++;
            }
            break;
        case 5:
            if (ACTOR_ANIMATION_STATUS(self) < 0) {
                self->animation = 32;
                data->animationStartFrame = 0;
                self->phase++;
                data->timer = 30;
            }
            break;
        case 6:
            if (ACTOR_ANIMATION_STATUS(self) < 0) {
                if (data->timer != 0) {
                    data->timer--;
                } else {
                    self->animation = 40;
                    data->animationStartFrame = 0;
                    self->subPhase = 0;
                    self->phase++;
                }
            } else if ((self->animationEvents & 0x40) != 0) {
                ACTOR_PART_DATA(self->parts[4])->signedFlags.display |= PART_HIDDEN;
                ACTOR_PART_DATA(self->parts[5])->signedFlags.display |= PART_HIDDEN;
            }
            break;
        case 7:
            if (ACTOR_ANIMATION_STATUS(self) < 0) {
                self->phase++;
            } else if ((*(signed char *)&self->animationEvents & 0x80) != 0) {
                if (self->subPhase == 0) {
                    self->subPhase++;
                    ACTOR_PART_DATA(self->parts[4])->signedFlags.display &= ~PART_HIDDEN;
                } else {
                    ACTOR_PART_DATA(self->parts[5])->signedFlags.display &= ~PART_HIDDEN;
                }
            }
            break;
        case 8:
            if (Wojigairon_SetAnimationFromContact(self, 1, 0) == 0) {
                self->animation = 41;
                data->animationStartFrame = Wojigairon_GetTurnStartFrame(self);
                self->phase = 9;
                self->life = self->maxLife;
                data->status &= ~(WOJIGAIRON_HOLD_ANIMATION | WOJIGAIRON_LIFE_RAN_OUT);
                MoveEntityLocal((struct EntityBody *)self, 0, 0, 7728);
            }
            break;
        case 9:
            /* Only the whole units are set; the fractions keep whatever is on the stack. */
            if ((self->animationEvents & 2) == 0) {
                target.x.parts.units = -256;
                target.z.parts.units = -256;
                target.y.parts.units = g_player.position.components.y.parts.units;
                heading = GetHeadingTo(&target, &self->position.coordinates);
                TurnEntityToward((struct EntityBody *)self, heading, 8);
            }
            if (FixingOriginalBugs()) target.x.parts.units = target.z.parts.units = -0x100; /* bug fix */
            if (Wojigairon_IsTargetBehind(self, &target, 0x80) != 0 &&
                Wojigairon_SetAnimationFromContact(self, 1, 0) == 0) {
                self->phase = 10;
            }
            break;
        case 10:
            if (ACTOR_ANIMATION_STATUS(self) < 0) {
                self->step = 0;
                self->phase = 11;
                self->subPhase = 0;
                Wojigairon_SetAnimationAndMove(self, 1, -1024, 0);
            }
            break;
    }
    if (self->animation == 12) {
        if (self->animationFrame == 27) {
            PlaySoundAt(SOUND_WOJIGAIRON_STOMP, &self->position.coordinates);
        }
    }
    if (self->animation == 3) {
        if (self->animationFrame == 12) {
            PlaySoundAt(SOUND_WOJIGAIRON_STOMP, &self->position.coordinates);
        } else if (self->animationFrame == 68) {
            PlaySoundAt(SOUND_WOJIGAIRON_STOMP, &self->position.coordinates);
        }
    }
    if ((self->animation == 4 || self->animation == 5) && (self->animationFrame == 22 || self->animationFrame == 50)) {
        PlaySoundAt(SOUND_WOJIGAIRON_STOMP, &self->position.coordinates);
    }
}

/* 0x800E7AD8 */
void Wojigairon_Fight(Actor *self)
{
    WojigaironData *data = WOJIGAIRON_DATA(self);
    HitRecord *bodyHit;
    short *previousX;
    short *previousZ;
    uint8_t attack;
    EntityStats *stats;
    int result;
    int lifeRanOut = 0;
    PaddedShortVector partPoint;
    short spherePosition[4];
    short capsuleEnd[4];
    if (data->damageCooldown != 0) {
        data->damageCooldown--;
    }
    if ((self->statsRow) != 0) {
        stats = &g_entityStats[self->type][g_wojigaironFightStatsRows[self->statsRow] * 2 + 1];
    } else if (IsGameFlagSet(FLAG_SAUL_KADA_RUINS_B_BOSS_FIGHT_WON) == 0) {
        stats = &g_entityStats[self->type][g_wojigaironFightStatsRows[self->statsRow] * 2];
    } else {
        stats = &g_entityStats[self->type][g_wojigaironFightStatsRows[self->statsRow] * 2 + 1];
    }
    if ((data->headHitData.head.headHit.flags & HIT_FROM_PLAYER) != 0) {
        self->tint = ENTITY_TINT_FLASH;
        if (self->step != 2) {
            if (data->damageCooldown == 0) {
                lifeRanOut = AddEntityLife(self, -(int)(data->headHitData.head.headHit.flags & HIT_DAMAGE));
                data->damageCooldown = 4;
            }
            if (lifeRanOut != 0) {
                if (self->statsRow != 0) {
                    CountEnemyDefeat();
                    self->state = 3;
                    g_playerInvincibleSigned = -1;
                } else {
                    result = IsGameFlagSet(FLAG_SAUL_KADA_RUINS_B_BOSS_FIGHT_WON);
                    if (result != 0) {
                        SetGameFlag(FLAG_WOJIGAIRON_DEFEATED);
                        CountEnemyDefeat();
                    } else {
                        data->status |= WOJIGAIRON_LIFE_RAN_OUT;
                    }
                }
            } else if (self->statsRow == 0) {
                result = IsGameFlagSet(FLAG_SAUL_KADA_RUINS_B_BOSS_FIGHT_WON);
                if ((result != 0) && (self->life < ((int16_t)self->maxLife / 3) * 2)) {
                    result = IsGameFlagSet(FLAG_WOJIGAIRON_BELOW_TWO_THIRDS_LIFE);
                    if (result == 0) {
                        SetGameFlag(FLAG_WOJIGAIRON_BELOW_TWO_THIRDS_LIFE);
                    }
                }
            }
        }
        PlaySoundAt(SOUND_ENEMY_HIT, &self->position.coordinates);
    }
    g_wojigaironSteps[self->step](self);
    bodyHit = (HitRecord *)&data->headHitData.head.bodyHit;
    previousX = &self->previousPosition.x.parts.units;
    previousZ = &self->previousPosition.z.parts.units;
    attack = stats->contactDamage;
    data->headHitData.head.headHit.x = *previousX;
    data->headHitData.head.headHit.z = *previousZ;
    data->headHitData.head.headHit.flags = 0;
    data->headHitData.head.bodyHitX = *previousX;
    data->headHitData.head.bodyHitZ = *previousZ;
    data->headHitData.head.bodyHit = 0;
    partPoint.x = 0;
    partPoint.y = 0;
    partPoint.z = 0;
    TransformPointByModelPart(self, 0, &partPoint, spherePosition);
    AddHitSphere(spherePosition, bodyHit,
                 ((uint32_t)self->index << 24 | (HIT_NO_LOCK_ON | HIT_CLASS_ENEMY) | stats->hitStrength << 9) | 0x4b,
                 attack | HIT_ARMOR);
    partPoint.x = 0;
    partPoint.y = -48;
    partPoint.z = 0;
    TransformPointByModelPart(self, 1, &partPoint, spherePosition);
    AddHitSphere(spherePosition, bodyHit,
                 ((uint32_t)self->index << 24 | (HIT_NO_LOCK_ON | HIT_CLASS_ENEMY) | stats->hitStrength << 9) | 0x25,
                 attack | HIT_ARMOR);
    partPoint.x = 0;
    partPoint.y = -96;
    partPoint.z = 0;
    TransformPointByModelPart(self, 2, &partPoint, spherePosition);
    AddHitSphere(spherePosition, bodyHit,
                 ((uint32_t)self->index << 24 | (HIT_NO_LOCK_ON | HIT_CLASS_ENEMY) | stats->hitStrength << 9) | 0x57,
                 attack | HIT_ARMOR);
    partPoint.x = 0;
    partPoint.y = -144;
    partPoint.z = 0;
    TransformPointByModelPart(self, 2, &partPoint, spherePosition);
    AddHitSphere(spherePosition, bodyHit,
                 ((uint32_t)self->index << 24 | (HIT_NO_LOCK_ON | HIT_CLASS_ENEMY) | stats->hitStrength << 9) | 0x57,
                 attack | HIT_ARMOR);
    partPoint.x = 0;
    partPoint.y = 16;
    partPoint.z = -64;
    TransformPointByModelPart(self, 3, &partPoint, spherePosition);
    AddHitSphere(spherePosition, &data->headHitData.head.headHit,
                 ((uint32_t)data->companion->index << 24 | HIT_CLASS_ENEMY | stats->hitStrength << 9) | 0x32,
                 attack | HIT_BODY);
    partPoint.x = 0;
    partPoint.y = 112;
    partPoint.z = 0;
    TransformPointByModelPart(self, 8, &partPoint, spherePosition);
    AddHitSphere(spherePosition, bodyHit,
                 ((uint32_t)self->index << 24 | (HIT_NO_LOCK_ON | HIT_CLASS_ENEMY) | stats->hitStrength << 9) | 0x32,
                 attack | HIT_ARMOR);
    Wojigairon_SetPositionAndSpawnFlameTrail(self, spherePosition);
    partPoint.x = 0;
    partPoint.y = 112;
    partPoint.z = 0;
    TransformPointByModelPart(self, 11, &partPoint, spherePosition);
    AddHitSphere(spherePosition, bodyHit,
                 ((uint32_t)self->index << 24 | (HIT_NO_LOCK_ON | HIT_CLASS_ENEMY) | stats->hitStrength << 9) | 0x32,
                 attack | HIT_ARMOR);
    Wojigairon_SetPositionAndSpawnFlameTrail(self, spherePosition);
    partPoint.x = 0;
    partPoint.y = 64;
    partPoint.z = 0;
    TransformPointByModelPart(self, 14, &partPoint, spherePosition);
    AddHitSphere(spherePosition, bodyHit,
                 ((uint32_t)self->index << 24 | (HIT_NO_LOCK_ON | HIT_CLASS_ENEMY) | stats->hitStrength << 9) | 0x25,
                 attack | HIT_ARMOR);
    Wojigairon_SetPositionAndSpawnFlameTrail(self, spherePosition);
    partPoint.x = 0;
    partPoint.y = 64;
    partPoint.z = -96;
    TransformPointByModelPart(self, 14, &partPoint, spherePosition);
    AddHitSphere(spherePosition, bodyHit,
                 ((uint32_t)self->index << 24 | (HIT_NO_LOCK_ON | HIT_CLASS_ENEMY) | stats->hitStrength << 9) | 0x25,
                 attack | HIT_ARMOR);
    Wojigairon_SetPositionAndSpawnFlameTrail(self, spherePosition);
    partPoint.x = 0;
    partPoint.y = 64;
    partPoint.z = 0;
    TransformPointByModelPart(self, 17, &partPoint, spherePosition);
    AddHitSphere(spherePosition, bodyHit,
                 ((uint32_t)self->index << 24 | (HIT_NO_LOCK_ON | HIT_CLASS_ENEMY) | stats->hitStrength << 9) | 0x25,
                 attack | HIT_ARMOR);
    Wojigairon_SetPositionAndSpawnFlameTrail(self, spherePosition);
    partPoint.x = 0;
    partPoint.y = 64;
    partPoint.z = -96;
    TransformPointByModelPart(self, 17, &partPoint, spherePosition);
    AddHitSphere(spherePosition, bodyHit,
                 ((uint32_t)self->index << 24 | (HIT_NO_LOCK_ON | HIT_CLASS_ENEMY) | stats->hitStrength << 9) | 0x25,
                 attack | HIT_ARMOR);
    Wojigairon_SetPositionAndSpawnFlameTrail(self, spherePosition);
    partPoint.x = 0;
    partPoint.y = 0;
    partPoint.z = 0;
    TransformPointByModelPart(self, 6, &partPoint, spherePosition);
    partPoint.x = 0;
    partPoint.y = 0;
    partPoint.z = 0;
    TransformPointByModelPart(self, 7, &partPoint, capsuleEnd);
    AddHitCapsule(spherePosition, 20, capsuleEnd, 20, bodyHit,
                  ((uint32_t)self->index << 24 | (HIT_NO_LOCK_ON | 0x401000) | stats->hitStrength << 9),
                  attack | HIT_ARMOR);
    partPoint.x = 0;
    partPoint.y = 0;
    partPoint.z = 0;
    TransformPointByModelPart(self, 8, &partPoint, spherePosition);
    AddHitCapsule(capsuleEnd, 20, spherePosition, 20, bodyHit,
                  ((uint32_t)self->index << 24 | (HIT_NO_LOCK_ON | 0x401000) | stats->hitStrength << 9),
                  attack | HIT_ARMOR);
    partPoint.x = 0;
    partPoint.y = 0;
    partPoint.z = 0;
    TransformPointByModelPart(self, 9, &partPoint, spherePosition);
    partPoint.x = 0;
    partPoint.y = 0;
    partPoint.z = 0;
    TransformPointByModelPart(self, 10, &partPoint, capsuleEnd);
    AddHitCapsule(spherePosition, 20, capsuleEnd, 20, bodyHit,
                  ((uint32_t)self->index << 24 | (HIT_NO_LOCK_ON | 0x401000) | stats->hitStrength << 9),
                  attack | HIT_ARMOR);
    partPoint.x = 0;
    partPoint.y = 0;
    partPoint.z = 0;
    TransformPointByModelPart(self, 11, &partPoint, spherePosition);
    AddHitCapsule(capsuleEnd, 20, spherePosition, 20, bodyHit,
                  ((uint32_t)self->index << 24 | (HIT_NO_LOCK_ON | 0x401000) | stats->hitStrength << 9),
                  attack | HIT_ARMOR);
    partPoint.x = 0;
    partPoint.y = 0;
    partPoint.z = 0;
    TransformPointByModelPart(self, 12, &partPoint, spherePosition);
    partPoint.x = 0;
    partPoint.y = 0;
    partPoint.z = 0;
    TransformPointByModelPart(self, 13, &partPoint, capsuleEnd);
    AddHitCapsule(spherePosition, 20, capsuleEnd, 20, bodyHit,
                  ((uint32_t)self->index << 24 | (HIT_NO_LOCK_ON | 0x401000) | stats->hitStrength << 9),
                  attack | HIT_ARMOR);
    partPoint.x = 0;
    partPoint.y = 0;
    partPoint.z = 0;
    TransformPointByModelPart(self, 14, &partPoint, spherePosition);
    AddHitCapsule(capsuleEnd, 20, spherePosition, 20, bodyHit,
                  ((uint32_t)self->index << 24 | (HIT_NO_LOCK_ON | 0x401000) | stats->hitStrength << 9),
                  attack | HIT_ARMOR);
    partPoint.x = 0;
    partPoint.y = 0;
    partPoint.z = 0;
    TransformPointByModelPart(self, 15, &partPoint, spherePosition);
    partPoint.x = 0;
    partPoint.y = 0;
    partPoint.z = 0;
    TransformPointByModelPart(self, 16, &partPoint, capsuleEnd);
    AddHitCapsule(spherePosition, 20, capsuleEnd, 20, bodyHit,
                  ((uint32_t)self->index << 24 | (HIT_NO_LOCK_ON | 0x401000) | stats->hitStrength << 9),
                  attack | HIT_ARMOR);
    partPoint.x = 0;
    partPoint.y = 0;
    partPoint.z = 0;
    TransformPointByModelPart(self, 17, &partPoint, spherePosition);
    AddHitCapsule(capsuleEnd, 20, spherePosition, 20, bodyHit,
                  ((uint32_t)self->index << 24 | (HIT_NO_LOCK_ON | 0x401000) | stats->hitStrength << 9),
                  attack | HIT_ARMOR);
}

/* 0x800EF3C8 */
void Wojigairon_SaulKadaWindows_Variant2_RunStepWithHitSpheres(Actor *self)
{
    HitRecord *hit;
    EntityStats *stats;
    uint8_t contactDamage;
    ShortVector partPoint;
    PaddedShortVector spherePosition;
    PaddedShortVector capsuleEnd;
    hit = HIT_RECORD_DATA(self);
    stats = g_entityStats[self->type];
    if ((hit->flags & HIT_FROM_PLAYER) != 0) {
        self->tint = ENTITY_TINT_FLASH;
        PlaySoundAt(SOUND_ENEMY_HIT, &self->position.coordinates);
    }
    g_wojigaironWindowsSteps[self->step](self);
    contactDamage = stats->contactDamage;
    hit->x = self->previousPosition.x.parts.units;
    hit->z = self->previousPosition.z.parts.units;
    hit->flags = 0;
    partPoint.x = 0;
    partPoint.y = 0;
    partPoint.z = 0;
    TransformPointByModelPart(self, 0, &partPoint, &spherePosition);
    AddHitSphere(&spherePosition.x, hit,
                 (uint32_t)self->index << 24 | HIT_NO_LOCK_ON | HIT_CLASS_ENEMY | stats->hitStrength << 9 | 0x4b,
                 contactDamage | HIT_BODY);
    partPoint.x = 0;
    partPoint.y = -48;
    partPoint.z = 0;
    TransformPointByModelPart(self, 1, &partPoint, &spherePosition);
    AddHitSphere(&spherePosition.x, hit, (uint32_t)self->index << 24 | HIT_CLASS_ENEMY | stats->hitStrength << 9 | 0x25,
                 contactDamage | HIT_BODY);
    partPoint.x = 0;
    partPoint.y = -96;
    partPoint.z = 0;
    TransformPointByModelPart(self, 2, &partPoint, &spherePosition);
    AddHitSphere(&spherePosition.x, hit,
                 (uint32_t)self->index << 24 | HIT_NO_LOCK_ON | HIT_CLASS_ENEMY | stats->hitStrength << 9 | 0x57,
                 contactDamage | HIT_BODY);
    partPoint.x = 0;
    partPoint.y = -144;
    partPoint.z = 0;
    TransformPointByModelPart(self, 2, &partPoint, &spherePosition);
    AddHitSphere(&spherePosition.x, hit,
                 (uint32_t)self->index << 24 | HIT_NO_LOCK_ON | HIT_CLASS_ENEMY | stats->hitStrength << 9 | 0x57,
                 contactDamage | HIT_BODY);
    partPoint.x = 0;
    partPoint.y = 16;
    partPoint.z = -64;
    TransformPointByModelPart(self, 3, &partPoint, &spherePosition);
    AddHitSphere(&spherePosition.x, hit,
                 (uint32_t)self->index << 24 | HIT_NO_LOCK_ON | HIT_CLASS_ENEMY | stats->hitStrength << 9 | 0x32,
                 contactDamage | HIT_BODY);
    partPoint.x = 0;
    partPoint.y = 112;
    partPoint.z = 0;
    TransformPointByModelPart(self, 8, &partPoint, &spherePosition);
    AddHitSphere(&spherePosition.x, hit,
                 (uint32_t)self->index << 24 | HIT_NO_LOCK_ON | HIT_CLASS_ENEMY | stats->hitStrength << 9 | 0x32,
                 contactDamage | HIT_BODY);
    partPoint.x = 0;
    partPoint.y = 112;
    partPoint.z = 0;
    TransformPointByModelPart(self, 11, &partPoint, &spherePosition);
    AddHitSphere(&spherePosition.x, hit,
                 (uint32_t)self->index << 24 | HIT_NO_LOCK_ON | HIT_CLASS_ENEMY | stats->hitStrength << 9 | 0x32,
                 contactDamage | HIT_BODY);
    partPoint.x = 0;
    partPoint.y = 64;
    partPoint.z = 0;
    TransformPointByModelPart(self, 14, &partPoint, &spherePosition);
    AddHitSphere(&spherePosition.x, hit,
                 (uint32_t)self->index << 24 | HIT_NO_LOCK_ON | HIT_CLASS_ENEMY | stats->hitStrength << 9 | 0x25,
                 contactDamage | HIT_BODY);
    partPoint.x = 0;
    partPoint.y = 64;
    partPoint.z = -96;
    TransformPointByModelPart(self, 14, &partPoint, &spherePosition);
    AddHitSphere(&spherePosition.x, hit,
                 (uint32_t)self->index << 24 | HIT_NO_LOCK_ON | HIT_CLASS_ENEMY | stats->hitStrength << 9 | 0x25,
                 contactDamage | HIT_BODY);
    partPoint.x = 0;
    partPoint.y = 64;
    partPoint.z = 0;
    TransformPointByModelPart(self, 17, &partPoint, &spherePosition);
    AddHitSphere(&spherePosition.x, hit,
                 (uint32_t)self->index << 24 | HIT_NO_LOCK_ON | HIT_CLASS_ENEMY | stats->hitStrength << 9 | 0x25,
                 contactDamage | HIT_BODY);
    partPoint.x = 0;
    partPoint.y = 64;
    partPoint.z = -96;
    TransformPointByModelPart(self, 17, &partPoint, &spherePosition);
    AddHitSphere(&spherePosition.x, hit,
                 (uint32_t)self->index << 24 | HIT_NO_LOCK_ON | HIT_CLASS_ENEMY | stats->hitStrength << 9 | 0x25,
                 contactDamage | HIT_BODY);
    partPoint.x = 0;
    partPoint.y = 0;
    partPoint.z = 0;
    TransformPointByModelPart(self, 6, &partPoint, &spherePosition);
    partPoint.x = 0;
    partPoint.y = 0;
    partPoint.z = 0;
    TransformPointByModelPart(self, 7, &partPoint, &capsuleEnd);
    AddHitCapsule(&spherePosition.x, 20, &capsuleEnd.x, 20, hit,
                  (uint32_t)self->index << 24 | 0x481000 | stats->hitStrength << 9, contactDamage | HIT_BODY);
    partPoint.x = 0;
    partPoint.y = 0;
    partPoint.z = 0;
    TransformPointByModelPart(self, 8, &partPoint, &spherePosition);
    AddHitCapsule(&capsuleEnd.x, 20, &spherePosition.x, 20, hit,
                  (uint32_t)self->index << 24 | 0x481000 | stats->hitStrength << 9, contactDamage | HIT_BODY);
    partPoint.x = 0;
    partPoint.y = 0;
    partPoint.z = 0;
    TransformPointByModelPart(self, 9, &partPoint, &spherePosition);
    partPoint.x = 0;
    partPoint.y = 0;
    partPoint.z = 0;
    TransformPointByModelPart(self, 10, &partPoint, &capsuleEnd);
    AddHitCapsule(&spherePosition.x, 20, &capsuleEnd.x, 20, hit,
                  (uint32_t)self->index << 24 | 0x481000 | stats->hitStrength << 9, contactDamage | HIT_BODY);
    partPoint.x = 0;
    partPoint.y = 0;
    partPoint.z = 0;
    TransformPointByModelPart(self, 11, &partPoint, &spherePosition);
    AddHitCapsule(&capsuleEnd.x, 20, &spherePosition.x, 20, hit,
                  (uint32_t)self->index << 24 | 0x481000 | stats->hitStrength << 9, contactDamage | HIT_BODY);
    partPoint.x = 0;
    partPoint.y = 0;
    partPoint.z = 0;
    TransformPointByModelPart(self, 12, &partPoint, &spherePosition);
    partPoint.x = 0;
    partPoint.y = 0;
    partPoint.z = 0;
    TransformPointByModelPart(self, 13, &partPoint, &capsuleEnd);
    AddHitCapsule(&spherePosition.x, 20, &capsuleEnd.x, 20, hit,
                  (uint32_t)self->index << 24 | 0x481000 | stats->hitStrength << 9, contactDamage | HIT_BODY);
    partPoint.x = 0;
    partPoint.y = 0;
    partPoint.z = 0;
    TransformPointByModelPart(self, 14, &partPoint, &spherePosition);
    AddHitCapsule(&capsuleEnd.x, 20, &spherePosition.x, 20, hit,
                  (uint32_t)self->index << 24 | 0x481000 | stats->hitStrength << 9, contactDamage | HIT_BODY);
    partPoint.x = 0;
    partPoint.y = 0;
    partPoint.z = 0;
    TransformPointByModelPart(self, 15, &partPoint, &spherePosition);
    partPoint.x = 0;
    partPoint.y = 0;
    partPoint.z = 0;
    TransformPointByModelPart(self, 16, &partPoint, &capsuleEnd);
    AddHitCapsule(&spherePosition.x, 20, &capsuleEnd.x, 20, hit,
                  (uint32_t)self->index << 24 | 0x481000 | stats->hitStrength << 9, contactDamage | HIT_BODY);
    partPoint.x = 0;
    partPoint.y = 0;
    partPoint.z = 0;
    TransformPointByModelPart(self, 17, &partPoint, &spherePosition);
    AddHitCapsule(&capsuleEnd.x, 20, &spherePosition.x, 20, hit,
                  (uint32_t)self->index << 24 | 0x481000 | stats->hitStrength << 9, contactDamage | HIT_BODY);
}
