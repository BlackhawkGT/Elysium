#include "entity.h"
#include "game_functions.h"
#include "player_struct.h"
#include "retained_part_fade.h"
#include "entity_animation_functions.h"
#include "entity_model_parts.h"

/* 0x800EE730 */
uint32_t FadeInActorPartsByDelay(Actor *self, short *fadeLevel)
{
    int partDelay;
    PartPosition *part;
    signed char *delays;
    int partCount;
    int partsLeft;
    uint32_t brightness;
    int level;

    level = *fadeLevel;
    partsLeft = 15;
    delays = g_klaymoorPartFadeStarts;
    partCount = partsLeft;
    self->tint = 0;
    do {
        partDelay = *delays;
        delays++;
        part = GetModelPartPosition(self, partCount - partsLeft);
        if (level <= partDelay) {
            brightness = partDelay - level;
            if ((int)brightness > 16) {
                brightness = 16;
            }
            part->blend = (uint16_t)(brightness | brightness << 5 | brightness << 10);
        } else {
            part->blend = 0;
        }
        partsLeft--;
    } while (partsLeft != 0);
    level--;
    if (level < 0) {
        SetPrimaryMotionModeBits(self, 0, 1);
        return 1;
    }
    *fadeLevel = level;
    return 0;
}
