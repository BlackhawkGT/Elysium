#include "entity.h"
#include "galgalfummi_bubble.h"
#include "game_functions.h"

/* The target is not used. */
/* 0x800FDF84 */
void TurnTowardStoredAngles(SceneObject *self, EntityPosition *target)
{
    GalgalfummiBubbleData *data = GALGALFUMMI_BUBBLE_DATA(self);
    int16_t angle;
    TurnEntityTowardNoSnap((EntityBody *)self, data->heading, 16);
    angle = self->rotation.pitch;
    if (data->pitch - (int)angle > 0) {
        self->rotation.pitch = angle + 16;
        return;
    }
    self->rotation.pitch = angle - 16;
}
