#include "frame_counter.h"
#include "flag_names.h"
#include "area_transition.h"
#include "gameplay_transition_calls.h"
#include "random.h"
#include "main_resource_updates.h"
#include "main_video_task.h"

/* 0x800AE840 */
void GameplayStateLoadStage(GameplayState *gameplay)
{
    int ready;
    uint32_t seed;
    switch (gameplay->stateData.bytes.phase) {
        case 0:
            ready = EnsurePresentationMode(2);
            if (ready != 0) {
                QueueStageFiles(gameplay->location.bytes.stage);
                gameplay->stateData.bytes.phase++;
                return;
            }
            break;
        case 1:
            if ((g_discRequestFlags & DISC_REQUESTS_QUEUED) != 0) {
                return;
            }
            gameplay->stateData.bytes.phase++;
        case 2:
            ready = EnsurePresentationMode(2);
            if (ready != 0) {
                FadeOutAudioChannels(AUDIO_CHANNELS_ALL_STREAMS, 273, 0);
                ApplySceneSpawnState(gameplay);
                gameplay->stateData.bytes.phase++;
                return;
            }
            break;
        case 3:
            if (g_screenMode != 0) {
                if (g_screenFadeDirection != 0) {
                    return;
                }
                if (g_drawBufferIndex == 0) {
                    return;
                }
                SetScreenMode(0);
            }
            g_modelBufferIndex ^= 1;
            g_mapBufferIndex ^= 1;
            RefreshSceneDatSelection();
            QueueSceneDatForMode(gameplay->location.bytes.stage);
            gameplay->stateData.bytes.phase++;
            return;
        case 4:
            if (g_screenFadeDirection == 0 && (g_discRequestFlags & DISC_REQUESTS_QUEUED) == 0 &&
                (ready = AreAudioChannelFadesDone(AUDIO_CHANNELS_ALL_STREAMS), ready != 0)) {
                FinishAudioResourceTransfers();
                ResetHud();
                BeginRecordedInputPlayback();
                if (*(signed char *)&g_areaTransition.placement < 0) {
                    SetDrawBufferScreenPosition(g_drawBuffers);
                    SetDrawBufferScreenPosition(g_drawBuffers + 1);
                }
/* The Japanese version reseeds on every transition, the US version only in game mode 2. */
#if !MML2_REGION_JP
                if (g_gameplayState.gameMode == 2) {
#endif
                    seed = g_frameCounter;
                    g_randomSeed = (seed << 16 | seed << 1) + (seed << 16 | (int)seed >> 31) + 1 ^ RANDOM_SEED_XOR;
#if !MML2_REGION_JP
                }
#endif
                InitializeSceneMapState();
                SetPrimPacketBank(0);
                gameplay->stateData.bytes.state = 2;
                gameplay->stateData.bytes.phase = 1;
            }
    }
}
