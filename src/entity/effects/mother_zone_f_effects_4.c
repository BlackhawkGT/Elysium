/* Stage unit 0x02 belongs to Mother Zone F. */

#include "entity.h"
#include "sera_black_hole.h"

/* 0x800F352C */
void SeraBlackHole_Init(Unit *self)
{
    SeraBlackHoleWork *work = SERA_BLACK_HOLE_WORK(self);
    if (self->step) {
        if (work->verticalSpeed >= 0)
            SERA_BLACK_HOLE_DATA(self)->ringOffset = -((short)work->ringHeight << 4);
        else
            SERA_BLACK_HOLE_DATA(self)->ringOffset = (short)self->subPhase << 4;
    } else {
        if (!work->spawnCount)
            work->spawnCount = 255;
        if (!work->spawnInterval)
            work->spawnInterval = 255;
        SERA_BLACK_HOLE_DATA(self)->nextRing = 0;
    }
    self->state = 1;
}
