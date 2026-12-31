#include "angles.h"
#include "area_camera.h"
#include "area_transition.h"
#include "background_layer_sources.h"
#include "background_layers.h"
#include "callbacks.h"
#include "camera.h"
#include "controller.h"
#include "drache_ships.h"
#include "draw_env.h"
#include "effect_sprite.h"
#include "entity.h"
#include "entity_descriptor_creation.h"
#include "entity_spawn.h"
#include "event_scene.h"
#include "fixed_point.h"
#include "flag_names.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "gameplay_state.h"
#include "gpu_primitives.h"
#include "item_ids.h"
#include "items.h"
#include "main_disc.h"
#include "map_piece.h"
#include "menu_functions.h"
#include "message_functions.h"
#include "message_ids.h"
#include "packet_tags.h"
#include "player.h"
#include "player_functions.h"
#include "player_position_words.h"
#include "player_views.h"
#include "render_functions.h"
#include "scalar_types.h"
#include "scene_data.h"
#include "scene_functions.h"
#include "sera.h"
#include "ps1_libgpu.h"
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
#include "yosyonke_city.h"

/* clang-format off */
/* 0x800F233C */
EntitySpawn g_yosyonkeCityArea0Actors[2] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x00, 0, 64, 0, { 0, 0, 0, MESSAGE_YOSYONKE_CITY_GODDESS_LEGEND_ASK },   0, 0, -1024, 1024 }, /* Townsperson (Yosyonke) */
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x00, 0, 14, 0, { 1, 0, 0, MESSAGE_YOSYONKE_CITY_LETTER_FOR_YOU }, 256, 0, -6400,    0 }, /* Townsperson (Yosyonke) */
};
/* clang-format on */

/* clang-format off */
/* 0x800F2364 */
EntitySpawn g_yosyonkeCityArea0Story15Entities[2] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_MODEL, SPAWN_STAGE_TYPE, 0x4E, 0, 1, 0, { 0, 0, 0, 0 }, 6656, 0, -6912, 1024 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x00, 0, 16, 0, { 0, 128, 0, MESSAGE_YOSYONKE_CITY_DID_JOE_MAKE_IT }, 5376, 0, -7168, 2912 },
};
/* clang-format on */

extern SmallEntityFunc g_yosyonkeCitySpawnerStates[];

/* 0x800EF5F8 */
int PlaceRollAtYosyonkeEntrance(EntityBody *roll)
{
    int entrance;
    int playerX;
    entrance = 0;
    if (g_player.position.components.x.parts.units == 0 && g_player.position.components.z.parts.units == -7680) {
        roll->position.components.x.parts.units = 0;
        roll->position.components.z.parts.units = -7808;
        roll->rotation.heading = ANGLE_180;
    } else if (g_player.position.components.x.parts.units == -960 &&
               g_player.position.components.z.parts.units == -6400) {
        roll->position.components.x.parts.units = -848;
        roll->position.components.z.parts.units = -6400;
        roll->rotation.heading = ANGLE_90;
        entrance = 1;
    } else if (g_player.position.components.x.parts.units == -960 &&
               g_player.position.components.z.parts.units == -4864) {
        roll->position.components.x.parts.units = -848;
        roll->position.components.z.parts.units = -4864;
        roll->rotation.heading = ANGLE_90;
        entrance = 2;
        BeginDialogueWithEntity((EntityBody *)roll, 0, 0, MESSAGE_YOSYONKE_CITY_GO_TO_JUNK_SHOP);
    } else if ((playerX = g_player.position.components.x.parts.units) == -3840 &&
               g_player.position.components.z.parts.units == -5568) {
        roll->position.components.x.parts.units = playerX;
        roll->position.components.z.parts.units = -5456;
        roll->rotation.heading = 0;
        entrance = 3;
        BeginDialogueWithEntity((EntityBody *)roll, 0, 0, MESSAGE_YOSYONKE_CITY_GRAMPS_WOULD_LOVE_IT);
    } else if (g_player.position.components.x.parts.units == 848 &&
               g_player.position.components.z.parts.units == -5888) {
        roll->position.components.x.parts.units = 736;
        roll->position.components.z.parts.units = -5888;
        roll->rotation.heading = ANGLE_270;
        entrance = 4;
        BeginDialogueWithEntity((EntityBody *)roll, 0, 0, MESSAGE_YOSYONKE_CITY_POST_OFFICE);
    } else if ((playerX = g_player.position.components.x.parts.units) == -2896 &&
               g_player.position.components.z.parts.units == -768) {
        roll->position.components.x.parts.units = playerX;
        roll->position.components.z.parts.units = -880;
        roll->rotation.heading = ANGLE_180;
        entrance = 5;
        BeginDialogueWithEntity((EntityBody *)roll, 0, 0, MESSAGE_YOSYONKE_CITY_ENTERING_HOUSES);
    } else if (g_player.position.components.x.parts.units == 2432 &&
               g_player.position.components.z.parts.units == 256) {
        roll->position.components.x.parts.units = 2352;
        roll->position.components.z.parts.units = 256;
        roll->rotation.heading = ANGLE_270;
        entrance = 6;
        BeginDialogueWithEntity((EntityBody *)roll, 0, 0, MESSAGE_YOSYONKE_CITY_ENTERING_HOUSES);
    } else if (g_player.position.components.x.parts.units == 2560 &&
               g_player.position.components.z.parts.units == -3328) {
        roll->position.components.x.parts.units = 2464;
        roll->position.components.z.parts.units = -3328;
        roll->rotation.heading = ANGLE_270;
        entrance = 7;
        BeginDialogueWithEntity((EntityBody *)roll, 0, 0, MESSAGE_YOSYONKE_CITY_RICH_HOUSE);
    }
    if (g_player.position.components.x.parts.units == 0 && g_player.position.components.z.parts.units == 1792) {
        roll->position.components.x.parts.units = 0;
        roll->position.components.z.parts.units = 1696;
        roll->rotation.heading = ANGLE_180;
        entrance = 8;
        BeginDialogueWithEntity((EntityBody *)roll, 0, 0, MESSAGE_YOSYONKE_CITY_WRONG_WAY);
    }
    return entrance;
}

/* 0x800E7188 */
void SetupYosyonkeCity(void)
{
    g_actorTypes = g_yosyonkeCityActorTypes;
    g_modelTypes = g_yosyonkeCityModelTypes;
    g_objectTypes = g_yosyonkeCityObjectTypes;
    g_unitTypes = g_yosyonkeCityUnitTypes;
    g_smallTypes = g_yosyonkeCitySmallTypes;
    g_stageSpawnTriggers = g_yosyonkeCitySpawnTriggers;
    g_stageSpawnGroups = g_yosyonkeCitySpawnGroups;
    g_stageEncounters = 0;
    g_areaSignals = 0;
    g_stagePaletteFades = 0;
    g_cellZones = 0;
    ResetSpawners(0);
    g_stageWalkRoutes = g_yosyonkeCityWalkRoutes;
    g_stageEventScenes = g_yosyonkeCityEventScenes;
    g_stageVoiceClips = 0;
    g_stageVoiceClipsHigh = 0;
    SetupStageAudio(MUSIC_YOSYONKE_CITY, 0);
    g_minimapDrawer = DrawMinimapOutdoor;
    g_stageMapDrawer = DrawMapCalinca;
}

/* 0x800E7290 */
void EnterYosyonkeCityArea(int mode)
{
    LoadMapRenderHeader(&g_yosyonkeCityMapTileTextures, g_yosyonkeCityFogLevels,
                        &g_yosyonkeCityAreaDrawSettings[g_gameplayState.location.bytes.area]);
    SetupBackgroundLayers(g_yosyonkeCityBackgroundLayers[g_gameplayState.location.bytes.area]);
    SetBackgroundGradient(g_yosyonkeCityBackdrops[g_gameplayState.location.bytes.area]);
    SpawnAreaEntities((const struct Descriptor *)g_yosyonkeCityAreaEntities[g_gameplayState.location.bytes.area],
                      (signed char)g_areaTransition.placement);
    if (mode >= 0)
        InitializeAreaCamera(&g_yosyonkeCityAreaCameras[g_gameplayState.location.bytes.area]);
    PrepareYosyonkeCityArea();
    SelectSpawnTriggers(g_gameplayState.location.bytes.area);
    g_areaZones = 0;
    g_areaDoors = g_yosyonkeCityAreaDoors[g_gameplayState.location.bytes.area];
    SelectSpecialWeaponMode(0);
}

/* 0x800E73C0 */
void PrepareYosyonkeCityArea(void)
{
    ClearGameFlag(FLAG_ALL_DOORS_LOCKED);
    ClearGameFlag(FLAG_DOOR_LOCKED(1));
    STAGE_EVENT_SET_STEP(&g_stageEventState, 0);
    SetAreaAutoNav(0, g_yosyonkeCityAutoNavAreas, g_yosyonkeCityAutoNavExits);
    ApplyYosyonkeStoryChanges();
}

/* 0x800E7410 */
void UpdateNinoShipDock(void)
{
    StageAreaUpdate **areaEvents = g_stageAreaEvents;
    unsigned progress = g_gameplayState.storyProgress;
    unsigned area = g_gameplayState.location.bytes.area;
    areaEvents[progress][area](&g_stageEventState);
    if (IsGameFlagSet(FLAG_STAGE_SCENE_REQUESTED))
        StartEventScene(EVENT_SCENE_STAGE_SCENE);
}

void UpdateCalincaTundraB(void)
{
    StageAreaUpdate **areaEvents = g_calincaTundraBStageAreaEvents;
    unsigned progress = g_gameplayState.storyProgress;
    unsigned area = g_gameplayState.location.bytes.area;
    areaEvents[progress][area](&g_stageEventState);
    if (IsGameFlagSet(FLAG_STAGE_SCENE_REQUESTED))
        StartEventScene(EVENT_SCENE_STAGE_SCENE);
}

void UpdateIcefieldA(void)
{
    StageAreaUpdate **areaEvents = g_icefieldAStageAreaEvents;
    unsigned progress = g_gameplayState.storyProgress;
    unsigned area = g_gameplayState.location.bytes.area;
    areaEvents[progress][area](&g_stageEventState);
    if (IsGameFlagSet(FLAG_STAGE_SCENE_REQUESTED))
        StartEventScene(EVENT_SCENE_STAGE_SCENE);
}

void UpdateIcefieldC(void)
{
    StageAreaUpdate **areaEvents = g_icefieldCStageAreaEvents;
    unsigned progress = g_gameplayState.storyProgress;
    unsigned area = g_gameplayState.location.bytes.area;
    areaEvents[progress][area](&g_stageEventState);
    if (IsGameFlagSet(FLAG_STAGE_SCENE_REQUESTED))
        StartEventScene(EVENT_SCENE_STAGE_SCENE);
}

void UpdateKimotomaF(void)
{
    StageAreaUpdate **areaEvents = g_kimotomaFStageAreaEvents;
    unsigned progress = g_gameplayState.storyProgress;
    unsigned area = g_gameplayState.location.bytes.area;
    areaEvents[progress][area](&g_stageEventState);
    if (IsGameFlagSet(FLAG_STAGE_SCENE_REQUESTED))
        StartEventScene(EVENT_SCENE_STAGE_SCENE);
}

void UpdateYosyonkeA(void)
{
    StageAreaUpdate **areaEvents = g_yosyonkeAStageAreaEvents;
    unsigned progress = g_gameplayState.storyProgress;
    unsigned area = g_gameplayState.location.bytes.area;
    areaEvents[progress][area](&g_stageEventState);
    if (IsGameFlagSet(FLAG_STAGE_SCENE_REQUESTED))
        StartEventScene(EVENT_SCENE_STAGE_SCENE);
}

void UpdateYosyonkeCity(void)
{
    StageAreaUpdate **areaEvents = g_yosyonkeCityStageAreaEvents;
    unsigned progress = g_gameplayState.storyProgress;
    unsigned area = g_gameplayState.location.bytes.area;
    areaEvents[progress][area](&g_stageEventState);
    if (IsGameFlagSet(FLAG_STAGE_SCENE_REQUESTED))
        StartEventScene(EVENT_SCENE_STAGE_SCENE);
}

void UpdateYosyonkeC(void)
{
    StageAreaUpdate **areaEvents = g_yosyonkeCStageAreaEvents;
    unsigned progress = g_gameplayState.storyProgress;
    unsigned area = g_gameplayState.location.bytes.area;
    areaEvents[progress][area](&g_stageEventState);
    if (IsGameFlagSet(FLAG_STAGE_SCENE_REQUESTED))
        StartEventScene(EVENT_SCENE_STAGE_SCENE);
}

void UpdateCalincaTundraA(void)
{
    StageAreaUpdate **areaEvents = g_calincaTundraAStageAreaEvents;
    unsigned progress = g_gameplayState.storyProgress;
    unsigned area = g_gameplayState.location.bytes.area;
    areaEvents[progress][area](&g_stageEventState);
    if (IsGameFlagSet(FLAG_STAGE_SCENE_REQUESTED))
        StartEventScene(EVENT_SCENE_STAGE_SCENE);
}

void UpdateAbandonedMine(void)
{
    StageAreaUpdate **areaEvents = g_abandonedMineStageAreaEvents;
    unsigned progress = g_gameplayState.storyProgress;
    unsigned area = g_gameplayState.location.bytes.area;
    areaEvents[progress][area](&g_stageEventState);
    if (IsGameFlagSet(FLAG_STAGE_SCENE_REQUESTED))
        StartEventScene(EVENT_SCENE_STAGE_SCENE);
}

void UpdateMandaRuinsC(void)
{
    StageAreaUpdate **areaEvents = g_mandaRuinsCStageAreaEvents;
    unsigned progress = g_gameplayState.storyProgress;
    unsigned area = g_gameplayState.location.bytes.area;
    areaEvents[progress][area](&g_stageEventState);
    if (IsGameFlagSet(FLAG_STAGE_SCENE_REQUESTED))
        StartEventScene(EVENT_SCENE_STAGE_SCENE);
}

void UpdateCalbaniaPlainsC(void)
{
    StageAreaUpdate **areaEvents = g_calbaniaPlainsCStageAreaEvents;
    unsigned progress = g_gameplayState.storyProgress;
    unsigned area = g_gameplayState.location.bytes.area;
    areaEvents[progress][area](&g_stageEventState);
    if (IsGameFlagSet(FLAG_STAGE_SCENE_REQUESTED))
        StartEventScene(EVENT_SCENE_STAGE_SCENE);
}

void UpdatePoktePlains(void)
{
    StageAreaUpdate **areaEvents = g_poktePlainsStageAreaEvents;
    unsigned progress = g_gameplayState.storyProgress;
    unsigned area = g_gameplayState.location.bytes.area;
    areaEvents[progress][area](&g_stageEventState);
    if (IsGameFlagSet(FLAG_STAGE_SCENE_REQUESTED))
        StartEventScene(EVENT_SCENE_STAGE_SCENE);
}

void UpdateKimotomaC(void)
{
    StageAreaUpdate **areaEvents = g_kimotomaCStageAreaEvents;
    unsigned progress = g_gameplayState.storyProgress;
    unsigned area = g_gameplayState.location.bytes.area;
    areaEvents[progress][area](&g_stageEventState);
    if (IsGameFlagSet(FLAG_STAGE_SCENE_REQUESTED))
        StartEventScene(EVENT_SCENE_STAGE_SCENE);
}

void UpdateKimotomaD(void)
{
    StageAreaUpdate **areaEvents = g_kimotomaDStageAreaEvents;
    unsigned progress = g_gameplayState.storyProgress;
    unsigned area = g_gameplayState.location.bytes.area;
    areaEvents[progress][area](&g_stageEventState);
    if (IsGameFlagSet(FLAG_STAGE_SCENE_REQUESTED))
        StartEventScene(EVENT_SCENE_STAGE_SCENE);
}

void UpdateKimotomaE(void)
{
    StageAreaUpdate **areaEvents = g_kimotomaEStageAreaEvents;
    unsigned progress = g_gameplayState.storyProgress;
    unsigned area = g_gameplayState.location.bytes.area;
    areaEvents[progress][area](&g_stageEventState);
    if (IsGameFlagSet(FLAG_STAGE_SCENE_REQUESTED))
        StartEventScene(EVENT_SCENE_STAGE_SCENE);
}

void UpdateStage46(void)
{
    StageAreaUpdate **areaEvents = g_stage46StageAreaEvents;
    unsigned progress = g_gameplayState.storyProgress;
    unsigned area = g_gameplayState.location.bytes.area;
    areaEvents[progress][area](&g_stageEventState);
    if (IsGameFlagSet(FLAG_STAGE_SCENE_REQUESTED))
        StartEventScene(EVENT_SCENE_STAGE_SCENE);
}

void UpdateYosyonkeD(void)
{
    StageAreaUpdate **areaEvents = g_yosyonkeDStageAreaEvents;
    unsigned progress = g_gameplayState.storyProgress;
    unsigned area = g_gameplayState.location.bytes.area;
    areaEvents[progress][area](&g_stageEventState);
    if (IsGameFlagSet(FLAG_STAGE_SCENE_REQUESTED))
        StartEventScene(EVENT_SCENE_STAGE_SCENE);
}

void UpdateSaulKadaDesert(void)
{
    StageAreaUpdate **areaEvents = g_saulKadaDesertStageAreaEvents;
    unsigned progress = g_gameplayState.storyProgress;
    unsigned area = g_gameplayState.location.bytes.area;
    areaEvents[progress][area](&g_stageEventState);
    if (IsGameFlagSet(FLAG_STAGE_SCENE_REQUESTED))
        StartEventScene(EVENT_SCENE_STAGE_SCENE);
}

/* 0x800EF518 */
void UpdateYosyonkeCitySpawner(SmallEntity *self)
{
    g_yosyonkeCitySpawnerStates[self->state](self);
}

/* 0x800E76B0 */
void ApplyYosyonkeStoryChanges(void)
{
    GameplayState *state = &g_gameplayState;
    ScreenRect rect;
    uint32_t *pkt;
    uint32_t *ot;
    if (state->storyProgress >= 15) {
        SetMapPieceState(g_mapCells[g_mapCellCountX * (48 - g_mapCellMinZ) + (71 - g_mapCellMinX)].attribute, 1);
        if (state->storyProgress >= 16) {
            SetMapPieceState(g_mapCells[g_mapCellCountX * (50 - g_mapCellMinZ) + (73 - g_mapCellMinX)].attribute, 1);
            SetMapPieceState(g_mapCells[g_mapCellCountX * (49 - g_mapCellMinZ) + (74 - g_mapCellMinX)].attribute, 1);
        }
        pkt = g_nextPacket;
        ot = &g_currentDrawBuffer->orderingTable[7];
        rect.x = 752;
        rect.y = 480;
        rect.w = state->storyProgress >= 16 ? 10 : 4;
        rect.h = 32;
        SetDrawMove((DR_MOVE *)pkt, &rect, 814, 192);
        *pkt = *ot | 0x5000000;
        *ot = PACKET_ADDRESS(g_nextPacket);
        pkt += 6;
        g_nextPacket = pkt;
    }
}

/* 0x800EF554 */
void SpawnRollInYosyonkeCity(SmallEntity *spawner)
{
    ZeroWordRange(&spawner->data, &spawner->data.words[1]);
    if (g_gameplayState.location.bytes.area == 0 && g_gameplayState.storyProgress == 0 &&
        !IsGameFlagSet(FLAG_YOSYONKE_B_SCENE_4D_SEEN)) {
        Actor *roll;
        if (SpawnAndPlaceActor(&g_yosyonkeRollSettings, &g_yosyonkeRollSettings.x, &roll))
            PlaceRollAtYosyonkeEntrance((struct EntityBody *)roll);
    }
    ENTITY_START_STATE(spawner, 1);
    DoNothingForSmallEntity(spawner);
}

/* 0x800E7480 */
void UpdateYosyonkeCityArea0_Story0(StageEventState *state)
{
    if (state->step == 0) {
        if (IsGameFlagSet(FLAG_YOSYONKE_B_SCENE_4D_SEEN)) {
            SpawnStageEntities(g_yosyonkeCityArea0Actors, 2);
            if (!IsGameFlagSet(FLAG_YOSYONKE_CITY_SCENE_4E_SEEN)) {
                StartEventScene(EVENT_SCENE_CALINCA_4E);
                SetGameFlag(FLAG_YOSYONKE_CITY_SCENE_4E_SEEN);
            }
        }
        SetGameFlag(FLAG_DOOR_LOCKED(1));
        state->step++;
    }
}

/* 0x800E7504 */
void UpdateYosyonkeCityArea0_Story1(StageEventState *state)
{
    if (state->step == 0) {
        SpawnStageEntities(g_yosyonkeCityArea0Actors, 2);
        SetGameFlag(FLAG_DOOR_LOCKED(1));
        state->step++;
    }
}

/* 0x800E75F4 */
void UpdateYosyonkeCityArea0_Story16(StageEventState *state)
{
    if (state->step == 0) {
        SpawnStageEntities(g_yosyonkeCityArea0Actors, 2);
        if (!IsGameFlagSet(FLAG_YOSYONKE_CITY_SCENE_72_SEEN)) {
            StartEventScene(EVENT_SCENE_CALINCA_72);
            SetGameFlag(FLAG_YOSYONKE_CITY_SCENE_72_SEEN);
        }
        ++state->step;
    }
}

/* 0x800E75A8 */
void UpdateYosyonkeCityArea0_Story15(StageEventState *state)
{
    if (state->step == 0) {
        SpawnStageEntities(g_yosyonkeCityArea0Story15Entities, 2);
        state->step++;
    }
}

/* 0x800E7664 */
void UpdateYosyonkeCityArea0_Story17To20(StageEventState *state)
{
    if (state->step == 0) {
        SpawnStageEntities(g_yosyonkeCityArea0Actors, 2);
        state->step++;
    }
}

/* 0x800E755C */
void UpdateYosyonkeCityArea0_Story2To14(StageEventState *state)
{
    if (state->step == 0) {
        SpawnStageEntities(g_yosyonkeCityArea0Actors, 2);
        state->step++;
    }
}
