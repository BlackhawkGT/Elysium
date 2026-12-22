#include "angles.h"
#include "area_transition.h"
#include "audio_functions.h"
#include "audio_listener.h"
#include "bal_kacche_trigger.h"
#include "callbacks.h"
#include "callbacks_entity.h"
#include "camera.h"
#include "controller.h"
#include "dialogue_event.h"
#include "effect_sprite.h"
#include "effects_small.h"
#include "entity.h"
#include "entity_allocators.h"
#include "entity_spawn.h"
#include "entity_variant_dispatch.h"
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
#include "main_disc.h"
#include "main_functions.h"
#include "main_resource_bits.h"
#include "map_piece.h"
#include "menu_data.h"
#include "menu_functions.h"
#include "message_functions.h"
#include "minimap_runtime_state.h"
#include "player.h"
#include "player_functions.h"
#include "player_position_words.h"
#include "player_struct.h"
#include "player_views.h"
#include "race_state.h"
#include "render_functions.h"
#include "saul_kada_group_triggers.h"
#include "saul_kada_ruins_abc.h"
#include "saul_kada_ruins_loading.h"
#include "saul_kada_ruins_map.h"
#include "scalar_types.h"
#include "scene_data.h"
#include "scene_functions.h"
#include "scene_objects.h"
#include "scene_resource_allocators.h"
#include "shop_tables.h"
#include "sound_names.h"
#include "stage_data.h"
#include "stage_event_state.h"
#include "stage_functions.h"
#include "state_tables.h"
#include "units.h"
#include "weapon.h"
#include "world_functions.h"
#include "world_units.h"
#include "trigger_spawner.h"
#include "background_layer_sources.h"
#include "entity_descriptor_creation.h"


/* 0x800E73FC */
void PrepareSaulKadaRuinsA_Area(void)
{
    STAGE_EVENT_SET_STEP(&g_stageEventState, 0);
    SetAreaAutoNav(0xff, 0, 0);
    if (g_gameplayState.location.bytes.area == 0) {
        SetGameFlag(FLAG_SAUL_KADA_RUINS_A_AREA0_VISITED);
    }
    if (g_gameplayState.location.bytes.area == 5) {
        if (IsGameFlagSet(FLAG_SAUL_KADA_RUINS_WINDOW_A_SMASHED) != 0) {
            SetMapPieceState(g_mapCells[g_mapCellCountX * (64 - g_mapCellMinZ) + (68 - g_mapCellMinX)].attribute, 1);
        }
        if (IsGameFlagSet(FLAG_SAUL_KADA_RUINS_WINDOW_B_SMASHED) != 0) {
            SetMapPieceState(g_mapCells[g_mapCellCountX * (64 - g_mapCellMinZ) + (60 - g_mapCellMinX)].attribute, 1);
        }
    }
}

/* 0x800E78B0 in DAT/ST28T.BIN */
void CheckEventSceneRequest(StageEventState *state)
{
    if (IsGameFlagSet(FLAG_STAGE_SCENE_REQUESTED))
        StartEventScene(EVENT_SCENE_STAGE_SCENE);
}

/* 0x800E7710 */
void CheckEventSceneRequest2(StageEventState *state)
{
    if (IsGameFlagSet(FLAG_STAGE_SCENE_REQUESTED))
        StartEventScene(EVENT_SCENE_STAGE_SCENE);
}

/* 0x800E7830 */
void CheckEventSceneRequest3(StageEventState *state)
{
    if (IsGameFlagSet(FLAG_STAGE_SCENE_REQUESTED))
        StartEventScene(EVENT_SCENE_STAGE_SCENE);
}

/* 0x800E78DC */
void CheckEventSceneRequest4(StageEventState *state)
{
    if (IsGameFlagSet(FLAG_STAGE_SCENE_REQUESTED))
        StartEventScene(EVENT_SCENE_STAGE_SCENE);
}

/* 0x800E790C */
void CheckEventSceneRequest5(StageEventState *state)
{
    if (IsGameFlagSet(FLAG_STAGE_SCENE_REQUESTED))
        StartEventScene(EVENT_SCENE_STAGE_SCENE);
}

/* 0x800E7734 */
void SaulKadaRuins_CheckEventSceneRequest(StageEventState *state)
{
    if (IsGameFlagSet(FLAG_STAGE_SCENE_REQUESTED))
        StartEventScene(EVENT_SCENE_STAGE_SCENE);
}

/* 0x800E78A4 */
void SaulKadaRuins_CheckEventSceneRequest2(StageEventState *state)
{
    if (IsGameFlagSet(FLAG_STAGE_SCENE_REQUESTED))
        StartEventScene(EVENT_SCENE_STAGE_SCENE);
}

/* 0x800E78D4 */
void SaulKadaRuins_CheckEventSceneRequest3(StageEventState *state)
{
    if (IsGameFlagSet(FLAG_STAGE_SCENE_REQUESTED))
        StartEventScene(EVENT_SCENE_STAGE_SCENE);
}

/* 0x800E71B4 */
void SetupSaulKadaRuinsA(void)
{
    g_actorTypes = g_saulKadaRuinsAActorTypes;
    g_modelTypes = g_saulKadaRuinsAModelTypes;
    g_objectTypes = g_saulKadaRuinsAObjectTypes;
    g_unitTypes = g_saulKadaRuinsAUnitTypes;
    g_smallTypes = g_saulKadaRuinsASmallTypes;
    g_stageSpawnTriggers = g_saulKadaRuinsASpawnTriggers;
    g_stageSpawnGroups = g_saulKadaRuinsASpawnGroups;
    g_stageEncounters = 0;
    g_areaSignals = g_saulKadaRuinsAreaSignals;
    g_stagePaletteFades = g_saulKadaRuinsAPaletteFades;
    g_cellZones = 0;
    ResetSpawners(0x15);
    g_stageEventScenes = g_saulKadaRuinsAEventScenes;
    g_stageVoiceClips = g_saulKadaRuinsVoiceClips;
    g_stageVoiceClipsHigh = g_saulKadaRuinsVoiceClipsHigh;
    SetupStageAudio(MUSIC_SAUL_KADA_RUINS, 1);
    g_stageMapDrawer = DrawMapSaulKadaRuins;
    g_minimapDrawer = DrawMinimapSaulKadaRuins;
}

/* 0x800E7520 */
void UpdateSaulKadaRuinsD(void)
{
    g_saulKadaRuinsDStageAreaUpdates[g_gameplayState.storyProgress][g_gameplayState.location.bytes.area](&g_stageEventState);
    if (g_gameplayState.storyProgress > 13) {
        if (IsGameFlagSet(FLAG_STAGE_SCENE_REQUESTED)) {
            StartEventScene(EVENT_SCENE_STAGE_SCENE);
        }
    }
}

void UpdateSaulKadaRuinsA(void)
{
    g_saulKadaRuinsAStageAreaUpdates[g_gameplayState.storyProgress][g_gameplayState.location.bytes.area](&g_stageEventState);
    if (g_gameplayState.storyProgress > 13) {
        if (IsGameFlagSet(FLAG_STAGE_SCENE_REQUESTED)) {
            StartEventScene(EVENT_SCENE_STAGE_SCENE);
        }
    }
}

void UpdateSaulKadaRuinsB(void)
{
    g_saulKadaRuinsBStageAreaUpdates[g_gameplayState.storyProgress][g_gameplayState.location.bytes.area](&g_stageEventState);
    if (g_gameplayState.storyProgress > 13) {
        if (IsGameFlagSet(FLAG_STAGE_SCENE_REQUESTED)) {
            StartEventScene(EVENT_SCENE_STAGE_SCENE);
        }
    }
}

void UpdateSaulKadaRuinsC(void)
{
    g_saulKadaRuinsCStageAreaUpdates[g_gameplayState.storyProgress][g_gameplayState.location.bytes.area](&g_stageEventState);
    if (g_gameplayState.storyProgress > 13) {
        if (IsGameFlagSet(FLAG_STAGE_SCENE_REQUESTED)) {
            StartEventScene(EVENT_SCENE_STAGE_SCENE);
        }
    }
}

void UpdateSaulKadaRuinsE(void)
{
    g_saulKadaRuinsEStageAreaUpdates[g_gameplayState.storyProgress][g_gameplayState.location.bytes.area](&g_stageEventState);
    if (g_gameplayState.storyProgress > 13) {
        if (IsGameFlagSet(FLAG_STAGE_SCENE_REQUESTED)) {
            StartEventScene(EVENT_SCENE_STAGE_SCENE);
        }
    }
}

/* 0x800E72CC */
void EnterSaulKadaRuinsA_Area(int mode)
{
    LoadMapRenderHeader(&g_saulKadaRuinsAMapTileTextures, g_saulKadaRuinsAFogLevels,
                        &g_saulKadaRuinsAAreaDrawSettings[g_gameplayState.location.bytes.area]);
    SetupBackgroundLayers(g_saulKadaRuinsABackgroundLayers[g_gameplayState.location.bytes.area]);
    SetBackgroundGradient(g_saulKadaRuinsABackdrops[g_gameplayState.location.bytes.area]);
    SpawnAreaEntities((const struct Descriptor *)g_saulKadaRuinsAAreaEntities[g_gameplayState.location.bytes.area],
                      (signed char)g_areaTransition.placement);
    if (mode >= 0)
        InitializeAreaCamera(&g_saulKadaRuinsAAreaCameras[g_gameplayState.location.bytes.area]);
    PrepareSaulKadaRuinsA_Area();
    SelectSpawnTriggers(g_gameplayState.location.bytes.area);
    g_areaZones = 0;
    g_areaDoors = g_saulKadaRuinsAAreaDoors[g_gameplayState.location.bytes.area];
    SelectSpecialWeaponMode(1);
}

/* 0x800F68C4 */
void SaulKadaRuinsA_StartGroup1Or2ByZ(SmallEntity *trigger)
{
    Player *player = &g_player;
    if (!trigger->step) {
        if (SAUL_KADA_GROUP_TRIGGER_DATA(trigger)->startFlagSet) {
            if (player->position.components.z.parts.units < 2560) {
                SpawnTriggerGroup(1);
                trigger->step = 1;
                return;
            }
            SpawnTriggerGroup(2);
        }
        trigger->step = 1;
    }
}

/* 0x800F6930 */
void SaulKadaRuinsA_StartGroup3Or4(SmallEntity *trigger)
{
    if (!trigger->step) {
        if (SAUL_KADA_GROUP_TRIGGER_DATA(trigger)->startFlagSet) {
            SpawnTriggerGroup(4);
            trigger->step = 1;
            return;
        }
        SpawnTriggerGroup(3);
        trigger->step = 1;
    }
}

/* 0x800F6984 */
void SaulKadaRuinsA_StartGroup5ByFlags(SmallEntity *trigger)
{
    if (!trigger->step) {
        if (IsGameFlagSet(FLAG_SAUL_KADA_RUINS_A_ELEVATOR_POWERED) &&
            !IsGameFlagSet(FLAG_SAUL_KADA_RUINS_A_DOOR_9_UNLOCKED))
            SpawnTriggerGroup(5);
        trigger->step = 1;
    }
}

/* 0x800E75A8 */
void UpdateSaulKadaRuinsA_Area0(StageEventState *state)
{
    switch (state->step) {
        case 0:
            SpawnStageEntities(g_saulKadaRuinsAArea0MessageTrigger, 1);
            SetGameFlag(FLAG_DOOR_LOCKED(1));
            if (IsGameFlagSet(FLAG_SAUL_KADA_RUINS_A_ENTRY_SCENE_SEEN))
                state->step = 2;
            else
                state->step = 1;
            break;
        case 1:
            if (g_playerPosZ.parts.units > -1792) {
                StartEventScene(EVENT_SCENE_SAUL_KADA_RUINS_63);
                SetGameFlag(FLAG_SAUL_KADA_RUINS_A_ENTRY_SCENE_SEEN);
                state->step = 2;
            }
            break;
        case 2:
            if (IsGameFlagSet(ITEM_FLAG_BASE + ITEM_FIRST_FLOOR_KEY)) {
                ClearGameFlag(FLAG_DOOR_LOCKED(1));
                state->step = 3;
            }
            break;
    }
    if (IsGameFlagSet(FLAG_STAGE_SCENE_REQUESTED)) {
        StartEventScene(EVENT_SCENE_STAGE_SCENE);
    }
}

/* 0x800E769C */
void UpdateSaulKadaRuinsA_Area1(StageEventState *state)
{
    switch (state->step) {
        case 0:
            SpawnStageEntities(g_saulKadaRuinsAArea1MessageTrigger, 1);
            SetGameFlag(FLAG_DOOR_LOCKED(2));
            state->step = 1;
            break;
        case 1:
            if (IsGameFlagSet(FLAG_SAUL_KADA_RUINS_A_ELEVATOR_POWERED)) {
                ClearGameFlag(FLAG_DOOR_LOCKED(2));
                state->step = 2;
            }
            break;
    }
    if (IsGameFlagSet(FLAG_STAGE_SCENE_REQUESTED)) {
        StartEventScene(EVENT_SCENE_STAGE_SCENE);
    }
}

/* 0x800E79C4 */
void UpdateSaulKadaRuinsA_Area2(StageEventState *state)
{
    if (state->step == 0) {
        ClearGameFlag(FLAG_DOOR_LOCKED(2));
        state->step++;
    }
}

/* 0x800E7764 */
void UpdateSaulKadaRuinsA_Area3_Story13(StageEventState *state)
{
    switch (state->step) {
        case 2:
            break;
        case 0:
            SetGameFlag(FLAG_DOOR_LOCKED(9));
            SetGameFlag(FLAG_ALL_DOORS_LOCKED);
            state->step = 1;
            break;
        case 1:
            if (!IsGameFlagSet(FLAG_SAUL_KADA_RUINS_A_ELEVATOR_POWERED) ||
                IsGameFlagSet(FLAG_SAUL_KADA_RUINS_A_DOOR_9_UNLOCKED)) {
                ClearGameFlag(FLAG_DOOR_LOCKED(9));
                ClearGameFlag(FLAG_ALL_DOORS_LOCKED);
                state->step = 2;
                break;
            }
            if (IsGameFlagSet(FLAG_SAUL_KADA_RUINS_A_ELEVATOR_POWERED) &&
                IsStageFlagSet(STAGE_FLAG_SAUL_KADA_RUINS_A_AREA3_POH_1_DEFEATED) &&
                IsStageFlagSet(STAGE_FLAG_SAUL_KADA_RUINS_A_AREA3_POH_2_DEFEATED) &&
                IsStageFlagSet(STAGE_FLAG_SAUL_KADA_RUINS_A_AREA3_POH_3_DEFEATED) &&
                IsStageFlagSet(STAGE_FLAG_SAUL_KADA_RUINS_A_AREA3_POH_4_DEFEATED) &&
                IsStageFlagSet(STAGE_FLAG_SAUL_KADA_RUINS_A_AREA3_POH_5_DEFEATED) &&
                IsStageFlagSet(STAGE_FLAG_SAUL_KADA_RUINS_A_AREA3_POH_6_DEFEATED)) {
                ClearGameFlag(FLAG_DOOR_LOCKED(9));
                ClearGameFlag(FLAG_ALL_DOORS_LOCKED);
                SetGameFlag(FLAG_SAUL_KADA_RUINS_A_DOOR_9_UNLOCKED);
                state->step = 2;
            }
            break;
    }
    if (IsGameFlagSet(FLAG_STAGE_SCENE_REQUESTED)) {
        StartEventScene(EVENT_SCENE_STAGE_SCENE);
    }
}

/* 0x800E7A0C */
void UpdateSaulKadaRuinsA_Area3_Story14To20(StageEventState *state)
{
    if (state->step == 0) {
        ClearGameFlag(FLAG_DOOR_LOCKED(9));
        state->step++;
    }
}

/* 0x800E7904 */
void UpdateSaulKadaRuinsA_Area6(StageEventState *state)
{
    if (state->step == 0) {
        if (!IsGameFlagSet(FLAG_SAUL_KADA_RUINS_KEY_FOUND))
            SpawnStageEntities(g_saulKadaRuinsAArea6TalkingNpc, 1);
        state->step = 1;
    }
    if (IsGameFlagSet(FLAG_STAGE_SCENE_REQUESTED))
        StartEventScene(EVENT_SCENE_STAGE_SCENE);
}

/* 0x800F6A20 */
void SaulKadaRuinsA_StartGroup8Or9ByX(SmallEntity *trigger)
{
    SaulKadaGroupTriggerData *data = SAUL_KADA_GROUP_TRIGGER_DATA(trigger);
    Player *player = &g_player;
    if (data->startFlagSet) {
        trigger->step = 2;
        if (player->position.components.x.parts.units > 8192) {
            data->secondGroup = 0;
            SpawnTriggerGroup(8);
            return;
        }
        data->secondGroup = 1;
        SpawnTriggerGroup(9);
        return;
    }
    trigger->step = 1;
    if (player->position.components.x.parts.units > 8192) {
        data->secondGroup = 0;
        SpawnTriggerGroup(6);
        return;
    }
    data->secondGroup = 1;
    SpawnTriggerGroup(7);
}

/* 0x800F681C */
void InitializeSaulKadaRuinsAGroupTrigger(SmallEntity *trigger)
{
    ZeroWordRange(&trigger->data, &trigger->data.words[1]);
    if (IsGameFlagSet(ITEM_FLAG_BASE + ITEM_FIRST_FLOOR_KEY))
        SAUL_KADA_GROUP_TRIGGER_DATA(trigger)->startFlagSet = 1;
    else
        SAUL_KADA_GROUP_TRIGGER_DATA(trigger)->startFlagSet = 0;
    if (!IsGameFlagSet(FLAG_SAUL_KADA_RUINS_KEY_FOUND))
        trigger->state = 1;
    else
        trigger->state = 2;
    trigger->step = 0;
    trigger->phase = 0;
    trigger->subPhase = 0;
}

/* 0x800F6C44 */
void SaulKadaRuinsA_StartGroup6Or7ByX(SmallEntity *trigger)
{
    Player *player = &g_player;
    if (!trigger->step) {
        if (player->position.components.x.parts.units > 8192) {
            SpawnTriggerGroup(6);
            trigger->step = 1;
            return;
        }
        SpawnTriggerGroup(7);
        trigger->step = 1;
    }
}

/* 0x800F6AB8 */
void SaulKadaRuinsA_RunSpawnStep_SpawnWojigaironOnEntry(SmallEntity *self)
{
    SaulKadaSpawnStepWork *work = (SaulKadaSpawnStepWork *)&self->data;
    if (!self->phase && IsInCellArea(g_playerPos, &g_saulKadaRuinsAWojigaironAreas[work->areaIndex])) {
        SpawnSaulKadaWojigaironAt((short *)&g_saulKadaRuinsAWojigaironSpots[work->areaIndex]);
        ++self->phase;
    }
}

extern SmallEntityFunc g_saulKadaRuinsAGroupTriggerStates[];

/* 0x800F67E0 */
void UpdateSaulKadaRuinsAGroupTrigger(SmallEntity *self)
{
    g_saulKadaRuinsAGroupTriggerStates[self->state](self);
}

extern SmallEntityFunc g_saulKadaRuinsASpawnSteps[];
extern SmallEntityFunc g_saulKadaRuinsASpawnerVariants[];

/* 0x800F69E4 */
void SaulKadaRuinsA_RunSpawnStep(SmallEntity *self)
{
    ENTITY_HANDLER(self, g_saulKadaRuinsASpawnSteps, step)(self);
}

/* 0x800F6B48 */
void SaulKadaRuinsA_RunSpawnerKind(SmallEntity *self)
{
    ENTITY_HANDLER(self, g_saulKadaRuinsASpawnerVariants, variant)(self);
}

extern SmallEntityFunc g_saulKadaRuinsAGroupTriggerVariants[];

/* 0x800F6888 */
void RunSaulKadaRuinsAGroupTrigger(SmallEntity *self)
{
    ENTITY_HANDLER(self, g_saulKadaRuinsAGroupTriggerVariants, variant)(self);
}
