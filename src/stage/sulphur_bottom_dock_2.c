#include "background_layer_sources.h"
#include "entity_descriptor_creation.h"
#include "flag_names.h"
#include "game_functions.h"
#include "game_globals.h"
#include "gameplay_state.h"
#include "scene_data.h"
#include "stage_loading.h"
#include "sulphur_bottom_stage.h"
#include "trigger_spawner.h"
#include "weapon_functions.h"
#include "world_functions.h"
#include "stage_event_state.h"

/* 0x800E74F8 */
void PrepareSulphurBottomDockArea(void)
{
    STAGE_EVENT_SET_STEP(&g_stageEventState, 0);
    SetAreaAutoNav(0xff, 0, 0);
    ClearGameFlag(FLAG_ALL_DOORS_LOCKED);
}
