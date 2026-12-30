#include "angles.h"
#include "area_camera.h"
#include "area_transition.h"
#include "audio_functions.h"
#include "audio_state.h"
#include "background_layer_sources.h"
#include "background_layers.h"
#include "calbania_island_map.h"
#include "calbania_plains_stage.h"
#include "callbacks.h"
#include "callbacks_entity.h"
#include "controller.h"
#include "dialogue_event.h"
#include "draw_env.h"
#include "effect_sprite.h"
#include "effects_small.h"
#include "entity.h"
#include "entity_descriptor_creation.h"
#include "entity_spawn.h"
#include "entity_views.h"
#include "event_scene.h"
#include "event_scene_views.h"
#include "fixed_point.h"
#include "flag_names.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "gameplay_state.h"
#include "item_ids.h"
#include "items.h"
#include "manda_ruins_stage.h"
#include "map_piece.h"
#include "map_streams.h"
#include "menu_data.h"
#include "menu_functions.h"
#include "message_data.h"
#include "message_functions.h"
#include "packet_tags.h"
#include "player.h"
#include "player_functions.h"
#include "player_struct.h"
#include "player_turn.h"
#include "player_views.h"
#include "scalar_types.h"
#include "scene_data.h"
#include "scene_functions.h"
#include "ps1_libc.h"
#include "sound_names.h"
#include "stage_data.h"
#include "stage_event_state.h"
#include "stage_functions.h"
#include "stage_loading.h"
#include "state_tables.h"
#include "trigger_spawner.h"
#include "units.h"
#include "weapon_functions.h"
#include "world_functions.h"
#include "world_units.h"
#include "yosyonke_gallery.h"

extern SmallEntityFunc g_calbaniaPlainsBSpawnerStates[];

/* 0x800E738C */
void UpdateCalbaniaPlainsB(void)
{
    StageEventState *state = &g_stageEventState;
    switch (state->step) {
        case 0:
            SetGameFlag(FLAG_DOOR_LOCKED(1));
            state->step = 1;
            break;
        case 1:
            if (IsGameFlagSet(ITEM_FLAG_BASE + ITEM_CLASS_SS_LICENSE) ||
                IsGameFlagSet(ITEM_FLAG_BASE + ITEM_CLASS_S_LICENSE) ||
                IsGameFlagSet(ITEM_FLAG_BASE + ITEM_CLASS_A_LICENSE) ||
                IsGameFlagSet(ITEM_FLAG_BASE + ITEM_CLASS_C_LICENSE)) {
                ClearGameFlag(FLAG_DOOR_LOCKED(1));
                state->step = 2;
            }
            break;
    }
    if (IsGameFlagSet(FLAG_STAGE_SCENE_REQUESTED)) {
        StartEventScene(EVENT_SCENE_STAGE_SCENE);
    }
}

/* 0x800F92FC */
void CalbaniaPlainsBSpawner_Init(SmallEntity *self)
{
    EntitySpawn *spawn;
    ZeroWordRange(&self->data, &self->data.words[1]);
    if (g_gameplayState.storyProgress == 8) {
        if (!IsGameFlagSet(0x599)) {
            spawn = g_calbaniaPlainsBAppoAndDah;
            SpawnActorFromSpawnList(spawn, &spawn->x);
            spawn++;
            SpawnActorFromSpawnList(spawn, &spawn->x);
        }
        if (IsGameFlagSet(FLAG_KITO_VILLAGE_SCENE_10_SEEN)) {
            SetGameFlag(0x598);
        }
    }
    ENTITY_START_STATE(self, 1);
}

/* 0x800E7094 */
void SetupCalbaniaPlainsB(void)
{
    unsigned i;
    g_actorTypes = g_calbaniaPlainsBActorTypes;
    g_modelTypes = g_calbaniaPlainsBModelTypes;
    g_objectTypes = g_calbaniaPlainsBObjectTypes;
    g_unitTypes = g_calbaniaPlainsBUnitTypes;
    g_smallTypes = g_calbaniaPlainsBSmallTypes;
    g_stageSpawnTriggers = 0;
    g_stageSpawnGroups = 0;
    g_stageEncounters = &g_calbaniaPlainsBEncounters;
    g_areaSignals = g_calbaniaPlainsBAreaSignals;
    g_stagePaletteFades = 0;
    g_cellZones = g_calbaniaPlainsBCellZones;
    ResetSpawners(0x12);
    g_stageEventScenes = g_calbaniaPlainsBEventScenes;
    g_stageVoiceClips = 0;
    g_stageVoiceClipsHigh = 0;
    SetupStageAudio(MUSIC_CALBANIA_PLAINS_B, AUDIO_HAS_BATTLE_MUSIC | MUSIC_CALBANIA_PLAINS_B_BATTLE << 8);
    for (i = 0; i < 256; ++i)
        ((uint8_t *)g_lightPattern)[i] = rcossin_tbl[(i * 16 & ANGLE_MASK) * 2] / 80;
    g_minimapDrawer = DrawMinimapCalbaniaIsland;
    g_stageMapDrawer = DrawMapCalbaniaIsland;
}

/* 0x800F92C0 */
void UpdateCalbaniaPlainsBSpawner(SmallEntity *self)
{
    g_calbaniaPlainsBSpawnerStates[self->state](self);
}

/* 0x800E71F8 */
void EnterCalbaniaPlainsB_Area(int mode)
{
    LoadMapRenderHeader(&g_calbaniaPlainsBMapTileTextures, g_calbaniaPlainsBAreaFogLevels,
                        &g_calbaniaPlainsBAreaDrawSettings[g_gameplayState.location.bytes.area]);
    SetupBackgroundLayers(g_calbaniaPlainsBStageBackgroundLayers[g_gameplayState.location.bytes.area]);
    SetBackgroundGradient(g_calbaniaPlainsBBackdrops[g_gameplayState.location.bytes.area]);
    SpawnAreaEntities((const struct Descriptor *)g_calbaniaPlainsBAreaEntities[g_gameplayState.location.bytes.area],
                      (signed char)g_areaTransition.placement);
    if (mode >= 0)
        InitializeAreaCamera(&g_calbaniaPlainsBAreaCameras[g_gameplayState.location.bytes.area]);
    PrepareCalbaniaPlainsArea();
    SelectSpawnTriggers(g_gameplayState.location.bytes.area);
    g_areaZones = 0;
    g_areaDoors = g_calbaniaPlainsBAreaDoors[g_gameplayState.location.bytes.area];
    SelectSpecialWeaponMode(1);
}

/* 0x800F92A0 */
void CalbaniaPlainsB_DespawnSmallEntity(SmallEntity *self)
{
    RemoveSmallEntity(self);
}
