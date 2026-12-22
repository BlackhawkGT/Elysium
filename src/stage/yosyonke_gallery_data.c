#include "area_camera.h"
#include "auto_nav.h"
#include "background_layer_data.h"
#include "callback_adapters.h"
#include "entity.h"
#include "entity_spawn.h"
#include "game_functions.h"
#include "game_globals.h"
#include "handler_tables.h"
#include "main_disc.h"
#include "map_render_settings.h"
#include "message_ids.h"
#include "player.h"
#include "scalar_types.h"
#include "scene_script.h"
#include "stage_tables.h"
#include "state_tables.h"

void UpdateTownsperson(Actor *self);
void UpdateTownsperson_TalkingNpc(Actor *self);
void UpdateTownsperson_FlutterA_TalkingNpc(Actor *self);
void UpdateRuinsElevator(Model *self);
void UpdateCandleFlame_Yosyonke(Unit *self);
void RunEventScene13(EventScene *scene);
void RunEventScene14(EventScene *scene);
void UpdateYosyonkeGalleryArea0_Story0To1(StageEventState *state);
void UpdateYosyonkeGalleryArea1_Story0To1(StageEventState *state);
void UpdateYosyonkeGalleryArea0_Story16To20(StageEventState *state);
void UpdateYosyonkeGalleryArea1_Story16To20(StageEventState *state);

/* 0x800EE654 */
ActorFunc g_yosyonkeGalleryTownspersonSubtypes[] = {
    UpdateTownsperson,
};

/* 0x800EE658 */
ActorFunc g_yosyonkeGalleryTownspersonTalkingNpcSubtypes[] = {
    UpdateTownsperson_TalkingNpc,
};

/* 0x800EE66C */
ModelFunc g_yosyonkeGalleryRuinsElevatorSubtypes[] = {
    UpdateRuinsElevator,
};

/* 0x800EE6F4 */
UnitFunc g_yosyonkeGalleryUnitTypes[] = {
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, UpdateCandleFlame_Yosyonke,
};

/* 0x800EEA8C */
EventSceneStepFunc g_yosyonkeGalleryEventScenes[] = {
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, RunEventScene13, RunEventScene14,
};

/* 0x800EEDE8 */
StageAreaUpdate g_yosyonkeGalleryAreaUpdatesStory0To1[] = {
    UpdateYosyonkeGalleryArea0_Story0To1,
    UpdateYosyonkeGalleryArea1_Story0To1,
};

/* 0x800EEDF8 */
StageAreaUpdate g_yosyonkeGalleryAreaUpdatesStory16To20[] = {
    UpdateYosyonkeGalleryArea0_Story16To20,
    UpdateYosyonkeGalleryArea1_Story16To20,
    DoNothing,
    DoNothing,
};

void UpdateWeatherParticles(Model *self);

/* 0x800EE65C */
ActorFunc *g_yosyonkeGalleryActorTypes[2] = {
    g_yosyonkeGalleryTownspersonSubtypes,          /* 0x00 */
    g_yosyonkeGalleryTownspersonTalkingNpcSubtypes /* 0x01 */
};

/* 0x800EE664 */
/* Unused model type 0 has one null subtype. */
ModelFunc g_yosyonkeGalleryEmptyModelSubtypes[1] = { 0 };

/* 0x800EE668 */
ModelFunc g_yosyonkeGalleryWeatherParticlesSubtypes[1] = { UpdateWeatherParticles };

/* 0x800EE670 */
ModelFunc *g_yosyonkeGalleryModelTypes[32] = {
    g_yosyonkeGalleryEmptyModelSubtypes,       /* 0x00 */
    0,                                         /* 0x01 */
    g_yosyonkeGalleryWeatherParticlesSubtypes, /* 0x02 */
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
    0,                                      /* 0x03..0x18 */
    g_yosyonkeGalleryRuinsElevatorSubtypes, /* 0x19 */
    0,
    0,
    0,
    0,
    0,
    0 /* 0x1A..0x1F */
};

/* clang-format off */
/* 0x800EE9F0 */
GroupSpawn g_yosyonkeGallerySpawnGroup0[1] = {
    { LIST_END },
};
/* clang-format on */

/* 0x800EEA08 */
GroupSpawn *g_yosyonkeGallerySpawnGroups[1] = { g_yosyonkeGallerySpawnGroup0 };

/* clang-format off */
/* 0x800EEA0C */
SpawnTrigger g_yosyonkeGalleryAreas0To1SpawnTriggers[2] = {
    { 0, 0, 0, 0, -1, 1, 5, 4 },
    { LIST_END },
};
/* clang-format on */

/* 0x800EEA1C */
SpawnTrigger *g_yosyonkeGallerySpawnTriggers[2] = { g_yosyonkeGalleryAreas0To1SpawnTriggers,
                                                    g_yosyonkeGalleryAreas0To1SpawnTriggers };

void UpdateYosyonkeGalleryArea0_Story2To15(StageEventState *state);
void UpdateYosyonkeGalleryArea1_Story2To15(StageEventState *state);

/* 0x800EEDF0 */
StageAreaUpdate g_yosyonkeGalleryAreaUpdatesStory2To15[] = {
    UpdateYosyonkeGalleryArea0_Story2To15,
    UpdateYosyonkeGalleryArea1_Story2To15,
};

/* clang-format off */
/* 0x800EEE08 */
StageAreaUpdate *g_yosyonkeGalleryAreaUpdates[21] = {
    g_yosyonkeGalleryAreaUpdatesStory0To1,
    g_yosyonkeGalleryAreaUpdatesStory0To1,
    g_yosyonkeGalleryAreaUpdatesStory2To15,
    g_yosyonkeGalleryAreaUpdatesStory2To15,
    g_yosyonkeGalleryAreaUpdatesStory2To15,
    g_yosyonkeGalleryAreaUpdatesStory2To15,
    g_yosyonkeGalleryAreaUpdatesStory2To15,
    g_yosyonkeGalleryAreaUpdatesStory2To15,
    g_yosyonkeGalleryAreaUpdatesStory2To15,
    g_yosyonkeGalleryAreaUpdatesStory2To15,
    g_yosyonkeGalleryAreaUpdatesStory2To15,
    g_yosyonkeGalleryAreaUpdatesStory2To15,
    g_yosyonkeGalleryAreaUpdatesStory2To15,
    g_yosyonkeGalleryAreaUpdatesStory2To15,
    g_yosyonkeGalleryAreaUpdatesStory2To15,
    g_yosyonkeGalleryAreaUpdatesStory2To15,
    g_yosyonkeGalleryAreaUpdatesStory16To20,
    g_yosyonkeGalleryAreaUpdatesStory16To20,
    g_yosyonkeGalleryAreaUpdatesStory16To20,
    g_yosyonkeGalleryAreaUpdatesStory16To20,
    g_yosyonkeGalleryAreaUpdatesStory16To20,
};
/* clang-format on */

/* clang-format off */
/* 0x800EE90C */
EntitySpawn g_yosyonkeGalleryArea0Entities[9] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_PLAYER, 0x01, 0x00, 0, 0, 0, { 0, 0, 0, 0 },  0, -576, -6400, 2048 },
    { ENTITY_ACTIVE,                  0, SPAWN_MODEL,  0x00, 0x02, 0, 1, 0, { 8, 8, 0, 32 }, 0,   -1,     0,    0 },
    { ENTITY_ACTIVE,                  0, SPAWN_MODEL,  0x00, 0x02, 0, 1, 0, { 6, 8, 0, 32 }, 0,   -1,     0,    0 },
    { ENTITY_ACTIVE,                  0, SPAWN_MODEL,  0x00, 0x02, 0, 1, 0, { 8, 8, 0, 32 }, 0,   -1,     0,    0 },
    { ENTITY_ACTIVE,                  0, SPAWN_MODEL,  0x00, 0x02, 0, 1, 0, { 6, 8, 0, 32 }, 0,   -1,     0,    0 },
    { ENTITY_ACTIVE,                  0, SPAWN_MODEL,  0x00, 0x02, 0, 1, 0, { 7, 8, 0, 32 }, 0,   -1,     0,    0 },
    { ENTITY_ACTIVE,                  0, SPAWN_MODEL,  0x00, 0x02, 0, 1, 0, { 9, 8, 0, 32 }, 0,   -1,     0,    0 },
    { ENTITY_ACTIVE,                  0, SPAWN_MODEL,  0x00, 0x02, 0, 1, 0, { 8, 8, 0, 32 }, 0,   -1,     0,    0 },
    { LIST_END },
};
/* clang-format on */

/* clang-format off */
/* 0x800EE9C0 */
EntitySpawn g_yosyonkeGalleryArea1Entities[2] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_PLAYER, 0x01, 0x00, 0, 0, 0, { 0, 0, 0, 0 }, 0, -1, 0, 2048 },
    { LIST_END },
};
/* clang-format on */

/* 0x800EE9E8 */
EntitySpawn *g_yosyonkeGalleryAreaEntities[2] = { g_yosyonkeGalleryArea0Entities, g_yosyonkeGalleryArea1Entities };

/* clang-format off */
/* 0x800EEA24 */
AreaDoor g_yosyonkeGalleryArea0Doors[2] = {
    { 0x00, 0, 0x00, 0, MESSAGE_DOOR_LOCKED, 0x09, 0, { 0, -1136, -7424, 0 }, { 0, 0, 1792, 0 } },
    { LIST_END },
};
/* clang-format on */

/* clang-format off */
/* 0x800EEA54 */
AreaDoor g_yosyonkeGalleryArea1Doors[2] = {
    { 0x00, 0, 0x00, 0, MESSAGE_DOOR_LOCKED, 0x2D, 0, { 0, -32, 768, 0 }, { 0, -512, 4608, 0 } },
    { LIST_END },
};
/* clang-format on */

/* 0x800EEA84 */
AreaDoor *g_yosyonkeGalleryAreaDoors[2] = { g_yosyonkeGalleryArea0Doors, g_yosyonkeGalleryArea1Doors };

/* 0x800EE780 */
uint32_t g_yosyonkeGalleryArea0Sky[97] = {
    0x00B0A8A8, 0x00B0A8A8, 0x00B0A8A8, 0x00B0A8A8, 0x00B0A8A8, 0x00B0A8A8, 0x00B0A8A8, 0x00B0A8A8, 0x00B0A8A8,
    0x00B0A8A8, 0x00B0A8A8, 0x00B0A8A8, 0x00B0A8A8, 0x00B0A8A8, 0x00B0A8A8, 0x00B0A8A8, 0x00B0A8A8, 0x00B0A8A8,
    0x00B0A8A8, 0x00B0A8A8, 0x00B0A8A8, 0x00B0A8A8, 0x00B0A8A8, 0x00B0A8A8, 0x00B0A8A8, 0x00B0A8A8, 0x00B0A8A8,
    0x00B0A8A8, 0x00B0A8A8, 0x00B0A8A8, 0x00B0A8A8, 0x00B0A8A8, 0x00B0A8A8, 0x00B0A8A8, 0x00B0A8A8, 0x00B0A8A8,
    0x00B0A8A8, 0x00B0A8A8, 0x00B0A8A8, 0x00B0A8A8, 0x00B0A8A8, 0x00B0A8A8, 0x00B0A8A8, 0x00B0A8A8, 0x00B0A8A8,
    0x00B0A8A8, 0x00B0A8A8, 0x00B0A8A8, 0x00B0A8A8, 0x00B0A8A8, 0x00B0A8A8, 0x00B0A8A8, 0x00B0A8A8, 0x00B0A8A8,
    0x00B0A8A8, 0x00B0A8A8, 0x00B0A8A8, 0x00B0A8A8, 0x00B0A8A8, 0x00B0A8A8, 0x00B0A8A8, 0x00B0A8A8, 0x00B0A8A8,
    0x00B0A8A8, 0x00B0A8A8, 0x00B0A8A8, 0x00B0A8A8, 0x00B0A8A8, 0x00B0A8A8, 0x00B0A8A8, 0x00B0A8A8, 0x00B0A8A8,
    0x00B0A8A8, 0x00B0A8A8, 0x00B0A8A8, 0x00B0A8A8, 0x00B0A8A8, 0x00B0A8A8, 0x00B0A8A8, 0x00B0A8A8, 0x00B0A8A8,
    0x00B0A8A8, 0x00B0A8A8, 0x00B0A8A8, 0x00B0A8A8, 0x00B0A8A8, 0x00B0A8A8, 0x00B0A8A8, 0x00B0A8A8, 0x00B0A8A8,
    0x00B0A8A8, 0x00B0A8A8, 0x00B0A8A8, 0x00B0A8A8, 0x00B0A8A8, 0x00B0A8A8, 0xFFFFFFFF
};

/* 0x800EE904 */
uint32_t *g_yosyonkeGalleryBackdrops[2] = {
    g_yosyonkeGalleryArea0Sky,
    0,
};

/* 0x800EE6F0 */
SceneObjectFunc g_yosyonkeGalleryObjectTypes[1] = { 0 };

/* 0x800EE774 */
SmallEntityFunc g_yosyonkeGallerySmallTypes[1] = { 0 };

/* 0x800EE778 */
BackgroundLayerSettings **g_yosyonkeGalleryBackgroundLayers[] = {
    0,
    0,
};

/* 0x800EEAC8 */
AreaCamera g_yosyonkeGalleryAreaCameras[2] = {
    { 0, 0, 160, 192, 2048, 80, 0 },
    { 0, 0, 160, 192, 2048, 80, 0 },
};

/* 0x800EEAE0 */
MapTileTextures g_yosyonkeGalleryMapTileTextures = {
    { { 0x40, 0x00, 0x5F, 0x00 }, { 0x60, 0x00, 0x7F, 0x00 }, { 0x80, 0x00, 0x9F, 0x00 }, { 0x60, 0x20, 0x7F, 0x20 },
      { 0x80, 0x20, 0x9F, 0x20 }, { 0xA0, 0x20, 0xBF, 0x20 }, { 0xC0, 0x20, 0xDF, 0x20 }, { 0x80, 0x80, 0x9F, 0x80 },
      { 0xA0, 0x80, 0xBF, 0x80 }, { 0xC0, 0xA0, 0xDF, 0xA0 }, { 0xE0, 0xA0, 0xFF, 0xA0 }, { 0xA0, 0x00, 0xBF, 0x00 },
      { 0xC0, 0x00, 0xDF, 0x00 }, { 0xE0, 0x00, 0xFF, 0x00 }, { 0xE0, 0x20, 0xFF, 0x20 }, { 0x00, 0x00, 0x1F, 0x00 },
      { 0x00, 0x00, 0x1F, 0x00 }, { 0x00, 0x00, 0x1F, 0x00 }, { 0x00, 0x00, 0x1F, 0x00 }, { 0x00, 0x00, 0x1F, 0x00 },
      { 0x00, 0x00, 0x1F, 0x00 }, { 0x00, 0x00, 0x1F, 0x00 }, { 0x00, 0x00, 0x1F, 0x00 }, { 0x00, 0x00, 0x1F, 0x00 },
      { 0x00, 0x00, 0x1F, 0x00 }, { 0x00, 0x00, 0x1F, 0x00 }, { 0x00, 0x00, 0x1F, 0x00 }, { 0x00, 0x00, 0x1F, 0x00 },
      { 0x00, 0x00, 0x1F, 0x00 }, { 0x00, 0x00, 0x1F, 0x00 }, { 0x00, 0x00, 0x1F, 0x00 }, { 0x00, 0x00, 0x1F, 0x00 } },
    { { 0x00, 0x01, 0x08, 0x09 }, { 0x10, 0x11, 0x18, 0x19 }, { 0x12, 0x13, 0x1A, 0x1B }, { 0x14, 0x15, 0x1C, 0x1D },
      { 0x16, 0x17, 0x1E, 0x1F }, { 0x20, 0x21, 0x28, 0x29 }, { 0x22, 0x23, 0x2A, 0x2B }, { 0x30, 0x21, 0x38, 0x29 },
      { 0x22, 0x31, 0x2A, 0x39 }, { 0x22, 0x26, 0x2A, 0x2C }, { 0x27, 0x21, 0x2D, 0x29 }, { 0x10, 0x11, 0x3A, 0x3B },
      { 0x12, 0x13, 0x3C, 0x3D }, { 0x32, 0x33, 0x18, 0x19 }, { 0x34, 0x35, 0x1A, 0x1B }, { 0x00, 0x00, 0x00, 0x00 },
      { 0x00, 0x00, 0x00, 0x00 }, { 0x00, 0x00, 0x00, 0x00 }, { 0x00, 0x00, 0x00, 0x00 }, { 0x00, 0x00, 0x00, 0x00 },
      { 0x00, 0x00, 0x00, 0x00 }, { 0x00, 0x00, 0x00, 0x00 }, { 0x00, 0x00, 0x00, 0x00 }, { 0x00, 0x00, 0x00, 0x00 },
      { 0x00, 0x00, 0x00, 0x00 }, { 0x00, 0x00, 0x00, 0x00 }, { 0x00, 0x00, 0x00, 0x00 }, { 0x00, 0x00, 0x00, 0x00 },
      { 0x00, 0x00, 0x00, 0x00 }, { 0x00, 0x00, 0x00, 0x00 }, { 0x00, 0x00, 0x00, 0x00 }, { 0x00, 0x00, 0x00, 0x00 } }
};

/* 0x800EEBE0 */
uint32_t g_yosyonkeGalleryAreaFogLevels[64] = {
    0, 0, 1, 1, 2, 2, 3, 4, 5, 6, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
};

/* clang-format off */
/* 0x800EECE0 */
MapRenderSettings g_yosyonkeGalleryAreaDrawSettings[2] = {
    { { 0x40, 0x40, 0x40 }, 0, 13107, 0, 0, { 1536, 768, 384 }, 1, { 1536, 768, 384 }, 0, 1, 0, 0, 1536, 1536, 6144, 256 },
    { { 0x40, 0x40, 0x40 }, 1, 13107, 8, 66, { 3584, 1792, 896 }, 1, { 3584, 1792, 896 }, 0, 1, 0, 0, 2560, 2816, 5632, 384 },
};
/* clang-format on */

#if MML2_REGION_JP
/* 0x800EED28 */
MainDiscSegment g_yosyonkeGalleryVoiceClips[23] = {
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
/* 0x800EED28 */
MainDiscSegment g_yosyonkeGalleryVoiceClips[23] = {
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

/* 0x800EEDE0 */
MainDiscSegment g_yosyonkeGalleryVoiceClipsHigh[1] = {
    { 0, 0, 0, { { 0, 0, 0 } } },
};

/* clang-format off */
/* 0x800EEE5C */
EntitySpawn g_yosyonkeGalleryArea0Actors[2] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x00, 0, 32, 0, { 0, 128, 0, MESSAGE_YOSYONKE_GALLERY_GRAVES }, 976, -619, -5760, 3072 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 1, SPAWN_ACTOR, 0x02, 0x00, 0, 5, 0, { 0, 128, 0, MESSAGE_YOSYONKE_GALLERY_MY_OWN_GRAVE }, -2560, -576, -6016, 1024 },
};
/* clang-format on */

/* clang-format off */
/* 0x800EEE84 */
EntitySpawn g_yosyonkeGalleryArea1Actors[3] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x00, 0, 28, 0, { 0, 128, 0, MESSAGE_YOSYONKE_GALLERY_PRIEST_BLESSING }, 0, -32, 384, 0 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 1, SPAWN_ACTOR, 0x02, 0x01, 0, 0, 0, { 0, 0, 0, MESSAGE_DATA_MENU }, 576, -32, 512, 0 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 2, SPAWN_ACTOR, 0x02, 0x00, 0, 49, 0, { 0, 128, 0, MESSAGE_YOSYONKE_GALLERY_GUILD_CLERK_TALK }, -352, 0, 240, 3840 },
};
/* clang-format on */

/* 0x800EEEC0 */
EntitySpawn g_yosyonkeGalleryArea1Units[6] = {
    { ENTITY_ACTIVE, 3, SPAWN_UNIT, SPAWN_STAGE_TYPE, 0x1F, 0, 0, 0, { 0, 0, 12, 0 }, -192, -344, 768, 0 },
    { ENTITY_ACTIVE, 4, SPAWN_UNIT, SPAWN_STAGE_TYPE, 0x1F, 0, 0, 0, { 2, 0, 12, 0 }, -160, -360, 768, 0 },
    { ENTITY_ACTIVE, 5, SPAWN_UNIT, SPAWN_STAGE_TYPE, 0x1F, 0, 0, 0, { 1, 0, 12, 0 }, -128, -344, 768, 0 },
    { ENTITY_ACTIVE, 6, SPAWN_UNIT, SPAWN_STAGE_TYPE, 0x1F, 0, 0, 0, { 7, 0, 12, 0 }, 128, -344, 768, 0 },
    { ENTITY_ACTIVE, 7, SPAWN_UNIT, SPAWN_STAGE_TYPE, 0x1F, 0, 0, 0, { 3, 0, 12, 0 }, 160, -360, 768, 0 },
    { ENTITY_ACTIVE, 8, SPAWN_UNIT, SPAWN_STAGE_TYPE, 0x1F, 0, 0, 0, { 6, 0, 12, 0 }, 192, -344, 768, 0 },
};

/* 0x800F1550 */
extern SceneWord g_eventScene14CameraScript0[10];

/* 0x800F1578 */
extern SceneWord g_eventScene14CameraScript1[10];

/* 0x800F15A0 */
extern SceneWord g_eventScene14CameraScript2[10];

/* 0x800F15C8 */
extern SceneWord g_eventScene14CameraScript3[10];

/* 0x800EEFC4 */
AutoNavMarker g_yosyonkeGalleryAutoNavExits[46] = {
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

/* 0x800EF134 */
uint32_t g_yosyonkeGalleryAutoNavAreas[24] = {
    0x1000104, 0x101000A, 0x102010A, 0x103000F, 0x104002D, 0x105020A, 0x106000C, 0x207010B,
    0x1090108, 0x10A0247, 0x40B1008, 0xC0F1009, 0x11B130A, 0x11C140A, 0x21D100B, 0x11F110C,
    0x120120C, 0x321100D, 0x224110D, 0x226100E, 0x228110E, 0x32A1047, 0x12D1147, 0x780FFFF,
};

/* clang-format off */
/* 0x800EEF38 */
EntitySpawn g_yosyonkeGalleryArea1Story16To20Entities[7] = {
    { ENTITY_ACTIVE, 3, SPAWN_UNIT, SPAWN_STAGE_TYPE, 0x1F, 0, 0, 0, { 3, 0, 12, 0 }, -448, -344, 768, 0 },
    { ENTITY_ACTIVE, 4, SPAWN_UNIT, SPAWN_STAGE_TYPE, 0x1F, 0, 0, 0, { 6, 0, 12, 0 }, -416, -360, 768, 0 },
    { ENTITY_ACTIVE, 5, SPAWN_UNIT, SPAWN_STAGE_TYPE, 0x1F, 0, 0, 0, { 0, 0, 12, 0 }, -384, -344, 768, 0 },
    { ENTITY_ACTIVE, 6, SPAWN_UNIT, SPAWN_STAGE_TYPE, 0x1F, 0, 0, 0, { 1, 0, 12, 0 }, 384, -344, 768, 0 },
    { ENTITY_ACTIVE, 7, SPAWN_UNIT, SPAWN_STAGE_TYPE, 0x1F, 0, 0, 0, { 7, 0, 12, 0 }, 416, -360, 768, 0 },
    { ENTITY_ACTIVE, 8, SPAWN_UNIT, SPAWN_STAGE_TYPE, 0x1F, 0, 0, 0, { 4, 0, 12, 0 }, 448, -344, 768, 0 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 9, SPAWN_MODEL, SPAWN_STAGE_TYPE, 0x19, 0, 0, 0, { MESSAGE_YOSYONKE_GALLERY_ENTER_RUINS_ASK, 1, 0, MESSAGE_DOOR_LOCKED }, 0, -32, 768, 0 },
};
/* clang-format on */
