#include "angles.h"
#include "collision_shape.h"
#include "drache_ships.h"
#include "effects_small.h"
#include "entity.h"
#include "entity_allocators.h"
#include "entity_model_parts.h"
#include "entity_stats.h"
#include "entity_views.h"
#include "fixed_point.h"
#include "flag_names.h"
#include "frame_counter.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "geetz_wingtip_trail_work.h"
#include "hit_record.h"
#include "life_and_energy.h"
#include "mammoo.h"
#include "menu_data.h"
#include "minimap_runtime_state.h"
#include "model_part_transform_views.h"
#include "model_state_views.h"
#include "nakel.h"
#include "nakel_return.h"
#include "nakel_route.h"
#include "nakel_shot.h"
#include "player.h"
#include "player_hit_views.h"
#include "player_position_words.h"
#include "player_record.h"
#include "player_struct.h"
#include "pose.h"
#include "random.h"
#include "reaverbot_functions.h"
#include "render_data.h"
#include "scalar_types.h"
#include "scene_data.h"
#include "sound_names.h"
#include "stage_data.h"
#include "struct_copies.h"
#include "weapon_shot_states.h"
#include "world_functions.h"
#include "world_units.h"
#include "wrapped_weapon_updates.h"
#include "zimmerman_variant1_steps.h"

/* 0x800EA5F0 */
void Nakel_WaitForPlayer(Actor *self)
{
    short home[4];
    short playerPosition[4];
    short z;
    NakelData *data = NAKEL_DATA(self);
    if ((self->engineFlags & ENGINE_OUT_OF_VIEW) != 0) {
        self->state = 2;
        return;
    }
    if ((data->status & NAKEL_HEADING_HOME) == 0) {
        home[0] = self->spawn.values.spawnValue;
        z = self->spawn.values.spawnValue2;
        home[2] = z;
        home[1] = self->position.components.y.parts.units;
    } else {
        home[0] = data->homeX;
        z = data->homeZ;
        home[2] = z;
        home[1] = self->position.components.y.parts.units;
    }
    playerPosition[0] = g_player.position.components.x.parts.units;
    playerPosition[1] = g_player.position.components.y.parts.units;
    playerPosition[2] = g_player.position.components.z.parts.units;
    GetDistanceXZShort(playerPosition, home);
    if (GetDistanceXZShort(playerPosition, home) < 3000) {
        self->step = 4;
        self->phase = 0;
        self->subPhase = 1;
        self->animation = 13;
        data->timer = 0;
    }
}

/* 0x800E88E0 */
void UpdateNakel(Actor *self)
{
    NakelData *data = NAKEL_DATA(self);
    self->previousAnimation = self->animation;
    self->previousPosition = self->position.coordinates;
    SAVE_PREVIOUS_FACING(self);
    self->tint = ENTITY_TINT_NORMAL;
    self->wasAirborne = self->airborne;
    self->wasOnEntity = self->onEntity;
    g_nakelStates[self->state](self);
    if (self->animation == self->previousAnimation) {
        if ((data->status & NAKEL_HOLD_ANIMATION) == 0) {
            AdvancePrimaryAnimationFrame(self);
        } else {
            ProcessPrimaryAnimationFrame(self);
        }
    } else {
        SetPrimaryAnimationFrame(self, (uint32_t)self->animation, 0);
    }
    if ((data->status & NAKEL_SPINNING) != 0) {
        *(volatile uint16_t *)&g_poseParts[1].pitch =
            *(volatile uint16_t *)&g_poseParts[1].pitch + *(volatile uint16_t *)&self->moveHeading;
        *(volatile uint16_t *)&g_poseParts[2].pitch =
            *(volatile uint16_t *)&g_poseParts[2].pitch + *(volatile uint16_t *)&self->moveHeading;
        *(volatile uint16_t *)&g_poseParts[3].pitch =
            *(volatile uint16_t *)&g_poseParts[3].pitch + *(volatile uint16_t *)&self->moveHeading;
    }
    UpdateAnimationRootTransform(self);
}

/* 0x800E8F00 */
void Nakel_SwimSubmerged(Actor *self)
{
    NakelData *data = (NakelData *)&self->data;
    NakelHitData *partHits = NAKEL_DATA(self)->hits;
    ResidualVector target;
    PaddedShortVector position;
    uint32_t distance;
    uint32_t signal;
    int heading;
    signed char i;

    if (data->status & NAKEL_HOLDING_BACK) {
        if (!(data->status & NAKEL_HEADING_HOME)) {
            target = MakeHeadingVectorXZ((int16_t)(data->homeHeading + ANGLE_180), 1200);
            target.x = self->spawn.values.spawnValue + target.x;
            target.z = self->spawn.values.spawnValue2 + target.z;
            target.y = self->position.components.y.parts.units;
        } else {
            target = MakeHeadingVectorXZ(data->homeHeading, 1200);
            target.x = data->homeX + target.x;
            target.z = data->homeZ + target.z;
            target.y = self->position.components.y.parts.units;
        }
        MoveEntityLocal((struct EntityBody *)self, 0, 0, -384);
        position.x = self->position.components.x.parts.units;
        position.y = self->position.components.y.parts.units;
        position.z = self->position.components.z.parts.units;
        if (GetDistanceXZShort(&position.x, &target.x) >= 300) {
            heading = GetHeadingToShort(&target.x, &position.x);
            TurnEntityToward((struct EntityBody *)self, heading, 48);
        }
        data->countdown--;
        if (!(data->status & NAKEL_HEADING_HOME)) {
            target.x = self->spawn.values.spawnValue;
            target.z = self->spawn.values.spawnValue2;
            target.y = self->position.components.y.parts.units;
        } else {
            target.x = data->homeX;
            target.z = data->homeZ;
            target.y = self->position.components.y.parts.units;
        }
        position.x = g_player.position.components.x.parts.units;
        position.y = g_player.position.components.y.parts.units;
        position.z = g_player.position.components.z.parts.units;
        distance = GetDistanceXZShort(&position.x, &target.x);
        if (distance > 3000) {
            self->step = 7;
            self->headPitchData.stepChanged = 1;
            return;
        }
        if (!(g_frameCounter & 7)) {
            SpawnFlameTrail((EntityBody *)self, 0, &target.x);
        }
        if ((signed char)data->countdown == 0) {
            if (self->variant & 1) {
                if (distance < 2900) {
                    data->status ^= NAKEL_HOLDING_BACK;
                } else {
                    data->countdown = 1;
                }
            } else {
                if (distance < 2900 && IsOffScreenAndFar(&self->position.coordinates, 0) == 0) {
                    data->status ^= NAKEL_HOLDING_BACK;
                } else {
                    data->countdown = 1;
                }
            }
        }
        return;
    }
    if (!(data->status & NAKEL_HEADING_HOME)) {
        target.x = self->spawn.values.spawnValue;
        target.z = self->spawn.values.spawnValue2;
    } else {
        target.x = data->homeX;
        target.z = data->homeZ;
    }
    target.y = self->position.components.y.parts.units;
    position.x = self->position.components.x.parts.units;
    position.y = self->position.components.y.parts.units;
    position.z = self->position.components.z.parts.units;
    if ((self->variant & 2) && (signed char)data->direction < 0) {
        data->direction = NEXT_RANDOM2() & 1;
        if (data->previousDirection == data->direction) {
            if (data->moveCount > 3) {
                /* Both branches select direction 1. */
                if (data->direction) {
                    data->direction = 1;
                    data->moveCount = 0;
                } else {
                    data->direction = 1;
                    data->moveCount = 0;
                }
            } else {
                data->moveCount++;
            }
        } else {
            data->moveCount = 0;
        }
    }
    if (!(self->variant & 0x7f) || data->direction == 0) {
        distance = 400;
    } else {
        distance = 200;
    }
    if (GetDistanceXZShort(&position.x, &target.x) >= distance) {
        if (!(data->status & NAKEL_HEADING_HOME)) {
            heading = GetHeadingToShort(&target.x, &position.x);
            TurnEntityToward((struct EntityBody *)self, heading, 64);
        } else {
            heading = GetHeadingToShort(&target.x, &position.x);
            TurnEntityToward((struct EntityBody *)self, heading, 64);
        }
        MoveEntityLocal((struct EntityBody *)self, 0, 0, -384);
        self->position.components.y.parts.units = data->groundY + 208;
        if (!(g_frameCounter & 7)) {
            SpawnFlameTrail((EntityBody *)self, 0, &target.x);
        }
        return;
    }
    if (!(data->status & NAKEL_HEADING_HOME)) {
        target.x = data->homeX;
        target.z = data->homeZ;
        target.y = self->position.components.y.parts.units;
        position.x = self->position.components.x.parts.units;
        position.y = self->position.components.y.parts.units;
        position.z = self->position.components.z.parts.units;
    } else {
        target.x = self->spawn.values.spawnValue;
        target.z = self->spawn.values.spawnValue2;
        target.y = self->position.components.y.parts.units;
        position.x = self->position.components.x.parts.units;
        position.y = self->position.components.y.parts.units;
        position.z = self->position.components.z.parts.units;
    }
    heading = GetHeadingToShort(&target.x, &position.x);
    if ((uint32_t)(ShortestAngleDelta12(self->rotation.heading, heading) + 64) <= 128) {
        if (!(self->variant & 0x7f) || data->direction == 0) {
            signal = ReadAreaSignal(data->areaSignal, 0) & 3;
            if (signal != 3) {
                self->step = 1;
                self->headPitchData.stepChanged = 1;
                data->previousDirection = data->direction;
                data->direction = -1;
                self->animation = 0;
                PlaySoundAt(SOUND_NAKEL_EMERGE, &self->position.coordinates);
                data->status |= NAKEL_SIGNALING;
                if (signal & 1) {
                    data->signalBits = 2;
                } else {
                    data->signalBits = 1;
                }
                MoveEntityLocal((struct EntityBody *)self, 0, 2816, 4864);
                data->status ^= NAKEL_EXPOSED;
                for (i = 4; i < 11; i++) {
                    self->parts[i].display &= ~PART_HIDDEN;
                }
                heading = GetHeadingTo(&g_player.position.coordinates, &self->position.coordinates);
                TurnEntityToward((struct EntityBody *)self, heading, 64);
            } else {
                data->countdown = 127;
                data->status |= NAKEL_HOLDING_BACK;
            }
        } else {
            if ((self->variant & 1) || data->direction == 1) {
                self->step = 5;
                self->headPitchData.stepChanged = 1;
                data->previousDirection = data->direction;
                data->direction = -1;
                self->animation = 12;
                data->timer = 10;
                data->status ^= NAKEL_EXPOSED;
                for (i = 4; i < 11; i++) {
                    self->parts[i].display &= ~PART_HIDDEN;
                }
                if (!(data->status & NAKEL_HEADING_HOME)) {
                    data->status |= NAKEL_HEADING_HOME;
                    heading = GetHeadingToShort(&target.x, &position.x);
                    TurnEntityToward((struct EntityBody *)self, heading, 64);
                } else {
                    data->status ^= NAKEL_HEADING_HOME;
                    heading = GetHeadingToShort(&target.x, &position.x);
                    TurnEntityToward((struct EntityBody *)self, heading, 64);
                }
                partHits->splashPoints[0].position.x = self->position.components.x.parts.units;
                partHits->splashPoints[0].position.y = self->position.components.y.parts.units;
                partHits->splashPoints[0].position.z = self->position.components.z.parts.units;
                PlaySoundAt(SOUND_NAKEL_EMERGE, &self->position.coordinates);
            }
        }
    } else {
        if (!(data->status & NAKEL_HEADING_HOME)) {
            heading = GetHeadingToShort(&target.x, &position.x);
            TurnEntityToward((struct EntityBody *)self, heading, 64);
        } else {
            heading = GetHeadingToShort(&target.x, &position.x);
            TurnEntityToward((struct EntityBody *)self, heading, 64);
        }
    }
}

/* 0x800E9BAC */
void Nakel_DiveUnder(Actor *self)
{
    NakelData *data = NAKEL_DATA(self);
    NakelHitData *partHits;
    int k;
    signed char i;
    short position[3];
    short splashPoint[3];
    partHits = data->hits;
    switch (self->phase) {
        case 0:
            if ((signed char)self->animationStatus < 0) {
                self->animation = 5;
                MoveEntityLocal((struct EntityBody *)self, 0, -5792, -832);
                self->phase++;
            }
            break;
        case 1:
            if (0 <= (signed char)self->animationStatus) {
                k = (signed char)self->animationPose;
                MoveEntityLocal((struct EntityBody *)self, 0, (uint16_t)g_nakelPoseRise[k] << 4,
                                (uint16_t)g_nakelPoseAdvance[k] << 4);
                if (3 == (signed char)self->animationPose) {
                    partHits->splashPoints[1].position.x = self->position.components.x.parts.units;
                    partHits->splashPoints[1].position.y = self->position.components.y.parts.units;
                    partHits->splashPoints[1].position.z = self->position.components.z.parts.units;
                    PlaySoundAt(SOUND_NAKEL_DIVE, &self->position.coordinates);
                }
                if ((signed char)self->animationPose >= 3 && (g_frameCounter & 3) == 0) {
                    splashPoint[0] = partHits->splashPoints[1].position.x;
                    splashPoint[1] = 144 + partHits->splashPoints[1].position.y;
                    splashPoint[2] = partHits->splashPoints[1].position.z;
                    SpawnFlameTrail((EntityBody *)self, 1, splashPoint);
                }
            } else {
                if ((signed char)data->timer != 0) {
                    data->status |= NAKEL_EXPOSED;
                    data->timer--;
                    MoveEntityLocal((struct EntityBody *)self, 0, 304, -2192);
                    return;
                }
                for (i = 4; i < 11; i++) {
                    self->parts[i].display = (signed char)self->parts[i].display | PART_HIDDEN;
                }
                self->headPitchData.stepChanged = 1;
                self->animation = 13;
                self->step++;
                data->timer = 66;
                k = ReadAreaSignal(data->areaSignal, 0);
                RaiseAreaSignal(data->areaSignal, k ^ data->signalBits);
                data->signalBits = 0;
                if ((data->status & NAKEL_HEADING_HOME) == 0) {
                    self->rotation.heading = (data->homeHeading + ANGLE_180) & ANGLE_MASK;
                    position[0] = self->spawn.values.spawnValue;
                    position[2] = self->spawn.values.spawnValue2;
                    position[1] = self->position.components.y.parts.units;
                    MoveShortPositionAtHeading(position, self->rotation.heading, 0, 0, -32767);
                    self->position.components.x.parts.units = position[0];
                    self->position.components.z.parts.units = position[2];
                } else {
                    self->rotation.heading = data->homeHeading;
                    position[0] = data->homeX;
                    position[2] = data->homeZ;
                    position[1] = self->position.components.y.parts.units;
                    MoveShortPositionAtHeading(position, self->rotation.heading, 0, 0, -32767);
                    self->position.components.x.parts.units = position[0];
                    self->position.components.z.parts.units = position[2];
                }
            }
            break;
    }
}

/* 0x800E9E60 */
void Nakel_RiseToSwimDepth(Actor *self)
{
    uint32_t heading;
    int groundHeight;
    short destination[4];
    short here[4];
    NakelData *data = NAKEL_DATA(self);
    if ((signed char)data->timer != 0) {
        data->timer--;
        return;
    }
    if ((data->status & NAKEL_HEADING_HOME) == 0) {
        destination[0] = self->spawn.values.spawnValue;
        destination[2] = self->spawn.values.spawnValue2;
    } else {
        destination[0] = data->homeX;
        destination[2] = data->homeZ;
    }
    destination[1] = self->position.components.y.parts.units;
    here[0] = self->position.components.x.parts.units;
    here[1] = self->position.components.y.parts.units;
    here[2] = self->position.components.z.parts.units;
    /* Both branches are the same in the game's code. */
    if ((data->status & NAKEL_HEADING_HOME) == 0) {
        heading = GetHeadingToShort(destination, here);
        TurnEntityToward((struct EntityBody *)self, heading, 64);
    } else {
        heading = GetHeadingToShort(destination, here);
        TurnEntityToward((struct EntityBody *)self, heading, 64);
    }
    MoveEntityLocal((struct EntityBody *)self, 0, -304, -256);
    groundHeight = data->groundY;
    if (groundHeight + 208 > self->position.components.y.parts.units) {
        self->step = 0;
        self->position.components.y.parts.units = groundHeight + 208;
        self->headPitchData.timer = 1;
        data->timer = 2;
        if (self->subPhase == 0) {
            data->countdown = 127;
            data->status |= NAKEL_HOLDING_BACK;
            return;
        }
        data->countdown = 1;
        data->status |= NAKEL_HOLDING_BACK;
        self->subPhase = 0;
        return;
    }
    if ((g_frameCounter & 7) == 0) {
        SpawnFlameTrail((EntityBody *)self, 0, destination);
    }
}

/* 0x800E9FD8 */
void Nakel_LeapAcross(Actor *self)
{
    int frame;
    signed char i;
    NakelData *data = NAKEL_DATA(self);
    NakelHitData *hits;
    ShortVector splashPoint;
    hits = data->hits;
    if ((signed char)self->animationStatus >= 0) {
        frame = (signed char)self->animationPose;
        MoveEntityLocal((struct EntityBody *)self, 0, (uint32_t)g_nakelLeapAcrossFrameMoveY[frame] << 4,
                        (uint32_t)g_nakelLeapAcrossFrameMoveZ[frame] << 4);
        if ((signed char)self->animationPose == 24) {
            hits->splashPoints[1].position.x = self->position.components.x.parts.units;
            hits->splashPoints[1].position.y = self->position.components.y.parts.units;
            hits->splashPoints[1].position.z = self->position.components.z.parts.units;
            PlaySoundAt(SOUND_NAKEL_DIVE, &self->position.coordinates);
        }
        if ((signed char)self->animationPose > 19) {
            data->status |= NAKEL_EXPOSED;
        }
        if ((g_frameCounter & 7) == 0) {
            splashPoint.x = hits->splashPoints[0].position.x;
            splashPoint.y = hits->splashPoints[0].position.y - 144;
            splashPoint.z = hits->splashPoints[0].position.z;
            SpawnFlameTrail((EntityBody *)self, 1, &splashPoint.x);
        }
        if ((signed char)self->animationPose >= 24 && (g_frameCounter & 7) == 0) {
            splashPoint.x = hits->splashPoints[1].position.x;
            splashPoint.y = hits->splashPoints[1].position.y - 144;
            splashPoint.z = hits->splashPoints[1].position.z;
            SpawnFlameTrail((EntityBody *)self, 1, &splashPoint.x);
        }
    } else {
        if ((signed char)data->timer != 0) {
            MoveEntityLocal((struct EntityBody *)self, 0, 752, -656);
            data->timer--;
            return;
        }
        for (i = 4; i < 11; i++) {
            self->parts[i].display = (signed char)self->parts[i].display | PART_HIDDEN;
        }
        self->step = 4;
        self->phase = 0;
        self->headPitchData.stepChanged = 1;
        self->animation = 13;
        data->timer = 66;
    }
}

/* 0x800EA1D8 */
void Nakel_BreakApart(Actor *self)
{
    NakelData *data = NAKEL_DATA(self);
    ShortVector onPart;
    ShortVector point;
    signed char partIndex;
    Model *explosion;
    if (self->phase == 0) {
        if ((signed char)data->countdown == 0) {
            self->phase++;
        } else {
            data->countdown--;
        }
        if (self->subPhase == 0) {
            self->subPhase++;
            for (partIndex = 0; partIndex < 9; partIndex++) {
                if (partIndex == 0) {
                    onPart.x = 0;
                    onPart.y = -16;
                    onPart.z = -72;
                } else {
                    onPart.x = 0;
                    onPart.y = 8;
                    onPart.z = 20;
                }
                TransformPointByModelPart(self, partIndex, &onPart, &point);
                explosion = CreateCommonModel();
                if (explosion == 0) {
                    continue;
                }
                explosion->flags = 1;
                explosion->type = 8;
                explosion->variant = 0;
                explosion->spawnFlags |= 2;
                explosion->position.components.x.parts.units = point.x;
                explosion->position.components.y.parts.units = point.y;
                explosion->position.components.z.parts.units = point.z;
                explosion->spawn.values.spawnValue = 0x60;
                explosion->spawn.values.spawnValue2 = 0x28;
            }
        }
    } else if ((signed char)data->timer == 0) {
        if (data->direction < 9) {
            if (data->direction == 0) {
                onPart.x = 0;
                onPart.y = -16;
                onPart.z = -72;
            } else {
                onPart.x = 0;
                onPart.y = 8;
                onPart.z = 32;
            }
            TransformPointByModelPart(self, data->direction, &onPart, &point);
            explosion = CreateCommonModel();
            if (explosion != 0) {
                explosion->flags = 1;
                explosion->type = 7;
                explosion->variant = 0;
                explosion->spawnFlags |= 2;
                explosion->position.components.x.parts.units = point.x;
                explosion->position.components.y.parts.units = point.y;
                explosion->position.components.z.parts.units = point.z;
                explosion->spawn.values.spawnValue = 0x80;
                explosion->spawn.values.spawnValue2 = 0;
            }
            partIndex = data->direction;
            if (partIndex == 0) {
                for (partIndex = 0; partIndex < 3; partIndex++) {
                    self->parts[partIndex].display = (signed char)self->parts[partIndex].display | PART_HIDDEN;
                }
            } else {
                self->parts[partIndex + 2].display |= PART_HIDDEN;
            }
            data->timer = 2;
            data->direction++;
        } else {
            self->state = 2;
            CountEnemyDefeat();
        }
    } else {
        data->timer--;
    }
}

/* 0x800EC2CC */
void Nakel_Init(Actor *self)
{
    NakelData *data = NAKEL_DATA(self);
    uint8_t *partGroup;
    NakelHitData *slot;
    int life;
    signed char i;
    ResidualVector forward;

    self->flags |= ENTITY_VISIBLE;
    if (AttachEntityModelDefault(self) == 0) {
        RemoveActor(self);
        return;
    }
    self->animation = 13;
    self->previousAnimation = ANIMATION_NONE;
    life = EntityStatsOf(self->type)->life;
    self->maxLife = life;
    self->life = life;
    self->collisionShape = &g_nakelCollisionShape;
    self->extraCollisionShapes = 0;
    self->extraCollisionShapeCount = 0;
    *(uint32_t *)&self->velocity = 0;
    *(uint32_t *)&self->velocity.z = 0;
    self->rotation.roll = 0;
    self->rotation.pitch = 0;
    self->moveHeading = 0;
    self->airborne = 0;
    self->onEntity = 0;
    self->groundEntity = 0;
    self->entityCollision = 0;
    partGroup = GetModelPartGroup(self, 2);
    data->hits = slot = (NakelHitData *)(partGroup + 0x60);
    data->status = 1;
    data->countdown = 0;
    forward = MakeHeadingVectorXZ(self->rotation.heading, 768);
    data->homeX = self->spawn.values.spawnValue + forward.x;
    data->homeZ = self->spawn.values.spawnValue2 + forward.z;
    data->homeHeading = self->rotation.heading;
    data->previousDirection = data->direction = -1;
    data->moveCount = 0;
    data->damageTaken = 0;
    data->areaSignal = FindAreaSignalForEntity(self, 0);
    data->signalBits = 0;
    slot->hits[0].flags = 0;
    slot->hits[1].flags = 0;
    for (i = 4; i < 11; i++) {
        self->parts[i].display = (signed char)self->parts[i].display | PART_HIDDEN;
    }
    data->groundY = self->position.components.y.parts.units;
    self->position.components.y.parts.units = GetEntityFloorHeight((EntityBody *)self) + 320;
    self->state = 1;
    self->step = 8;
    self->subPhase = 1;
}

/* 0x800E8BFC */
void Nakel_Fight(Actor *self)
{
    short oldLife;
    NakelHitData *hits;
    EntityStats *stats;
    signed char partIndex;
    ShortVector onPart;
    PaddedShortVector point;
    uint32_t signal;
    NakelData *data = NAKEL_DATA(self);
    hits = data->hits;
    if ((hits->hits[0].flags & HIT_FROM_PLAYER) != 0 && (data->status & NAKEL_DEFEATED) == 0) {
        self->tint = ENTITY_TINT_FLASH;
        oldLife = self->life;
        if (AddEntityLife(self, -(int)(hits->hits[0].flags & HIT_DAMAGE)) != 0) {
            data->status |= NAKEL_DEFEATED | NAKEL_HOLD_ANIMATION;
            self->step = 6;
            self->phase = 0;
            self->subPhase = 0;
            data->countdown = 40;
            data->timer = 0;
            data->direction = 0;
        } else {
            if ((data->status & NAKEL_EXPOSED) != 0) {
                if (data->damageTaken > g_entityStats[self->type]->stunDamage) {
                    data->damageTaken = 0;
                    data->status |= NAKEL_STUNNED;
                } else {
                    data->damageTaken += oldLife - self->life;
                }
            }
            PlaySoundAt(SOUND_ENEMY_HIT, &self->position.coordinates);
        }
    }
    self->headPitchData.stepChanged = 0;
    g_nakelFightSteps[self->step](self);
    if (self->step != 8) {
        if ((data->status & NAKEL_SIGNALING) != 0) {
            signal = ReadAreaSignal(data->areaSignal, 0);
            RaiseAreaSignal(data->areaSignal, signal | data->signalBits);
        }
        if ((data->status & NAKEL_DEFEATED) == 0) {
            hits->hits[0].flags = 0;
            hits->hits[1].flags = 0;
            partIndex = 10;
            stats = g_entityStats[self->type];
            for (; partIndex > 1; --partIndex) {
                if (partIndex == 2) {
                    onPart.x = 0;
                    onPart.y = -16;
                    onPart.z = -72;
                } else {
                    onPart.x = 0;
                    onPart.y = 8;
                    onPart.z = 32;
                }
                TransformPointByModelPart(self, partIndex, &onPart, &point);
                if (partIndex == 2) {
                    if ((data->status & NAKEL_EXPOSED) != 0) {
                        AddHitSphere(&point.x, &hits->hits[0],
                                     (uint32_t)self->index << 24 | (HIT_NO_LOCK_ON | HIT_CLASS_ENEMY) |
                                         stats->hitStrength << 9 | 0x24,
                                     stats->contactDamage | (HIT_BODY | HIT_NO_DANGER_WARNING));
                    } else {
                        AddHitSphere(&point.x, &hits->hits[0],
                                     (uint32_t)self->index << 24 | HIT_CLASS_ENEMY | stats->hitStrength << 9 | 0x24,
                                     stats->contactDamage | HIT_BODY);
                    }
                } else if (self->animation != 13) {
                    AddHitSphere(&point.x, &hits->hits[1],
                                 (uint32_t)self->index << 24 | (HIT_NO_LOCK_ON | HIT_CLASS_ENEMY) |
                                     stats->hitStrength << 9 | 0x24,
                                 stats->contactDamage | (HIT_ARMOR | HIT_NO_DANGER_WARNING));
                }
            }
        }
    }
}

/* 0x800EA470 */
void Nakel_SinkToBottom(Actor *self)
{
    NakelData *data;
    ResidualVector target;
    PaddedShortVector position;
    int angle;
    data = (NakelData *)&self->data;
    if (!(data->status & NAKEL_HEADING_HOME)) {
        target = MakeHeadingVectorXZ((int16_t)(data->homeHeading + ANGLE_180), 1200);
        target.x = self->spawn.values.spawnValue + target.x;
        target.z = self->spawn.values.spawnValue2 + target.z;
        target.y = self->position.components.y.parts.units;
    } else {
        target = MakeHeadingVectorXZ(data->homeHeading, 1200);
        target.x = data->homeX + target.x;
        target.z = data->homeZ + target.z;
        target.y = self->position.components.y.parts.units;
    }
    MoveEntityLocal((struct EntityBody *)self, 0, 304, -384);
    position.x = self->position.components.x.parts.units;
    position.y = self->position.components.y.parts.units;
    position.z = self->position.components.z.parts.units;
    if (GetDistanceXZShort(&position.x, &target.x) >= 300) {
        angle = GetHeadingToShort(&target.x, &position.x);
        TurnEntityToward((struct EntityBody *)self, angle, 32);
    }
    data->countdown--;
    if (data->groundY + 208 > self->position.components.y.parts.units) {
        if (g_frameCounter & 7) {
            SpawnFlameTrail((EntityBody *)self, 0, &target.x);
        }
    } else if (data->groundY + 320 <= self->position.components.y.parts.units) {
        self->step = 8;
    }
}

/* 0x800E95B4 */
void Nakel_RiseToSurface(Actor *self)
{
    NakelData *data;
    uint8_t flags;
    int playerHeading;
    data = (NakelData *)&self->data;
    if ((signed char)self->animationStatus >= 0) {
        MoveEntityLocal((struct EntityBody *)self, 0,
                        g_nakelRiseToSurfaceFrameMoveY[(signed char)self->animationPose] << 4,
                        g_nakelRiseToSurfaceFrameMoveZ[(signed char)self->animationPose] << 4);
    } else {
        self->step = 2;
        data->status |= NAKEL_SPINNING;
        flags = data->status;
        if ((flags & NAKEL_STUNNED) != 0) {
            data->countdown = 18;
            NEXT_RANDOM2();
            if ((g_randomSeed & 1) != 0) {
                self->animation = 6;
                self->phase = 0;
                MoveEntityLocal((struct EntityBody *)self, 0, 0, -3200);
            } else {
                self->animation = 9;
                self->phase = 1;
                MoveEntityLocal((struct EntityBody *)self, 0, 0, -3200);
            }
        } else {
            data->countdown = 12;
            self->animation = 1;
            data->timer = 3;
            self->phase = 0;
            MoveEntityLocal((struct EntityBody *)self, 0, 0, -3200);
        }
    }
    playerHeading = GetHeadingTo(&g_player.position.coordinates, &self->position.coordinates);
    TurnEntityToward((struct EntityBody *)self, playerHeading, 64);
}

/* 0x800FAF50, 0x800FAF78, 0x8010071C */
uint16_t g_nakelRiseToSurfaceFrameMoveY[26] = {
    0xFF67, 0xFF89, 0xFFAA, 0xFFCD, 0xFFEE, 0xFFFD, 0xFFFC, 24,     25,     24,     25, 24, 25,
    11,     11,     0xFFEC, 0xFFEF, 0xFFF1, 0xFFF3, 0xFFF7, 0xFFFA, 0xFFFC, 0xFFFF, 0,  0,  0,
};

/* 0x800FAF84, 0x800FAFAC, 0x80100750 */
uint16_t g_nakelRiseToSurfaceFrameMoveZ[26] = {
    0xFFA0, 0xFFB5, 0xFFCA, 0xFFE0, 0xFFF5, 0xFFFA, 0xFFFA, 0xFFF1, 0xFFF1, 0xFFF1, 0xFFF1, 0xFFF1, 0xFFF1,
    0xFFFA, 0xFFFA, 106,    87,     67,     48,     29,     10,     0xFFFC, 0xFFFB, 0,      0,      0,
};

/* 0x800E9704 */
void Nakel_SpinAndFire(Actor *self)
{
    EntityPosition aimPoint;
    PartPosition target;
    PaddedShortVector home;
    PaddedShortVector playerPoint;
    PaddedShortVector position;
    SceneObject *shot;
    Player *player;
    PartPosition *muzzlePosition;
    uint32_t distance;
    int angle;
    int angleDelta;
    signed char i;
    NakelData *data = (NakelData *)&self->data;
    if ((signed char)self->animationStatus < 0) {
        if (data->status & NAKEL_STUNNED) {
            if (self->phase == 0) {
                if (self->animation == 7) {
                    self->previousAnimation = ANIMATION_NONE;
                }
                self->animation = 7;
            } else {
                if (self->animation == 10) {
                    self->previousAnimation = ANIMATION_NONE;
                }
                self->animation = 10;
            }
        } else if ((signed char)data->timer == 0) {
            if (self->phase == 0) {
                self->animation = 2;
                data->timer = 3;
                self->phase++;
            } else {
                self->animation = 3;
                data->timer = 3;
                self->phase--;
            }
        } else {
            data->timer--;
        }
    }
    if (self->animationEvents & 1) {
        data->countdown--;
        shot = CreateStageObject();
        if (shot != 0) {
            shot->flags = 1;
            shot->type = 0;
            shot->spawnFlags |= 2;
            muzzlePosition = GetModelPartPosition(self, 2);
            shot->position.components.x.parts.units = muzzlePosition->x;
            shot->position.components.y.parts.units = muzzlePosition->y;
            shot->position.components.z.parts.units = muzzlePosition->z;
            SCENE_OBJECT_DATA(shot)->velocity.xy = 0;
            shot->velocity.z = -768;
            aimPoint = g_player.position.coordinates;
            aimPoint.y.parts.units -= 100;
            if (IsOffScreenAndFar(&self->position.coordinates, 0) == 0) {
                shot->rotation.pitch = GetPitchTo(&shot->position.coordinates, &aimPoint) + ANGLE_180;
                shot->rotation.heading = self->rotation.heading;
            } else {
                shot->rotation.pitch = GetPitchTo(&shot->position.coordinates, &aimPoint) +
                                       (int16_t)((NEXT_RANDOM2() & 0x7f) + ANGLE_180) - 63;
                shot->rotation.heading = self->rotation.heading + (NEXT_RANDOM2() & 0x7f) - 63;
            }
            shot->rotation.roll = 0;
            shot->spawn.values.spawnValue = 0x96;
            shot->spawn.settings.spawnSetting3 = g_entityStats[self->type]->attackDamage;
        }
    }
    home.x = self->spawn.values.spawnValue;
    home.z = self->spawn.values.spawnValue2;
    home.y = self->position.components.y.parts.units;
    player = &g_player;
    playerPoint.x = player->position.components.x.parts.units;
    playerPoint.y = player->position.components.y.parts.units;
    playerPoint.z = player->position.components.z.parts.units;
    distance = GetDistanceXZShort(&playerPoint.x, &home.x);
    if ((signed char)data->countdown != 0 && distance <= 3000) {
        angle = GetHeadingTo(&player->position.coordinates, &self->position.coordinates);
        TurnEntityToward((struct EntityBody *)self, angle, 64);
        if (data->status & NAKEL_SPINNING) {
            target = player->partPositions[1];
            angle = GetPitchToShort(&GetModelPartPosition(self, 2)->x, &target.x) + ANGLE_180;
            angleDelta = ShortestAngleDelta12(self->moveHeading, angle);
            if (angleDelta + 32 > 64) {
                if (angleDelta > 0) {
                    self->moveHeading += 32;
                } else {
                    self->moveHeading -= 32;
                }
            } else {
                self->moveHeading = angle;
            }
            angle = ShortestAngleDelta12(0, self->moveHeading);
            if (angle > ANGLE_45) {
                self->moveHeading = ANGLE_45;
            } else if (angle < -ANGLE_45) {
                self->moveHeading = -ANGLE_45;
            }
        }
        if (!(g_frameCounter & 7)) {
            position.x = self->position.components.x.parts.units;
            position.y = self->position.components.y.parts.units;
            position.z = self->position.components.z.parts.units;
            SpawnFlameTrail((EntityBody *)self, 1, &position.x);
        }
    } else if ((signed char)self->animationStatus < 0) {
        self->step = 3;
        self->headPitchData.stepChanged = 1;
        if (data->status & NAKEL_STUNNED) {
            if (self->animation == 7)
                self->animation = 8;
            else
                self->animation = 11;
        } else {
            self->animation = 4;
        }
        self->phase = 0;
        data->status = (data->status | NAKEL_EXPOSED) ^ 0x82;
        self->moveHeading = 0;
        data->timer = 5;
        for (i = 8; i < 11; i++) {
            self->parts[i].display &= ~PART_HIDDEN;
        }
    }
}
