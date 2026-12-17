#include "ps1_libc.h"
#include "entity.h"
#include "entity_views.h"
#include "flag_names.h"
#include "game_functions.h"
#include "mirumijee_matrix_battery.h"
#include "struct_copies.h"

/* 0x800F5A28 */
void Mirumijee_WaitToActivate(Actor *self)
{
    int kind;
    int floorHeight;
    int result;
    uint32_t areaSignal;
    int signalId;
    ResidualVector jump;
    int distance;
    MirumijeeData *data = MIRUMIJEE_DATA(self);
    if (self->phase == 0) {
        data->status = 0;
        kind = self->variant;
        ENTITY_START_PHASE(self, 1);
        self->animation = 0;
        self->tint = ENTITY_TINT_NORMAL;
        switch (kind) {
            case 0:
                data->extra.timer = 1;
                floorHeight = GetEntityFloorHeight(self);
                self->position.components.y.parts.units = (uint16_t)floorHeight;
                break;
            case 1:
                data->extra.timer = 1;
                break;
            case 2:
                result = rand();
                data->extra.timer = ((uint16_t)result & 0xf) + 1;
                result = rand() & 0xfff;
                distance = (rand() & 0x1ff) << 4;
                jump = MakeHeadingVectorXZ(result, distance);
                MoveEntityLocal((struct EntityBody *)self, jump.x, jump.y, jump.z);
                break;
        }
    }
    Mirumijee_MoveWithCollision(self);
    switch (self->variant) {
        case 2:
            if ((data->contact & (MIRUMIJEE_CONTACT_WALL_X | MIRUMIJEE_CONTACT_WALL_Z)) != 0) {
                ENTITY_START_STATE(self, 5);
            }
        case 0:
        case 1:
            data->extra.timer--;
            if (data->extra.timer == 0) {
                ENTITY_START_STATE(self, 2);
                return;
            }
            break;
        case 3:
            if (self->subPhase == 0) {
                signalId = FindAreaSignalForEntity(self, 3);
                areaSignal = ReadAreaSignal(signalId, 0);
                if (areaSignal != 0) {
                    self->subPhase++;
                    result = rand();
                    data->extra.timer = ((uint16_t)result & 7) + 1;
                    return;
                }
                result = IsOffScreenAndFar(&self->position.coordinates, 0);
                if (result == 0) {
                    ENTITY_START_STATE(self, 2);
                    RaiseAreaSignal(signalId, 1);
                    return;
                }
            } else {
                data->extra.timer--;
                if (data->extra.timer == 0) {
                    ENTITY_START_STATE(self, 2);
                }
            }
    }
}
