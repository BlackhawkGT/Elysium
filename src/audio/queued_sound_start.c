#include "audio_queued_sound.h"
#include "audio_data.h"

/* 0x8001DAC4 */
int StartQueuedSound(AudioState *context)
{
    const SoundDescription *record = LookupSound(context->commandRecord.argument);
    return g_playSoundByKind[record->flags >> 4](context, record);
}

/* 0x8001DB1C */
int StartQueuedSoundByAddress(AudioState *context)
{
    const SoundDescription *record = (const SoundDescription *)context->commandRecord.pair8.whole;
    g_playSoundByKind[record->flags >> 4](context, record);
    return 0;
}
