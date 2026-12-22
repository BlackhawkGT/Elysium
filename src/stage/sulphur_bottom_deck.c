#include "angles.h"
#include "area_camera.h"
#include "area_transition.h"
#include "background_layer_sources.h"
#include "background_layers.h"
#include "callbacks.h"
#include "entity_descriptor_creation.h"
#include "flag_names.h"
#include "game_functions.h"
#include "game_globals.h"
#include "gameplay_state.h"
#include "map_streams.h"
#include "minimap_runtime_state.h"
#include "scalar_types.h"
#include "scene_data.h"
#include "shop_menu.h"
#include "sound_names.h"
#include "stage_03.h"
#include "stage_data.h"
#include "stage_event_state.h"
#include "stage_loading.h"
#include "sulphur_bottom_stage.h"
#include "trigger_spawner.h"
#include "weapon_functions.h"
#include "world_functions.h"

extern StageAreaUpdate g_sulphurBottomDeckAreaUpdates[];

/* 0x800E7A60 */
void UpdateSulphurBottomDeckArea5(StageEventState *state)
{
    switch (state->step) {
        case 0:
            if (IsGameFlagSet(FLAG_SULPHUR_BOTTOM_DECK_SCENE_5A_REQUESTED)) {
                StartEventScene(EVENT_SCENE_SULPHUR_BOTTOM_DECK_5A);
                state->step++;
            }
            break;
        case 1:
            if (IsGameFlagSet(FLAG_SULPHUR_BOTTOM_DECK_SCENE_5B_REQUESTED)) {
                StartEventScene(EVENT_SCENE_SULPHUR_BOTTOM_DECK_5B);
                state->step++;
                return;
            }
            break;
    }
}

/* 0x800E783C */
void EnterSulphurBottomDeckArea(int mode)
{
    LoadMapRenderHeader(&g_sulphurBottomDeckMapTileTextures, g_sulphurBottomDeckFogLevels,
                        &g_sulphurBottomDeckAreaDrawSettings[g_gameplayState.location.bytes.area]);
    SetupBackgroundLayers(g_sulphurBottomDeckBackgroundLayers[g_gameplayState.location.bytes.area]);
    SetBackgroundGradient(g_sulphurBottomDeckBackdrops[g_gameplayState.location.bytes.area]);
    SpawnAreaEntities((const struct Descriptor *)g_sulphurBottomDeckAreaEntities[g_gameplayState.location.bytes.area],
                      (signed char)g_areaTransition.placement);
    if (mode >= 0)
        InitializeAreaCamera(&g_sulphurBottomDeckAreaCameras[g_gameplayState.location.bytes.area]);
    ResetStageAreaEvents();
    SelectSpawnTriggers(g_gameplayState.location.bytes.area);
    g_areaZones = 0;
    g_areaDoors = g_sulphurBottomDeckAreaDoors[g_gameplayState.location.bytes.area];
    if (g_gameplayState.location.bytes.area == 5) {
        SelectSpecialWeaponMode(1);
        return;
    }
    SelectSpecialWeaponMode(0);
}

/* 0x800E79F8 */
void UpdateSulphurBottomDeckArea0(StageEventState *state)
{
    if (state->step == 0) {
        StartEventScene(EVENT_SCENE_SULPHUR_BOTTOM_DECK_59);
        state->step++;
    }
}

/* 0x800E79B4 */
void UpdateSulphurBottomDeck(void)
{
    g_sulphurBottomDeckAreaUpdates[g_currentArea](&g_stageEventState);
}

/* 0x800E76E4 */
void SetupSulphurBottomDeck(void)
{
    unsigned i;
    g_actorTypes = g_sulphurBottomDeckActorTypes;
    g_modelTypes = g_sulphurBottomDeckModelTypes;
    g_objectTypes = g_sulphurBottomDeckObjectTypes;
    g_unitTypes = g_sulphurBottomDeckUnitTypes;
    g_smallTypes = g_sulphurBottomDeckSmallTypes;
    g_stageSpawnTriggers = g_sulphurBottomDeckSpawnTriggers;
    g_stageSpawnGroups = g_sulphurBottomDeckSpawnGroups;
    g_stageEncounters = 0;
    g_areaSignals = 0;
    g_stagePaletteFades = g_sulphurBottomDeckPaletteFades;
    g_cellZones = 0;
    ResetSpawners(0);
    g_stageEventScenes = g_sulphurBottomDeckEventScenes;
    g_stageVoiceClips = g_sulphurBottomDeckStageVoiceClipList;
    g_stageVoiceClipsHigh = g_sulphurBottomDeckStageVoiceClipListHigh;
    SetupStageAudio(MUSIC_NONE, 0);
    /* One turn of the sine wave in 256 steps, scaled to -51..51. As bytes, the negative values become 205 to 255. */
    for (i = 0; i < 256; ++i)
        ((uint8_t *)g_lightPattern)[i] = rcossin_tbl[(i * 16 & ANGLE_MASK) * 2] / 80;
}

/* 0x800E7A40 */
void SulphurBottomDeck_DoNothing(StageEventState *state)
{
}

/* 0x800E7A48 */
void SulphurBottomDeck_DoNothing2(StageEventState *state)
{
}

/* 0x800E7A50 */
void SulphurBottomDeck_DoNothing3(StageEventState *state)
{
}

/* 0x800E7A58 */
void SulphurBottomDeck_DoNothing4(StageEventState *state)
{
}
