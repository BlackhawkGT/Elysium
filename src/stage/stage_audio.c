#include "audio_reverb.h"
#include "game_globals.h"
#include "main_disc_requests.h"
#include "main_tables.h"
#include "elysium_stage.h"
#include "main_resource_flag_range.h"
#include "main_resource_state.h"

/* 0x8001D7CC */
void SetupStageAudio(int sound, uint32_t flags)
{
    /* Stage music uses the disc request queue; reverb is set on the SPU. */
    if (sound != 255)
        QueueDiscSound(sound);
    else
        flags |= 2;
    SetAudioModeFlags(flags);
    g_claimedLoopingSounds = 0;
    g_playingLoopingSounds = 0;
    g_keepLoopingSounds = 0;
    if (!(flags & 0x40))
        ApplyReverbPreset(1);
}
