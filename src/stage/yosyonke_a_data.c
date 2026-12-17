#include "background_layer_data.h"
#include "area_camera.h"
#include "auto_nav.h"
#include "callback_adapters.h"
#include "callbacks.h"
#include "entity.h"
#include "entity_spawn.h"
#include "game_functions.h"
#include "game_globals.h"
#include "handler_tables.h"
#include "main_disc.h"
#include "main_memory_card.h"
#include "map_render_settings.h"
#include "menus.h"
#include "message_ids.h"
#include "player.h"
#include "save_game_menu_status.h"
#include "scalar_types.h"
#include "stage_tables.h"
#include "state_tables.h"

void UpdateTownsperson(Actor *self);
void UpdateTownsperson_YosyonkeVariant1(Actor *self);
void UpdateTownsperson_YosyonkeAVariant2(Actor *self);
void UpdateTownsperson_YosyonkeCityVariant3(Actor *self);
void UpdateTownsperson_FlutterA_TalkingNpc(Actor *self);
void UpdateFlutter(Actor *self);
void UpdateRisingSmoke(Model *self);
void UpdateSightCheck(SmallEntity *self);
void UpdateYosyonkeLandingPadSpawner(SmallEntity *self);
void RunDoorScene0(EventScene *scene);
void RunDoorScene1(EventScene *scene);
void PlayEventScene4(EventScene *scene);
void RunEventScene13(EventScene *scene);

/* 0x800F1CB0 */
ActorFunc g_yosyonkeATownspersonTalkingNpcSubtypes[] = {
    UpdateTownsperson_FlutterA_TalkingNpc,
};

/* 0x800F1CB4 */
ActorFunc g_yosyonkeAFlutterSubtypes[] = {
    UpdateFlutter,
};

/* 0x800F1D9C */
SmallEntityFunc g_yosyonkeASmallTypes[] = {
    0, 0, 0, 0, 0, 0, 0, UpdateSightCheck, 0, 0, UpdateYosyonkeLandingPadSpawner,
};

/* 0x800F212C */
EventSceneStepFunc g_yosyonkeAEventScenes[] = {
    RunDoorScene0, RunDoorScene1, 0, 0, PlayEventScene4, 0, 0, 0, 0, 0, 0, 0, 0, RunEventScene13,
};

void UpdateTownsperson_YosyonkeAVariant3(Actor *self);
void UpdateWeatherParticles(Model *self);

/* 0x800F1CA0 */
ActorFunc g_yosyonkeATownspersonSubtypes[] = {
    UpdateTownsperson,
    UpdateTownsperson_YosyonkeVariant1,
    UpdateTownsperson_YosyonkeAVariant2,
    UpdateTownsperson_YosyonkeAVariant3,
};

/* 0x800F1D84 */
ModelFunc g_yosyonkeAWeatherParticlesSubtypes[] = {
    UpdateWeatherParticles,
};

/* 0x800F1CB8 */
ActorFunc *g_yosyonkeAActorTypes[49] = {
    g_yosyonkeATownspersonSubtypes,           /* 0x00 */
    g_yosyonkeATownspersonTalkingNpcSubtypes, /* 0x01 */
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,                         /* 0x02..0x2F */
    g_yosyonkeAFlutterSubtypes /* 0x30 */
};

/* clang-format off */
/* 0x800F2048 */
SpawnTrigger g_yosyonkeANoSpawnTriggers[1] = {
    { LIST_END },
};
/* clang-format on */

/* 0x800F2050 */
SpawnTrigger *g_yosyonkeASpawnTriggers[2] = { g_yosyonkeANoSpawnTriggers, g_yosyonkeANoSpawnTriggers };

/* clang-format off */
/* 0x800F2058 */
WalkRoutePoint g_yosyonkeAWalkRoute0[4] = {
    { {  1,  2,  3, -1 }, 1792, -2304 },
    { {  0,  2,  3, -1 }, 1792, -1536 },
    { {  0,  2,  3, -1 }, 2560, -1536 },
    { {  0,  1,  2, -1 }, 2560, -2304 },
};
/* clang-format on */

/* 0x800F2078 */
WalkRoutePoint *g_yosyonkeAWalkRoutes[1] = { g_yosyonkeAWalkRoute0 };

/* 0x800F207C */
AreaDoor g_yosyonkeAArea0Doors[5] = {
    { 0x00, 0, 0x00, 0, MESSAGE_DOOR_LOCKED, 0x09, 0, { 0, -256, 3328, 2048 }, { 0, -1, -7680, 2048 } },
    { 0x01, 0, 0x00, 0, MESSAGE_DOOR_LOCKED, 0x08, 1, { 1944, -256, 1536, 1024 }, { 448, -257, 0, 1024 } },
    { 0x00, 0, 0x00, 0, MESSAGE_DOOR_LOCKED, 0x0D, 0, { 1536, 0, -2864, 0 }, { -11008, -1065, -4608, 0 } },
    { 0x00, 0, 0x00, 0, MESSAGE_DOOR_LOCKED, 0x04, 1, { -1504, -1024, 16, 1024 }, { 192, -1, -384, 1024 } },
    { LIST_END },
};

/* 0x800F20F4 */
AreaDoor g_yosyonkeAArea1Doors[2] = {
    { 0x00, 0, 0x00, 0, MESSAGE_DOOR_LOCKED, 0x08, 0, { 584, -256, 0, 3072 }, { 2080, -257, 1536, 3072 } },
    { LIST_END },
};

/* 0x800F2124 */
AreaDoor *g_yosyonkeAAreaDoors[2] = { g_yosyonkeAArea0Doors, g_yosyonkeAArea1Doors };

void SpawnRollAtYosyonkeLandingPad(SmallEntity *self);

/* 0x800F4A84 */
SmallEntityFunc g_yosyonkeLandingPadSpawnerStates[] = {
    SpawnRollAtYosyonkeLandingPad,
    DoNothing,
};

void UpdateYosyonkeLandingPadProps(Model *self);

/* 0x800F1D80 */
ModelFunc g_yosyonkeALandingPadPropsSubtypes[] = {
    UpdateYosyonkeLandingPadProps,
};

extern ModelFunc g_yosyonkeAEmptyModelSubtypes[];

/* 0x800F1D88 */
ModelFunc *g_yosyonkeAModelTypes[] = {
    g_yosyonkeAEmptyModelSubtypes,
    g_yosyonkeALandingPadPropsSubtypes,
    g_yosyonkeAWeatherParticlesSubtypes,
};

extern uint32_t g_yosyonkeAArea0Backdrop[];

/* 0x800F1F54 */
uint32_t *g_yosyonkeABackdrops[] = {
    g_yosyonkeAArea0Backdrop,
    0,
};

extern EntitySpawn g_yosyonkeAArea0Entities[];
extern EntitySpawn g_yosyonkeAArea1Entities[];

/* 0x800F2038 */
EntitySpawn *g_yosyonkeAAreaEntities[] = {
    g_yosyonkeAArea0Entities,
    g_yosyonkeAArea1Entities,
};

extern StageAreaUpdate g_yosyonkeAAreaUpdatesStory0[];
extern StageAreaUpdate g_yosyonkeAAreaUpdatesStory1To20[];

/* 0x800F249C */
StageAreaUpdate *g_yosyonkeAStageAreaEvents[] = {
    g_yosyonkeAAreaUpdatesStory0,     g_yosyonkeAAreaUpdatesStory1To20, g_yosyonkeAAreaUpdatesStory1To20,
    g_yosyonkeAAreaUpdatesStory1To20, g_yosyonkeAAreaUpdatesStory1To20, g_yosyonkeAAreaUpdatesStory1To20,
    g_yosyonkeAAreaUpdatesStory1To20, g_yosyonkeAAreaUpdatesStory1To20, g_yosyonkeAAreaUpdatesStory1To20,
    g_yosyonkeAAreaUpdatesStory1To20, g_yosyonkeAAreaUpdatesStory1To20, g_yosyonkeAAreaUpdatesStory1To20,
    g_yosyonkeAAreaUpdatesStory1To20, g_yosyonkeAAreaUpdatesStory1To20, g_yosyonkeAAreaUpdatesStory1To20,
    g_yosyonkeAAreaUpdatesStory1To20, g_yosyonkeAAreaUpdatesStory1To20, g_yosyonkeAAreaUpdatesStory1To20,
    g_yosyonkeAAreaUpdatesStory1To20, g_yosyonkeAAreaUpdatesStory1To20, g_yosyonkeAAreaUpdatesStory1To20,
};

void LoadGameMenu_Close(LoadGameMenu *menu);
void RunSaveGameCardPrompt(SaveGameMenu *menu, MainMemoryCardState *card);
void RunSaveGameCardFormat(SaveGameMenu *menu, MainMemoryCardState *card);
void ScanSaveGameCard(SaveGameMenu *menu, MainMemoryCardState *card);
void ChooseSaveGameSlot(LoadGameMenu *menu, MainMemoryCardState *card);
void WriteSaveGame(SaveGameMenu *menu, MainMemoryCardState *card);

/* 0x800F4990 */
extern LoadGameMenuStep g_flutterASaveGameMenuSteps[7];

/* 0x800F1D7C */
ModelFunc g_yosyonkeAEmptyModelSubtypes[1] = { 0 };

/* 0x800F1D94 */
SceneObjectFunc g_yosyonkeAObjectTypes[1] = { 0 };

/* 0x800F1D98 */
UnitFunc g_yosyonkeAUnitTypes[1] = { 0 };

/* 0x800F1DC8 */
BackgroundLayerSettings **g_yosyonkeABackgroundLayers[] = {
    0,
    0,
};

/* 0x800F1DD0 */
uint32_t g_yosyonkeAArea0Backdrop[97] = {
    0xB0A8A8, 0xB0A8A8, 0xB0A8A8, 0xB0A8A8, 0xB0A8A8, 0xB0A8A8, 0xB0A8A8, 0xB0A8A8, 0xB0A8A8,   0xB0A8A8, 0xB0A8A8,
    0xB0A8A8, 0xB0A8A8, 0xB0A8A8, 0xB0A8A8, 0xB0A8A8, 0xB0A8A8, 0xB0A8A8, 0xB0A8A8, 0xB0A8A8,   0xB0A8A8, 0xB0A8A8,
    0xB0A8A8, 0xB0A8A8, 0xB0A8A8, 0xB0A8A8, 0xB0A8A8, 0xB0A8A8, 0xB0A8A8, 0xB0A8A8, 0xB0A8A8,   0xB0A8A8, 0xB0A8A8,
    0xB0A8A8, 0xB0A8A8, 0xB0A8A8, 0xB0A8A8, 0xB0A8A8, 0xB0A8A8, 0xB0A8A8, 0xB0A8A8, 0xB0A8A8,   0xB0A8A8, 0xB0A8A8,
    0xB0A8A8, 0xB0A8A8, 0xB0A8A8, 0xB0A8A8, 0xB0A8A8, 0xB0A8A8, 0xB0A8A8, 0xB0A8A8, 0xB0A8A8,   0xB0A8A8, 0xB0A8A8,
    0xB0A8A8, 0xB0A8A8, 0xB0A8A8, 0xB0A8A8, 0xB0A8A8, 0xB0A8A8, 0xB0A8A8, 0xB0A8A8, 0xB0A8A8,   0xB0A8A8, 0xB0A8A8,
    0xB0A8A8, 0xB0A8A8, 0xB0A8A8, 0xB0A8A8, 0xB0A8A8, 0xB0A8A8, 0xB0A8A8, 0xB0A8A8, 0xB0A8A8,   0xB0A8A8, 0xB0A8A8,
    0xB0A8A8, 0xB0A8A8, 0xB0A8A8, 0xB0A8A8, 0xB0A8A8, 0xB0A8A8, 0xB0A8A8, 0xB0A8A8, 0xB0A8A8,   0xB0A8A8, 0xB0A8A8,
    0xB0A8A8, 0xB0A8A8, 0xB0A8A8, 0xB0A8A8, 0xB0A8A8, 0xB0A8A8, 0xB0A8A8, 0xB0A8A8, 0xFFFFFFFF,
};

/* 0x800F1F5C */
EntitySpawn g_yosyonkeAArea0Entities[9] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_PLAYER, 0x01, 0x00, 0, 0, 0, { 0, 0, 0, 0 }, 0, -1, 0, 2048 },
    { ENTITY_ACTIVE, 0, SPAWN_MODEL, 0x00, 0x02, 0, 1, 0, { 8, 8, 0, 32 }, 0, -1, 0, 0 },
    { ENTITY_ACTIVE, 0, SPAWN_MODEL, 0x00, 0x02, 0, 1, 0, { 6, 8, 0, 32 }, 0, -1, 0, 0 },
    { ENTITY_ACTIVE, 0, SPAWN_MODEL, 0x00, 0x02, 0, 1, 0, { 8, 8, 0, 32 }, 0, -1, 0, 0 },
    { ENTITY_ACTIVE, 0, SPAWN_MODEL, 0x00, 0x02, 0, 1, 0, { 6, 8, 0, 32 }, 0, -1, 0, 0 },
    { ENTITY_ACTIVE, 0, SPAWN_MODEL, 0x00, 0x02, 0, 1, 0, { 7, 8, 0, 32 }, 0, -1, 0, 0 },
    { ENTITY_ACTIVE, 0, SPAWN_MODEL, 0x00, 0x02, 0, 1, 0, { 9, 8, 0, 32 }, 0, -1, 0, 0 },
    { ENTITY_ACTIVE, 0, SPAWN_MODEL, 0x00, 0x02, 0, 1, 0, { 8, 8, 0, 32 }, 0, -1, 0, 0 },
    { LIST_END },
};

/* 0x800F2010 */
EntitySpawn g_yosyonkeAArea1Entities[2] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_PLAYER, 0x01, 0x00, 0, 0, 0, { 0, 0, 0, 0 }, 448, -257, 0, 1024 },
    { LIST_END },
};

/* 0x800F2040 */
GroupSpawn *g_yosyonkeASpawnGroups[] = {
    0,
    0,
};

/* 0x800F2164 */
AreaCamera g_yosyonkeAAreaCameras[2] = {
    { 0, 0, 160, 192, 2048, 80, 0 },
    { 0, 2, 192, 160, 2048, 480, 0 },
};

/* 0x800F217C */
MapTileTextures g_yosyonkeAMapTileTextures = {
    { { 0x40, 0x00, 0x5F, 0x00 }, { 0x60, 0x00, 0x7F, 0x00 }, { 0x80, 0x00, 0x9F, 0x00 }, { 0x60, 0x20, 0x7F, 0x20 },
      { 0x80, 0x20, 0x9F, 0x20 }, { 0x40, 0xC0, 0x5F, 0xC0 }, { 0x60, 0xC0, 0x7F, 0xC0 }, { 0x00, 0xC0, 0x1F, 0xC0 },
      { 0x20, 0xC0, 0x3F, 0xC0 }, { 0x00, 0xE0, 0x1F, 0xE0 }, { 0x20, 0xE0, 0x3F, 0xE0 }, { 0x40, 0xE0, 0x5F, 0xE0 },
      { 0x60, 0xE0, 0x7F, 0xE0 }, { 0x80, 0xE0, 0x9F, 0xE0 }, { 0xA0, 0xE0, 0xBF, 0xE0 }, { 0xA0, 0x00, 0xBF, 0x00 },
      { 0xC0, 0x00, 0xDF, 0x00 }, { 0xC0, 0xE0, 0xDF, 0xE0 }, { 0xE0, 0xE0, 0xFF, 0xE0 }, { 0x00, 0x00, 0x1F, 0x00 },
      { 0x00, 0x00, 0x1F, 0x00 }, { 0x00, 0x00, 0x1F, 0x00 }, { 0x00, 0x00, 0x1F, 0x00 }, { 0x00, 0x00, 0x1F, 0x00 },
      { 0x00, 0x00, 0x1F, 0x00 }, { 0x00, 0x00, 0x1F, 0x00 }, { 0x00, 0x00, 0x1F, 0x00 }, { 0x00, 0x00, 0x1F, 0x00 },
      { 0x00, 0x00, 0x1F, 0x00 }, { 0x00, 0x00, 0x1F, 0x00 }, { 0x00, 0x00, 0x1F, 0x00 }, { 0x00, 0x00, 0x1F, 0x00 } },
    { { 0x00, 0x01, 0x08, 0x09 }, { 0x10, 0x11, 0x18, 0x19 }, { 0x12, 0x13, 0x1A, 0x1B }, { 0x14, 0x15, 0x1C, 0x1D },
      { 0x16, 0x17, 0x1E, 0x1F }, { 0x20, 0x21, 0x28, 0x29 }, { 0x22, 0x23, 0x2A, 0x2B }, { 0x24, 0x25, 0x28, 0x29 },
      { 0x26, 0x27, 0x2A, 0x2B }, { 0x60, 0x21, 0x2C, 0x2D }, { 0x22, 0x23, 0x2E, 0x2F }, { 0x00, 0x2F, 0x08, 0x2E },
      { 0x26, 0x01, 0x27, 0x09 }, { 0x00, 0x2D, 0x08, 0x09 }, { 0x2C, 0x2B, 0x18, 0x19 }, { 0x10, 0x11, 0x18, 0x0D },
      { 0x12, 0x13, 0x0E, 0x1B }, { 0x2A, 0x29, 0x1A, 0x1B }, { 0x28, 0x01, 0x08, 0x09 }, { 0x00, 0x00, 0x00, 0x00 },
      { 0x00, 0x00, 0x00, 0x00 }, { 0x00, 0x00, 0x00, 0x00 }, { 0x00, 0x00, 0x00, 0x00 }, { 0x00, 0x00, 0x00, 0x00 },
      { 0x00, 0x00, 0x00, 0x00 }, { 0x00, 0x00, 0x00, 0x00 }, { 0x00, 0x00, 0x00, 0x00 }, { 0x00, 0x00, 0x00, 0x00 },
      { 0x00, 0x00, 0x00, 0x00 }, { 0x00, 0x00, 0x00, 0x00 }, { 0x00, 0x00, 0x00, 0x00 }, { 0x00, 0x00, 0x00, 0x00 } }
};

/* 0x800F227C */
uint32_t g_yosyonkeAAreaFogLevels[64] = {
    0, 0, 1, 1, 2, 2, 3, 4, 5, 6, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
};

/* clang-format off */
/* 0x800F237C */
MapRenderSettings g_yosyonkeAAreaDrawSettings[2] = {
    { { 0x40, 0x40, 0x40 }, 0, 13107, 8, 0, { 1792, 896, 384 }, 48, { 1792, 896, 384 }, 0, 1, 0, 0, 1792, 1792, 4096, 256 },
    { { 0x40, 0x40, 0x40 }, 1, 13107, 4, 66, { 3584, 1792, 896 }, 1, { 3584, 1792, 896 }, 0, 1, 0, 0, 2560, 2816, 5632, 384 },
};
/* clang-format on */

#if MML2_REGION_JP
/* 0x800F23C4 */
MainDiscSegment g_yosyonkeAVoiceClips[23] = {
    { 14, 0, 0, { { 0, 0, 4696 } } },        { 14, 0, 4696, { { 0, 0, 7352 } } },
    { 14, 0, 0, { { 0x1, 0, 2089 } } },      { 14, 0, 2088, { { 0x1, 0, 5929 } } },
    { 14, 0, 5928, { { 0x1, 0, 13201 } } },  { 14, 0, 13200, { { 0x1, 0, 21289 } } },
    { 14, 0, 0, { { 0x2, 0, 22906 } } },     { 14, 0, 0, { { 0x3, 0, 15275 } } },
    { 14, 0, 15272, { { 0x3, 0, 16259 } } }, { 14, 0, 0, { { 0x4, 0, 10052 } } },
    { 14, 0, 10048, { { 0x4, 0, 19692 } } }, { 14, 0, 0, { { 0x5, 0, 8133 } } },
    { 14, 0, 8128, { { 0x5, 0, 12301 } } },  { 14, 0, 0, { { 0x6, 0, 27438 } } },
    { 14, 0, 0, { { 0x7, 0, 7927 } } },      { 14, 0, 7920, { { 0x7, 0, 9127 } } },
    { 14, 0, 9120, { { 0x7, 0, 10031 } } },  { 14, 0, 10024, { { 0x7, 0, 13135 } } },
    { 14, 0, 13128, { { 0x7, 0, 14775 } } }, { 14, 0, 14768, { { 0x7, 0, 17879 } } },
    { 14, 0, 17872, { { 0x7, 0, 22535 } } }, { 14, 0, 22528, { { 0x7, 0, 25519 } } },
    { 14, 0, 25512, { { 0x7, 0, 26343 } } },
};
#else
/* 0x800F23C4 */
MainDiscSegment g_yosyonkeAVoiceClips[23] = {
    { 14, 0, 0, { { 0, 0, 4696 } } },        { 14, 0, 4696, { { 0, 0, 7432 } } },
    { 14, 0, 0, { { 0x1, 0, 2089 } } },      { 14, 0, 2088, { { 0x1, 0, 5929 } } },
    { 14, 0, 5928, { { 0x1, 0, 13201 } } },  { 14, 0, 13200, { { 0x1, 0, 21289 } } },
    { 14, 0, 0, { { 0x2, 0, 22906 } } },     { 14, 0, 0, { { 0x3, 0, 15275 } } },
    { 14, 0, 15272, { { 0x3, 0, 16259 } } }, { 14, 0, 0, { { 0x4, 0, 10052 } } },
    { 14, 0, 10048, { { 0x4, 0, 19692 } } }, { 14, 0, 0, { { 0x5, 0, 8133 } } },
    { 14, 0, 8128, { { 0x5, 0, 12301 } } },  { 14, 0, 0, { { 0x6, 0, 27438 } } },
    { 14, 0, 0, { { 0x7, 0, 7927 } } },      { 14, 0, 7920, { { 0x7, 0, 9127 } } },
    { 14, 0, 9120, { { 0x7, 0, 10031 } } },  { 14, 0, 10024, { { 0x7, 0, 13135 } } },
    { 14, 0, 13128, { { 0x7, 0, 14775 } } }, { 14, 0, 14768, { { 0x7, 0, 17879 } } },
    { 14, 0, 17872, { { 0x7, 0, 22535 } } }, { 14, 0, 22528, { { 0x7, 0, 25519 } } },
    { 14, 0, 25512, { { 0x7, 0, 26343 } } },
};
#endif

/* 0x800F247C */
MainDiscSegment g_yosyonkeAVoiceClipsHigh[1] = {
    { 0, 0, 0, { { 0, 0, 0 } } },
};

/* clang-format off */
/* 0x800F24F0 */
EntitySpawn g_yosyonkeALandingPadEntities[5] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE | ENTITY_DRAWN_OFF_SCREEN, 0, SPAWN_ACTOR, 0x00, 0x30, 0, 0, 0, { 0, 0, 0, 0 }, -1856, -1000, 384, 0 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 1, SPAWN_ACTOR, 0x02, 0x01, 0, 0, 0, { 0, 0, 0, MESSAGE_DATA_MENU }, -624, 0, -1024, 3072 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 2, SPAWN_ACTOR, 0x02, 0x00, 0, 63, 0, { 0, 16, 0, MESSAGE_YOSYONKE_A_DIGGERS_STOPPED_COMING }, 1904, 0, -2528, 2048 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 3, SPAWN_MODEL, SPAWN_STAGE_TYPE, 0x01, 0, 4, 0, { 0, 0, 0, 0 }, -288, 0, 2816, 0 },
    { ENTITY_ACTIVE, 4, SPAWN_SMALL, 0x02, 0x0A, 0, 0, 0, { 0, 0, 0, 0 }, 0, 0, 0, 0 },
};
/* clang-format on */

/* clang-format off */
/* 0x800F2554 */
EntitySpawn g_yosyonkeAJoesLabModel[1] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 2, SPAWN_MODEL, SPAWN_STAGE_TYPE, 0x01, 0, 0, 0, { 0, 0, 0, 0 }, 328, -256, -400, 0 },
};
/* clang-format on */

/* 0x800F2568 */
AutoNavMarker g_yosyonkeAAutoNavExits[46] = {
    { 0x861F0008, 0, 0 },          { 0x6C200009, 512, -256 },    { 0x6A200009, 512, 256 },
    { 0xA168000D, 0, 0 },          { 0x3622010B, 0, 0 },         { 0x6C1B0009, 0, 992 },
    { 0x6B250009, -388, 0 },       { 0x3822000B, 0, -640 },      { 0x8080002D, 0, 768 },
    { 0x86250008, 584, 0 },        { 0x63290047, 0, -352 },      { 0x80800104, -1504, 16 },
    { 0x80800108, 1952, 1536 },    { 0x80800009, 0, 3328 },      { 0x8080000D, 1536, -2864 },
    { 0x80800008, 0, -8448 },      { 0x8080000A, -1088, -6400 }, { 0x8080010A, -1088, -4864 },
    { 0x8080020A, -3840, -5696 },  { 0x8080030A, -2496, -6912 }, { 0x8080040A, -3136, -6912 },
    { 0x8080000B, 0, 2832 },       { 0x8080000C, 1088, -5888 },  { 0x8080010C, -3136, -768 },
    { 0x8080020C, 2624, 256 },     { 0x80800047, 2560, -3008 },  { 0x8080010D, 6144, -6912 },
    { 0x80800009, -576, -256 },    { 0x80800009, 512, 288 },     { 0x80800009, 0, -7424 },
    { 0x8080010B, 0, 1184 },       { 0x80800009, 448, 0 },       { 0x80800009, -448, 0 },
    { 0x80800008, -11008, -3840 }, { 0x8080000E, 14592, -4864 }, { 0x8080000F, 13056, -2304 },
    { 0x80800009, -1792, 5888 },   { 0x8080010E, 3840, 5888 },   { 0x8080000D, -9472, -1280 },
    { 0x8080010E, 10496, 9984 },   { 0x8080010D, -11008, 2816 }, { 0x8080000E, -30976, -8448 },
    { 0x80800009, 0, -468 },       { 0x80800147, -384, -128 },   { 0x80800247, -384, -128 },
    { 0x63260047, 0, -352 },
};

/* 0x800F26D8 */
uint32_t g_yosyonkeAAutoNavAreas[24] = {
    0x1000104, 0x101000A, 0x102010A, 0x103000F, 0x104002D, 0x105020A, 0x106000C, 0x207010B,
    0x1090108, 0x10A0247, 0x40B1008, 0xC0F1009, 0x11B130A, 0x11C140A, 0x21D100B, 0x11F110C,
    0x120120C, 0x321100D, 0x224110D, 0x226100E, 0x228110E, 0x32A1047, 0x12D1147, 0x780FFFF,
};

/* clang-format off */
/* 0x800F2738 */
EntitySpawn g_yosyonkeAJoesLabSpawns[5] = {
    /* props */
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 16, SPAWN_MODEL, SPAWN_STAGE_TYPE, 0x01, 0, 1, 0, { 0, 0, 0, 0 }, -176, -64, -176, 2048 },
    /* props */
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 17, SPAWN_MODEL, SPAWN_STAGE_TYPE, 0x01, 0, 2, 0, { 0, 0, 0, 0 }, -176, -344, -176, 2048 },
    /* landing pad */
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 18, SPAWN_MODEL, SPAWN_STAGE_TYPE, 0x01, 0, 3, 0, { 0, 0, 0, 0 }, -464, 0, 272, 2048 },
    /* landing pad */
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 19, SPAWN_MODEL, SPAWN_STAGE_TYPE, 0x01, 0, 3, 0, { 0, 0, 0, 0 }, -352, 0, 280, 2048 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 20, SPAWN_ACTOR, 0x02, 0x00, 0, 22, 0, { 0, 128, 0, MESSAGE_YOSYONKE_A_DAD_ALREADY_TOLD_YOU }, 336, -256, -256, 2112 },
};
/* clang-format on */

/* clang-format off */
/* 0x800F4A5C */
EntitySpawn g_landingPadRollSpawn =
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x00, 1, 16, 0, { 0, 0, 0, MESSAGE_YOSYONKE_A_GO_TO_JUNK_SHOP_FIRST }, 1328, 0, -2704, 0 };
/* clang-format on */

/* clang-format off */
/* 0x800F4A70 */
EntitySpawn g_landingPadRollAfterScene4DSpawn =
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x00, 2, 16, 0, { 0, 128, 0, MESSAGE_YOSYONKE_A_ROLL_WONDERS_ABOUT_FATHER }, 2096, 0, 1536, 1024 };
/* clang-format on */

/* 0x800F4B04 */
extern signed char g_quadrantDirections[5];

/* 0x800F4B09 - unused bytes */
extern uint8_t g_quadrantDirectionsPadding;
extern uint16_t g_quadrantDirectionsPadding2;

/* The tables a load of their file puts back */
const FileTable g_fileTables_stage_yosyonke_a_data[] = {
    {"DAT/ST08T.BIN", (void *)&g_yosyonkeAStageAreaEvents, sizeof(g_yosyonkeAStageAreaEvents)},
    {0},
};
