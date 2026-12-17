#include "jagd_krabbe.h"
#include "jagd_krabbe_tables.h"
#include "game_macros.h"
#include "dialogue_event.h"
#include "entity.h"
#include "game_functions.h"
#include "random.h"

/* 0x800FA1C8 */
JagdKrabbeMessageLine g_jagdKrabbeLines[8] = { { 0x8c }, { 0x8d }, { 0x8e }, { 0x8f },
                                               { 0x90 }, { 0x91 }, { 0x92 }, { 0x93 } };

/* 0x800EE2FC */
void JagdKrabbe_SayRandomLine(Actor *self)
{
    JagdKrabbeData *data = JAGD_KRABBE_DATA(self);
    JagdKrabbeExtra *extra = data->battleData.battle.extra;
    uint32_t line;

    line = NEXT_RANDOM2() & 3;
    if ((data->battleData.battle.status & JAGD_KRABBE_SECOND_LINE_GROUP) == 0) {
        while ((extra->linesSaid >> line) & 1) {
            line++;
            line &= 3;
        }
        extra->linesSaid |= 1 << line;
        if ((extra->linesSaid & 0xf) == 0xf) {
            data->battleData.battle.status |= JAGD_KRABBE_SECOND_LINE_GROUP;
        }
    } else {
        while ((extra->linesSaid >> (line + 4)) & 1) {
            line++;
            line &= 3;
        }
        line += 4;
        extra->linesSaid |= 1 << line;
        if ((extra->linesSaid & 0xf0) == 0xf0) {
            data->battleData.battle.status &= ~JAGD_KRABBE_SECOND_LINE_GROUP;
            extra->linesSaid = 0;
        }
    }
    OpenMessageBox(4, DIALOGUE_TEXT_TABLE, g_jagdKrabbeLines[line].halves.text);
}
