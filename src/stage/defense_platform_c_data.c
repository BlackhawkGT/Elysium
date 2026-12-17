#include "area_camera.h"
#include "callbacks.h"
#include "entity_spawn.h"
#include "game_functions.h"
#include "handler_tables.h"
#include "map_render_settings.h"
#include "message_ids.h"
#include "player.h"
#include "position_spot.h"
#include "scalar_types.h"
#include "stage_tables.h"
#include "state_tables.h"

void UpdateDefensePlatformC_Area0_Story6(StageEventState *state);
void UpdateDefensePlatformC_RuminoaCity_Story6To8(struct StageEventState *state);
void UpdateDefensePlatformC_Area3(StageEventState *state);
void UpdateDefensePlatformC_Area0_Story7To9(StageEventState *state);
void UpdateDefensePlatformC_RuminoaCity_Story9(StageEventState *state);
void UpdateDefensePlatformC_Area0_Story10To20(StageEventState *state);
void UpdateDefensePlatformC_RuminoaCity_Story10To20(StageEventState *state);

/* 0x800F5F54 in DAT/ST1902T.BIN */
StageAreaUpdate g_defensePlatformCAreaScriptsStory6[] = {
    UpdateDefensePlatformC_Area0_Story6,
    UpdateDefensePlatformC_RuminoaCity_Story6To8,
    DoNothing,
    UpdateDefensePlatformC_Area3,
};

/* 0x800F5F64 in DAT/ST1902T.BIN */
StageAreaUpdate g_defensePlatformCAreaScriptsStory7To8[] = {
    UpdateDefensePlatformC_Area0_Story7To9,
    UpdateDefensePlatformC_RuminoaCity_Story6To8,
    DoNothing,
    DoNothing,
};

/* 0x800F5F74 in DAT/ST1902T.BIN */
StageAreaUpdate g_defensePlatformCAreaScriptsStory9[] = {
    UpdateDefensePlatformC_Area0_Story7To9,
    UpdateDefensePlatformC_RuminoaCity_Story9,
    DoNothing,
    DoNothing,
};

/* 0x800F5F84 in DAT/ST1902T.BIN */
StageAreaUpdate g_defensePlatformCAreaScriptsStory10To20[] = {
    UpdateDefensePlatformC_Area0_Story10To20,
    UpdateDefensePlatformC_RuminoaCity_Story10To20,
    DoNothing,
    DoNothing,
};

extern StageAreaUpdate g_emptyFourAreaUpdates[];

/* 0x800F5FA4 in DAT/ST1902T.BIN and DAT/ST19T.BIN */
StageAreaUpdate *g_defensePlatformCAreaScripts[21] = {
    g_emptyFourAreaUpdates,
    g_emptyFourAreaUpdates,
    g_emptyFourAreaUpdates,
    g_emptyFourAreaUpdates,
    g_emptyFourAreaUpdates,
    g_emptyFourAreaUpdates,
    g_defensePlatformCAreaScriptsStory6,
    g_defensePlatformCAreaScriptsStory7To8,
    g_defensePlatformCAreaScriptsStory7To8,
    g_defensePlatformCAreaScriptsStory9,
    g_defensePlatformCAreaScriptsStory10To20,
    g_defensePlatformCAreaScriptsStory10To20,
    g_defensePlatformCAreaScriptsStory10To20,
    g_defensePlatformCAreaScriptsStory10To20,
    g_defensePlatformCAreaScriptsStory10To20,
    g_defensePlatformCAreaScriptsStory10To20,
    g_defensePlatformCAreaScriptsStory10To20,
    g_defensePlatformCAreaScriptsStory10To20,
    g_defensePlatformCAreaScriptsStory10To20,
    g_defensePlatformCAreaScriptsStory10To20,
    g_defensePlatformCAreaScriptsStory10To20,
};

/* 0x800F5974 */
AreaCamera g_defensePlatformCAreaCameras[4] = {
    { 0, 0, 160, 192, 2048, 80, 0 },
    { 0, 0, 160, 192, 2048, 80, 0 },
    { 0, 0, 160, 192, 2048, 80, 0 },
    { 0, 0, 160, 192, 2048, 80, 0 },
};

/* 0x800F59A4 */
MapTileTextures g_defensePlatformCMapTileTextures = {
    { { 0x00, 0x00, 0x1F, 0x00 }, { 0x00, 0x00, 0x1F, 0x00 }, { 0x00, 0x00, 0x1F, 0x00 }, { 0x00, 0x00, 0x1F, 0x00 },
      { 0x00, 0x00, 0x1F, 0x00 }, { 0x00, 0x00, 0x1F, 0x00 }, { 0x00, 0x00, 0x1F, 0x00 }, { 0x00, 0x00, 0x1F, 0x00 },
      { 0x00, 0x00, 0x1F, 0x00 }, { 0x00, 0x00, 0x1F, 0x00 }, { 0x00, 0x00, 0x1F, 0x00 }, { 0x00, 0x00, 0x1F, 0x00 },
      { 0x00, 0x00, 0x1F, 0x00 }, { 0x00, 0x00, 0x1F, 0x00 }, { 0x00, 0x00, 0x1F, 0x00 }, { 0x00, 0x00, 0x1F, 0x00 },
      { 0x00, 0x00, 0x1F, 0x00 }, { 0x00, 0x00, 0x1F, 0x00 }, { 0x00, 0x00, 0x1F, 0x00 }, { 0x00, 0x00, 0x1F, 0x00 },
      { 0x00, 0x00, 0x1F, 0x00 }, { 0x00, 0x00, 0x1F, 0x00 }, { 0x00, 0x00, 0x1F, 0x00 }, { 0x00, 0x00, 0x1F, 0x00 },
      { 0x00, 0x00, 0x1F, 0x00 }, { 0x00, 0x00, 0x1F, 0x00 }, { 0x00, 0x00, 0x1F, 0x00 }, { 0x00, 0x00, 0x1F, 0x00 },
      { 0x00, 0x00, 0x1F, 0x00 }, { 0x00, 0x00, 0x1F, 0x00 }, { 0x00, 0x00, 0x1F, 0x00 }, { 0x00, 0x00, 0x1F, 0x00 } },
    { { 0x00, 0x00, 0x00, 0x00 }, { 0x00, 0x00, 0x00, 0x00 }, { 0x00, 0x00, 0x00, 0x00 }, { 0x00, 0x00, 0x00, 0x00 },
      { 0x00, 0x00, 0x00, 0x00 }, { 0x00, 0x00, 0x00, 0x00 }, { 0x00, 0x00, 0x00, 0x00 }, { 0x00, 0x00, 0x00, 0x00 },
      { 0x00, 0x00, 0x00, 0x00 }, { 0x00, 0x00, 0x00, 0x00 }, { 0x00, 0x00, 0x00, 0x00 }, { 0x00, 0x00, 0x00, 0x00 },
      { 0x00, 0x00, 0x00, 0x00 }, { 0x00, 0x00, 0x00, 0x00 }, { 0x00, 0x00, 0x00, 0x00 }, { 0x00, 0x00, 0x00, 0x00 },
      { 0x00, 0x00, 0x00, 0x00 }, { 0x00, 0x00, 0x00, 0x00 }, { 0x00, 0x00, 0x00, 0x00 }, { 0x00, 0x00, 0x00, 0x00 },
      { 0x00, 0x00, 0x00, 0x00 }, { 0x00, 0x00, 0x00, 0x00 }, { 0x00, 0x00, 0x00, 0x00 }, { 0x00, 0x00, 0x00, 0x00 },
      { 0x00, 0x00, 0x00, 0x00 }, { 0x00, 0x00, 0x00, 0x00 }, { 0x00, 0x00, 0x00, 0x00 }, { 0x00, 0x00, 0x00, 0x00 },
      { 0x00, 0x00, 0x00, 0x00 }, { 0x00, 0x00, 0x00, 0x00 }, { 0x00, 0x00, 0x00, 0x00 }, { 0x00, 0x00, 0x00, 0x00 } }
};

/* 0x800F5AA4 */
uint32_t g_defensePlatformCAreaFogLevels[][32] = {
    { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 1, 1, 2, 2, 2, 3, 3, 4, 4, 5, 5, 6, 7, 7, 7, 7, 7, 7, 7, 7, 7 },
    { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 1, 1, 2, 2, 2, 3, 3, 4, 4, 5, 5, 6, 7, 7, 7, 7, 7, 7, 7, 7, 7 },
    { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 1, 1, 2, 2, 2, 3, 3, 4, 4, 5, 5, 6, 7, 7, 7, 7, 7, 7, 7, 7, 7 },
    { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 },
};

/* 0x800F5CA4 */
MapRenderSettings g_defensePlatformCAreaDrawSettings[4] = {
    { { 0x40, 0x40, 0x40 },
      0,
      13107,
      8,
      0,
      { 3584, 1792, 896 },
      1,
      { 3584, 1792, 896 },
      0,
      1,
      0,
      0,
      2560,
      2816,
      5632,
      384 },
    { { 0x40, 0x40, 0x40 },
      0,
      13107,
      8,
      0,
      { 3584, 1792, 896 },
      1,
      { 3584, 1792, 896 },
      0,
      1,
      0,
      0,
      2560,
      2816,
      5632,
      384 },
    { { 0x40, 0x40, 0x40 },
      0,
      13107,
      4,
      66,
      { 3584, 1792, 896 },
      1,
      { 3584, 1792, 896 },
      0,
      1,
      0,
      0,
      2560,
      2816,
      5632,
      384 },
    { { 0x40, 0x40, 0x40 },
      0,
      13107,
      8,
      0,
      { 3584, 1792, 896 },
      1,
      { 3584, 1792, 896 },
      0,
      1,
      0,
      0,
      2560,
      2816,
      5632,
      384 },
};

/* clang-format off */
/* 0x800F6140 */
EntitySpawn g_defensePlatformCArea0Actors[3] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x01, 0, 0, 0, { 0, 0, 0, MESSAGE_DATA_MENU }, -96, -2048, -1664, 2048 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 1, SPAWN_ACTOR, 0x02, 0x60, 0, 1, 0, { 0, 0, 0, MESSAGE_DEFENSE_PLATFORM_C_ROLL_OFFERS_DEVELOPMENT }, -256, -2048, -1664, 2048 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 2, SPAWN_MODEL, 0x0A, 0x3A, 0, 0, 0, { 0, 0, 0, 0 }, -352, -2048, -1648, 2048 },
};
/* clang-format on */

/* 0x800F617C */
PositionSpot g_defensePlatformCAttachedGlowSpot1 = { -1888, -2320, -1424, 0 };

/* 0x800F6184 */
PositionSpot g_defensePlatformCAttachedGlowSpot2 = { 1888, -2320, 400, 0 };

/* 0x800F618C */
PositionSpot g_defensePlatformCAttachedGlowSpot3 = { -624, -2320, -1888, 0 };

/* The tables a load of their file puts back */
const FileTable g_fileTables_stage_defense_platform_c_data[] = {
    {"DAT/ST1902T.BIN", (void *)&g_defensePlatformCArea0Actors, sizeof(g_defensePlatformCArea0Actors)},
    {"DAT/ST1902T.BIN", (void *)&g_defensePlatformCAreaCameras, sizeof(g_defensePlatformCAreaCameras)},
    {"DAT/ST1902T.BIN", (void *)&g_defensePlatformCAreaDrawSettings, sizeof(g_defensePlatformCAreaDrawSettings)},
    {"DAT/ST1902T.BIN", (void *)&g_defensePlatformCAreaFogLevels, sizeof(g_defensePlatformCAreaFogLevels)},
    {"DAT/ST1902T.BIN", (void *)&g_defensePlatformCAreaScripts, sizeof(g_defensePlatformCAreaScripts)},
    {"DAT/ST1902T.BIN", (void *)&g_defensePlatformCAreaScriptsStory10To20, sizeof(g_defensePlatformCAreaScriptsStory10To20)},
    {"DAT/ST1902T.BIN", (void *)&g_defensePlatformCAreaScriptsStory6, sizeof(g_defensePlatformCAreaScriptsStory6)},
    {"DAT/ST1902T.BIN", (void *)&g_defensePlatformCAreaScriptsStory7To8, sizeof(g_defensePlatformCAreaScriptsStory7To8)},
    {"DAT/ST1902T.BIN", (void *)&g_defensePlatformCAreaScriptsStory9, sizeof(g_defensePlatformCAreaScriptsStory9)},
    {"DAT/ST1902T.BIN", (void *)&g_defensePlatformCAttachedGlowSpot1, sizeof(g_defensePlatformCAttachedGlowSpot1)},
    {"DAT/ST1902T.BIN", (void *)&g_defensePlatformCAttachedGlowSpot2, sizeof(g_defensePlatformCAttachedGlowSpot2)},
    {"DAT/ST1902T.BIN", (void *)&g_defensePlatformCAttachedGlowSpot3, sizeof(g_defensePlatformCAttachedGlowSpot3)},
    {"DAT/ST1902T.BIN", (void *)&g_defensePlatformCMapTileTextures, sizeof(g_defensePlatformCMapTileTextures)},
    {"DAT/ST19T.BIN", (void *)&g_defensePlatformCArea0Actors, sizeof(g_defensePlatformCArea0Actors)},
    {"DAT/ST19T.BIN", (void *)&g_defensePlatformCAreaCameras, sizeof(g_defensePlatformCAreaCameras)},
    {"DAT/ST19T.BIN", (void *)&g_defensePlatformCAreaDrawSettings, sizeof(g_defensePlatformCAreaDrawSettings)},
    {"DAT/ST19T.BIN", (void *)&g_defensePlatformCAreaFogLevels, sizeof(g_defensePlatformCAreaFogLevels)},
    {"DAT/ST19T.BIN", (void *)&g_defensePlatformCAreaScripts, sizeof(g_defensePlatformCAreaScripts)},
    {"DAT/ST19T.BIN", (void *)&g_defensePlatformCAreaScriptsStory10To20, sizeof(g_defensePlatformCAreaScriptsStory10To20)},
    {"DAT/ST19T.BIN", (void *)&g_defensePlatformCAreaScriptsStory6, sizeof(g_defensePlatformCAreaScriptsStory6)},
    {"DAT/ST19T.BIN", (void *)&g_defensePlatformCAreaScriptsStory7To8, sizeof(g_defensePlatformCAreaScriptsStory7To8)},
    {"DAT/ST19T.BIN", (void *)&g_defensePlatformCAreaScriptsStory9, sizeof(g_defensePlatformCAreaScriptsStory9)},
    {"DAT/ST19T.BIN", (void *)&g_defensePlatformCAttachedGlowSpot1, sizeof(g_defensePlatformCAttachedGlowSpot1)},
    {"DAT/ST19T.BIN", (void *)&g_defensePlatformCAttachedGlowSpot2, sizeof(g_defensePlatformCAttachedGlowSpot2)},
    {"DAT/ST19T.BIN", (void *)&g_defensePlatformCAttachedGlowSpot3, sizeof(g_defensePlatformCAttachedGlowSpot3)},
    {"DAT/ST19T.BIN", (void *)&g_defensePlatformCMapTileTextures, sizeof(g_defensePlatformCMapTileTextures)},
    {0},
};
