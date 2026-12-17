#include "entity_pool_updates.h"
#include "pokte_village.h"
#include "state_tables.h"
#include "area_door.h"
#include "entity_spawn.h"
#include "scalar_types.h"
#include "stage_tables.h"
#include "walk_routes.h"
#include "map_render_settings.h"
#include "background_layer_data.h"

#include "game_globals.h"
#include "game_functions.h"
#include "auto_nav.h"
#include "entity.h"
#include "handler_tables.h"
#include "player.h"
#include "callbacks.h"
#include "main_disc.h"
#include "message_ids.h"
#include "stage_data.h"
#include "stage_controller_tables.h"
void UpdateTownsperson(Actor *self);
void UpdateTron_Pokte(Actor *self);
void UpdateTron_Pokte_Variant1(Actor *self);
void UpdateJagdKrabbe(Actor *self);
void UpdateJagdKrabbe_Variant1(Actor *self);
void UpdateJagdKrabbe_Variant2(Actor *self);
void UpdateExaminableObject(Model *self);
void UpdateBonneDrache_Pokte(Model *self);
void UpdateExplosionBlast_PokteVillage(SceneObject *self);
void UpdateLobbedShot(SceneObject *self);
void UpdateStraightBullet(SceneObject *self);
void UpdateBlastRing(Unit *self);
void UpdateExplosionFlash(Unit *self);
void UpdateCrumbleDust(SmallEntity *self);
void RunDoorScene0(EventScene *scene);
void RunEventScene13(EventScene *scene);

/* 0x800F8AC4 */
ActorFunc g_pokteVillageTownspersonSubtypes[] = {
    UpdateTownsperson,
};

/* 0x800F8AC8 */
ActorFunc g_pokteVillageTronSubtypes[] = {
    UpdateTron_Pokte,
    UpdateTron_Pokte_Variant1,
};

/* 0x800F8AD0 */
ActorFunc g_pokteVillageJagdKrabbeSubtypes[] = {
    UpdateJagdKrabbe,
    UpdateJagdKrabbe_Variant1,
    UpdateJagdKrabbe_Variant2,
};

/* 0x800F8B5C */
ModelFunc g_pokteVillageExaminableObjectSubtypes[] = {
    UpdateExaminableObject,
};

/* 0x800F8B60 */
ModelFunc g_pokteVillageBonneDracheSubtypes[] = {
    UpdateBonneDrache_Pokte,
};

/* 0x800F8BE4 */
SceneObjectFunc g_pokteVillageObjectTypes[] = {
    0, 0, 0, UpdateExplosionBlast_PokteVillage, 0, 0, 0, UpdateLobbedShot, 0, UpdateStraightBullet, 0, 0, 0, 0, 0, 0,
};

/* 0x800F8C24 */
UnitFunc g_pokteVillageUnitTypes[] = {
    0, 0, 0, UpdateBlastRing, 0, 0, 0, UpdateExplosionFlash, 0, 0, 0, 0, 0, 0, 0, 0,
};

/* 0x800F8C64 */
SmallEntityFunc g_pokteVillageSmallTypes[] = {
    0, 0, 0, 0, 0, 0, 0, 0, 0, UpdateCrumbleDust, 0, 0, 0, 0, 0, 0,
};

/* 0x800F9220 */
EventSceneStepFunc g_pokteVillageEventScenes[] = {
    RunDoorScene0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, RunEventScene13, 0, 0,
};

/* 0x800F9260 */
AreaCamera g_pokteVillageAreaCameras[7] = {
    { 0, 0, 160, 192, 2048, 80, 0 },  { 0, 2, 192, 160, 2048, 480, 0 }, { 0, 2, 192, 160, 2048, 480, 0 },
    { 0, 2, 192, 160, 2048, 480, 0 }, { 0, 2, 192, 160, 2048, 480, 0 }, { 0, 0, 160, 192, 2048, 80, 0 },
    { 0, 0, 160, 192, 2048, 80, 0 },
};

/* 0x800F93B4 */
uint32_t g_pokteVillageAreaFogLevels[7][32] = {
    {
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 1, 1, 1, 2, 2, 2, 2, 3, 4, 5, 6, 7, 7, 7, 7, 7, 7, 7, 7, 7,
    },
    {
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    },
    {
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    },
    {
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    },
    {
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    },
    {
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    },
    {
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 1, 1, 1, 2, 2, 2, 2, 3, 4, 5, 6, 7, 7, 7, 7, 7, 7, 7, 7, 7,
    },
};

/* 0x800F9734 */
MapRenderSettings g_pokteVillageAreaDrawSettings[7] = {
    { { 0x40, 0x40, 0x40 },
      0,
      13107,
      4,
      0,
      { 3456, 1728, 864 },
      1,
      { 3584, 1792, 896 },
      0,
      1,
      0,
      0,
      1792,
      1792,
      2560,
      384 },
    { { 0x40, 0x40, 0x40 },
      1,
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
      1,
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
      1,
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
      1,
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
      4,
      128,
      { 3456, 1728, 864 },
      1,
      { 3584, 1792, 896 },
      0,
      1,
      0,
      0,
      1792,
      1792,
      2560,
      384 },
};

#if MML2_REGION_JP
/* 0x800F9830 */
MainDiscSegment g_pokteVillageVoiceClips[23] = {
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
/* 0x800F9830 */
MainDiscSegment g_pokteVillageVoiceClips[23] = {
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

#if MML2_REGION_JP
/* 0x800F98E8 */
MainDiscSegment g_pokteVillageVoiceClipsHigh[32] = {
    { 15, 0, 0, { { 0x80, 0, 1216 } } }, { 15, 0, 0, { { 0x81, 0, 513 } } },  { 15, 0, 0, { { 0x82, 0, 738 } } },
    { 15, 0, 0, { { 0x83, 0, 771 } } },  { 15, 0, 0, { { 0x84, 0, 612 } } },  { 15, 0, 0, { { 0x85, 0, 805 } } },
    { 15, 0, 0, { { 0x86, 0, 1158 } } }, { 15, 0, 0, { { 0x87, 0, 519 } } },  { 15, 0, 0, { { 0x88, 0, 200 } } },
    { 15, 0, 0, { { 0x89, 0, 2217 } } }, { 15, 0, 0, { { 0x8A, 0, 618 } } },  { 15, 0, 0, { { 0x8B, 0, 1707 } } },
    { 15, 0, 0, { { 0x8C, 0, 620 } } },  { 15, 0, 0, { { 0x8D, 0, 1485 } } }, { 15, 0, 0, { { 0x8E, 0, 302 } } },
    { 15, 0, 0, { { 0x8F, 0, 623 } } },  { 15, 0, 0, { { 0x90, 0, 816 } } },  { 15, 0, 0, { { 0x91, 0, 273 } } },
    { 15, 0, 0, { { 0x92, 0, 562 } } },  { 15, 0, 0, { { 0x93, 0, 755 } } },  { 15, 0, 0, { { 0x94, 0, 1268 } } },
    { 15, 0, 0, { { 0x95, 0, 213 } } },  { 15, 0, 0, { { 0x96, 0, 534 } } },  { 15, 0, 0, { { 0x97, 0, 631 } } },
    { 15, 0, 0, { { 0x98, 0, 376 } } },  { 15, 0, 0, { { 0x99, 0, 281 } } },  { 15, 0, 0, { { 0x9A, 0, 474 } } },
    { 15, 0, 0, { { 0x9B, 0, 347 } } },  { 15, 0, 0, { { 0x9C, 0, 444 } } },  { 15, 0, 0, { { 0x9D, 0, 317 } } },
    { 15, 0, 0, { { 0x9E, 0, 382 } } },  { 15, 0, 0, { { 0x9F, 0, 543 } } },
};
#else
/* 0x800F98E8 */
MainDiscSegment g_pokteVillageVoiceClipsHigh[32] = {
    { 15, 0, 0, { { 0x80, 0, 1248 } } }, { 15, 0, 0, { { 0x81, 0, 513 } } },  { 15, 0, 0, { { 0x82, 0, 642 } } },
    { 15, 0, 0, { { 0x83, 0, 771 } } },  { 15, 0, 0, { { 0x84, 0, 292 } } },  { 15, 0, 0, { { 0x85, 0, 581 } } },
    { 15, 0, 0, { { 0x86, 0, 1062 } } }, { 15, 0, 0, { { 0x87, 0, 487 } } },  { 15, 0, 0, { { 0x88, 0, 168 } } },
    { 15, 0, 0, { { 0x89, 0, 1801 } } }, { 15, 0, 0, { { 0x8A, 0, 586 } } },  { 15, 0, 0, { { 0x8B, 0, 1483 } } },
    { 15, 0, 0, { { 0x8C, 0, 524 } } },  { 15, 0, 0, { { 0x8D, 0, 1197 } } }, { 15, 0, 0, { { 0x8E, 0, 270 } } },
    { 15, 0, 0, { { 0x8F, 0, 367 } } },  { 15, 0, 0, { { 0x90, 0, 784 } } },  { 15, 0, 0, { { 0x91, 0, 273 } } },
    { 15, 0, 0, { { 0x92, 0, 466 } } },  { 15, 0, 0, { { 0x93, 0, 691 } } },  { 15, 0, 0, { { 0x94, 0, 1044 } } },
    { 15, 0, 0, { { 0x95, 0, 277 } } },  { 15, 0, 0, { { 0x96, 0, 406 } } },  { 15, 0, 0, { { 0x97, 0, 407 } } },
    { 15, 0, 0, { { 0x98, 0, 344 } } },  { 15, 0, 0, { { 0x99, 0, 281 } } },  { 15, 0, 0, { { 0x9A, 0, 346 } } },
    { 15, 0, 0, { { 0x9B, 0, 347 } } },  { 15, 0, 0, { { 0x9C, 0, 316 } } },  { 15, 0, 0, { { 0x9D, 0, 317 } } },
    { 15, 0, 0, { { 0x9E, 0, 382 } } },  { 15, 0, 0, { { 0x9F, 0, 447 } } },
};
#endif

/* 0x800F8FB0 */
SpawnTrigger g_pokteVillageAreas0To6SpawnTriggers[2] = {
    { 0, 0, 0, 0, -1, 1, 5, 4 },
    { LIST_END },
};

/* 0x800F8FC0 */
SpawnTrigger *g_pokteVillageSpawnTriggers[7] = {
    g_pokteVillageAreas0To6SpawnTriggers, g_pokteVillageAreas0To6SpawnTriggers, g_pokteVillageAreas0To6SpawnTriggers,
    g_pokteVillageAreas0To6SpawnTriggers, g_pokteVillageAreas0To6SpawnTriggers, g_pokteVillageAreas0To6SpawnTriggers,
    g_pokteVillageAreas0To6SpawnTriggers,
};

extern BackgroundLayerSettings *g_pokteLayers[];

/* 0x800F8CA4 */
BackgroundLayerSettings **g_pokteVillageBackgroundLayers[7] = {
    g_pokteLayers, 0, 0, 0, 0, 0, g_pokteLayers,
};

/* 0x800F8ADC */
ActorFunc *g_pokteVillageActorTypes[32] = {
    g_pokteVillageTownspersonSubtypes, /* 0x00 */
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,                          /* 0x01..0x08 */
    g_pokteVillageTronSubtypes, /* 0x09 */
    0,
    0,
    0,
    0,
    0,
    0,
    0,                                /* 0x0A..0x10 */
    g_pokteVillageJagdKrabbeSubtypes, /* 0x11 */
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
    0 /* 0x12..0x1F */
};

/* 0x800F8B64 */
ModelFunc *g_pokteVillageModelTypes[32] = {
    g_pokteVillageExaminableObjectSubtypes, /* 0x00 */
    0,
    0,
    0,
    0,
    0,                                 /* 0x01..0x05 */
    g_pokteVillageBonneDracheSubtypes, /* 0x06 */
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
    0 /* 0x07..0x1F */
};

/* 0x800F8CC0 */
uint32_t g_pokteVillageAreas0And6Sky[97] = {
    0xD8E8B8, 0xD8E8B8, 0xD8E8B8, 0xD8E8B8, 0xD8E8B8, 0xD8E8B8, 0xD8E8B8, 0xD8E8B8, 0xD8E8B8,  0xD8E8B8, 0xD8E8B8,
    0xD8E8B8, 0xD8E8B8, 0xD8E8B8, 0xD8E8B8, 0xD8E8B8, 0xD8E8B8, 0xD8E8B8, 0xD8E8B8, 0xD8E8B8,  0xD8E8B8, 0xD8E8B8,
    0xD8E8B8, 0xD8E8B8, 0xD8E8B8, 0xD8E8B8, 0xD8E8B8, 0xD8E8B8, 0xD8E8B8, 0xD8E8B8, 0xD8E8B8,  0xD8E8B8, 0xD8E8B8,
    0xD8E8B8, 0xD8E8B8, 0xD8E8B8, 0xD8E8B8, 0xD8E8B8, 0xD8E8B8, 0xD8E8B8, 0xD8E8B8, 0xD8E8B8,  0xD8E8B8, 0xD8E8B8,
    0xD8E8B8, 0xD8E8B8, 0xD8E8B8, 0xD8E8B8, 0xD8E8B8, 0x409080, 0x409080, 0x409080, 0x409080,  0x409080, 0x409080,
    0x409080, 0x409080, 0x409080, 0x409080, 0x409080, 0x409080, 0x409080, 0x409080, 0x409080,  0x409080, 0x409080,
    0x409080, 0x409080, 0x409080, 0x409080, 0x409080, 0x409080, 0x409080, 0x409080, 0x409080,  0x409080, 0x409080,
    0x409080, 0x409080, 0x409080, 0x409080, 0x409080, 0x409080, 0x409080, 0x409080, 0x409080,  0x409080, 0x409080,
    0x409080, 0x409080, 0x409080, 0x409080, 0x409080, 0x409080, 0x409080, 0x409080, 0xFFFFFFFF
};

/* 0x800F8E44 */
uint32_t *g_pokteVillageBackdrops[7] = {
    g_pokteVillageAreas0And6Sky, 0, 0, 0, 0, 0, g_pokteVillageAreas0And6Sky,
};

/* clang-format off */
/* 0x800F8E60 */
EntitySpawn g_pokteVillageArea0Entities[2] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_PLAYER, 0x01, 0x00, 0, 0, 0, { 0, 0, 0, 0 }, -256, -241, -3840, 2048 },
    { LIST_END }
};

/* 0x800F8E88 */
EntitySpawn g_pokteVillageArea1Entities[2] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_PLAYER, 0x01, 0x00, 0, 0, 0, { 0, 0, 0, 0 }, 0, -1, 0, 0 },
    { LIST_END }
};

/* 0x800F8EB0 */
EntitySpawn g_pokteVillageArea2Entities[2] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_PLAYER, 0x01, 0x00, 0, 0, 0, { 0, 0, 0, 0 }, 0, -1, 0, 0 },
    { LIST_END }
};

/* 0x800F8ED8 */
EntitySpawn g_pokteVillageArea3Entities[2] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_PLAYER, 0x01, 0x00, 0, 0, 0, { 0, 0, 0, 0 }, 0, -1, 0, 0 },
    { LIST_END }
};

/* 0x800F8F00 */
EntitySpawn g_pokteVillageArea4Entities[2] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_PLAYER, 0x01, 0x00, 0, 0, 0, { 0, 0, 0, 0 }, 0, -1, 0, 0 },
    { LIST_END }
};

/* 0x800F8F28 */
EntitySpawn g_pokteVillageArea5Entities[2] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_PLAYER, 0x01, 0x00, 0, 0, 0, { 0, 0, 0, 0 }, 0, -1, 0, 0 },
    { LIST_END }
};

/* 0x800F8F50 */
EntitySpawn g_pokteVillageArea6Entities[2] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_PLAYER, 0x01, 0x00, 0, 0, 0, { 0, 0, 0, 0 }, 0, -224, -993, 2048 },
    { LIST_END }
};

/* 0x800F8F78 */
EntitySpawn *g_pokteVillageAreaEntities[7] = {
    g_pokteVillageArea0Entities,
    g_pokteVillageArea1Entities,
    g_pokteVillageArea2Entities,
    g_pokteVillageArea3Entities,
    g_pokteVillageArea4Entities,
    g_pokteVillageArea5Entities,
    g_pokteVillageArea6Entities,
};

/* 0x800F8F94 */
GroupSpawn g_pokteVillageSpawnGroup0[1] = {
    { LIST_END }
};

/* 0x800F8FAC */
GroupSpawn *g_pokteVillageSpawnGroups[1] = {
    g_pokteVillageSpawnGroup0,
};

/* 0x800F8FDC */
WalkRoutePoint g_pokteVillageWalkRoute0[4] = {
    { {  1,  2,  3, -1 }, -2432, 3328 },
    { {  0,  2,  3, -1 }, -2432,  256 },
    { {  0,  2,  3, -1 },  -256,  256 },
    { {  0,  1,  2, -1 },  -256, 3328 }
};

/* 0x800F8FFC */
WalkRoutePoint g_pokteVillageWalkRoute1[4] = {
    { {  1,  2,  3, -1 }, -3328,  -512 },
    { {  0,  2,  3, -1 }, -2304, -1408 },
    { {  0,  2,  3, -1 },  -256, -2816 },
    { {  0,  1,  2, -1 },  -256,  -512 }
};

/* 0x800F901C */
WalkRoutePoint g_pokteVillageWalkRoute2[4] = {
    { {  1,  2,  3, -1 }, 2560, -768 },
    { {  0,  2,  3, -1 },  256, -768 },
    { {  0,  2,  3, -1 },  256,  256 },
    { {  0,  1,  2, -1 }, 2560,  256 }
};

/* 0x800F903C */
WalkRoutePoint g_pokteVillageWalkRoute3[4] = {
    { {  1,  2,  3, -1 },  256, 1664 },
    { {  0,  2,  3, -1 }, 2816, 1664 },
    { {  0,  2,  3, -1 }, 2816, 3072 },
    { {  0,  1,  2, -1 },  256, 3072 }
};

/* 0x800F905C */
WalkRoutePoint *g_pokteVillageWalkRoutes[4] = { g_pokteVillageWalkRoute0, g_pokteVillageWalkRoute1,
                                                g_pokteVillageWalkRoute2, g_pokteVillageWalkRoute3 };

/* 0x800F906C */
AreaDoor g_pokteVillageArea0Doors[7] = {
    { 0x00, 0, 0x00, 0, MESSAGE_DOOR_LOCKED, 0x24, 0, { -256, -1024, -4352, 0 }, { -3840, -1, 2048, 0 } },
    { 0x00, 0, 0x01, 0, MESSAGE_DOOR_LOCKED, 0x24, 1, { -256, -1024, 4864, 2048 },  { -1280, -1, 512, 2048 } },
    { 0x00, 2, 0x00, 0, MESSAGE_DOOR_LOCKED, 0x25, 1, { -2944, -480, -1536, 1024 }, { 352, -1, 0, 1024 } },
    { 0x00, 3, 0x00, 0, MESSAGE_DOOR_LOCKED, 0x25, 2, { 2432, -400, 1024, 3072 },   { -352, -1, 0, 3072 } },
    { 0x00, 0, 0x00, 0, MESSAGE_DOOR_LOCKED, 0x25, 3, { -2944, -480, 2560, 1024 },  { 352, -1, 0, 1024 } },
    { 0x00, 1, 0x00, 0, MESSAGE_DOOR_LOCKED, 0x25, 4, { 2432, -400, -1536, 3072 },  { -352, -1, 0, 3072 } },
    { LIST_END }
};

/* 0x800F9114 */
AreaDoor g_pokteVillageArea1Doors[2] = {
    { 0x00, 2, 0x00, 0, MESSAGE_DOOR_LOCKED, 0x25, 0, { 448, 0, 0, 3072 }, { -2552, -480, -1536, 3072 } },
    { LIST_END }
};

/* 0x800F9144 */
AreaDoor g_pokteVillageArea2Doors[2] = {
    { 0x00, 3, 0x00, 0, MESSAGE_DOOR_LOCKED, 0x25, 0, { -448, 0, 0, 1024 }, { 2040, -400, 1024, 1024 } },
    { LIST_END }
};

/* 0x800F9174 */
AreaDoor g_pokteVillageArea3Doors[2] = {
    { 0x00, 0, 0x00, 0, MESSAGE_DOOR_LOCKED, 0x25, 0, { 448, 0, 0, 3072 }, { -2552, -480, 2560, 3072 } },
    { LIST_END }
};

/* 0x800F91A4 */
AreaDoor g_pokteVillageArea4Doors[2] = {
    { 0x00, 1, 0x00, 0, MESSAGE_DOOR_LOCKED, 0x25, 0, { -448, 0, 0, 1024 }, { 2016, -389, -1536, 1024 } },
    { LIST_END }
};

/* 0x800F91D4 */
AreaDoor g_pokteVillageArea5NoDoors[1] = {
    { LIST_END }
};

/* 0x800F91EC */
AreaDoor g_pokteVillageArea6NoDoors[1] = {
    { LIST_END }
};

/* 0x800F9204 */
AreaDoor *g_pokteVillageAreaDoors[7] = { g_pokteVillageArea0Doors,  g_pokteVillageArea1Doors,
                                         g_pokteVillageArea2Doors,  g_pokteVillageArea3Doors,
                                         g_pokteVillageArea4Doors,  g_pokteVillageArea5NoDoors,
                                         g_pokteVillageArea6NoDoors };

/* 0x800F92B4 */
MapTileTextures g_pokteVillageMapTileTextures = {
    {
        { 0x00, 0x20, 0x1F, 0x20 }, { 0x20, 0x20, 0x3F, 0x20 }, { 0x60, 0x20, 0x7F, 0x20 }, { 0x80, 0xA0, 0x9F, 0xA0 },
        { 0x40, 0x40, 0x5F, 0x40 }, { 0x60, 0x40, 0x7F, 0x40 }, { 0x60, 0x60, 0x7F, 0x60 }, { 0x00, 0x80, 0x1F, 0x80 },
        { 0x20, 0x80, 0x3F, 0x80 }, { 0x00, 0xA0, 0x1F, 0xA0 }, { 0x80, 0x80, 0x9F, 0x80 }, { 0x00, 0xC0, 0x1F, 0xC0 },
        { 0x40, 0xE0, 0x5F, 0xE0 }, { 0x60, 0xE0, 0x7F, 0xE0 }, { 0x80, 0x20, 0x9F, 0x20 }, { 0xA0, 0x20, 0xBF, 0x20 },
        { 0xA0, 0x00, 0xBF, 0x00 }, { 0x80, 0xE0, 0x9F, 0xE0 }, { 0xE0, 0x80, 0xFF, 0x80 }, { 0xA0, 0x80, 0xBF, 0x80 },
        { 0xA0, 0xA0, 0xBF, 0xA0 }, { 0xA0, 0xE0, 0xBF, 0xE0 }, { 0x20, 0xA0, 0x3F, 0xA0 }, { 0x00, 0x00, 0x1F, 0x00 },
        { 0x00, 0x00, 0x1F, 0x00 }, { 0x00, 0x00, 0x1F, 0x00 }, { 0x00, 0x00, 0x1F, 0x00 }, { 0x00, 0x00, 0x1F, 0x00 },
        { 0x00, 0x00, 0x1F, 0x00 }, { 0x00, 0x00, 0x1F, 0x00 }, { 0x00, 0x00, 0x1F, 0x00 }, { 0x00, 0x00, 0x1F, 0x00 }
    },
    {
        { 0x00, 0x40, 0x80, 0xC0 }, { 0x01, 0x41, 0x81, 0xC1 }, { 0x00, 0x03, 0x0A, 0xC1 }, { 0x00, 0x40, 0x1C, 0x1D },
        { 0x18, 0x19, 0x81, 0xC1 }, { 0x04, 0x44, 0x84, 0xC4 }, { 0x1A, 0x5A, 0xDA, 0x9A }, { 0x14, 0x15, 0x84, 0xC4 },
        { 0x14, 0x07, 0x84, 0x55 }, { 0x04, 0x0E, 0x84, 0xC4 }, { 0x22, 0x23, 0x2A, 0x2B }, { 0x22, 0x31, 0x38, 0x39 },
        { 0x22, 0x23, 0x32, 0x33 }, { 0x34, 0x35, 0x2A, 0x2B }, { 0x16, 0x17, 0xDA, 0x9A }, { 0x16, 0x06, 0xDA, 0x57 },
        { 0x1A, 0x0F, 0xDA, 0x9A }, { 0x2E, 0x41, 0x2F, 0xC9 }, { 0x26, 0x66, 0xE6, 0xA6 }, { 0x00, 0x1E, 0x80, 0x1E },
        { 0x36, 0x37, 0x3E, 0x3F }, { 0x5C, 0xDD, 0x5D, 0xDC }, { 0x1F, 0x40, 0x1F, 0xC0 }, { 0x00, 0x00, 0x00, 0x00 },
        { 0x00, 0x00, 0x00, 0x00 }, { 0x00, 0x00, 0x00, 0x00 }, { 0x00, 0x00, 0x00, 0x00 }, { 0x00, 0x00, 0x00, 0x00 },
        { 0x00, 0x00, 0x00, 0x00 }, { 0x00, 0x00, 0x00, 0x00 }, { 0x00, 0x00, 0x00, 0x00 }, { 0x00, 0x00, 0x00, 0x00 }
    }
};

/* clang-format on */

extern StageAreaUpdate g_idleAreaUpdates[];
extern StageAreaUpdate g_saulKadaRuinsAIdleAreaUpdates[];
extern StageAreaUpdate g_pokteVillageAreaUpdatesStory3[];
extern StageAreaUpdate g_pokteVillageAreaUpdatesStory4To20[];

/* 0x800F9A3C */
StageAreaUpdate *g_pokteVillageStageAreaEvents[] = {
    g_idleAreaUpdates,
    g_idleAreaUpdates,
    g_idleAreaUpdates,
    g_pokteVillageAreaUpdatesStory3,
    g_pokteVillageAreaUpdatesStory4To20,
    g_pokteVillageAreaUpdatesStory4To20,
    g_pokteVillageAreaUpdatesStory4To20,
    g_pokteVillageAreaUpdatesStory4To20,
    g_pokteVillageAreaUpdatesStory4To20,
    g_pokteVillageAreaUpdatesStory4To20,
    g_pokteVillageAreaUpdatesStory4To20,
    g_pokteVillageAreaUpdatesStory4To20,
    g_pokteVillageAreaUpdatesStory4To20,
    g_pokteVillageAreaUpdatesStory4To20,
    g_pokteVillageAreaUpdatesStory4To20,
    g_pokteVillageAreaUpdatesStory4To20,
    g_pokteVillageAreaUpdatesStory4To20,
    g_pokteVillageAreaUpdatesStory4To20,
    g_pokteVillageAreaUpdatesStory4To20,
    g_pokteVillageAreaUpdatesStory4To20,
    g_pokteVillageAreaUpdatesStory4To20,
};

/* clang-format off */
/* 0x800F9A90 */
EntitySpawn g_pokteVillageExaminableObject[1] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_MODEL, 0x09, 0x00, 0, 0, 0, { MESSAGE_POKTE_VILLAGE_FOUND_ITEM, 0, 15, 1 }, -3328, -480, -1360, 0 },
};
/* clang-format on */

/* clang-format off */
/* 0x800F9AA4 */
EntitySpawn g_pokteVillageVillagers[5] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 1, SPAWN_ACTOR, 0x02, 0x00, 0, 73, 0, { 0, 0, 0, MESSAGE_POKTE_VILLAGE_TOO_OLD_TO_BE_A_HERO }, 2240, -398, 1792, 1024 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 2, SPAWN_ACTOR, 0x02, 0x00, 0, 4, 0, { 1, 0, 0, MESSAGE_POKTE_VILLAGE_CRAB_ROBOT_GONE }, -2672, -460, -448, 3072 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 3, SPAWN_ACTOR, 0x02, 0x00, 0, 54, 0, { 2, 4, 0, MESSAGE_POKTE_VILLAGE_GREEN_HOPPING_MONSTER }, 1480, -266, -720, 1024 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 4, SPAWN_ACTOR, 0x02, 0x00, 0, 69, 0, { 3, 0, 0, MESSAGE_POKTE_VILLAGE_OVERWHELMED_BY_CRAB }, -2448, -481, 1760, 3072 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 5, SPAWN_ACTOR, 0x02, 0x00, 0, 65, 0, { 0, 128, 0, MESSAGE_POKTE_VILLAGE_FIRST_SHOPKEEPER_TALK }, -2688, -480, -1536, 3072 },
};
/* clang-format on */

/* clang-format off */
/* 0x800F9B08 */
EntitySpawn g_pokteVillageSpot1Villager[1] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 6, SPAWN_ACTOR, 0x02, 0x00, 0, 70, 0, { 0, 128, 0, MESSAGE_POKTE_VILLAGE_SECOND_SHOPKEEPER_TALK }, 2208, -400, 1024, 1024 },
};
/* clang-format on */

/* clang-format off */
/* 0x800F9B1C */
EntitySpawn g_pokteVillageArea1Story4To7Spawn =
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x00, 0, 65, 0, { 0, 128, 0, MESSAGE_POKTE_VILLAGE_FIRST_SHOPKEEPER_TALK }, -176, -1, -256, 3072 };
/* clang-format on */

/* clang-format off */
/* 0x800F9B30 */
EntitySpawn g_pokteVillageArea2Story4To7Spawn =
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x00, 0, 70, 0, { 0, 128, 0, MESSAGE_POKTE_VILLAGE_SECOND_SHOPKEEPER_TALK }, 208, -1, 256, 0 };
/* clang-format on */

/* clang-format off */
/* 0x800F9B44 */
EntitySpawn g_pokteVillageArea3Story4To7Spawn =
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x00, 0, 43, 0, { 0, 128, 0, MESSAGE_POKTE_VILLAGE_MAYOR_CRAM_SCHOOL }, 0, -1, 0, 3072 };
/* clang-format on */

/* clang-format off */
/* 0x800F9B58 */
EntitySpawn g_pokteVillageArea4Story4To7Spawn =
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x00, 0, 44, 0, { 0, 128, 0, MESSAGE_POKTE_VILLAGE_SUB_RUINS_TO_THE_SOUTH }, -24, -1, -226, 1024 };
/* clang-format on */

/* 0x800F9B6C */
EntitySpawn g_pokteVillageJagdKrabbe = {
    ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x11, 0, 0, 0, { 1, 0, 0, 0 }, 0, -224, 0, 0
};

/* 0x800F9B80 */
FlaggedCell g_pokteDamagedSpots[4] = {
    { 57, 60, 0x103 },
    { 68, 65, 0x105 },
    { 57, 68, 0x107 },
    { 68, 60, 0x109 },
};

/* 0x800F9B90 */
FlaggedCell g_pokteWreckedSpots[4] = {
    { 57, 60, 0x102 },
    { 68, 65, 0x104 },
    { 57, 68, 0x106 },
    { 68, 60, 0x108 },
};

/* 0x800F9BA0 */
DamageFlagPair g_pokteDamageFlags[4] = {
    { 0x105, 0x104 },
    { 0x103, 0x102 },
    { 0x109, 0x108 },
    { 0x107, 0x106 },
};

/* 0x800F9BB0 */
uint16_t g_pokteSpot1RepairedFlags[5] = {
    0x4AB, 0x4AC, 0x55B, 0x55C, 0x55D,
};

/* 0x800F9BBC */
AutoNavMarker g_pokteVillageAutoNavExits[22] = {
    { 0x9B950024, 0, 0 },    { 0x7C690025, 448, 0 },     { 0x77740025, -448, 0 }, { 0xB4880024, 0, 0 },
    { 0x57870224, 0, 0 },    { 0x517D0124, -128, -464 }, { 0x104, 6352, 5376 },   { 0x25, -3840, 2816 },
    { 0x4E, 256, -7216 },    { 0x224, 3584, 640 },       { 0x25, -1280, -256 },   { 0x32, -1536, 3392 },
    { 0x124, 0, 576 },       { 0x12, 0, -272 },          { 0x24, -256, -4352 },   { 0x124, -256, 4864 },
    { 0x125, -2944, -1536 }, { 0x225, 2432, 1024 },      { 0x325, -2944, 2560 },  { 0x425, 2432, -1536 },
    { 0x25, 448, 0 },        { 0x25, -448, 0 },
};

/* 0x800F9C6C */
uint32_t g_pokteVillageAutoNavAreas[13] = {
    0x1000104, 0x1010125, 0x1020225, 0x103004E, 0x1040012, 0x1050032, 0x3061024,
    0x3091124, 0x20C1224, 0x50E1025, 0x1141325, 0x1151425, 0x7A8FFFF,
};

void CrumbleDust_Variant0(SmallEntity *self);
void SpawnBrokenMapPieceAndDrawGrid(SmallEntity *self);

/* 0x800FA498 */
extern SmallEntityFunc g_crumbleDustVariants[];

/* 0x800FBDD0 */
extern signed char g_quadrantDirections[5];

/* 0x800FBDD5 - unused bytes */
extern uint8_t g_quadrantDirectionsPadding;
extern uint16_t g_quadrantDirectionsPadding2;

/* clang-format off */
/* 0x800FC6AC */
extern BackgroundLayer80x48 g_pokteLayer0;
/* clang-format on */

/* 0x801002CC */
extern BackgroundLayerSettings *g_pokteLayers[16];

/* The tables a load of their file puts back */
const FileTable g_fileTables_stage_pokte_village_data[] = {
    {"DAT/ST2502T.BIN", (void *)&g_pokteDamageFlags, sizeof(g_pokteDamageFlags)},
    {"DAT/ST2502T.BIN", (void *)&g_pokteDamagedSpots, sizeof(g_pokteDamagedSpots)},
    {"DAT/ST2502T.BIN", (void *)&g_pokteSpot1RepairedFlags, sizeof(g_pokteSpot1RepairedFlags)},
    {"DAT/ST2502T.BIN", (void *)&g_pokteVillageActorTypes, sizeof(g_pokteVillageActorTypes)},
    {"DAT/ST2502T.BIN", (void *)&g_pokteVillageArea0Doors, sizeof(g_pokteVillageArea0Doors)},
    {"DAT/ST2502T.BIN", (void *)&g_pokteVillageArea0Entities, sizeof(g_pokteVillageArea0Entities)},
    {"DAT/ST2502T.BIN", (void *)&g_pokteVillageArea1Doors, sizeof(g_pokteVillageArea1Doors)},
    {"DAT/ST2502T.BIN", (void *)&g_pokteVillageArea1Entities, sizeof(g_pokteVillageArea1Entities)},
    {"DAT/ST2502T.BIN", (void *)&g_pokteVillageArea1Story4To7Spawn, sizeof(g_pokteVillageArea1Story4To7Spawn)},
    {"DAT/ST2502T.BIN", (void *)&g_pokteVillageArea2Doors, sizeof(g_pokteVillageArea2Doors)},
    {"DAT/ST2502T.BIN", (void *)&g_pokteVillageArea2Entities, sizeof(g_pokteVillageArea2Entities)},
    {"DAT/ST2502T.BIN", (void *)&g_pokteVillageArea2Story4To7Spawn, sizeof(g_pokteVillageArea2Story4To7Spawn)},
    {"DAT/ST2502T.BIN", (void *)&g_pokteVillageArea3Doors, sizeof(g_pokteVillageArea3Doors)},
    {"DAT/ST2502T.BIN", (void *)&g_pokteVillageArea3Entities, sizeof(g_pokteVillageArea3Entities)},
    {"DAT/ST2502T.BIN", (void *)&g_pokteVillageArea3Story4To7Spawn, sizeof(g_pokteVillageArea3Story4To7Spawn)},
    {"DAT/ST2502T.BIN", (void *)&g_pokteVillageArea4Doors, sizeof(g_pokteVillageArea4Doors)},
    {"DAT/ST2502T.BIN", (void *)&g_pokteVillageArea4Entities, sizeof(g_pokteVillageArea4Entities)},
    {"DAT/ST2502T.BIN", (void *)&g_pokteVillageArea4Story4To7Spawn, sizeof(g_pokteVillageArea4Story4To7Spawn)},
    {"DAT/ST2502T.BIN", (void *)&g_pokteVillageArea5Entities, sizeof(g_pokteVillageArea5Entities)},
    {"DAT/ST2502T.BIN", (void *)&g_pokteVillageArea5NoDoors, sizeof(g_pokteVillageArea5NoDoors)},
    {"DAT/ST2502T.BIN", (void *)&g_pokteVillageArea6Entities, sizeof(g_pokteVillageArea6Entities)},
    {"DAT/ST2502T.BIN", (void *)&g_pokteVillageArea6NoDoors, sizeof(g_pokteVillageArea6NoDoors)},
    {"DAT/ST2502T.BIN", (void *)&g_pokteVillageAreaCameras, sizeof(g_pokteVillageAreaCameras)},
    {"DAT/ST2502T.BIN", (void *)&g_pokteVillageAreaDoors, sizeof(g_pokteVillageAreaDoors)},
    {"DAT/ST2502T.BIN", (void *)&g_pokteVillageAreaDrawSettings, sizeof(g_pokteVillageAreaDrawSettings)},
    {"DAT/ST2502T.BIN", (void *)&g_pokteVillageAreaEntities, sizeof(g_pokteVillageAreaEntities)},
    {"DAT/ST2502T.BIN", (void *)&g_pokteVillageAreaFogLevels, sizeof(g_pokteVillageAreaFogLevels)},
    {"DAT/ST2502T.BIN", (void *)&g_pokteVillageAreas0And6Sky, sizeof(g_pokteVillageAreas0And6Sky)},
    {"DAT/ST2502T.BIN", (void *)&g_pokteVillageAreas0To6SpawnTriggers, sizeof(g_pokteVillageAreas0To6SpawnTriggers)},
    {"DAT/ST2502T.BIN", (void *)&g_pokteVillageAutoNavAreas, sizeof(g_pokteVillageAutoNavAreas)},
    {"DAT/ST2502T.BIN", (void *)&g_pokteVillageAutoNavExits, sizeof(g_pokteVillageAutoNavExits)},
    {"DAT/ST2502T.BIN", (void *)&g_pokteVillageBackdrops, sizeof(g_pokteVillageBackdrops)},
    {"DAT/ST2502T.BIN", (void *)&g_pokteVillageBackgroundLayers, sizeof(g_pokteVillageBackgroundLayers)},
    {"DAT/ST2502T.BIN", (void *)&g_pokteVillageBonneDracheSubtypes, sizeof(g_pokteVillageBonneDracheSubtypes)},
    {"DAT/ST2502T.BIN", (void *)&g_pokteVillageEventScenes, sizeof(g_pokteVillageEventScenes)},
    {"DAT/ST2502T.BIN", (void *)&g_pokteVillageExaminableObject, sizeof(g_pokteVillageExaminableObject)},
    {"DAT/ST2502T.BIN", (void *)&g_pokteVillageExaminableObjectSubtypes, sizeof(g_pokteVillageExaminableObjectSubtypes)},
    {"DAT/ST2502T.BIN", (void *)&g_pokteVillageJagdKrabbe, sizeof(g_pokteVillageJagdKrabbe)},
    {"DAT/ST2502T.BIN", (void *)&g_pokteVillageJagdKrabbeSubtypes, sizeof(g_pokteVillageJagdKrabbeSubtypes)},
    {"DAT/ST2502T.BIN", (void *)&g_pokteVillageMapTileTextures, sizeof(g_pokteVillageMapTileTextures)},
    {"DAT/ST2502T.BIN", (void *)&g_pokteVillageModelTypes, sizeof(g_pokteVillageModelTypes)},
    {"DAT/ST2502T.BIN", (void *)&g_pokteVillageObjectTypes, sizeof(g_pokteVillageObjectTypes)},
    {"DAT/ST2502T.BIN", (void *)&g_pokteVillageSmallTypes, sizeof(g_pokteVillageSmallTypes)},
    {"DAT/ST2502T.BIN", (void *)&g_pokteVillageSpawnGroup0, sizeof(g_pokteVillageSpawnGroup0)},
    {"DAT/ST2502T.BIN", (void *)&g_pokteVillageSpawnGroups, sizeof(g_pokteVillageSpawnGroups)},
    {"DAT/ST2502T.BIN", (void *)&g_pokteVillageSpawnTriggers, sizeof(g_pokteVillageSpawnTriggers)},
    {"DAT/ST2502T.BIN", (void *)&g_pokteVillageSpot1Villager, sizeof(g_pokteVillageSpot1Villager)},
    {"DAT/ST2502T.BIN", (void *)&g_pokteVillageStageAreaEvents, sizeof(g_pokteVillageStageAreaEvents)},
    {"DAT/ST2502T.BIN", (void *)&g_pokteVillageTownspersonSubtypes, sizeof(g_pokteVillageTownspersonSubtypes)},
    {"DAT/ST2502T.BIN", (void *)&g_pokteVillageTronSubtypes, sizeof(g_pokteVillageTronSubtypes)},
    {"DAT/ST2502T.BIN", (void *)&g_pokteVillageUnitTypes, sizeof(g_pokteVillageUnitTypes)},
    {"DAT/ST2502T.BIN", (void *)&g_pokteVillageVillagers, sizeof(g_pokteVillageVillagers)},
    {"DAT/ST2502T.BIN", (void *)&g_pokteVillageVoiceClips, sizeof(g_pokteVillageVoiceClips)},
    {"DAT/ST2502T.BIN", (void *)&g_pokteVillageVoiceClipsHigh, sizeof(g_pokteVillageVoiceClipsHigh)},
    {"DAT/ST2502T.BIN", (void *)&g_pokteVillageWalkRoute0, sizeof(g_pokteVillageWalkRoute0)},
    {"DAT/ST2502T.BIN", (void *)&g_pokteVillageWalkRoute1, sizeof(g_pokteVillageWalkRoute1)},
    {"DAT/ST2502T.BIN", (void *)&g_pokteVillageWalkRoute2, sizeof(g_pokteVillageWalkRoute2)},
    {"DAT/ST2502T.BIN", (void *)&g_pokteVillageWalkRoute3, sizeof(g_pokteVillageWalkRoute3)},
    {"DAT/ST2502T.BIN", (void *)&g_pokteVillageWalkRoutes, sizeof(g_pokteVillageWalkRoutes)},
    {"DAT/ST2502T.BIN", (void *)&g_pokteWreckedSpots, sizeof(g_pokteWreckedSpots)},
    {"DAT/ST25T.BIN", (void *)&g_pokteDamageFlags, sizeof(g_pokteDamageFlags)},
    {"DAT/ST25T.BIN", (void *)&g_pokteDamagedSpots, sizeof(g_pokteDamagedSpots)},
    {"DAT/ST25T.BIN", (void *)&g_pokteSpot1RepairedFlags, sizeof(g_pokteSpot1RepairedFlags)},
    {"DAT/ST25T.BIN", (void *)&g_pokteVillageActorTypes, sizeof(g_pokteVillageActorTypes)},
    {"DAT/ST25T.BIN", (void *)&g_pokteVillageArea0Doors, sizeof(g_pokteVillageArea0Doors)},
    {"DAT/ST25T.BIN", (void *)&g_pokteVillageArea0Entities, sizeof(g_pokteVillageArea0Entities)},
    {"DAT/ST25T.BIN", (void *)&g_pokteVillageArea1Doors, sizeof(g_pokteVillageArea1Doors)},
    {"DAT/ST25T.BIN", (void *)&g_pokteVillageArea1Entities, sizeof(g_pokteVillageArea1Entities)},
    {"DAT/ST25T.BIN", (void *)&g_pokteVillageArea1Story4To7Spawn, sizeof(g_pokteVillageArea1Story4To7Spawn)},
    {"DAT/ST25T.BIN", (void *)&g_pokteVillageArea2Doors, sizeof(g_pokteVillageArea2Doors)},
    {"DAT/ST25T.BIN", (void *)&g_pokteVillageArea2Entities, sizeof(g_pokteVillageArea2Entities)},
    {"DAT/ST25T.BIN", (void *)&g_pokteVillageArea2Story4To7Spawn, sizeof(g_pokteVillageArea2Story4To7Spawn)},
    {"DAT/ST25T.BIN", (void *)&g_pokteVillageArea3Doors, sizeof(g_pokteVillageArea3Doors)},
    {"DAT/ST25T.BIN", (void *)&g_pokteVillageArea3Entities, sizeof(g_pokteVillageArea3Entities)},
    {"DAT/ST25T.BIN", (void *)&g_pokteVillageArea3Story4To7Spawn, sizeof(g_pokteVillageArea3Story4To7Spawn)},
    {"DAT/ST25T.BIN", (void *)&g_pokteVillageArea4Doors, sizeof(g_pokteVillageArea4Doors)},
    {"DAT/ST25T.BIN", (void *)&g_pokteVillageArea4Entities, sizeof(g_pokteVillageArea4Entities)},
    {"DAT/ST25T.BIN", (void *)&g_pokteVillageArea4Story4To7Spawn, sizeof(g_pokteVillageArea4Story4To7Spawn)},
    {"DAT/ST25T.BIN", (void *)&g_pokteVillageArea5Entities, sizeof(g_pokteVillageArea5Entities)},
    {"DAT/ST25T.BIN", (void *)&g_pokteVillageArea5NoDoors, sizeof(g_pokteVillageArea5NoDoors)},
    {"DAT/ST25T.BIN", (void *)&g_pokteVillageArea6Entities, sizeof(g_pokteVillageArea6Entities)},
    {"DAT/ST25T.BIN", (void *)&g_pokteVillageArea6NoDoors, sizeof(g_pokteVillageArea6NoDoors)},
    {"DAT/ST25T.BIN", (void *)&g_pokteVillageAreaCameras, sizeof(g_pokteVillageAreaCameras)},
    {"DAT/ST25T.BIN", (void *)&g_pokteVillageAreaDoors, sizeof(g_pokteVillageAreaDoors)},
    {"DAT/ST25T.BIN", (void *)&g_pokteVillageAreaDrawSettings, sizeof(g_pokteVillageAreaDrawSettings)},
    {"DAT/ST25T.BIN", (void *)&g_pokteVillageAreaEntities, sizeof(g_pokteVillageAreaEntities)},
    {"DAT/ST25T.BIN", (void *)&g_pokteVillageAreaFogLevels, sizeof(g_pokteVillageAreaFogLevels)},
    {"DAT/ST25T.BIN", (void *)&g_pokteVillageAreas0And6Sky, sizeof(g_pokteVillageAreas0And6Sky)},
    {"DAT/ST25T.BIN", (void *)&g_pokteVillageAreas0To6SpawnTriggers, sizeof(g_pokteVillageAreas0To6SpawnTriggers)},
    {"DAT/ST25T.BIN", (void *)&g_pokteVillageAutoNavAreas, sizeof(g_pokteVillageAutoNavAreas)},
    {"DAT/ST25T.BIN", (void *)&g_pokteVillageAutoNavExits, sizeof(g_pokteVillageAutoNavExits)},
    {"DAT/ST25T.BIN", (void *)&g_pokteVillageBackdrops, sizeof(g_pokteVillageBackdrops)},
    {"DAT/ST25T.BIN", (void *)&g_pokteVillageBackgroundLayers, sizeof(g_pokteVillageBackgroundLayers)},
    {"DAT/ST25T.BIN", (void *)&g_pokteVillageBonneDracheSubtypes, sizeof(g_pokteVillageBonneDracheSubtypes)},
    {"DAT/ST25T.BIN", (void *)&g_pokteVillageEventScenes, sizeof(g_pokteVillageEventScenes)},
    {"DAT/ST25T.BIN", (void *)&g_pokteVillageExaminableObject, sizeof(g_pokteVillageExaminableObject)},
    {"DAT/ST25T.BIN", (void *)&g_pokteVillageExaminableObjectSubtypes, sizeof(g_pokteVillageExaminableObjectSubtypes)},
    {"DAT/ST25T.BIN", (void *)&g_pokteVillageJagdKrabbe, sizeof(g_pokteVillageJagdKrabbe)},
    {"DAT/ST25T.BIN", (void *)&g_pokteVillageJagdKrabbeSubtypes, sizeof(g_pokteVillageJagdKrabbeSubtypes)},
    {"DAT/ST25T.BIN", (void *)&g_pokteVillageMapTileTextures, sizeof(g_pokteVillageMapTileTextures)},
    {"DAT/ST25T.BIN", (void *)&g_pokteVillageModelTypes, sizeof(g_pokteVillageModelTypes)},
    {"DAT/ST25T.BIN", (void *)&g_pokteVillageObjectTypes, sizeof(g_pokteVillageObjectTypes)},
    {"DAT/ST25T.BIN", (void *)&g_pokteVillageSmallTypes, sizeof(g_pokteVillageSmallTypes)},
    {"DAT/ST25T.BIN", (void *)&g_pokteVillageSpawnGroup0, sizeof(g_pokteVillageSpawnGroup0)},
    {"DAT/ST25T.BIN", (void *)&g_pokteVillageSpawnGroups, sizeof(g_pokteVillageSpawnGroups)},
    {"DAT/ST25T.BIN", (void *)&g_pokteVillageSpawnTriggers, sizeof(g_pokteVillageSpawnTriggers)},
    {"DAT/ST25T.BIN", (void *)&g_pokteVillageSpot1Villager, sizeof(g_pokteVillageSpot1Villager)},
    {"DAT/ST25T.BIN", (void *)&g_pokteVillageStageAreaEvents, sizeof(g_pokteVillageStageAreaEvents)},
    {"DAT/ST25T.BIN", (void *)&g_pokteVillageTownspersonSubtypes, sizeof(g_pokteVillageTownspersonSubtypes)},
    {"DAT/ST25T.BIN", (void *)&g_pokteVillageTronSubtypes, sizeof(g_pokteVillageTronSubtypes)},
    {"DAT/ST25T.BIN", (void *)&g_pokteVillageUnitTypes, sizeof(g_pokteVillageUnitTypes)},
    {"DAT/ST25T.BIN", (void *)&g_pokteVillageVillagers, sizeof(g_pokteVillageVillagers)},
    {"DAT/ST25T.BIN", (void *)&g_pokteVillageVoiceClips, sizeof(g_pokteVillageVoiceClips)},
    {"DAT/ST25T.BIN", (void *)&g_pokteVillageVoiceClipsHigh, sizeof(g_pokteVillageVoiceClipsHigh)},
    {"DAT/ST25T.BIN", (void *)&g_pokteVillageWalkRoute0, sizeof(g_pokteVillageWalkRoute0)},
    {"DAT/ST25T.BIN", (void *)&g_pokteVillageWalkRoute1, sizeof(g_pokteVillageWalkRoute1)},
    {"DAT/ST25T.BIN", (void *)&g_pokteVillageWalkRoute2, sizeof(g_pokteVillageWalkRoute2)},
    {"DAT/ST25T.BIN", (void *)&g_pokteVillageWalkRoute3, sizeof(g_pokteVillageWalkRoute3)},
    {"DAT/ST25T.BIN", (void *)&g_pokteVillageWalkRoutes, sizeof(g_pokteVillageWalkRoutes)},
    {"DAT/ST25T.BIN", (void *)&g_pokteWreckedSpots, sizeof(g_pokteWreckedSpots)},
    {0},
};
