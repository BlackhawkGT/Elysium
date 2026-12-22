#include "audio_voice_parameters.h"

/* 0x8001F2A8 */
int32_t CalculateSoundNotePitch(int32_t note)
{
    int32_t scale = 4096;
    int32_t factor;
    int32_t *table;
    if (note >= 0) {
        table = g_semitoneUpRatios;
        factor = table[note % 12];
        scale <<= note / 12;
        scale *= factor;
    } else {
        note = -note;
        table = g_semitoneDownRatios;
        factor = table[note % 12];
        scale >>= note / 12;
        scale *= factor;
    }
    return scale >> 16;
}
