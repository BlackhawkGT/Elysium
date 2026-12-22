#include "angles.h"
#include "callbacks_entity.h"
#include "character_functions.h"
#include "common_unit_work.h"
#include "drache_ships.h"
#include "entity.h"
#include "event_scene.h"
#include "fixed_point.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "geetz_wingtip_trail_work.h"
#include "random.h"
#include "scalar_types.h"
#include "state_tables.h"
#include "townsperson.h"
#include "townsperson_route_branch.h"

/* 0x800EA500 */
void WalkToRouteTarget(Actor *self)
{
    EntityPosition waypoint;
    int heading;
    int distance;
    TownspersonData *data = TOWNSPERSON_DATA(self);
    if (self->subPhase == 0) {
        Townsperson_InitMotion(self);
        data->behavior = 0xc;
        self->subPhase = 1;
    }
    waypoint.x.value = data->lookX << 16;
    waypoint.z.value = data->lookZ << 16;
    heading = GetHeadingTo(&waypoint, &self->position.coordinates);
    TurnEntityTowardNoSnap((EntityBody *)self, heading, self->turnSpeed);
    MoveEntityLocal((EntityBody *)self, 0, 0, self->velocity.z);
    distance = waypoint.x.parts.units - self->position.components.x.parts.units;
    if ((uint32_t)(distance + 128) < 256) {
        distance = waypoint.z.parts.units - self->position.components.z.parts.units;
        if ((uint32_t)(distance + 128) < 256) {
            NEXT_RANDOM2();
            /* Walkers with setting bit 0x10 branch off about one time in four: 8 of the 32 bits of 0x5500AA are set. */
            if ((0x5500aa << (g_randomSeed & 0x1f)) >= 0 || (self->spawn.settings.spawnSetting2 & 0x10) == 0) {
                ENTITY_START_PHASE(self, 2);
            } else {
                PickRandomRouteBranch(self);
                ENTITY_START_PHASE(self, 4);
                return;
            }
        }
    }
    if ((data->contact & TOWNSPERSON_CONTACT_WALL) != 0) {
        ENTITY_START_PHASE(self, 3);
    }
}

/* 0x800EA658 */
void Townsperson_TakeRandomRouteBranch(Actor *self)
{
    PickRandomRouteBranch(self);
    ENTITY_RESET_PHASE(self);
    MoveEntityLocal((EntityBody *)self, 0, 0, self->velocity.z);
}

/* 0x800E86D4 */
void Townsperson_LookByMode(Actor *self)
{
    TownspersonData *data = TOWNSPERSON_DATA(self);
    int angleToPoint;
    EntityPosition walkPoint;
    short lookPoint[3];
    /* Both coordinates come from lookX; lookZ is not used for the walk point. */
    walkPoint.x.value = data->lookX * 0x10000;
    walkPoint.z.value = data->lookX * 0x10000;
    lookPoint[0] = data->lookX;
    lookPoint[2] = data->lookZ;
    switch (data->lookMode) {
        case 1:
            data->headTiltData.tilt.goalTilt = 0;
            data->headTiltData.tilt.goalTurn = 0;
            return;
        case 2:
            GetEntityPositionSnapped(0, lookPoint);
            Townsperson_TurnHeadTowardPoint(self, data, lookPoint);
            Townsperson_TiltTowardTargetHeight(self, data, lookPoint);
            return;
        case 3:
            data->headTiltData.tilt.goalTilt = 0;
            angleToPoint =
                ShortestAngleDelta12(self->rotation.heading, GetHeadingTo(&walkPoint, &self->position.coordinates));
            if ((uint32_t)(angleToPoint + 256) < ANGLE_45) {
                Townsperson_TurnHeadTowardPoint(self, data, lookPoint);
            } else {
                data->headTiltData.tilt.goalTurn = 0;
            }
            break;
        case 4:
            lookPoint[1] = self->position.components.y.parts.units;
            Townsperson_TiltTowardTargetHeight(self, data, lookPoint);
            angleToPoint =
                ShortestAngleDelta12(self->rotation.heading, GetHeadingTo(&walkPoint, &self->position.coordinates));
            if ((uint32_t)(angleToPoint + 256) < ANGLE_45) {
                Townsperson_TurnHeadTowardPoint(self, data, lookPoint);
            } else {
                data->headTiltData.tilt.goalTurn = 0;
            }
            break;
        case 5:
            if (data->lookTarget != 0) {
                GetEntityPositionSnapped(data->lookTarget, lookPoint);
                Townsperson_TurnHeadTowardPoint(self, data, lookPoint);
                Townsperson_TiltTowardTargetHeight(self, data, lookPoint);
                return;
            }
            break;
        case 6:
            if (data->lookTarget != 0) {
                GetEntityPositionSnapped(data->lookTarget, lookPoint);
                lookPoint[1] = self->position.components.y.parts.units;
                Townsperson_TurnHeadTowardPoint(self, data, lookPoint);
                Townsperson_TiltTowardTargetHeight(self, data, lookPoint);
                return;
            }
            break;
        case 7:
            data->headTiltData.tilt.goalTilt = -12;
            data->headTiltData.tilt.goalTurn = 0;
            return;
        case 8:
            data->headTiltData.tilt.goalTilt = 12;
            data->headTiltData.tilt.goalTurn = 0;
            break;
    }
}
