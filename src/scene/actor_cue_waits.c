#include "actor_cue_waits.h"

/* 0x800E8418 */
void YunaBody_MotherZoneF_WaitForCue3ToEnd(Actor *self, EventScene *scene)
{
    if (scene->cue != 3) {
        ENTITY_START_STATE(self, 2);
    }
}
