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
#include "scalar_types.h"
#include "state_tables.h"
#include "townsperson.h"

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
