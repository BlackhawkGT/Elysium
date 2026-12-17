#include "angles.h"
#include "callbacks_entity.h"
#include "drache_ships.h"
#include "entity.h"
#include "fixed_point.h"
#include "flag_names.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "hit_record.h"
#include "mammoo.h"
#include "mammoo_pits_flags.h"
#include "reaverbot_functions.h"
#include "mammoo_charger_states.h"
#include "menu_data.h"
#include "player.h"
#include "player_position_words.h"
#include "random.h"
#include "scalar_types.h"
#include "sera.h"
#include "stage_data.h"
#include "wrapped_weapon_updates.h"
#include "collision_functions.h"
#include "sound_names.h"
#include "entity_animation_functions.h"

/* 0x800EE7B0 */
void Mammoo_CalincaRuinsPits_PauseThenChooseMove(Actor *self)
{
    uint8_t moveFlags;
    uint32_t value;
    int result;
    uint32_t playerHeading;
    uint32_t playerDistance;
    MammooData *data = (MammooData *)&self->data;
    data->work.pits.status &= ~MAMMOO_CHARGING;
    moveFlags = data->work.pits.status;
    switch (self->phase) {
        case 0:
            data->work.pits.status = moveFlags & ~MAMMOO_HEADING_CHOSEN;
            result = Mammoo_PickHeadingByPosition(self);
            if ((0 <= result) || (value = GetMammooHeadingToCenter(self), 0 <= (int)value)) {
                data->work.pits.status |= MAMMOO_HEADING_CHOSEN;
            }
            self->animation = 4;
            self->phase++;
            data->canPickTarget = 1;
            break;
        case 1:
            self->phase = 2;
            break;
        case 2:
            if (((signed char)self->animationStatus & ANIMATION_FINISHED) == 0)
                break;
            self->animation = 5;
            self->phase++;
            break;
        case 3:
            if (((signed char)self->animationStatus & ANIMATION_FINISHED) == 0)
                break;
            if ((moveFlags & MAMMOO_HEADING_CHOSEN) != 0) {
                self->step = 15;
            } else {
                if (self->step == 12) {
                    playerHeading = GetHeadingTo(&g_player.position.coordinates, &self->position.coordinates);
                    result = ShortestAngleDelta12((int)self->rotation.heading, (int)playerHeading);
                    if (result + 1024U > 2048)
                        goto walkForward;
                }
                playerDistance = GetDistanceXZ(&self->position.coordinates, &g_player.position.coordinates);
                if ((uint32_t)playerDistance <= 2560) {
                    self->turnSpeed = 112;
                    self->velocity.z = 0;
                    self->step = 2;
                    ENTITY_RESET_PHASE(self);
                    break;
                }
            walkForward:
                self->turnSpeed = 64;
                self->velocity.z = -512;
                self->animation = 1;
                self->step = 1;
            }
            ENTITY_RESET_PHASE(self);
    }
    if ((data->work.pits.status & MAMMOO_HEADING_CHOSEN) == 0) {
        if (self->step != 12) {
            Mammoo_CalincaRuinsPits_PickWaypointHeading(self, 384);
        }
        value = FindEntityInNearbyCells((EntityBody *)self, &data->work.pits.nearbyLink, 1);
        if (value != 0) {
            self->turnSpeed = 112;
            self->velocity.z = 0;
            self->step = 10;
            ENTITY_RESET_PHASE(self);
        }
    }
    result = Mammoo_CalincaRuinsPits_StickToFloor(self, 2);
    if (result == 1) {
        self->velocity.y = 0;
        self->acceleration.y = 96;
        self->animation = 15;
        self->step = 4;
        ENTITY_RESET_PHASE(self);
    }
}

/* 0x800F0DD0 */
void Mammoo_Variant4_RunStep(Actor *self)
{
    uint8_t defeatCount;
    int result;
    MammooData *data = MAMMOO_DATA(self);
    if ((data->work.charger.status & MAMMOO_IGNORES_HITS) == 0) {
        result = Mammoo_ApplyDamage(self);
        if (result == -1) {
            self->step = 7;
            ENTITY_RESET_PHASE(self);
            self->animation = 10;
            self->velocity.z = 0;
            defeatCount = data->work.charger.hitSphereStep;
            data->work.charger.timer = 0;
            data->work.charger.hitSphereStep = defeatCount + 1;
        }
    }
    g_mammooVariant4Steps[self->step](self);
    result = GetEntityFloorHeight((EntityBody *)self);
    self->position.components.y.value = result << 16;
    if ((data->work.charger.status & MAMMOO_IGNORES_HITS) == 0) {
        SetMammooHitSphere(self, (uint32_t)data->work.charger.hitSphereStep);
    }
    if (self->animation == self->previousAnimation) {
        StepPrimaryAnimation(self);
    } else {
        SetPrimaryAnimationFrameAndUpdate(self, (uint32_t)self->animation, 0);
    }
    if ((self->flags & ENTITY_VISIBLE) != 0) {
        AddShadow((struct EntityBody *)self, 192, 256, 0);
    }
    if (((self->animation == 1) || (self->animation == 2)) &&
        ((self->animationFrame == 3 || (self->animationFrame == 9)))) {
        PlaySoundAt(SOUND_MAMMOO_STEP, &self->position.coordinates);
    }
}

/* 0x800F0510 */
void SetMammooHitSphere(Actor *self, int defeated)
{
    MammooData *data;
    uint32_t hitKind;
    uint32_t highByte;
    uint32_t attack;
    data = (MammooData *)&self->data;
    data->hit.x = self->previousPosition.x.parts.units;
    data->hit.z = self->previousPosition.z.parts.units;
    data->hit.flags = 0;
    if (defeated == 0) {
        hitKind = HIT_KNOCKDOWN | HIT_BODY;
        attack = g_entityStats[self->type][self->statsRow].contactDamage;
        highByte = 0;
    } else {
        hitKind = HIT_TOUCH;
        attack = 0;
        highByte = 0xff000000;
    }
    if (self->subtype == 1) {
        g_workPoint.parts.x = self->position.components.x.parts.units;
        g_workPoint.parts.y = self->position.components.y.parts.units - 160;
        g_workPoint.parts.z = self->position.components.z.parts.units;
        AddHitSphere(&g_workPoint.parts, &data->hit, self->index << 24 | HIT_CLASS_ENEMY | 0x58,
                     highByte | hitKind | attack);
        return;
    }
    g_workPoint.parts.x = self->position.components.x.parts.units;
    g_workPoint.parts.y = self->position.components.y.parts.units - 160;
    g_workPoint.parts.z = self->position.components.z.parts.units;
    AddHitSphere(&g_workPoint.parts, &data->hit, self->index << 24 | HIT_CLASS_ENEMY | 0x40,
                 highByte | hitKind | attack);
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

/* 0x800EE9E8 */
void Mammoo_CalincaRuinsPits_TurnAndWander(Actor *self)
{
    MammooData *data = MAMMOO_DATA(self);
    int currentPhase;
    int turnAmount;
    int heading;
    int floorResult;
    uint32_t entity;
    currentPhase = self->phase;
    switch (currentPhase) {
        case 0:
            self->animation = 9;
            turnAmount = (NEXT_RANDOM2() & 0x3ff) + 512;
            heading = data->work.pits.goalHeading;
            turnAmount = (turnAmount & 1) == 0 ? heading - turnAmount : heading + turnAmount;
            data->work.pits.goalHeading = turnAmount & ANGLE_MASK;
            self->phase++;
            break;
        case 1:
            Mammoo_CalincaRuinsPits_PickWaypointHeading(self, 384);
            if ((uint32_t)(TurnEntityToward((struct EntityBody *)self, (int)data->work.pits.goalHeading,
                                            (int)self->turnSpeed) +
                           self->turnSpeed) >= (uint32_t)(self->turnSpeed * 2)) {
                break;
            }
            data->work.home.y = 0;
            self->velocity.z = -512;
            self->animation = 1;
            self->phase++;
            break;
        case 2:
            MoveEntityLocal((struct EntityBody *)self, 0, 0, (int)self->velocity.z);
            if (Mammoo_PickClosestTarget(self, 384, 1792) != 0 || ++data->work.home.y == 60 ||
                (data->work.pits.status & MAMMOO_HIT) != 0) {
                self->animation = 6;
                self->step = 5;
                ENTITY_RESET_PHASE(self);
            }
            break;
    }
    floorResult = Mammoo_CalincaRuinsPits_StickToFloor(self, 2);
    entity = FindEntityInNearbyCells((EntityBody *)self, &data->work.pits.nearbyLink, 1);
    if (entity != 0) {
        self->turnSpeed = 112;
        self->velocity.z = 0;
        self->step = 10;
        ENTITY_RESET_PHASE(self);
    }
    if (floorResult == 2) {
        self->velocity.z = 256;
        self->animation = 8;
        self->step = 3;
        ENTITY_RESET_PHASE(self);
        StartCameraShakeAt(24576, 1280, 0, 1536, &self->position.coordinates);
        return;
    }
    if (floorResult == 1) {
        self->velocity.y = 0;
        self->acceleration.y = 96;
        self->animation = 15;
        self->step = 4;
        ENTITY_RESET_PHASE(self);
    }
}

/* 0x800F0400 */
int Mammoo_Variant0_StickToFloor(Actor *self, int collisionGroups)
{
    MammooData *data = MAMMOO_DATA(self);
    int floorHeight;
    int collision;
    if ((signed char)self->airborne == 0) {
        floorHeight = FindFloorHeightAt(&self->position.coordinates, self->collisionShape,
                                        self->position.components.y.parts.units - self->previousPosition.y.parts.units,
                                        collisionGroups);
        if ((uint32_t)(floorHeight - self->position.components.y.parts.units + 60) <= 120) {
            self->position.components.y.value = floorHeight << 16;
        } else if (self->position.components.y.parts.units > floorHeight) {
            if (ResolveEntityMapCollision((struct EntityBody *)self, collisionGroups) < 0) {
                self->position.coordinates = self->previousPosition;
            }
            return 2;
        } else {
            self->airborne = 1;
            data->work.charger.status |= MAMMOO_AIRBORNE;
            return 1;
        }
    } else {
        /* No collision groups are passed, so the callee gets what the register still holds. A negative result does not
           restore the previous position here. */
        collision = ResolveEntityMapCollision((struct EntityBody *)self, collisionGroups); /* PS1 wrap */
        if ((collision & COLLISION_FLOOR) != 0) {
            self->airborne = 0;
            data->work.charger.status &= ~MAMMOO_AIRBORNE;
        }
        return 2;
    }
    return 0;
}

/* 0x800F0710 */
uint32_t Mammoo_CalincaRuinsPits_PickWaypointHeading(Actor *self, int arcHalfWidth)
{
    MammooData *data;
    EntityPosition *selfPosition;
    EntityPosition waypoint;
    uint32_t arcWidth;
    int result;
    int i;

    result = Mammoo_PickHeadingByPosition(self);
    if (result < 0) {
        if ((int)GetMammooHeadingToCenter(self) >= 0)
            return 0;
        data = MAMMOO_DATA(self);
        i = 0;
        selfPosition = &self->position.coordinates;
        arcWidth = arcHalfWidth * 2;
        waypoint.y.value = self->position.components.y.value;
        for (; i < 3; i++) {
            waypoint.x.parts.units = g_mammooPitsX[i];
            waypoint.z.parts.units = g_mammooPitsZ[i];
            if ((data->work.pits.status & MAMMOO_HIT) != 0) {
                if (GetDistanceXZ(selfPosition, &waypoint) >= 2304U) {
                    if ((uint32_t)(ShortestAngleDelta12(self->rotation.heading, GetHeadingTo(&waypoint, selfPosition)) +
                                   arcHalfWidth) > arcWidth) {
                        if ((uint32_t)(ShortestAngleDelta12(
                                           self->rotation.heading,
                                           GetHeadingTo(&g_playerEntity.position.coordinates, selfPosition)) +
                                       arcHalfWidth) > arcWidth) {
                            self->turnSpeed = 112;
                            self->velocity.z = 0;
                            self->step = 2;
                            ENTITY_RESET_PHASE(self);
                            return 1;
                        }
                    }
                }
                data->work.pits.status &= ~MAMMOO_HIT;
            }
        }
    }
    return 0;
}
