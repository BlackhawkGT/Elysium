#include "entity.h"
#include "tanks.h"
#include "game_functions.h"
#include "game_globals.h"
#include "scalar_types.h"

/* 0x800EEE38 */
int GlydeTank_MoveToCellCenter(Actor *self, int speed, int turnRate)
{
    EntityPosition cellCenter = {0}; /* original stack */
    GlydeTankData *data = GLYDE_TANK_DATA(self);
    int x;
    int z;
    x = data->homeCellX;
    z = data->homeCellZ;
    cellCenter.x.parts.units = x * 256 + 128;
    cellCenter.z.parts.units = z * 256 + 128;
    data->targetHeading = GetHeadingTo(&cellCenter, &self->position.coordinates);
    if (speed < 0) {
        GLYDE_TANK_DATA(self)->moveFlags &= 0x3e;
    } else {
        GLYDE_TANK_DATA(self)->moveFlags = (GLYDE_TANK_DATA(self)->moveFlags & 0x3e) | 1;
    }
    TurnAndMoveTowardHeading(self, speed, turnRate);
    x = self->position.components.x.parts.units - cellCenter.x.parts.units;
    z = self->position.components.z.parts.units - cellCenter.z.parts.units;
    if (x + 256U < 512 && z + 256U < 512) {
        return -1;
    }
    return 0;
}
