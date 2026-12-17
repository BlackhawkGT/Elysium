#include "main_resource_sound_dispatch.h"

/* 0x8001DC20 */
int StartQueuedLoopingSound(AudioState *state)
{
    const SoundDescription *request = LookupSound(state->commandRecord.argument);
    uint32_t flags = request->flags;

    if ((flags & 0xF0) < 0x11u && (flags & 1) != 0) {
        return g_playSoundByKind[flags >> 4](state, request);
    }
    return 0;
}

/* 0x8001DCD8 */
int PlayBankSound(AudioState *state, const SoundDescription *request)
{
    int bank = request->bank;

    if (g_soundBanks[bank].tag == 0xFF || ((uint32_t)(bank - 1) < 2u && (state->playbackFlags & 0x20) != 0)) {
        return 0;
    }
    return ProcessSequenceCommand(state, (uint8_t *)request, bank);
}

/* 0x8001DF7C */
int PlayTaggedBankSound(AudioState *state, const SoundDescription *request)
{
    int bank = FindSoundBankByTag(request->bank);

    if (bank < 0) {
        return 0;
    }
    return ProcessSequenceCommand(state, (uint8_t *)request, bank);
}
