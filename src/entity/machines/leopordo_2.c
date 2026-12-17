#include "ps1_libgte.h"
#include "angles.h"
#include "entity.h"
#include "event_scene.h"
#include "game_functions.h"
#include "game_globals.h"
#include "leopordo_steps.h"
#include "machine_functions.h"
#include "models_misc.h"
#include "player_struct.h"
#include "player_views.h"
#include "random.h"
#include "scalar_types.h"
#include "tanks.h"
#include "world_functions.h"
#include "world_units.h"

extern uint8_t g_leopordoShotPauses[4];

/* 0x800EDE38 */
void Leopordo_SlowToStopAndChooseState(Actor *self)
{
    BonneTankData *data;
    uint32_t random;
    /* Dead code - this stack space is never used. */
    uint8_t unused[16];
    data = BONNE_TANK_DATA(self);
    switch (self->phase) {
        case 0:
            data->turretMode = 1;
            data->moveFlags = (data->moveFlags & 0x3e) | 1;
            self->acceleration.z = -8;
            data->actionFlags = 0;
            random = NEXT_RANDOM2();
            data->turnSide ^= random & 1;
            ENTITY_START_PHASE(self, 1);
        case 1:
            if (ApproachHorizontalSpeed((struct EntityBody *)self, 0) != 0) {
                self->velocity.z = 0;
                data->moveFlags &= ~(TANK_TOP_SPEED_CLIMBING | TANK_TOP_SPEED_DESCENDING);
                ENTITY_START_PHASE(self, 2);
            }
            break;
        case 2:
            if (data->turretMode == 0) {
                data->shotsLeft = 3;
                ENTITY_START_PHASE(self, 3);
            }
            break;
        case 3:
            switch (self->subPhase) {
                case 0:
                    data->turretMode = 0;
                    /* The lob mode shares the move-sound byte; the update reads it when it fires. */
                    data->moveSoundTimer =
                        GetDistanceXZ(&self->position.coordinates, &g_player.position.coordinates) <= 1600;
                    data->actionFlags |= TANK_LOB_SHOT;
                    data->targetHeading = self->rotation.heading + self->moveHeading;
                    data->turnSpeed = 4;
                    MovePositionAtHeading(&self->position.coordinates, data->targetHeading, 0, 0, 512);
                    self->subPhase = 1;
                    break;
                case 1:
                    MovePositionAtHeading(&self->position.coordinates, data->targetHeading, 0, 0, -128);
                    if (--data->turnSpeed == 0) {
                        data->turnSpeed = g_leopordoShotPauses[3 - (signed char)data->shotsLeft];
                        self->subPhase = 2;
                        data->turretMode = 7;
                    }
                    break;
                case 2:
                    if (--data->turnSpeed == 0) {
                        data->shotsLeft--;
                        if ((signed char)data->shotsLeft == 0) {
                            random = NEXT_RANDOM2();
                            data->sightDelay = g_leopordoSightDelays[random & 0xf];
                            Leopordo_ChooseStateByDistance(self);
                        } else {
                            self->subPhase = 0;
                        }
                    }
                    break;
            }
            break;
        case 4:
        case 5:
        case 6:
            break;
    }
    if (data->moveEvents & BONNE_TANK_TURRET_AT_LIMIT) {
        random = NEXT_RANDOM2();
        data->sightDelay = g_leopordoSightDelays[random & 0xf];
        Leopordo_ChooseStateByDistance(self);
    }
}

#include "entity.h"
#include "game_functions.h"
#include "game_globals.h"
#include "position_math_functions.h"

/* 0x800EEA30 */
int Leopordo_GetGroundRoll(Actor *self, int searchFloor)
{
    uint32_t angle;
    int first;
    int second;
    int value;
    short spot[3];
    FloorSpot firstSide;
    FloorSpot secondSide;
    angle = self->rotation.heading;
    value = ((angle + ANGLE_270) >> 6) & 0x3f;
    spot[0] = (g_sinTable64[value] * -192 >> 12) + self->position.components.x.parts.units;
    spot[1] = self->position.components.y.parts.units;
    spot[2] = (g_cosTable64[value] * -192 >> 12) + self->position.components.z.parts.units;
    firstSide = BonneTank_GetCellFloorPosition(self, spot, searchFloor);
    if ((firstSide.needsFloorHeight & (searchFloor ^ 1)) != 0) {
        firstSide.y = spot[1];
    }
    value = ((angle + ANGLE_90) >> 6) & 0x3f;
    spot[0] = (g_sinTable64[value] * -192 >> 12) + self->position.components.x.parts.units;
    spot[1] = self->position.components.y.parts.units;
    spot[2] = (g_cosTable64[value] * -192 >> 12) + self->position.components.z.parts.units;
    secondSide = BonneTank_GetCellFloorPosition(self, spot, searchFloor);
    if ((secondSide.needsFloorHeight & (searchFloor ^ 1)) != 0) {
        secondSide.y = spot[1];
    }
    angle = 0;
    first = firstSide.x - secondSide.x;
    second = firstSide.z - secondSide.z;
    value = SquareRoot0(first * first + second * second);
    first = firstSide.y;
    second = secondSide.y;
    if (first > second) {
        angle = ratan2(first - second, value);
    }
    if (first < second) {
        angle = -ratan2(second - first, value);
    }
    angle &= 0xffff;
    if ((firstSide.needsFloorHeight | secondSide.needsFloorHeight) != 0) {
        angle |= 0x80000000;
    }
    return angle;
}
