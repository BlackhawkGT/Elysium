#include "game_functions.h"
#include "game_globals.h"
#include "scalar_types.h"
#include "stage_event_state.h"
#include "flag_names.h"
#include "main_resource_update_values.h"
#include "main_resource_updates.h"

/* 0x800E74F8 */
void PrepareSulphurBottomB_Area(void)
{
    STAGE_EVENT_SET_STEP(&g_stageEventState, 0);
    SetAreaAutoNav(0xff, 0, 0);
    ClearGameFlag(FLAG_SULPHUR_BOTTOM_B_IN_AREA4);
    ClearGameFlag(FLAG_SULPHUR_BOTTOM_B_IN_AREA5);
    switch (g_currentArea) {
        case 4:
            SetGameFlag(FLAG_SULPHUR_BOTTOM_B_IN_AREA4);
            break;
        case 5:
            SetGameFlag(FLAG_SULPHUR_BOTTOM_B_IN_AREA5);
            break;
    }
    ClearGameFlag(0x686);
    if (g_currentArea == 2) {
        FadeAudioChannelsToLevel(AUDIO_CHANNELS_ALL_STREAMS, 273, 0, 0);
    } else {
        RestoreAudioChannelLevels(AUDIO_CHANNELS_ALL_STREAMS, 273, 0);
    }
    ClearGameFlag(FLAG_ALL_DOORS_LOCKED);
}
