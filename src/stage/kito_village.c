#include "angles.h"
#include "area_camera.h"
#include "area_marker_lists.h"
#include "area_transition.h"
#include "background_layer_sources.h"
#include "background_layers.h"
#include "calbania_island_map.h"
#include "callbacks.h"
#include "callbacks_entity.h"
#include "draw_env.h"
#include "effect_sprite.h"
#include "effects_small.h"
#include "entity.h"
#include "entity_descriptor_creation.h"
#include "entity_spawn.h"
#include "event_scene.h"
#include "fixed_point.h"
#include "flag_names.h"
#include "frame_counter.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "gameplay_state.h"
#include "gpu_primitives.h"
#include "item_ids.h"
#include "items.h"
#include "kito_village.h"
#include "kito_village_state.h"
#include "libgpu.h"
#include "map_piece.h"
#include "message_ids.h"
#include "packet_tags.h"
#include "player.h"
#include "scalar_types.h"
#include "scene_data.h"
#include "scene_functions.h"
#include "ps1_libgpu.h"
#include "sound_names.h"
#include "stage_event_state.h"
#include "stage_functions.h"
#include "stage_loading.h"
#include "state_tables.h"
#include "trigger_spawner.h"
#include "units.h"
#include "weapon.h"
#include "weapon_functions.h"
#include "world_functions.h"
#include "world_units.h"
#include "yosyonke_city.h"

/* clang-format off */
/* 0x800F1B9C */
EntitySpawn g_kitoVillageVillagersAfterSchoolSupplies[4] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x00, 0, 13, 0, { 0, 1, 0, MESSAGE_KITO_VILLAGE_KIDS_LIKE_STUDYING },  936, -640,  480, 1392 }, /* Townsperson (Kito Village) */
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x00, 0, 17, 0, { 0, 0, 0, MESSAGE_KITO_VILLAGE_ABC_SONG }, -621, -640, 1216, 3328 }, /* Townsperson (Kito Village) */
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x00, 0, 18, 0, { 0, 0, 0, MESSAGE_KITO_VILLAGE_SHU_IS_STRICT },  757, -640,  560, 1104 }, /* Townsperson (Kito Village) */
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x0A, 0,  2, 0, { 0, 0, 0, 0 } ,  828, -640,  911,  868 }, /* pig */
};
/* clang-format on */

/* 0x800E7494 */
void PrepareKitoVillageArea(void)
{
    unsigned int progress = g_storyProgress;
    STAGE_EVENT_SET_STEP(&g_stageEventState, 0);
    if (progress < 17)
        SetAreaAutoNav(5, g_kitoVillageEarlyAutoNavAreas, g_kitoVillageEarlyAutoNavExits);
    else
        SetAreaAutoNav(5, g_kitoVillageLateAutoNavAreas, g_kitoVillageLateAutoNavExits);
    ClearGameFlag(FLAG_ALL_DOORS_LOCKED);
    ClearGameFlag(FLAG_DOOR_LOCKED(1));
}

/* 0x800E7508 */
void UpdateKitoVillage(void)
{
    StageAreaUpdate **areaUpdates = g_kitoVillageAreaUpdates;
    SaveGameplayState *state = &g_saveGameplayState;
    unsigned progress = state->current.storyProgress;
    unsigned area = state->current.location.bytes.area;
    areaUpdates[progress][area](&g_stageEventState);
    if (IsGameFlagSet(FLAG_STAGE_SCENE_REQUESTED)) {
        StartEventScene(EVENT_SCENE_STAGE_SCENE);
        return;
    }
    if (IsGameFlagSet(FLAG_KITO_VILLAGE_REPUTATION_BONUS_REQUESTED)) {
        AdjustReputation(5000);
        ClearGameFlag(FLAG_KITO_VILLAGE_REPUTATION_BONUS_REQUESTED);
        state->regionChanges.counters[1] = 1;
    }
}

/* 0x800E75AC */
void UpdateKitoVillageArea0_Story8(StageEventState *state)
{
    switch (state->step) {
        case 0:
            state->step = 1;
            break;
        case 1:
            if (!IsGameFlagSet(FLAG_KITO_VILLAGE_SCENE_10_SEEN)) {
                StartEventScene(EVENT_SCENE_CALBANIA_10);
                SetGameFlag(FLAG_KITO_VILLAGE_SCENE_10_SEEN);
            }
            state->step = 2;
            return;
        case 2:
            if (IsGameFlagSet(FLAG_CALBANIA_BASE_FRONT_SCENE_20_REQUESTED)) {
                SpawnStageEntities(&g_kitoVillageVillagersBeforeSchoolSupplies[1], 4);
                state->step = 3;
                return;
            }
            /* Both branches spawn the same villagers. */
            if (IsGameFlagSet(0x591))
                SpawnStageEntities(&g_kitoVillageVillagersBeforeSchoolSupplies[3], 2);
            else
                SpawnStageEntities(&g_kitoVillageVillagersBeforeSchoolSupplies[3], 2);
            state->step = 3;
            return;
    }
}

/* 0x800E7258 */
void SetupKitoVillage(void)
{
    g_actorTypes = g_kitoVillageActorTypes;
    g_modelTypes = g_kitoVillageModelTypes;
    g_smallTypes = g_kitoVillageSmallTypes;
    g_stageSpawnTriggers = g_kitoVillageSpawnTriggers;
    g_stageSpawnGroups = g_kitoVillageSpawnGroups;
    g_stageEncounters = 0;
    g_areaSignals = 0;
    g_cellZones = 0;
    ResetSpawners(0);
    g_stageWalkRoutes = g_kitoVillageWalkRoutes;
    g_stageEventScenes = g_kitoVillageEventScenes;
    g_stageVoiceClips = 0;
    g_stageVoiceClipsHigh = 0;
    SetupStageAudio(MUSIC_KITO_VILLAGE, 0);
    g_stageMapDrawer = DrawMapCalbaniaIsland;
    g_minimapDrawer = 0;
}

/* 0x800E7330 */
void EnterKitoVillageArea(int mode)
{
    LoadMapRenderHeader(&g_kitoVillageMapTileTextures,
                        g_kitoVillageAreaFogLevels + g_gameplayState.location.bytes.area * 32,
                        &g_kitoVillageAreaDrawSettings[g_gameplayState.location.bytes.area]);
    SetupBackgroundLayers(g_kitoVillageBackgroundLayers[g_gameplayState.location.bytes.area]);
    SetBackgroundGradient(g_kitoVillageBackdrops[g_gameplayState.location.bytes.area]);
    SpawnAreaEntities((const struct Descriptor *)g_kitoVillageAreaEntities[g_gameplayState.location.bytes.area],
                      (signed char)g_areaTransition.placement);
    if (mode >= 0)
        InitializeAreaCamera(&g_kitoVillageAreaCameras[g_gameplayState.location.bytes.area]);
    PrepareKitoVillageArea();
    SelectSpawnTriggers(g_gameplayState.location.bytes.area);
    g_areaZones = 0;
    g_areaDoors = g_kitoVillageAreaDoors[g_gameplayState.location.bytes.area];
    SelectSpecialWeaponMode(0);
    g_minimapDrawer = g_gameplayState.location.bytes.area != 0 ? 0 : DrawMinimapOutdoor;
}

/* 0x800E7750 */
void UpdateKitoVillageArea0_Story10To16(StageEventState *state)
{
    if (state->step == 0) {
        if (!IsGameFlagSet(FLAG_SHU_HAS_SCHOOL_SUPPLIES)) {
            SpawnStageEntities(g_kitoVillageVillagersBeforeSchoolSupplies, 4);
            state->step = 1;
            return;
        }
        SpawnStageEntities(g_kitoVillageVillagersAfterSchoolSupplies, 4);
        state->step = 1;
    }
}

/* 0x800E77CC */
void UpdateKitoVillageArea0_Story17To20(StageEventState *state)
{
    if (state->step == 0) {
        SpawnStageEntities(g_kitoVillageLateVillagers, 4);
        state->step = 1;
    }
}

/* 0x800E7694 */
void UpdateKitoVillageArea0_Story9(StageEventState *state)
{
    switch (state->step) {
        case 0:
            if (!IsGameFlagSet(FLAG_KITO_VILLAGE_SCENE_11_SEEN)) {
                StartEventScene(EVENT_SCENE_CALBANIA_11);
                SetGameFlag(FLAG_KITO_VILLAGE_SCENE_11_SEEN);
            }
            state->step = 1;
            break;
        case 1:
            if (!IsGameFlagSet(FLAG_SHU_HAS_SCHOOL_SUPPLIES)) {
                SpawnStageEntities(g_kitoVillageVillagersBeforeSchoolSupplies, 4);
                state->step = 2;
                return;
            }
            SpawnStageEntities(g_kitoVillageVillagersAfterSchoolSupplies, 4);
            state->step = 2;
            return;
        /* Any number above 1 compiles the same here. */
        case 2:
            break;
    }
}

/* 0x800EED10 */
void UpdateKitoVillageWavingTexture(void)
{
    uint32_t *packet;
    uint32_t *ot;
    short pageX;
    short pageY;
    int y;
    uint8_t page;
    short splitHeight;
    ScreenRect sourceRect;
    int x;
    short wave;
    wave = *(rcossin_tbl + ((g_frameCounter << 4) & ANGLE_MASK) * 2);
    page = g_kitoVillageWavingTexture.page;
    ot = &g_currentDrawBuffer->orderingTable[7];
    pageX = (page & 0xf) << 6;
    pageY = (page << 4) & 0x100;
    if (wave == 0x1000) {
        wave = 0xfff;
    }
    splitHeight = (g_kitoVillageWavingTexture.size >> 1) + (wave >> 9);
    sourceRect.x = ((short)g_kitoVillageWavingTexture.sourceX >> 2) + pageX;
    sourceRect.y = pageY + g_kitoVillageWavingTexture.sourceY;
    sourceRect.h = splitHeight;
    x = pageX + (g_kitoVillageWavingTexture.destinationX >> 2);
    sourceRect.w = (short)g_kitoVillageWavingTexture.size >> 2;
    packet = (uint32_t *)(*(DR_MOVE **)&g_nextPacket)++;
    y = pageY + g_kitoVillageWavingTexture.destinationY + (g_kitoVillageWavingTexture.size - splitHeight);
    SetDrawMove((DR_MOVE *)packet, &sourceRect, x, y);
    *packet = PACKET_TAG(PACKET_AT(*ot), 5);
    *ot = PACKET_ADDRESS(packet);
    sourceRect.x = ((short)g_kitoVillageWavingTexture.sourceX >> 2) + pageX;
    sourceRect.y = splitHeight + (pageY + g_kitoVillageWavingTexture.sourceY);
    sourceRect.w = (short)g_kitoVillageWavingTexture.size >> 2;
    sourceRect.h = g_kitoVillageWavingTexture.size - splitHeight;
    packet = (uint32_t *)(*(DR_MOVE **)&g_nextPacket)++;
    SetDrawMove((DR_MOVE *)packet, &sourceRect, pageX + (g_kitoVillageWavingTexture.destinationX >> 2),
                pageY + g_kitoVillageWavingTexture.destinationY);
    *packet = PACKET_TAG(PACKET_AT(*ot), 5);
    *ot = PACKET_ADDRESS(packet);
}

/* 0x800E7734 */
void KitoVillage_UpdateAreaDefault(StageEventState *state)
{
    if (state->step == 0) {
        state->step = 1;
    }
}

/* 0x800E77B0 */
void KitoVillage_UpdateAreaDefault2(StageEventState *state)
{
    if (state->step == 0) {
        state->step = 1;
    }
}

/* 0x800E7810 */
void KitoVillage_UpdateAreaDefault3(StageEventState *state)
{
    if (state->step == 0) {
        state->step = 1;
    }
}
