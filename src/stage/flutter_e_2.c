#include "area_camera.h"
#include "area_transition.h"
#include "background_layer_sources.h"
#include "background_layers.h"
#include "entity_descriptor_creation.h"
#include "entity_spawn.h"
#include "flag_names.h"
#include "flutter_stages.h"
#include "game_functions.h"
#include "game_globals.h"
#include "gameplay_runtime_state.h"
#include "race_state.h"
#include "scene_data.h"
#include "scene_functions.h"
#include "stage_event_state.h"
#include "stage_loading.h"
#include "trigger_spawner.h"

/* 0x800E744C */
void UpdateFlutterE(void)
{
    g_flutterFireCounters = &g_stageSharedValues.flutterFire;
    g_flutterEAreaScripts[g_gameplayState.location.bytes.area](&g_stageEventState);
    if (IsGameFlagSet(FLAG_STAGE_SCENE_REQUESTED))
        StartEventScene(EVENT_SCENE_STAGE_SCENE);
}
