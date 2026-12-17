#include "ps1_libgte.h"
#include "angles.h"
#include "collision_shape.h"
#include "common_unit_work.h"
#include "entity.h"
#include "entity_stats.h"
#include "entity_views.h"
#include "event_scene.h"
#include "fixed_point.h"
#include "flag_names.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "geetz_wingtip_trail_work.h"
#include "main_flow_functions.h"
#include "model_variant_data.h"
#include "player.h"
#include "random.h"
#include "scalar_types.h"
#include "scene_entity_functions.h"
#include "state_tables.h"
#include "struct_copies.h"
#include "townsperson.h"
#include "townsperson_data.h"
#include "townsperson_collision.h"
#include "world_functions.h"
#include "townsperson_yosyonke_walk.h"
#include "entity_sight_checks.h"
#include "townsperson_kimotoma_states.h"
#include "hit_record.h"
#include "player_struct.h"
#include "pose.h"
#include "townsperson_yosyonke_a_update.h"
#include "entity_animation_functions.h"
#include "entity_model_parts.h"

/* 0x800E8BF4 */
void Townsperson_KimotomaEVariant1_RunVariant(Actor *self)
{
    if (self->variant == 0) {
        Townsperson_KimotomaEVariant1_RunStep(self);
        return;
    }
    Townsperson_RemoveIfFlagSet(self);
}

/* 0x800E94BC */
void UpdateTownsperson_SulphurBottomVariant1(Actor *self)
{
    TownspersonTurnerData *data = TOWNSPERSON_TURNER_DATA(self);
    signed char lookTarget;
    EventScene *scene = &g_eventScene;
    self->previousPosition = self->position.coordinates;
    SAVE_PREVIOUS_FACING(self);
    self->previousAnimation = self->animation;
    if (self->state == 0) {
        if (AttachEntityModelVariant(self, &g_townspersonSulphurBottomModels[self->variant].model) == 0) {
            RemoveActor(self);
            return;
        }
        self->collisionShape = &g_townspersonSulphurBottomCollisionShapes[self->variant];
        ZeroWordRange(data, &self->data.words[7]);
        ENTITY_START_STATE(self, 1);
        self->animation = 0;
        self->previousAnimation = ANIMATION_NONE;
        data->scene.sulphurBottom.goalHeading = self->rotation.heading;
        data->scene.sulphurBottom.turnSpeed = 0;
    }
    if ((self->flags & ENTITY_ACTIVE) != 0) {
        if ((signed char)self->spawn.settings.spawnSetting != -1) {
            self->animation = self->spawn.settings.spawnSetting;
            self->previousAnimation = ANIMATION_NONE;
            *(signed char *)&self->spawn.settings.spawnSetting = -1;
        }
        if ((signed char)self->spawn.settings.spawnSetting2 != 0) {
            data->scene.sulphurBottom.goalHeading =
                (signed char)self->spawn.settings.spawnSetting2 * 4 + self->rotation.heading;
            self->spawn.settings.spawnSetting2 = 0;
        }
        if ((signed char)self->spawn.settings.spawnSetting3 != 0) {
            data->scene.sulphurBottom.turnSpeed = ((signed char)self->spawn.settings.spawnSetting3 * 4) & ANGLE_MASK;
            self->spawn.settings.spawnSetting3 = 0;
        }
        lookTarget = self->spawn.settings.spawnSetting4;
        if (lookTarget != -1) {
            if (lookTarget < 32) {
                data->scene.sulphurBottom.goalHeading = GetHeadingTo(
                    &scene->entitiesData.bodies[lookTarget]->position.coordinates, &self->position.coordinates);
            } else {
                data->scene.sulphurBottom.goalHeading =
                    GetHeadingTo(&g_player.position.coordinates, &self->position.coordinates);
            }
            if (data->scene.sulphurBottom.turnSpeed == 0) {
                data->scene.sulphurBottom.turnSpeed = 64;
            }
        }
        if (data->scene.sulphurBottom.turnSpeed != 0) {
            if (TurnEntityToward((EntityBody *)self, data->scene.sulphurBottom.goalHeading,
                                 data->scene.sulphurBottom.turnSpeed) == 0) {
                data->scene.sulphurBottom.goalHeading = self->rotation.heading;
                data->scene.sulphurBottom.turnSpeed = 0;
            }
        }
        self->position.components.y.parts.units = GetEntityFloorHeight((EntityBody *)self);
        if (self->animation != self->previousAnimation) {
            SetPrimaryAnimationFrameAndUpdate(self, self->animation, 0);
        } else if ((data->animationFlags & 3) != 0) {
            ProcessPrimaryAnimationFrame(self);
            UpdateAnimationRootTransform(self);
        } else {
            StepPrimaryAnimation(self);
        }
        AddShadow((EntityBody *)self, g_townspersonSulphurBottomModels[self->variant].shadowSize,
                  g_townspersonSulphurBottomModels[self->variant].shadowScale, 0);
    }
}

/* 0x800ECB1C */
uint32_t Townsperson_YosyonkeA_SetWallAndFloorHitFlags(Actor *self)
{
    uint32_t pushedSides;
    TownspersonYosyonkeAData *data = TOWNSPERSON_YOSYONKE_A_DATA(self);
    pushedSides = self->entityCollision;
    if (pushedSides != 0) {
        if ((pushedSides & 0x300) != 0) {
            data->contact |= TOWNSPERSON_CONTACT_WALL_X;
        }
        if ((pushedSides & 0xc00) != 0) {
            data->contact |= TOWNSPERSON_CONTACT_WALL_Z;
        }
        if ((pushedSides & 0x3000) != 0) {
            data->contact |= 4;
        }
    }
    return 0;
}

/* 0x800EC960 */
uint32_t Townsperson_YosyonkeA_MoveWithCollision(Actor *self)
{
    int result;
    uint32_t collision;
    TownspersonYosyonkeAData *data = TOWNSPERSON_YOSYONKE_A_DATA(self);
    data->contact = 0;
    result = TestEntityMapCollision((EntityBody *)self);
    if (result < 0) {
        collision = MoveEntityWithMapCollision((EntityBody *)self);
        if ((int)collision < 0) {
            self->position.coordinates = self->previousPosition;
        }
        if ((collision & COLLISION_WALL_X) != 0) {
            data->contact |= TOWNSPERSON_CONTACT_WALL_X;
        }
        if ((collision & COLLISION_WALL_Z) != 0) {
            data->contact |= TOWNSPERSON_CONTACT_WALL_Z;
        }
        if ((data->behavior & 0x40) != 0) {
            result = ReflectAnglesOnCollision(&self->rotation, collision);
            if (result != 0) {
                data->contact |= 4;
            }
        }
    } else {
        collision = FindAreaZone(&self->position.coordinates);
        if (collision != 0) {
            collision = CollideEntityWithAreaZone((EntityBody *)self, collision);
            if ((collision & COLLISION_WALL_X) != 0) {
                data->contact |= TOWNSPERSON_CONTACT_WALL_X;
            }
            if ((collision & COLLISION_WALL_Z) != 0) {
                data->contact |= TOWNSPERSON_CONTACT_WALL_Z;
            }
        }
    }
    QueueCollisionBody(self);
    result = GetEntityFloorHeight((EntityBody *)self);
    if (self->airborne == 0) {
        if (32 < result - self->position.components.y.parts.units) {
            data->contact |= 8;
            return 1;
        }
        self->position.components.y.parts.units = (short)result;
        return 0;
    }
    if (((data->behavior & 0x40) == 0) && ((collision & (COLLISION_FLOOR | COLLISION_CEILING)) != 0)) {
        self->airborne = 0;
        self->position.components.y.parts.units = (short)result;
        data->contact |= 4;
    }
    return 0;
}

/* 0x800EA288 */
uint32_t Townsperson_Wanderer_MoveWithCollision(Actor *self)
{
    int result;
    uint32_t collision;
    TownspersonWandererData *data = TOWNSPERSON_WANDERER_DATA(self);
    data->wallHits = 0;
    result = TestEntityMapCollision((EntityBody *)self);
    if (result < 0) {
        collision = MoveEntityWithMapCollision((EntityBody *)self);
        if ((int)collision < 0) {
            self->position.coordinates = self->previousPosition;
        }
        if ((collision & COLLISION_WALL_X) != 0) {
            data->wallHits |= TOWNSPERSON_CONTACT_WALL_X;
        }
        if ((collision & COLLISION_WALL_Z) != 0) {
            data->wallHits |= TOWNSPERSON_CONTACT_WALL_Z;
        }
        if ((data->behavior & 0x40) != 0) {
            result = ReflectAnglesOnCollision(&self->rotation, collision);
            if (result != 0) {
                data->wallHits |= 4;
            }
        }
    } else {
        collision = FindAreaZone(&self->position.coordinates);
        if (collision != 0) {
            collision = CollideEntityWithAreaZone((EntityBody *)self, collision);
            if ((collision & COLLISION_WALL_X) != 0) {
                data->wallHits |= TOWNSPERSON_CONTACT_WALL_X;
            }
            if ((collision & COLLISION_WALL_Z) != 0) {
                data->wallHits |= TOWNSPERSON_CONTACT_WALL_Z;
            }
        }
    }
    QueueCollisionBody(self);
    result = GetEntityFloorHeight((EntityBody *)self);
    if (self->airborne == 0) {
        if (32 < result - self->position.components.y.parts.units) {
            data->wallHits |= 8;
            return 1;
        }
        self->position.components.y.parts.units = (short)result;
        return 0;
    }
    if (((data->behavior & 0x40) == 0) && ((collision & (COLLISION_FLOOR | COLLISION_CEILING)) != 0)) {
        self->airborne = 0;
        self->position.components.y.parts.units = (short)result;
        data->wallHits |= 4;
    }
    return 0;
}

/* 0x800E9DB0 */
void Townsperson_WanderTowardPlayer(Actor *self)
{
    /* Dead code - this stack space is never used. */
    uint8_t unused[16];
    int angleDelta;
    int heading;
    TownspersonWandererData *data = TOWNSPERSON_WANDERER_DATA(self);
    switch (self->phase) {
        case 0:
            data->behavior = 0x60;
            self->animation = 1;
            self->velocity.z = -128;
            self->phase = 1;
        case 1:
            self->phase = 2;
            data->turnData.timer = 32;
            heading = GetHeadingTo(&g_player.position.coordinates, &self->position.coordinates);
            self->moveHeading = heading;
            angleDelta = (self->rotation.heading & ANGLE_MASK) - ((uint32_t)heading & ANGLE_MASK);
            if (ANGLE_360 < angleDelta + 2048U) {
                angleDelta = (-angleDelta ^ 0xfffU) + 1;
            }
            if (angleDelta < 0) {
                self->moveHeading -= (NEXT_RANDOM2() & 0x3ff);
            } else {
                self->moveHeading += (NEXT_RANDOM2() & 0x3ff);
            }
        case 2:
            data->turnData.timer--;
            if (data->turnData.timer == 0) {
                self->phase = 1;
            }
            break;
    }
    TurnEntityToward((EntityBody *)self, self->moveHeading, 64);
    MovePositionAtHeading(&self->position.coordinates, self->rotation.heading, 0, 0, self->velocity.z);
    if ((data->wallHits & (TOWNSPERSON_CONTACT_WALL_X | TOWNSPERSON_CONTACT_WALL_Z)) != 0) {
        self->moveHeading = self->rotation.heading;
        data->turnData.timer = 32;
    }
    if (((data->sight & SIGHT_CHECK_DONE) != 0) && ((data->sight & SIGHT_CHECK_BLOCKED) == 0)) {
        self->step = 2;
        ENTITY_RESET_PHASE(self);
    }
}

/* 0x800ED930 */
CollisionShape g_townspersonSulphurBottomCollisionShapes[4] = {
    { -32, 32, -160, 0, -32, 32 },
    { -32, 32, -160, 0, -32, 32 },
    { -32, 32, -160, 0, -32, 32 },
    { -32, 32, -160, 0, -32, 32 },
};

/* 0x800ED960 */
ModelShadow g_townspersonSulphurBottomModels[4] = {
    { 10, 48, 352 },
    { 20, 48, 352 },
    { 11, 48, 352 },
    { 21, 48, 352 },
};

extern ActorFunc g_townspersonYosyonkeVariant1States[2];

/* 0x800E93EC */
void UpdateTownsperson_YosyonkeVariant1(Actor *self)
{
    TownspersonWandererData *data;
    int behavior;
    short angle;
    short pitch;
    PartPosition *headPosition;
    int delta;
    EntityStats *stats;

    data = TOWNSPERSON_WANDERER_DATA(self);
    self->spawn.settings.spawnSetting = 0;
    g_townspersonYosyonkeVariant1States[self->state](self);
    if ((self->flags & ENTITY_ACTIVE) == 0) {
        return;
    }
    if (self->animation == self->previousAnimation) {
        AdvancePrimaryAnimationFrame(self);
    } else {
        SetPrimaryAnimationFrame(self, (uint32_t)self->animation, 0);
    }
    if ((data->behavior & 0x20) != 0) {
        angle = self->headTurnData.headTurn;
        if (angle < 0) {
            self->headTurnData.headTurn = angle + 64;
            if ((short)(angle + 64) > 0) {
                self->headTurnData.headTurn = 0;
            }
        } else {
            self->headTurnData.headTurn = angle - 64;
            if ((short)(angle - 64) < 0) {
                self->headTurnData.headTurn = 0;
            }
        }
        angle = self->headPitchData.headPitch;
        if (angle < 0) {
            self->headPitchData.headPitch = angle + 64;
            if ((short)(angle + 64) > 0) {
                self->headPitchData.headPitch = 0;
            }
        } else {
            self->headPitchData.headPitch = angle - 64;
            if ((short)(angle - 64) < 0) {
                self->headPitchData.headPitch = 0;
            }
        }
    } else {
        delta = ratan2(self->position.coordinates.x.value - g_player.position.coordinates.x.value,
                       self->position.coordinates.z.value - g_player.position.coordinates.z.value) &
                ANGLE_MASK;
        delta = ((self->rotation.heading + self->headTurnData.headTurn) & ANGLE_MASK) - delta;
        if ((uint32_t)(delta + 2048) > 4096) {
            delta = (-delta ^ 0xfff) + 1;
        }
        angle = self->headTurnData.headTurn;
        if (delta < -32) {
            self->headTurnData.headTurn = angle + 64;
            if ((short)(angle + 64) > 768) {
                self->headTurnData.headTurn = 768;
            }
        } else if (delta > 32) {
            self->headTurnData.headTurn = angle - 64;
            if ((short)(angle - 64) < -768) {
                self->headTurnData.headTurn = -768;
            }
        }
        delta = self->headPitchData.headPitch +
                ((self->position.coordinates.y.parts.units - g_player.position.coordinates.y.parts.units) >> 1);
        pitch = self->headPitchData.headPitch;
        if (delta < -32) {
            self->headPitchData.headPitch = pitch + 64;
            if ((short)(pitch + 64) > 512) {
                self->headPitchData.headPitch = 512;
            }
        } else if (delta > 32) {
            self->headPitchData.headPitch = pitch - 64;
            if ((short)(pitch - 64) < -512) {
                self->headPitchData.headPitch = -512;
            }
        }
    }
    g_poseParts[1].pitch += self->headPitchData.headPitch;
    g_poseParts[1].heading += self->headTurnData.headTurn;
    UpdateAnimationRootTransform(self);
    behavior = data->behavior;
    stats = g_entityStats[self->type];
    headPosition = GetModelPartPosition(self, 0);
    data->hit.flags = 0;
    data->hit.x = self->previousPosition.x.parts.units;
    data->hit.z = self->previousPosition.z.parts.units;
    if ((behavior & TOWNSPERSON_IGNORES_EXAMINE) == 0) {
        if ((behavior & 0x10) == 0) {
            AddHitSphere(&headPosition->x, &data->hit, (uint32_t)self->index << 24 | 0x408010, HIT_NO_DANGER_WARNING);
        } else {
            AddHitSphere(&headPosition->x, &data->hit, (uint32_t)self->index << 24 | 0x408014,
                         stats->stunDamage | (HIT_NO_DANGER_WARNING | HIT_BODY));
        }
    }
    AddShadow((struct EntityBody *)self, 48, 352, 0);
    QueueCollisionProbe(self, 0, -1, 0);
}

/* 0x800E92C4 */
void PickRandomRouteTurn(Actor *self)
{
    uint32_t junction;
    /* Dead code - this stack space is never used. */
    uint8_t unused[16];
    TownspersonData *data = TOWNSPERSON_DATA(self);
    if (((signed char)self->spawn.settings.spawnSetting2 & 0x80) == 0) {
        junction = self->spawn.settings.spawnSetting2 & 7;
        switch (junction) {
            case 0:
            case 4:
                data->lookMode = 1;
                break;
            case 1:
            case 2:
            case 5:
            case 6:
                data->lookMode = g_routeTurnChoices[junction][NEXT_RANDOM2() & 7];
                break;
        }
    }
}

/* 0x800EC114 */
void UpdateTownsperson_YosyonkeAVariant2(Actor *self)
{
    TownspersonYosyonkeAData *data;
    int behavior;
    uint32_t noLockOn;
    short headAngle;
    short oldHeadAngle;
    PartAngles *headPose;
    short headYaw;
    uint32_t headingToPlayer;
    PartPosition *headPosition;
    int difference;
    data = TOWNSPERSON_YOSYONKE_A_DATA(self);
    self->spawn.settings.spawnSetting = 0;
    g_townspersonYosyonkeAVariant2States[self->state](self);
    if ((self->flags & ENTITY_ACTIVE) == 0) {
        return;
    }
    if (self->animation == self->previousAnimation) {
        AdvancePrimaryAnimationFrame(self);
    } else {
        SetPrimaryAnimationFrame(self, self->animation, 0);
    }
    if ((data->behavior & 0x20) != 0) {
        oldHeadAngle = self->headTurnData.headTurn;
        if (oldHeadAngle < 0) {
            self->headTurnData.headTurn = oldHeadAngle + 64;
            if ((short)(oldHeadAngle + 64) > 0) {
                self->headTurnData.headTurn = 0;
            }
        } else {
            self->headTurnData.headTurn = oldHeadAngle - 64;
            if ((short)(oldHeadAngle - 64) < 0) {
                self->headTurnData.headTurn = 0;
            }
        }
        oldHeadAngle = self->headPitchData.headPitch;
        if (oldHeadAngle < 0) {
            self->headPitchData.headPitch = oldHeadAngle + 64;
            if ((short)(oldHeadAngle + 64) > 0) {
                self->headPitchData.headPitch = 0;
            }
        } else {
            self->headPitchData.headPitch = oldHeadAngle - 64;
            if ((short)(oldHeadAngle - 64) < 0) {
                self->headPitchData.headPitch = 0;
            }
        }
    } else {
        headingToPlayer = ratan2(self->position.components.x.value - g_player.position.components.x.value,
                                 self->position.components.z.value - g_player.position.components.z.value) &
                          ANGLE_MASK;
        if ((data->behavior & 0x10) != 0) {
            headingToPlayer -= 384;
        }
        difference =
            ((self->rotation.heading + self->headTurnData.headTurn) & ANGLE_MASK) - (headingToPlayer & ANGLE_MASK);
        if (difference + 2048U > 4096) {
            difference = (-difference ^ 0xfffU) + 1;
        }
        headYaw = self->headTurnData.headTurn;
        if (difference < -32) {
            self->headTurnData.headTurn = headYaw + 64;
            if (self->headTurnData.headTurn > 768) {
                self->headTurnData.headTurn = 768;
            }
        } else if (difference > 32) {
            self->headTurnData.headTurn = headYaw - 64;
            if (self->headTurnData.headTurn < -768) {
                self->headTurnData.headTurn = -768;
            }
        }
        difference = self->headPitchData.headPitch +
                     ((self->position.components.y.parts.units - g_player.position.components.y.parts.units) >> 1);
        if ((data->behavior & 0x10) != 0) {
            difference -= 192;
        }
        headAngle = self->headPitchData.headPitch;
        if (difference < -16) {
            self->headPitchData.headPitch = headAngle + 32;
            if (self->headPitchData.headPitch > ANGLE_45) {
                self->headPitchData.headPitch = ANGLE_45;
            }
        } else if (difference > 16) {
            self->headPitchData.headPitch = headAngle - 32;
            if (self->headPitchData.headPitch < -ANGLE_45) {
                self->headPitchData.headPitch = -ANGLE_45;
            }
        }
    }
    headPose = &g_pose.parts[1];
    headPose->pitch += self->headPitchData.headPitch;
    headPose->heading += self->headTurnData.headTurn;
    UpdateAnimationRootTransform(self);
    behavior = data->behavior;
    headPosition = GetModelPartPosition(self, 0);
    data->hit.flags = 0;
    data->hit.x = self->previousPosition.x.parts.units;
    data->hit.z = self->previousPosition.z.parts.units;
    if ((behavior & TOWNSPERSON_IGNORES_EXAMINE) == 0) {
        noLockOn = ((behavior & 0x80) != 0) << 19;
        AddHitSphere(&headPosition->x, &data->hit,
                     ((uint32_t)self->index << 24) | ((noLockOn | HIT_CLASS_OBJECT) & 0x00ffffffu) |
                         (HIT_RECORD_ATTACKER_DIRECTION | 0xa),
                     (HIT_NO_DANGER_WARNING | HIT_BODY | HIT_TOUCH));
    }
    AddShadow((EntityBody *)self, 48, 352, 0);
    QueueCollisionProbe(self, 1, -1, 0);
}
