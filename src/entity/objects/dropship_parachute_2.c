#include "dropship_parachute.h"
#include "parachute_cord.h"
#include "parachute_cord_drawing.h"

/* 0x800EB738 */
void ParachuteCord_DrawEachFrame(Unit *self, ParachuteCordData *cord)
{
    DrawParachuteCord(self, cord);
}
