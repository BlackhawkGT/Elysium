#include "area_transition.h"
#include "background_layer_sources.h"
#include "entity_descriptor_creation.h"
#include "flag_names.h"
#include "game_functions.h"
#include "game_globals.h"
#include "gameplay_state.h"
#include "message_ids.h"
#include "scene_data.h"
#include "scene_event_runners.h"
#include "shop_scene_steps.h"
#include "sound_names.h"
#include "stage_event_state.h"
#include "trigger_spawner.h"
#include "yosyonke_b.h"

/* clang-format off */
/* 0x800EF554 */
EntitySpawn g_yosyonkeBArea0Actor[1] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x00, 0, 3, 0, { 0, 128, 0, MESSAGE_YOSYONKE_B_OPEN_SHOP }, -200, -1, -256, 3072 },
};
/* clang-format on */

/* clang-format off */
/* 0x800EF568 */
EntitySpawn g_yosyonkeBGeneralStorePeople[2] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x00, 0, 35, 0, { 0, 128, 0, MESSAGE_YOSYONKE_B_BROTHER_CAME_BACK }, -200, -1, 320, 3072 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 1, SPAWN_ACTOR, 0x02, 0x00, 0, 59, 0, { 0, 128, 0, MESSAGE_YOSYONKE_B_SAVED_BY_GIRL_IN_PIGTAILS }, -336, -1, -96, 3328 },
};
/* clang-format on */

/* clang-format off */
/* 0x800EF590 */
EntitySpawn g_yosyonkeBArea2EarlyPeople[2] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x00, 0, 31, 0, { 0, 136, 0, MESSAGE_YOSYONKE_B_LOVING_A_MAN_WITHOUT_MEMORY }, 256, -1, 112, 1280 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 1, SPAWN_ACTOR, 0x02, 0x00, 0, 26, 0, { 0, 128, 0, MESSAGE_YOSYONKE_B_OWNER_HAD_A_FEW }, 0, 0, 336, 3072 },
};
/* clang-format on */

/* clang-format off */
/* 0x800EF5B8 */
EntitySpawn g_yosyonkeBArea3Entities[1] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x00, 0, 3, 0, { 0, 128, 0, MESSAGE_YOSYONKE_B_LIKE_FOSSILS_ASK }, -200, -1, -256, 3072 },
};
/* clang-format on */

/* clang-format off */
/* 0x800EF5CC */
EntitySpawn g_yosyonkeBArea4Entities[1] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x00, 0, 26, 0, { 0, 128, 0, MESSAGE_YOSYONKE_B_I_FOUND_THE_RUINS }, 0, 0, 336, 3072 },
};
/* clang-format on */

/* clang-format off */
/* 0x800EF5E0 */
EntitySpawn g_yosyonkeBGeneralStoreCandleFlames[3] = {
    { ENTITY_ACTIVE, 2, SPAWN_UNIT, SPAWN_STAGE_TYPE, 0x1F, 0, 0, 0, { 0, 0, 28, 0 }, -456, -40, 328, 0 },
    { ENTITY_ACTIVE, 3, SPAWN_UNIT, SPAWN_STAGE_TYPE, 0x1F, 0, 0, 0, { 3, 0, 36, 0 }, -432, -24, 320, 0 },
    { ENTITY_ACTIVE, 4, SPAWN_UNIT, SPAWN_STAGE_TYPE, 0x1F, 0, 0, 0, { 6, 0, 36, 0 }, -456, -24, 288, 0 },
};
/* clang-format on */

/* clang-format off */
/* 0x800EF61C */
EntitySpawn g_yosyonkeBArea2And4CandleFlames[3] = {
    { ENTITY_ACTIVE, 2, SPAWN_UNIT, SPAWN_STAGE_TYPE, 0x1F, 0, 0, 0, { 0, 0, 44, 0 }, -376, -38, 80, 0 },
    { ENTITY_ACTIVE, 3, SPAWN_UNIT, SPAWN_STAGE_TYPE, 0x1F, 0, 0, 0, { 3, 0, 28, 0 }, -354, -24, 52, 0 },
    { ENTITY_ACTIVE, 4, SPAWN_UNIT, SPAWN_STAGE_TYPE, 0x1F, 0, 0, 0, { 6, 0, 36, 0 }, -402, -24, 96, 0 },
};
/* clang-format on */

/* 0x800E7224 */
void SetupYosyonkeB(void)
{
    g_actorTypes = g_yosyonkeBActorTypes;
    g_modelTypes = g_yosyonkeBModelTypes;
    g_objectTypes = g_yosyonkeBObjectTypes;
    g_unitTypes = g_yosyonkeBUnitTypes;
    g_smallTypes = g_yosyonkeBSmallTypes;
    g_stageSpawnTriggers = g_yosyonkeBSpawnTriggers;
    g_stageSpawnGroups = g_yosyonkeBSpawnGroups;
    g_stageEncounters = 0;
    g_areaSignals = 0;
    g_stagePaletteFades = g_yosyonkeBPaletteFades;
    g_cellZones = 0;
    ResetSpawners(0);
    g_stageEventScenes = g_yosyonkeBEventScenes;
    g_stageEventScene08 = RunShopScene;
    g_stageVoiceClips = 0;
    g_stageVoiceClipsHigh = 0;
    SetupStageAudio(MUSIC_NONE, 0);
    g_minimapDrawer = 0;
    g_stageMapDrawer = DrawMapCalinca;
}

/* 0x800E732C */
void EnterYosyonkeB_Area(int mode)
{
    LoadMapRenderHeader(&g_yosyonkeBMapTileTextures, g_yosyonkeBFogLevels,
                        &g_yosyonkeBAreaDrawSettings[g_gameplayState.location.bytes.area]);
    if (g_gameplayState.location.bytes.area == 2)
        BuildMapRenderStreams(g_yosyonkeBArea2MapAnimationSequences, g_yosyonkeBArea2MapAnimations);
    SetupBackgroundLayers(g_yosyonkeBBackgroundLayers[g_gameplayState.location.bytes.area]);
    SetBackgroundGradient(g_yosyonkeBBackdrops[g_gameplayState.location.bytes.area]);
    SpawnAreaEntities((const struct Descriptor *)g_yosyonkeBAreaEntities[g_gameplayState.location.bytes.area],
                      (signed char)g_areaTransition.placement);
    if (mode >= 0)
        InitializeAreaCamera(&g_yosyonkeBAreaCameras[g_gameplayState.location.bytes.area]);
    PrepareYosyonkeB_Area();
    SelectSpawnTriggers(g_gameplayState.location.bytes.area);
    g_areaZones = 0;
    g_areaDoors = g_yosyonkeBAreaDoors[g_gameplayState.location.bytes.area];
    SelectSpecialWeaponMode(0);
}

/* 0x800E7480 */
void PrepareYosyonkeB_Area(void)
{
    STAGE_EVENT_SET_STEP(&g_stageEventState, 0);
    SetAreaAutoNav(0, g_yosyonkeBAutoNavAreas, g_yosyonkeBAutoNavExits);
    if (g_gameplayState.location.bytes.area != 0) {
        PlaySoundAlways(MUSIC_YOSYONKE_INDOORS);
        return;
    }
    if (g_gameplayState.storyProgress != 0)
        PlaySoundAlways(MUSIC_YOSYONKE_INDOORS);
}

/* 0x800E74E8 */
void UpdatePokteVillage(void)
{
    StageAreaUpdate **areaEvents = g_pokteVillageStageAreaEvents;
    unsigned progress = g_gameplayState.storyProgress;
    unsigned area = g_gameplayState.location.bytes.area;
    areaEvents[progress][area](&g_stageEventState);
    if (IsGameFlagSet(FLAG_STAGE_SCENE_REQUESTED)) {
        StartEventScene(EVENT_SCENE_STAGE_SCENE);
        return;
    }
    if (IsGameFlagSet(FLAG_SHOP_REQUESTED))
        SetupEventScene(EVENT_SCENE_SHOP);
}

void UpdateYosyonkeB(void)
{
    StageAreaUpdate **areaEvents = g_yosyonkeBStageAreaEvents;
    unsigned progress = g_gameplayState.storyProgress;
    unsigned area = g_gameplayState.location.bytes.area;
    areaEvents[progress][area](&g_stageEventState);
    if (IsGameFlagSet(FLAG_STAGE_SCENE_REQUESTED)) {
        StartEventScene(EVENT_SCENE_STAGE_SCENE);
        return;
    }
    if (IsGameFlagSet(FLAG_SHOP_REQUESTED))
        SetupEventScene(EVENT_SCENE_SHOP);
}

/* 0x800E7578 */
void UpdateYosyonkeB_Area0_Story0(StageEventState *state)
{
    switch (state->step) {
        case 0:
            if (!IsGameFlagSet(FLAG_YOSYONKE_B_SCENE_4D_SEEN)) {
                StartEventScene(EVENT_SCENE_CALINCA_4D);
                SetGameFlag(FLAG_YOSYONKE_B_SCENE_4D_SEEN);
                state->step = 2;
                return;
            }
            SpawnStageEntities(g_yosyonkeBArea0Actor, 1);
            state->step = 1;
            break;
        case 1:
            PlaySoundAlways(MUSIC_YOSYONKE_INDOORS);
            state->step = 2;
            return;
        case 2:
            break;
    }
}

/* 0x800E760C */
void UpdateYosyonkeB_GeneralStore_Story0(StageEventState *state)
{
    if (state->step == 0) {
        SpawnStageEntities(g_yosyonkeBGeneralStorePeople, 1);
        SpawnStageEntities(g_yosyonkeBGeneralStoreCandleFlames, 3);
        state->step++;
    }
}

/* 0x800E7668 */
void UpdateYosyonkeB_Area2_Story0(StageEventState *state)
{
    if (state->step == 0) {
        SpawnStageEntities(g_yosyonkeBArea2EarlyPeople, 2);
        SpawnStageEntities(g_yosyonkeBArea2And4CandleFlames, 3);
        state->step++;
    }
}

/* 0x800E76C4 */
void UpdateYosyonkeB_Area3_Story0(StageEventState *state)
{
    if (state->step == 0) {
        SpawnStageEntities(g_yosyonkeBArea3Entities, 1);
        state->step++;
    }
}

/* 0x800E7718 */
void UpdateYosyonkeB_Area0_Story1(StageEventState *state)
{
    if (state->step == 0) {
        SpawnStageEntities(g_yosyonkeBArea0Actor, 1);
        state->step++;
    }
}

/* 0x800E7764 */
void UpdateYosyonkeB_GeneralStore_Story1(StageEventState *state)
{
    if (state->step == 0) {
        SpawnStageEntities(g_yosyonkeBGeneralStorePeople, 1);
        SpawnStageEntities(g_yosyonkeBGeneralStoreCandleFlames, 3);
        state->step++;
    }
}

/* 0x800E77C0 */
void UpdateYosyonkeB_Area2_Story1(StageEventState *state)
{
    if (state->step == 0) {
        SpawnStageEntities(g_yosyonkeBArea2EarlyPeople, 2);
        SpawnStageEntities(g_yosyonkeBArea2And4CandleFlames, 3);
        state->step++;
    }
}

/* 0x800E781C */
void UpdateYosyonkeB_Area3_Story1(StageEventState *state)
{
    if (state->step == 0) {
        SpawnStageEntities(g_yosyonkeBArea3Entities, 1);
        state->step++;
    }
}

/* 0x800E7870 */
void UpdateYosyonkeB_Area0_Story2To20(StageEventState *state)
{
    if (state->step == 0) {
        SpawnStageEntities(g_yosyonkeBArea0Actor, 1);
        state->step++;
    }
}

/* 0x800E78BC */
void UpdateYosyonkeB_GeneralStore_Story2To20(StageEventState *state)
{
    if (state->step == 0) {
        SpawnStageEntities(g_yosyonkeBGeneralStorePeople, 2);
        SpawnStageEntities(g_yosyonkeBGeneralStoreCandleFlames, 3);
        state->step++;
    }
}

/* 0x800E7918 */
void UpdateYosyonkeB_Area2_Story2To20(StageEventState *state)
{
    if (state->step == 0) {
        SpawnStageEntities(&g_yosyonkeBArea2EarlyPeople[1], 1);
        SpawnStageEntities(g_yosyonkeBArea2And4CandleFlames, 3);
        state->step++;
    }
}

/* 0x800E7974 */
void UpdateYosyonkeB_Area3_Story2To20(StageEventState *state)
{
    if (state->step == 0) {
        SpawnStageEntities(g_yosyonkeBArea3Entities, 1);
        state->step++;
    }
}

/* 0x800E79C0 */
void UpdateYosyonkeB_Area4(StageEventState *state)
{
    if (state->step == 0) {
        SpawnStageEntities(g_yosyonkeBArea4Entities, 1);
        SpawnStageEntities(g_yosyonkeBArea2And4CandleFlames, 3);
        state->step++;
    }
}

/* 0x800E7868 */
void YosyonkeB_DoNothing(StageEventState *state)
{
}

/* 0x800E7710 */
void YosyonkeB_DoNothing2(StageEventState *state)
{
}
