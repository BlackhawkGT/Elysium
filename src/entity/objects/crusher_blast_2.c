#include "crusher_blast_functions.h"
#include "crusher_blast_work.h"
#include "entity.h"
#include "fixed_point.h"
#include "flag_names.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "geetz_wingtip_trail_work.h"
#include "scalar_types.h"
#include "state_tables.h"
#include "sound_names.h"

/* 0x8010A750 */
void CrusherBlast_Explode(Model *self, CrusherBlastWork *state)
{
    int count, total, elapsed;
    state->timeLeft--;
    if (state->timeLeft) {
        for (count = 0; count < 3; count++) {
            state->orientations[count].pitch += 176;
            state->orientations[count].heading += 176;
        }
        total = state->duration;
        elapsed = total - state->timeLeft;
        if (elapsed > 2) {
            state->radius = (state->targetRadius * ((state->timeLeft + total) >> 1)) / total;
        } else {
            state->radius = (state->targetRadius * (11 - elapsed)) >> 3;
        }
        CrusherBlast_TestHits(self, state);
        DrawCrusherBlastSprite(self, state);
        DrawCrusherBlastMesh(self, state);
        state->style--;
        if (!state->style) {
            PlaySoundAt(SOUND_CRUSHER_BLAST_PULSE, &self->position.coordinates);
            state->style = 10;
            return;
        }
    } else {
        PlaySoundAt(SOUND_CRUSHER_BLAST_END, &self->position.coordinates);
        RemoveModel(self);
    }
}
