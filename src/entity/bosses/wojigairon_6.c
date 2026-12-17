#include "entity.h"
#include "entity_helpers.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "wojigairon.h"

/* 0x800EC57C */
void Wojigairon_TurnHeadTowardPlayer(Actor *self)
{
    WojigaironData *data = WOJIGAIRON_DATA(self);
    short savedHeading;
    short aimTurn;
    int wrappedAim;
    uint32_t heading;
    heading = GetHeadingTo(&g_player.position.coordinates, &self->position.coordinates);
    savedHeading = self->rotation.heading;
    self->rotation.heading = savedHeading + data->headTurn;
    TurnEntityToward((struct EntityBody *)self, (int)(short)heading, 8);
    aimTurn = self->rotation.heading - self->previousRotation.heading;
    data->headTurn = aimTurn;
    wrappedAim = ShortestAngleDelta12(0, aimTurn);
    if (512 < (short)wrappedAim) {
        data->headTurn = 512;
        self->rotation.heading = savedHeading;
        return;
    }
    if ((short)wrappedAim < -512) {
        data->headTurn = -512;
    }
    self->rotation.heading = savedHeading;
}
