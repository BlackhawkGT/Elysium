#include "angles.h"
#include "area_transition.h"
#include "audio_functions.h"
#include "audio_reverb.h"
#include "background_layer_data.h"
#include "callbacks.h"
#include "callbacks_entity.h"
#include "cavern_stages.h"
#include "common_map.h"
#include "controller.h"
#include "dialogue_event.h"
#include "effect_sprite.h"
#include "effects_small.h"
#include "entity.h"
#include "entity_spawn.h"
#include "entity_variant_dispatch.h"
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
#include "main_resource_bits.h"
#include "manda_ruins_stage.h"
#include "map_piece.h"
#include "menu_functions.h"
#include "player.h"
#include "player_functions.h"
#include "player_position_words.h"
#include "player_struct.h"
#include "player_views.h"
#include "random.h"
#include "scalar_types.h"
#include "scene_data.h"
#include "scene_functions.h"
#include "sound_names.h"
#include "stage_55.h"
#include "stage_data.h"
#include "stage_event_state.h"
#include "stage_functions.h"
#include "state_tables.h"
#include "title_screen.h"
#include "units.h"
#include "world_functions.h"
#include "world_units.h"
#include "background_layer_sources.h"
#include "entity_descriptor_creation.h"


/* 0x800E742C */
void PrepareKimotomaCavernsArea(void)
{
    STAGE_EVENT_SET_STEP(&g_stageEventState, 0);
    SetAreaAutoNav(0xff, 0, 0);
    if (g_currentArea == 0) {
        SetGameFlag(FLAG_KIMOTOMA_CAVERNS_AREA0_VISITED);
    }
    SpawnStageEntities(g_kimotomaCavernsUnderwaterEntities, 2);
}

/* 0x800E7840 */
void UpdateKimotomaCavernsArea9(StageEventState *state)
{
    int flagSet;
    switch (state->step) {
        case 2:
            break;
        case 0:
            flagSet = IsGameFlagSet(FLAG_KIMOTOMA_CAVERNS_AREA9_EXTRA_GROUP);
            if (flagSet != 0) {
                SpawnTriggerGroup(10);
            }
            flagSet = IsGameFlagSet(FLAG_KIMOTOMA_CAVERNS_AREA9_CLEARED);
            if (flagSet == 0) {
                SpawnTriggerGroup(9);
                SetGameFlag(FLAG_ALL_DOORS_LOCKED);
                state->step = 1;
                break;
            }
            state->step = 2;
            break;
        case 1:
            flagSet = IsStageFlagSet(STAGE_FLAG_KIMOTOMA_CAVERNS_AREA9_MIDOSU_1_DEFEATED);
            if (flagSet == 0) {
                break;
            }
            flagSet = IsStageFlagSet(STAGE_FLAG_KIMOTOMA_CAVERNS_AREA9_MIDOSU_2_DEFEATED);
            if (flagSet == 0) {
                break;
            }
            flagSet = IsStageFlagSet(STAGE_FLAG_KIMOTOMA_CAVERNS_AREA9_MIDOSU_3_DEFEATED);
            if (flagSet == 0) {
                break;
            }
            ClearGameFlag(FLAG_ALL_DOORS_LOCKED);
            SetGameFlag(FLAG_KIMOTOMA_CAVERNS_AREA9_CLEARED);
            state->step = 2;
            break;
    }
    flagSet = IsGameFlagSet(FLAG_STAGE_SCENE_REQUESTED);
    if (flagSet != 0) {
        StartEventScene(EVENT_SCENE_STAGE_SCENE);
    }
}

/* 0x800E7928 */
void UpdateKimotomaCavernsArea10(StageEventState *state)
{
    if (state->step == 0 && !IsGameFlagSet(FLAG_KIMOTOMA_CAVERNS_TREASURE_TAKEN)) {
        SpawnStageEntities(g_kimotomaCavernsArea10FloatingTreasure, 1);
        state->step++;
    }
    if (IsGameFlagSet(FLAG_STAGE_SCENE_REQUESTED))
        StartEventScene(EVENT_SCENE_STAGE_SCENE);
}

/* 0x800E74E0 */
void UpdateCavernsArea0(StageEventState *state)
{
    if (state->step == 0) {
        SpawnTriggerGroup(0);
        state->step++;
    }
    if (IsGameFlagSet(FLAG_STAGE_SCENE_REQUESTED))
        StartEventScene(EVENT_SCENE_STAGE_SCENE);
}

/* 0x800E7540 */
void UpdateCavernsArea1(StageEventState *state)
{
    if (state->step == 0) {
        SpawnTriggerGroup(1);
        state->step++;
    }
    if (IsGameFlagSet(FLAG_STAGE_SCENE_REQUESTED))
        StartEventScene(EVENT_SCENE_STAGE_SCENE);
}

/* 0x800E75A0 */
void UpdateCavernsArea2(StageEventState *state)
{
    if (state->step == 0) {
        SpawnTriggerGroup(2);
        state->step++;
    }
    if (IsGameFlagSet(FLAG_STAGE_SCENE_REQUESTED))
        StartEventScene(EVENT_SCENE_STAGE_SCENE);
}

/* 0x800E7600 */
void UpdateCavernsArea3(StageEventState *state)
{
    if (state->step == 0) {
        SpawnTriggerGroup(3);
        state->step++;
    }
    if (IsGameFlagSet(FLAG_STAGE_SCENE_REQUESTED))
        StartEventScene(EVENT_SCENE_STAGE_SCENE);
}

/* 0x800E7660 */
void UpdateCavernsArea4(StageEventState *state)
{
    if (state->step == 0) {
        SpawnTriggerGroup(4);
        state->step++;
    }
    if (IsGameFlagSet(FLAG_STAGE_SCENE_REQUESTED))
        StartEventScene(EVENT_SCENE_STAGE_SCENE);
}

/* 0x800E76C0 */
void UpdateCavernsArea5(StageEventState *state)
{
    if (state->step == 0) {
        SpawnTriggerGroup(5);
        state->step++;
    }
    if (IsGameFlagSet(FLAG_STAGE_SCENE_REQUESTED))
        StartEventScene(EVENT_SCENE_STAGE_SCENE);
}

/* 0x800E7720 */
void UpdateCavernsArea6(StageEventState *state)
{
    if (state->step == 0) {
        SpawnTriggerGroup(6);
        state->step++;
    }
    if (IsGameFlagSet(FLAG_STAGE_SCENE_REQUESTED))
        StartEventScene(EVENT_SCENE_STAGE_SCENE);
}

/* 0x800E7780 */
void UpdateKimotomaCavernsArea7(StageEventState *state)
{
    if (state->step == 0) {
        SpawnTriggerGroup(7);
        state->step++;
    }
    if (IsGameFlagSet(FLAG_STAGE_SCENE_REQUESTED))
        StartEventScene(EVENT_SCENE_STAGE_SCENE);
}

/* 0x800E77E0 */
void UpdateCavernsArea8(StageEventState *state)
{
    if (state->step == 0) {
        SpawnTriggerGroup(8);
        state->step++;
    }
    if (IsGameFlagSet(FLAG_STAGE_SCENE_REQUESTED))
        StartEventScene(EVENT_SCENE_STAGE_SCENE);
}

/* 0x800E70D8 */
void SetupKimotomaCaverns(void)
{
    g_actorTypes = g_kimotomaCavernsActorTypes;
    g_modelTypes = g_kimotomaCavernsModelTypes;
    g_objectTypes = g_kimotomaCavernsObjectTypes;
    g_unitTypes = g_kimotomaCavernsUnitTypes;
    g_smallTypes = g_kimotomaCavernsSmallTypes;
    ClearGameFlag(FLAG_RUIN_ENEMY_LAYOUT_1);
    ClearGameFlag(FLAG_RUIN_ENEMY_LAYOUT_2);
    ClearGameFlag(FLAG_RUIN_ENEMY_LAYOUT_3);
    if (IsGameFlagSet(FLAG_KIMOTOMA_CAVERNS_AREA9_CLEARED) && !(NEXT_RANDOM2() & 3))
        SetGameFlag(FLAG_KIMOTOMA_CAVERNS_AREA9_EXTRA_GROUP);
    else
        ClearGameFlag(FLAG_KIMOTOMA_CAVERNS_AREA9_EXTRA_GROUP);
    switch (NEXT_RANDOM2() & 3) {
        case 1:
            SetGameFlag(FLAG_RUIN_ENEMY_LAYOUT_1);
            g_stageSpawnTriggers = g_kimotomaCavernsSpawnTriggers;
            g_stageSpawnGroups = g_kimotomaCavernsSpawnGroups;
            break;
        case 2:
            SetGameFlag(FLAG_RUIN_ENEMY_LAYOUT_2);
            g_stageSpawnTriggers = g_kimotomaCavernsSpawnTriggers;
            g_stageSpawnGroups = g_kimotomaCavernsLayout2SpawnGroups;
            break;
        default:
            SetGameFlag(FLAG_RUIN_ENEMY_LAYOUT_3);
            g_stageSpawnTriggers = g_kimotomaCavernsSpawnTriggers;
            g_stageSpawnGroups = g_kimotomaCavernsLayout3SpawnGroups;
            break;
    }
    g_stageEncounters = 0;
    g_areaSignals = g_kimotomaCavernsAreaSignals;
    g_stagePaletteFades = g_kimotomaCavernsPaletteFades;
    g_cellZones = 0;
    ResetSpawners(0x15);
    g_stageEventScenes = g_kimotomaCavernsEventScenes;
    g_stageVoiceClips = 0;
    g_stageVoiceClipsHigh = 0;
    SetupStageAudio(MUSIC_KIMOTOMA_CAVERNS, 0x41);
    ApplyReverbPreset(2);
    g_stageMapDrawer = DrawMapCommon;
    g_minimapDrawer = DrawMinimapGuildAndTutorialRuins;
}

extern MapTileTextures g_kimotomaCavernsMapTileTextures;
extern uint32_t g_kimotomaCavernsFogLevels[];
extern MapRenderSettings g_kimotomaCavernsAreaDrawSettings[];
extern BackgroundLayerSettings **g_kimotomaCavernsBackgroundLayers[];
extern uint32_t *g_kimotomaCavernsBackdrops[];
extern EntitySpawn *g_kimotomaCavernsAreaEntities[];
extern AreaCamera g_kimotomaCavernsAreaCameras[];
extern AreaDoor *g_kimotomaCavernsAreaDoors[];

/* 0x800E72FC */
void EnterKimotomaCavernsArea(int mode)
{
    LoadMapRenderHeader(&g_kimotomaCavernsMapTileTextures, g_kimotomaCavernsFogLevels,
                        &g_kimotomaCavernsAreaDrawSettings[g_gameplayState.location.bytes.area]);
    SetupBackgroundLayers(g_kimotomaCavernsBackgroundLayers[g_gameplayState.location.bytes.area]);
    SetBackgroundGradient(g_kimotomaCavernsBackdrops[g_gameplayState.location.bytes.area]);
    SpawnAreaEntities((const struct Descriptor *)g_kimotomaCavernsAreaEntities[g_gameplayState.location.bytes.area],
                      (signed char)g_areaTransition.placement);
    if (mode >= 0)
        InitializeAreaCamera(&g_kimotomaCavernsAreaCameras[g_gameplayState.location.bytes.area]);
    PrepareKimotomaCavernsArea();
    SelectSpawnTriggers(g_gameplayState.location.bytes.area);
    g_areaZones = 0;
    g_areaDoors = g_kimotomaCavernsAreaDoors[g_gameplayState.location.bytes.area];
    SelectSpecialWeaponMode(1);
}

/* 0x800E7488 */
void UpdateKimotomaCaverns(void)
{
    g_kimotomaCavernsAreaUpdates[g_currentArea](&g_stageEventState);
    g_ticksPerFrame = UnderwaterFrameTicks(); /* PSP options */
    g_playerUnderwater = 1;
}

extern SmallEntityFunc g_kimotomaCavernsSpawnerVariants[];

/* 0x800FB0C4 */
void KimotomaCaverns_RunSpawnerKind(SmallEntity *self)
{
    ENTITY_HANDLER(self, g_kimotomaCavernsSpawnerVariants, variant)(self);
}
