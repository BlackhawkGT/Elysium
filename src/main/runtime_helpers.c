#include "ps1_libds.h"
#include "main_runtime_helpers.h"
#include "main_disc_volume.h"
#include "main_disc_files.h"
#include "libds.h"
#include "audio_state.h"
#include "audio_levels.h"
#include "game_globals.h"
#include "game_macros.h"
#include "gameplay_state.h"
#include "main_disc_position_callback.h"
#include "main_disc_queue.h"
#include "main_disc_state_dispatch.h"
#include "main_game_loop.h"
#include "math_macros.h"

/* 0x80017BC4 */
void UpdateDiscErrorRecovery(DiscReadState *state)
{
    uint16_t flags = g_discRequestFlags;

    if (!(flags & DISC_LID_OPENED)) {
        if (state->discStatus & DslStatShellOpen) {
            g_discRequestFlags = flags | DISC_LID_OPENED;
            if (g_discVoicePlaybackFlags != 0) {
                FadeDiscVolumeToZero(0);
                g_discVoicePlaybackFlags = 0;
            }
            if (state->readStatus == 2) {
                DsEndReadySystem();
                state->readStatus = 0;
            }
            if (g_discRequestFlags & DISC_DRIVE_BUSY) {
                state->state = 0xB;
                state->control.word = 0;
            }
            g_discAudioJobsReady.word = 0;
        }
    } else if (DsSystemStatus() == 1) {
        uint16_t recoveredFlags = g_discRequestFlags;
        g_discRequestFlags = recoveredFlags & ~DISC_LID_OPENED;
        if (!(recoveredFlags & DISC_DRIVE_BUSY)) {
            CheckMainDisc();
        }
    }
}

/* 0x80017944 */
void ProcessPendingDatLoads(void)
{
    DslATV mix;
    DiscReadState *state = &g_discReadState;
    int volumeStep;
    unsigned int level;

    g_discStateHandlers[state->state](state);
    state->discStatus = DsStatus();
    UpdateDiscErrorRecovery(state);
    if (g_discRequestFlags & DISC_SEEKING) {
        if (DsSystemStatus() == 1) {
            DsCommand(DslGetlocP, 0, DiscPositionCallback, 0);
        }
        if (ABS((int)(state->reportedSector - state->startSector)) < 16) {
            g_discRequestFlags &= ~(DISC_SEEKING | DISC_DRIVE_BUSY);
        }
    } else if (g_discVoicePlaybackFlags != 0) {
        if (DsSystemStatus() == 1) {
            DsCommand(DslGetlocP, 0, DiscPositionCallback, 16);
        }
        volumeStep = state->fadeStep;
        if (volumeStep != 0) {
            if (volumeStep > 0) {
                if (state->fadeLevel >= AUDIO_MAX_VOLUME - volumeStep) {
                    state->fadeStep = 0;
                    state->fadeLevel = AUDIO_MAX_VOLUME;
                    g_discVoicePlaybackFlags |= 2;
                }
            } else if (-volumeStep >= state->fadeLevel) {
                state->fadeStep = 0;
                state->fadeLevel = 0;
                state->volume = 0;
                PauseDisc(state);
            }
            state->fadeLevel += state->fadeStep;
            level =
                state->volume * state->fadeLevel * g_audioState.streamVolume / (AUDIO_MAX_VOLUME * AUDIO_MAX_VOLUME);
            if (g_gameplayState.monoSound == 0) {
                mix.val0 = level;
                mix.val1 = 0;
                mix.val2 = level;
                mix.val3 = 0;
            } else {
                mix.val0 = level >> 1;
                mix.val1 = level >> 1;
                mix.val2 = level >> 1;
                mix.val3 = level >> 1;
            }
            DsMix(&mix);
        }
        if (state->reportedSector > state->endSector) {
            g_discRequestFlags &= ~DISC_DRIVE_BUSY;
            PauseDisc(state);
            state->fadeStep = 0;
            state->fadeLevel = 0;
            state->volume = 0;
        }
    }
}
