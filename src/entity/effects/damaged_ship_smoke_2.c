#include "damaged_ship_smoke_attached.h"
#include "damaged_ship_smoke_work.h"
#include "entity.h"
#include "game_functions.h"
#include "random.h"
#include "scene_entity_functions.h"
#include "struct_copies.h"

/* 0x800F79E4 */
void DamagedShipSmoke_UpdateAttachedTrail(Model *self, uint32_t *position)
{
    struct DamagedShipSmokePuff *puff;
    int detached;
    PaddedShortVector attachedPosition;
    DamagedShipSmokeTrail *trail = &((DamagedShipSmokeModel *)self)->smoke.trail;
    switch (self->step) {
        case 0:
            detached = DamagedShipSmoke_GetAttachedPosition(self, &attachedPosition);
            if (detached != 0) {
                trail->state.drawHead = 0;
                self->step = 1;
            }
            if (--trail->state.puffTimer == 0) {
                puff = &trail->puffs[trail->state.nextPuff];
                if ((puff->flags & SMOKE_PUFF_IN_USE) == 0) {
                    puff->flags = SMOKE_PUFF_IN_USE;
                    puff->verticalSpeed = 6;
                    puff->position.vector = attachedPosition;
                    puff->width = 48;
                    puff->position.components.angle = (short)((NEXT_RANDOM2() & 0x1f) << 5);
                    trail->state.fade++;
                }
                trail->state.nextPuff = trail->state.nextPuff + 1 & 7;
                trail->state.puffTimer = (NEXT_RANDOM2() & 1) + 6;
            }
            if ((signed char)self->spawn.settings.spawnSetting2 != 0) {
                self->step = 2;
            }
            break;
        case 1:
            trail->state.drawHead = 0;
            trail->state.puffTimer--;
            if (trail->state.fade <= 0) {
                RemoveModel(self);
                return;
            }
            break;
        case 2:
            self->position.components.y.parts.units += 4;
            detached = DamagedShipSmoke_GetAttachedPosition(self, &attachedPosition);
            if (detached != 0) {
                trail->state.drawHead = 0;
                self->step = 1;
            }
            trail->state.puffTimer--;
            trail->state.puffWidth -= 4;
            if (trail->state.puffWidth < 4) {
                RemoveModel(self);
                return;
            }
            break;
    }
    /* A detached trail copies whatever was left on the stack. */
    *(PaddedShortVector *)position = attachedPosition;
}
