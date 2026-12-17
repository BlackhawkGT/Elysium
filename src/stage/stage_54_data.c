#include "area_signal.h"
#include "background_layer_data.h"
#include "entity.h"
#include "game_functions.h"
#include "game_globals.h"
#include "handler_tables.h"
#include "scene_effect_state_runners.h"
#include "stage_tables.h"
#include "state_tables.h"

#include "player.h"
#include "entity_spawn.h"
#include "area_camera.h"
#include "map_render_settings.h"
#include "scalar_types.h"
#include "main_disc.h"

void UpdateRoll_Ending(Actor *self);
void UpdateTron_Ending(Actor *self);
void UpdateServbot_Ending(Actor *self);
void UpdateBluecher_Ending(Actor *self);
void UpdateBarrell_Ending(Actor *self);
void UpdateData_Ending(Actor *self);
void UpdateTeisel_Ending(Actor *self);
void UpdateEndingBird(Actor *self);
void UpdateRocket(Actor *self);
void UpdateRisingSmoke(Model *self);
void UpdatePaperAirplane(Model *self);

/* 0x800F10C0 */
ActorFunc g_stage54RollSubtypes[] = {
    UpdateRoll_Ending,
};

/* 0x800F10C4 */
ActorFunc g_stage54TronSubtypes[] = {
    UpdateTron_Ending,
};

/* 0x800F10C8 */
ActorFunc g_stage54ServbotSubtypes[] = {
    UpdateServbot_Ending,
};

/* 0x800F10CC */
ActorFunc g_stage54BluecherSubtypes[] = {
    UpdateBluecher_Ending,
};

/* 0x800F10D0 */
ActorFunc g_stage54BarrellSubtypes[] = {
    UpdateBarrell_Ending,
};

/* 0x800F10D4 */
ActorFunc g_stage54DataSubtypes[] = {
    UpdateData_Ending,
};

/* 0x800F10D8 */
ActorFunc g_stage54TeiselSubtypes[] = {
    UpdateTeisel_Ending,
};

/* 0x800F10DC */
ActorFunc g_stage54EndingBirdSubtypes[] = {
    UpdateEndingBird,
};

/* 0x800F10E0 */
ActorFunc g_stage54RocketSubtypes[] = {
    UpdateRocket,
};

/* 0x800F1328 */
ModelFunc g_stage54RisingSmokeSubtypes[] = {
    UpdateRisingSmoke,
};

/* 0x800F132C */
ModelFunc g_stage54PaperAirplaneSubtypes[] = {
    UpdatePaperAirplane,
};

/* 0x800F1514 */
UnitFunc g_stage54UnitTypes[] = {
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, UpdateCutsceneLightEffect,
    0, 0, 0, 0, 0, 0,
};

extern ModelFunc g_stage54ModelType67Subtypes[];

/* 0x800F10BC */
/* Unused actor type 0 has one null subtype. */
ActorFunc g_stage54EmptyActorSubtypes[1] = { 0 };

/* 0x800F10E4 */
ActorFunc *g_stage54ActorTypes[144] = {
    /* 0x00 */ g_stage54EmptyActorSubtypes,
    0,
    g_stage54RollSubtypes,
    0,
    0,
    0,
    0,
    0,
    /* 0x08 */ 0,
    g_stage54TronSubtypes,
    0,
    g_stage54ServbotSubtypes,
    0,
    0,
    0,
    0,
    /* 0x10 */ 0,
    0,
    0,
    0,
    0,
    0,
    g_stage54BluecherSubtypes,
    0,
    /* 0x18 */ 0,
    0,
    g_stage54BarrellSubtypes,
    0,
    0,
    0,
    0,
    0,
    /* 0x20 */ 0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    /* 0x28 */ 0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    /* 0x30 */ 0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    /* 0x38 */ 0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    /* 0x40 */ 0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    /* 0x48 */ 0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    /* 0x50 */ 0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    /* 0x58 */ 0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    /* 0x60 */ 0,
    0,
    0,
    g_stage54DataSubtypes,
    0,
    0,
    0,
    0,
    /* 0x68 */ 0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    /* 0x70 */ 0,
    0,
    g_stage54TeiselSubtypes,
    0,
    0,
    0,
    0,
    0,
    /* 0x78 */ 0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    /* 0x80 */ 0,
    0,
    0,
    0,
    g_stage54EndingBirdSubtypes,
    g_stage54RocketSubtypes,
    0,
    0,
    /* 0x88 */ 0,
    0,
    0,
    0,
    0,
    0,
    0,
    0
};

/* 0x800F1324 */
/* Unused model type 0 has one null subtype. */
ModelFunc g_stage54EmptyModelSubtypes[1] = { 0 };

/* 0x800F1334 */
ModelFunc *g_stage54ModelTypes[104] = {
    /* 0x00 */ g_stage54EmptyModelSubtypes,
    0,
    0,
    g_stage54RisingSmokeSubtypes,
    0,
    0,
    0,
    0,
    /* 0x08 */ 0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    /* 0x10 */ 0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    /* 0x18 */ 0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    /* 0x20 */ 0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    /* 0x28 */ 0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    /* 0x30 */ 0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    /* 0x38 */ 0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    /* 0x40 */ 0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    /* 0x48 */ 0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    /* 0x50 */ 0,
    g_stage54PaperAirplaneSubtypes,
    0,
    0,
    0,
    0,
    0,
    0,
    /* 0x58 */ 0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    /* 0x60 */ 0,
    0,
    0,
    0,
    0,
    0,
    0,
    g_stage54ModelType67Subtypes
};

/* 0x800F17F4 */
GroupSpawn g_stage54SpawnGroup0[1] = {
    { LIST_END },
};

/* 0x800F180C */
GroupSpawn *g_stage54SpawnGroups[1] = { g_stage54SpawnGroup0 };

/* 0x800F1810 */
SpawnTrigger g_stage54Area0SpawnTriggers[2] = {
    { 0, 0, 0, 0, -1, 1, 5, 4 },
    { LIST_END },
};

/* 0x800F1820 */
SpawnTrigger *g_stage54SpawnTriggers[3] = {
    g_stage54Area0SpawnTriggers,
    g_stage54Area0SpawnTriggers,
    g_stage54Area0SpawnTriggers,
};

void UpdateRocketExhaust(Model *self);

/* 0x800F1330 */
ModelFunc g_stage54ModelType67Subtypes[] = {
    UpdateRocketExhaust,
};

extern BackgroundLayer80x48 g_stage54Layer0;

/* 0x800F60F0 */
BackgroundLayerSettings *g_stage54Layers[16] = {
    &g_stage54Layer0.settings, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
};

/* 0x800F15D4 */
BackgroundLayerSettings **g_stage54BackgroundLayers[3] = { g_stage54Layers, g_stage54Layers, g_stage54Layers };

/* 0x800F182C */
AreaDoor g_stage54Area0Doors[1] = {
    { LIST_END },
};

/* 0x800F1844 */
AreaDoor g_stage54Area1Doors[1] = {
    { LIST_END },
};

/* 0x800F185C */
AreaDoor g_stage54Area2Doors[1] = {
    { LIST_END },
};

/* 0x800F1874 */
AreaDoor *g_stage54AreaDoors[3] = { g_stage54Area0Doors, g_stage54Area1Doors, g_stage54Area2Doors };

/* 0x800F1880 */
EventSceneStepFunc g_stage54EventScenes[16] = { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 };

/* 0x800F18E4 */
MapTileTextures g_stage54MapTileTextures = {
    { { 0xE0, 0x00, 0xFF, 0x00 }, { 0x20, 0x20, 0x3F, 0x20 }, { 0x40, 0x20, 0x5F, 0x20 }, { 0x60, 0x20, 0x7F, 0x20 },
      { 0x80, 0x20, 0x9F, 0x20 }, { 0xE0, 0x20, 0xFF, 0x20 }, { 0xC0, 0x20, 0xDF, 0x20 }, { 0xA0, 0x40, 0xBF, 0x40 },
      { 0x80, 0x40, 0x9F, 0x40 }, { 0x20, 0x80, 0x3F, 0x80 }, { 0x40, 0x60, 0x5F, 0x60 }, { 0x60, 0x60, 0x7F, 0x60 },
      { 0xE0, 0x60, 0xFF, 0x60 }, { 0xC0, 0x60, 0xDF, 0x60 }, { 0xC0, 0x40, 0xDF, 0x40 }, { 0xE0, 0x40, 0xFF, 0x40 },
      { 0x40, 0xA0, 0x5F, 0xA0 }, { 0xA0, 0xA0, 0xBF, 0xA0 }, { 0x40, 0x80, 0x5F, 0x80 }, { 0x60, 0x80, 0x7F, 0x80 },
      { 0xC0, 0x80, 0xDF, 0x80 }, { 0xE0, 0x80, 0xFF, 0x80 }, { 0x20, 0xE0, 0x3F, 0xE0 }, { 0x40, 0xE0, 0x5F, 0xE0 },
      { 0x60, 0xE0, 0x7F, 0xE0 }, { 0x80, 0xE0, 0x9F, 0xE0 }, { 0xA0, 0xE0, 0xBF, 0xE0 }, { 0xC0, 0xE0, 0xDF, 0xE0 },
      { 0xE0, 0xE0, 0xFF, 0xE0 }, { 0xC0, 0xA0, 0xDF, 0xA0 }, { 0xE0, 0xA0, 0xFF, 0xA0 }, { 0xE0, 0x80, 0xFF, 0x80 } },
    { { 0x00, 0x88, 0x08, 0x80 }, { 0x01, 0x02, 0x00, 0x08 }, { 0x06, 0x03, 0x04, 0x05 }, { 0x05, 0x00, 0x00, 0x08 },
      { 0x06, 0x46, 0x86, 0xC6 }, { 0x00, 0x88, 0x82, 0x81 }, { 0x0D, 0x4D, 0xCD, 0x8D }, { 0x11, 0x20, 0x12, 0x13 },
      { 0x10, 0x10, 0x11, 0x20 }, { 0x11, 0x20, 0x20, 0x11 }, { 0x00, 0x18, 0x18, 0x19 }, { 0x19, 0x11, 0x20, 0x11 },
      { 0x1C, 0x1D, 0x1D, 0x00 }, { 0x20, 0x11, 0x11, 0x1C }, { 0x19, 0x11, 0x12, 0x13 }, { 0x11, 0x59, 0x12, 0x13 },
      { 0x00, 0x18, 0x28, 0x29 }, { 0x58, 0x08, 0x2B, 0x2C }, { 0x82, 0x81, 0x01, 0x02 }, { 0x82, 0xC5, 0x01, 0x05 },
      { 0x22, 0x22, 0x22, 0x23 }, { 0x22, 0x24, 0x22, 0x23 }, { 0x11, 0x11, 0x33, 0x33 }, { 0x34, 0x34, 0x35, 0x35 },
      { 0x11, 0x11, 0x11, 0x30 }, { 0x30, 0x31, 0x31, 0x32 }, { 0x32, 0x35, 0x35, 0x35 }, { 0x35, 0x38, 0x35, 0x35 },
      { 0x11, 0x11, 0x36, 0x11 }, { 0x37, 0x36, 0x38, 0x37 }, { 0x35, 0x35, 0x35, 0x35 }, { 0x27, 0x27, 0x27, 0x67 } }
};

/* clang-format off */
/* 0x800F24D0 */
BackgroundLayer80x48 g_stage54Layer0 = {
    { 0x03, 0, 80, 48, 0x18, 0x1200, 0, 0, 576, 0x06808080, 0x00, 4, { 0, 0, 0, 0, 0 } },
    {
        {
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800)
        },
        {
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800)
        },
        {
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_TILE(0x00, 0x60, 0x7800), BG_TILE(0x20, 0x60, 0x7800),
        BG_TILE(0x40, 0x60, 0x7800), BG_TILE(0x60, 0x60, 0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800)
        },
        {
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_TILE(0x80, 0x60, 0x7800), BG_TILE(0xA0, 0x60, 0x7800),
        BG_TILE(0xC0, 0x60, 0x7800), BG_TILE(0xE0, 0x60, 0x7800), BG_TILE(0xE0, 0x40, 0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800)
        },
        {
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800)
        },
        {
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800)
        },
        {
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_TILE(0x20, 0x00, 0x7800), BG_TILE(0x40, 0x00, 0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800)
        },
        {
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_TILE(0x20, 0x20, 0x7800), BG_TILE(0xC0, 0x00, 0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800)
        },
        {
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800)
        },
        {
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_TILE(0x00, 0x60, 0x7800), BG_TILE(0x20, 0x60, 0x7800),
        BG_TILE(0x40, 0x60, 0x7800), BG_TILE(0x60, 0x60, 0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800)
        },
        {
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_TILE(0x00, 0x60, 0x7800),
        BG_TILE(0x20, 0x60, 0x7800), BG_TILE(0x40, 0x60, 0x7800), BG_TILE(0x60, 0x60, 0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_TILE(0x80, 0x60, 0x7800), BG_TILE(0xA0, 0x60, 0x7800),
        BG_TILE(0xC0, 0x60, 0x7800), BG_TILE(0xE0, 0x60, 0x7800), BG_TILE(0xE0, 0x40, 0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_TILE(0x00, 0x60, 0x7800), BG_TILE(0x20, 0x60, 0x7800),
        BG_TILE(0x40, 0x60, 0x7800), BG_TILE(0x60, 0x60, 0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_TILE(0x00, 0x60, 0x7800), BG_TILE(0x20, 0x60, 0x7800),
        BG_TILE(0x40, 0x60, 0x7800), BG_TILE(0x60, 0x60, 0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800)
        },
        {
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_TILE(0x80, 0x60, 0x7800),
        BG_TILE(0xA0, 0x60, 0x7800), BG_TILE(0xC0, 0x60, 0x7800), BG_TILE(0xE0, 0x60, 0x7800),
        BG_TILE(0xE0, 0x40, 0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_TILE(0x80, 0x60, 0x7800), BG_TILE(0xA0, 0x60, 0x7800),
        BG_TILE(0xC0, 0x60, 0x7800), BG_TILE(0xE0, 0x60, 0x7800), BG_TILE(0xE0, 0x40, 0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_TILE(0x00, 0x60, 0x7800), BG_TILE(0x20, 0x60, 0x7800), BG_TILE(0x40, 0x60, 0x7800),
        BG_TILE(0x60, 0x60, 0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_TILE(0x80, 0x60, 0x7800), BG_TILE(0xA0, 0x60, 0x7800),
        BG_TILE(0xC0, 0x60, 0x7800), BG_TILE(0xE0, 0x60, 0x7800), BG_TILE(0xE0, 0x40, 0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800)
        },
        {
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_TILE(0x80, 0x60, 0x7800), BG_TILE(0xA0, 0x60, 0x7800), BG_TILE(0xC0, 0x60, 0x7800),
        BG_TILE(0xE0, 0x60, 0x7800), BG_TILE(0xE0, 0x40, 0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800)
        },
        {
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_TILE(0x00, 0x60, 0x7800), BG_TILE(0x20, 0x60, 0x7800),
        BG_TILE(0x40, 0x60, 0x7800), BG_TILE(0x60, 0x60, 0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_TILE(0x00, 0x60, 0x7800), BG_TILE(0x20, 0x60, 0x7800), BG_TILE(0x40, 0x60, 0x7800),
        BG_TILE(0x60, 0x60, 0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800)
        },
        {
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_TILE(0x80, 0x60, 0x7800), BG_TILE(0xA0, 0x60, 0x7800),
        BG_TILE(0xC0, 0x60, 0x7800), BG_TILE(0xE0, 0x60, 0x7800), BG_TILE(0xE0, 0x40, 0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_TILE(0x80, 0x60, 0x7800), BG_TILE(0xA0, 0x60, 0x7800), BG_TILE(0xC0, 0x60, 0x7800),
        BG_TILE(0xE0, 0x60, 0x7800), BG_TILE(0xE0, 0x40, 0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800)
        },
        {
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800)
        },
        {
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800)
        },
        {
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_TILE(0x00, 0x60, 0x7800),
        BG_TILE(0x20, 0x60, 0x7800), BG_TILE(0x40, 0x60, 0x7800), BG_TILE(0x60, 0x60, 0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800)
        },
        {
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_TILE(0x80, 0x60, 0x7800),
        BG_TILE(0xA0, 0x60, 0x7800), BG_TILE(0xC0, 0x60, 0x7800), BG_TILE(0xE0, 0x60, 0x7800),
        BG_TILE(0xE0, 0x40, 0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800)
        },
        {
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800)
        },
        {
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_TILE(0x60, 0x00, 0x7800), BG_TILE(0x80, 0x00, 0x7800), BG_TILE(0xA0, 0x00, 0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_TILE(0x60, 0x00, 0x7800), BG_TILE(0x80, 0x00, 0x7800),
        BG_TILE(0xA0, 0x00, 0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_TILE(0x60, 0x00, 0x7800),
        BG_TILE(0x80, 0x00, 0x7800), BG_TILE(0xA0, 0x00, 0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_TILE(0x60, 0x00, 0x7800), BG_TILE(0x80, 0x00, 0x7800),
        BG_TILE(0xA0, 0x00, 0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_TILE(0x60, 0x00, 0x7800),
        BG_TILE(0x80, 0x00, 0x7800), BG_TILE(0xA0, 0x00, 0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_TILE(0x60, 0x00, 0x7800), BG_TILE(0x80, 0x00, 0x7800), BG_TILE(0xA0, 0x00, 0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_TILE(0x60, 0x00, 0x7800),
        BG_TILE(0x80, 0x00, 0x7800), BG_TILE(0xA0, 0x00, 0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_TILE(0x60, 0x00, 0x7800), BG_TILE(0x80, 0x00, 0x7800), BG_TILE(0xA0, 0x00, 0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_TILE(0x60, 0x00, 0x7800), BG_TILE(0x80, 0x00, 0x7800),
        BG_TILE(0xA0, 0x00, 0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_TILE(0x60, 0x00, 0x7800),
        BG_TILE(0x80, 0x00, 0x7800), BG_TILE(0xA0, 0x00, 0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_TILE(0x60, 0x00, 0x7800), BG_TILE(0x80, 0x00, 0x7800),
        BG_TILE(0xA0, 0x00, 0x7800), BG_NO_TILE(0x7800)
        },
        {
        BG_TILE(0x00, 0x20, 0x7800), BG_NO_TILE(0x7800), BG_TILE(0x40, 0x20, 0x7800),
        BG_TILE(0x60, 0x20, 0x7800), BG_TILE(0x80, 0x20, 0x7800), BG_TILE(0xA0, 0x20, 0x7800),
        BG_TILE(0xC0, 0x20, 0x7800), BG_TILE(0x00, 0x20, 0x7800), BG_NO_TILE(0x7800),
        BG_TILE(0x40, 0x20, 0x7800), BG_TILE(0x60, 0x20, 0x7800), BG_TILE(0x80, 0x20, 0x7800),
        BG_TILE(0xA0, 0x20, 0x7800), BG_TILE(0xC0, 0x20, 0x7800), BG_TILE(0x00, 0x20, 0x7800),
        BG_NO_TILE(0x7800), BG_TILE(0x40, 0x20, 0x7800), BG_TILE(0x60, 0x20, 0x7800),
        BG_TILE(0x80, 0x20, 0x7800), BG_TILE(0xA0, 0x20, 0x7800), BG_TILE(0xC0, 0x20, 0x7800),
        BG_TILE(0x00, 0x20, 0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_TILE(0x40, 0x20, 0x7800), BG_TILE(0x60, 0x20, 0x7800), BG_TILE(0x80, 0x20, 0x7800),
        BG_TILE(0xA0, 0x20, 0x7800), BG_TILE(0xC0, 0x20, 0x7800), BG_TILE(0x00, 0x20, 0x7800),
        BG_NO_TILE(0x7800), BG_TILE(0x40, 0x20, 0x7800), BG_TILE(0x60, 0x20, 0x7800),
        BG_TILE(0x80, 0x20, 0x7800), BG_TILE(0xA0, 0x20, 0x7800), BG_TILE(0xC0, 0x20, 0x7800),
        BG_TILE(0x00, 0x20, 0x7800), BG_NO_TILE(0x7800), BG_TILE(0x40, 0x20, 0x7800),
        BG_TILE(0x60, 0x20, 0x7800), BG_TILE(0x80, 0x20, 0x7800), BG_TILE(0xA0, 0x20, 0x7800),
        BG_TILE(0xC0, 0x20, 0x7800), BG_TILE(0x00, 0x20, 0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_TILE(0x40, 0x20, 0x7800), BG_TILE(0x60, 0x20, 0x7800),
        BG_TILE(0x80, 0x20, 0x7800), BG_TILE(0xA0, 0x20, 0x7800), BG_TILE(0xC0, 0x20, 0x7800),
        BG_TILE(0x00, 0x20, 0x7800), BG_NO_TILE(0x7800), BG_TILE(0x40, 0x20, 0x7800),
        BG_TILE(0x60, 0x20, 0x7800), BG_TILE(0x80, 0x20, 0x7800), BG_TILE(0xA0, 0x20, 0x7800),
        BG_TILE(0xC0, 0x20, 0x7800), BG_TILE(0x00, 0x20, 0x7800), BG_NO_TILE(0x7800),
        BG_TILE(0x40, 0x20, 0x7800), BG_TILE(0x60, 0x20, 0x7800), BG_TILE(0x80, 0x20, 0x7800),
        BG_TILE(0xA0, 0x20, 0x7800), BG_TILE(0xC0, 0x20, 0x7800), BG_TILE(0x00, 0x20, 0x7800),
        BG_NO_TILE(0x7800), BG_TILE(0x40, 0x20, 0x7800), BG_TILE(0x60, 0x20, 0x7800),
        BG_TILE(0x80, 0x20, 0x7800), BG_TILE(0xA0, 0x20, 0x7800), BG_TILE(0xC0, 0x20, 0x7800),
        BG_TILE(0x00, 0x20, 0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_TILE(0x40, 0x20, 0x7800), BG_TILE(0x60, 0x20, 0x7800), BG_TILE(0x80, 0x20, 0x7800),
        BG_TILE(0xA0, 0x20, 0x7800), BG_TILE(0xC0, 0x20, 0x7800)
        },
        {
        BG_TILE(0x00, 0x40, 0x7800), BG_TILE(0x20, 0x40, 0x7800), BG_TILE(0x40, 0x40, 0x7800),
        BG_TILE(0x60, 0x40, 0x7800), BG_TILE(0x80, 0x40, 0x7800), BG_TILE(0xA0, 0x40, 0x7800),
        BG_TILE(0xC0, 0x40, 0x7800), BG_TILE(0x00, 0x40, 0x7800), BG_TILE(0x20, 0x40, 0x7800),
        BG_TILE(0x40, 0x40, 0x7800), BG_TILE(0x60, 0x40, 0x7800), BG_TILE(0x80, 0x40, 0x7800),
        BG_TILE(0xA0, 0x40, 0x7800), BG_TILE(0xC0, 0x40, 0x7800), BG_TILE(0x00, 0x40, 0x7800),
        BG_TILE(0x20, 0x40, 0x7800), BG_TILE(0x40, 0x40, 0x7800), BG_TILE(0x60, 0x40, 0x7800),
        BG_TILE(0x80, 0x40, 0x7800), BG_TILE(0xA0, 0x40, 0x7800), BG_TILE(0xC0, 0x40, 0x7800),
        BG_TILE(0x00, 0x40, 0x7800), BG_TILE(0x20, 0x40, 0x7800), BG_TILE(0x20, 0x40, 0x7800),
        BG_TILE(0x40, 0x40, 0x7800), BG_TILE(0x60, 0x40, 0x7800), BG_TILE(0x80, 0x40, 0x7800),
        BG_TILE(0xA0, 0x40, 0x7800), BG_TILE(0xC0, 0x40, 0x7800), BG_TILE(0x00, 0x40, 0x7800),
        BG_TILE(0x20, 0x40, 0x7800), BG_TILE(0x40, 0x40, 0x7800), BG_TILE(0x60, 0x40, 0x7800),
        BG_TILE(0x80, 0x40, 0x7800), BG_TILE(0xA0, 0x40, 0x7800), BG_TILE(0xC0, 0x40, 0x7800),
        BG_TILE(0x00, 0x40, 0x7800), BG_TILE(0x20, 0x40, 0x7800), BG_TILE(0x40, 0x40, 0x7800),
        BG_TILE(0x60, 0x40, 0x7800), BG_TILE(0x80, 0x40, 0x7800), BG_TILE(0xA0, 0x40, 0x7800),
        BG_TILE(0xC0, 0x40, 0x7800), BG_TILE(0x00, 0x40, 0x7800), BG_TILE(0x20, 0x40, 0x7800),
        BG_TILE(0x20, 0x40, 0x7800), BG_TILE(0x40, 0x40, 0x7800), BG_TILE(0x60, 0x40, 0x7800),
        BG_TILE(0x80, 0x40, 0x7800), BG_TILE(0xA0, 0x40, 0x7800), BG_TILE(0xC0, 0x40, 0x7800),
        BG_TILE(0x00, 0x40, 0x7800), BG_TILE(0x20, 0x40, 0x7800), BG_TILE(0x40, 0x40, 0x7800),
        BG_TILE(0x60, 0x40, 0x7800), BG_TILE(0x80, 0x40, 0x7800), BG_TILE(0xA0, 0x40, 0x7800),
        BG_TILE(0xC0, 0x40, 0x7800), BG_TILE(0x00, 0x40, 0x7800), BG_TILE(0x20, 0x40, 0x7800),
        BG_TILE(0x40, 0x40, 0x7800), BG_TILE(0x60, 0x40, 0x7800), BG_TILE(0x80, 0x40, 0x7800),
        BG_TILE(0xA0, 0x40, 0x7800), BG_TILE(0xC0, 0x40, 0x7800), BG_TILE(0x00, 0x40, 0x7800),
        BG_TILE(0x20, 0x40, 0x7800), BG_TILE(0x40, 0x40, 0x7800), BG_TILE(0x60, 0x40, 0x7800),
        BG_TILE(0x80, 0x40, 0x7800), BG_TILE(0xA0, 0x40, 0x7800), BG_TILE(0xC0, 0x40, 0x7800),
        BG_TILE(0x00, 0x40, 0x7800), BG_TILE(0x20, 0x40, 0x7800), BG_TILE(0x20, 0x40, 0x7800),
        BG_TILE(0x40, 0x40, 0x7800), BG_TILE(0x60, 0x40, 0x7800), BG_TILE(0x80, 0x40, 0x7800),
        BG_TILE(0xA0, 0x40, 0x7800), BG_TILE(0xC0, 0x40, 0x7800)
        },
        {
        BG_TILE(0xE0, 0x00, 0x7800), BG_TILE(0xE0, 0x00, 0x7800), BG_TILE(0xE0, 0x00, 0x7800),
        BG_TILE(0xE0, 0x00, 0x7800), BG_TILE(0xE0, 0x00, 0x7800), BG_TILE(0xE0, 0x00, 0x7800),
        BG_TILE(0xE0, 0x00, 0x7800), BG_TILE(0xE0, 0x00, 0x7800), BG_TILE(0xE0, 0x00, 0x7800),
        BG_TILE(0xE0, 0x00, 0x7800), BG_TILE(0xE0, 0x00, 0x7800), BG_TILE(0xE0, 0x00, 0x7800),
        BG_TILE(0xE0, 0x00, 0x7800), BG_TILE(0xE0, 0x00, 0x7800), BG_TILE(0xE0, 0x00, 0x7800),
        BG_TILE(0xE0, 0x00, 0x7800), BG_TILE(0xE0, 0x00, 0x7800), BG_TILE(0xE0, 0x00, 0x7800),
        BG_TILE(0xE0, 0x00, 0x7800), BG_TILE(0xE0, 0x00, 0x7800), BG_TILE(0xE0, 0x00, 0x7800),
        BG_TILE(0xE0, 0x00, 0x7800), BG_TILE(0xE0, 0x00, 0x7800), BG_TILE(0xE0, 0x00, 0x7800),
        BG_TILE(0xE0, 0x00, 0x7800), BG_TILE(0xE0, 0x00, 0x7800), BG_TILE(0xE0, 0x00, 0x7800),
        BG_TILE(0xE0, 0x00, 0x7800), BG_TILE(0xE0, 0x00, 0x7800), BG_TILE(0xE0, 0x00, 0x7800),
        BG_TILE(0xE0, 0x00, 0x7800), BG_TILE(0xE0, 0x00, 0x7800), BG_TILE(0xE0, 0x00, 0x7800),
        BG_TILE(0xE0, 0x00, 0x7800), BG_TILE(0xE0, 0x00, 0x7800), BG_TILE(0xE0, 0x00, 0x7800),
        BG_TILE(0xE0, 0x00, 0x7800), BG_TILE(0xE0, 0x00, 0x7800), BG_TILE(0xE0, 0x00, 0x7800),
        BG_TILE(0xE0, 0x00, 0x7800), BG_TILE(0xE0, 0x00, 0x7800), BG_TILE(0xE0, 0x00, 0x7800),
        BG_TILE(0xE0, 0x00, 0x7800), BG_TILE(0xE0, 0x00, 0x7800), BG_TILE(0xE0, 0x00, 0x7800),
        BG_TILE(0xE0, 0x00, 0x7800), BG_TILE(0xE0, 0x00, 0x7800), BG_TILE(0xE0, 0x00, 0x7800),
        BG_TILE(0xE0, 0x00, 0x7800), BG_TILE(0xE0, 0x00, 0x7800), BG_TILE(0xE0, 0x00, 0x7800),
        BG_TILE(0xE0, 0x00, 0x7800), BG_TILE(0xE0, 0x00, 0x7800), BG_TILE(0xE0, 0x00, 0x7800),
        BG_TILE(0xE0, 0x00, 0x7800), BG_TILE(0xE0, 0x00, 0x7800), BG_TILE(0xE0, 0x00, 0x7800),
        BG_TILE(0xE0, 0x00, 0x7800), BG_TILE(0xE0, 0x00, 0x7800), BG_TILE(0xE0, 0x00, 0x7800),
        BG_TILE(0xE0, 0x00, 0x7800), BG_TILE(0xE0, 0x00, 0x7800), BG_TILE(0xE0, 0x00, 0x7800),
        BG_TILE(0xE0, 0x00, 0x7800), BG_TILE(0xE0, 0x00, 0x7800), BG_TILE(0xE0, 0x00, 0x7800),
        BG_TILE(0xE0, 0x00, 0x7800), BG_TILE(0xE0, 0x00, 0x7800), BG_TILE(0xE0, 0x00, 0x7800),
        BG_TILE(0xE0, 0x00, 0x7800), BG_TILE(0xE0, 0x00, 0x7800), BG_TILE(0xE0, 0x00, 0x7800),
        BG_TILE(0xE0, 0x00, 0x7800), BG_TILE(0xE0, 0x00, 0x7800), BG_TILE(0xE0, 0x00, 0x7800),
        BG_TILE(0xE0, 0x00, 0x7800), BG_TILE(0xE0, 0x00, 0x7800), BG_TILE(0xE0, 0x00, 0x7800),
        BG_TILE(0xE0, 0x00, 0x7800), BG_TILE(0xE0, 0x00, 0x7800)
        },
        {
        BG_TILE(0xE0, 0x20, 0x7800), BG_TILE(0xE0, 0x20, 0x7800), BG_TILE(0xE0, 0x20, 0x7800),
        BG_TILE(0xE0, 0x20, 0x7800), BG_TILE(0xE0, 0x20, 0x7800), BG_TILE(0xE0, 0x20, 0x7800),
        BG_TILE(0xE0, 0x20, 0x7800), BG_TILE(0xE0, 0x20, 0x7800), BG_TILE(0xE0, 0x20, 0x7800),
        BG_TILE(0xE0, 0x20, 0x7800), BG_TILE(0xE0, 0x20, 0x7800), BG_TILE(0xE0, 0x20, 0x7800),
        BG_TILE(0xE0, 0x20, 0x7800), BG_TILE(0xE0, 0x20, 0x7800), BG_TILE(0xE0, 0x20, 0x7800),
        BG_TILE(0xE0, 0x20, 0x7800), BG_TILE(0xE0, 0x20, 0x7800), BG_TILE(0xE0, 0x20, 0x7800),
        BG_TILE(0xE0, 0x20, 0x7800), BG_TILE(0xE0, 0x20, 0x7800), BG_TILE(0xE0, 0x20, 0x7800),
        BG_TILE(0xE0, 0x20, 0x7800), BG_TILE(0xE0, 0x20, 0x7800), BG_TILE(0xE0, 0x20, 0x7800),
        BG_TILE(0xE0, 0x20, 0x7800), BG_TILE(0xE0, 0x20, 0x7800), BG_TILE(0xE0, 0x20, 0x7800),
        BG_TILE(0xE0, 0x20, 0x7800), BG_TILE(0xE0, 0x20, 0x7800), BG_TILE(0xE0, 0x20, 0x7800),
        BG_TILE(0xE0, 0x20, 0x7800), BG_TILE(0xE0, 0x20, 0x7800), BG_TILE(0xE0, 0x20, 0x7800),
        BG_TILE(0xE0, 0x20, 0x7800), BG_TILE(0xE0, 0x20, 0x7800), BG_TILE(0xE0, 0x20, 0x7800),
        BG_TILE(0xE0, 0x20, 0x7800), BG_TILE(0xE0, 0x20, 0x7800), BG_TILE(0xE0, 0x20, 0x7800),
        BG_TILE(0xE0, 0x20, 0x7800), BG_TILE(0xE0, 0x20, 0x7800), BG_TILE(0xE0, 0x20, 0x7800),
        BG_TILE(0xE0, 0x20, 0x7800), BG_TILE(0xE0, 0x20, 0x7800), BG_TILE(0xE0, 0x20, 0x7800),
        BG_TILE(0xE0, 0x20, 0x7800), BG_TILE(0xE0, 0x20, 0x7800), BG_TILE(0xE0, 0x20, 0x7800),
        BG_TILE(0xE0, 0x20, 0x7800), BG_TILE(0xE0, 0x20, 0x7800), BG_TILE(0xE0, 0x20, 0x7800),
        BG_TILE(0xE0, 0x20, 0x7800), BG_TILE(0xE0, 0x20, 0x7800), BG_TILE(0xE0, 0x20, 0x7800),
        BG_TILE(0xE0, 0x20, 0x7800), BG_TILE(0xE0, 0x20, 0x7800), BG_TILE(0xE0, 0x20, 0x7800),
        BG_TILE(0xE0, 0x20, 0x7800), BG_TILE(0xE0, 0x20, 0x7800), BG_TILE(0xE0, 0x20, 0x7800),
        BG_TILE(0xE0, 0x20, 0x7800), BG_TILE(0xE0, 0x20, 0x7800), BG_TILE(0xE0, 0x20, 0x7800),
        BG_TILE(0xE0, 0x20, 0x7800), BG_TILE(0xE0, 0x20, 0x7800), BG_TILE(0xE0, 0x20, 0x7800),
        BG_TILE(0xE0, 0x20, 0x7800), BG_TILE(0xE0, 0x20, 0x7800), BG_TILE(0xE0, 0x20, 0x7800),
        BG_TILE(0xE0, 0x20, 0x7800), BG_TILE(0xE0, 0x20, 0x7800), BG_TILE(0xE0, 0x20, 0x7800),
        BG_TILE(0xE0, 0x20, 0x7800), BG_TILE(0xE0, 0x20, 0x7800), BG_TILE(0xE0, 0x20, 0x7800),
        BG_TILE(0xE0, 0x20, 0x7800), BG_TILE(0xE0, 0x20, 0x7800), BG_TILE(0xE0, 0x20, 0x7800),
        BG_TILE(0xE0, 0x20, 0x7800), BG_TILE(0xE0, 0x20, 0x7800)
        },
        {
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800)
        },
        {
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800)
        },
        {
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800)
        },
        {
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800)
        },
        {
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800)
        },
        {
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800)
        },
        {
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800)
        },
        {
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800)
        },
        {
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800)
        },
        {
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800)
        },
        {
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800)
        },
        {
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800)
        },
        {
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800)
        },
        {
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800)
        },
        {
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800)
        },
        {
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800)
        },
        {
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800)
        },
        {
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800)
        },
        {
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800)
        },
        {
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800)
        },
        {
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800)
        },
        {
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800)
        },
        {
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800)
        }
    }
};
/* clang-format on */

/* 0x800F15E0 */
uint32_t g_stage54Area0Sky[97] = {
    0x00FD7018, 0x00FD7018, /* band 0 */
    0x00FD7018, 0x00FD7018, /* band 1 */
    0x00FD7018, 0x00FD7018, /* band 2 */
    0x00FD7018, 0x00FD7018, /* band 3 */
    0x00FD7018, 0x00FD7018, /* band 4 */
    0x00FD7018, 0x00FD7018, /* band 5 */
    0x00FD7018, 0x00FD7018, /* band 6 */
    0x00FD7018, 0x00FD7018, /* band 7 */
    0x00FD7018, 0x00FD7018, /* band 8 */
    0x00FD7018, 0x00FD7018, /* band 9 */
    0x00FD7018, 0x00FD7018, /* band 10 */
    0x00FD7018, 0x00FD7018, /* band 11 */
    0x00FD7018, 0x00FD7018, /* band 12 */
    0x00FD7018, 0x00FD7018, /* band 13 */
    0x00FD7018, 0x00FB8C17, /* band 14 */
    0x00FB8C17, 0x00F9A816, /* band 15 */
    0x00F9A816, 0x00F9A816, /* band 16 */
    0x00F9A816, 0x00F9A816, /* band 17 */
    0x00F9A816, 0x00F9A816, /* band 18 */
    0x00F9A816, 0x00F9A816, /* band 19 */
    0x00F9A816, 0x00F9B73E, /* band 20 */
    0x00F9B73E, 0x00F9C669, /* band 21 */
    0x00F9C669, 0x00F9DDA8, /* band 22 */
    0x00F9DDA8, 0x00F8F8F8, /* band 23 */
    0x00F8F8F8, 0x00F8F8F8, /* band 24 */
    0x00F8F8F8, 0x00F8F8F8, /* band 25 */
    0x00F8F8F8, 0x00F8F8F8, /* band 26 */
    0x00F8F8F8, 0x00F8F8F8, /* band 27 */
    0x00F8F8F8, 0x00F8F8F8, /* band 28 */
    0x00F8F8F8, 0x00F8F8F8, /* band 29 */
    0x00F8F8F8, 0x00F8F8F8, /* band 30 */
    0x00F8F8F8, 0x00F8F8F8, /* band 31 */
    0x00F8F8F8, 0x00F8F8F8, /* band 32 */
    0x00F8F8F8, 0x00F8F8F8, /* band 33 */
    0x00F8F8F8, 0x00F8F8F8, /* band 34 */
    0x00F8F8F8, 0x00F8F8F8, /* band 35 */
    0x00F8F8F8, 0x00F8F8F8, /* band 36 */
    0x00F8F8F8, 0x00F8F8F8, /* band 37 */
    0x00F8F8F8, 0x00F8F8F8, /* band 38 */
    0x00F8F8F8, 0x00F8F8F8, /* band 39 */
    0x00F8F8F8, 0x00F8F8F8, /* band 40 */
    0x00F8F8F8, 0x00F8F8F8, /* band 41 */
    0x00F8F8F8, 0x00F8F8F8, /* band 42 */
    0x00F8F8F8, 0x00F8F8F8, /* band 43 */
    0x00F8F8F8, 0x00F8F8F8, /* band 44 */
    0x00F8F8F8, 0x00F8F8F8, /* band 45 */
    0x00F8F8F8, 0x00F8F8F8, /* band 46 */
    0x00F8F8F8, 0x00F8F8F8, /* band 47 */
    0xFFFFFFFF              /* end */
};

/* 0x800F1764 */
uint32_t *g_stage54Backdrops[3] = {
    g_stage54Area0Sky,
    g_stage54Area0Sky,
    g_stage54Area0Sky,
};

/* clang-format off */
/* 0x800F1770 */
EntitySpawn g_stage54Area0Entities[2] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_PLAYER, 0x01, 0x00, 0, 0, 0, { 0, 0, 0, 0 }, 0, -641, 0, 0 }, /* MegaMan */
    { LIST_END },
};
/* clang-format on */

/* 0x800F1798 */
EntitySpawn g_stage54Area1Entities[2] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_PLAYER, 0x01, 0x00, 0, 0, 0, { 0, 0, 0, 0 }, 0, -1, 0, 0 }, /* MegaMan */
    { LIST_END },
};

/* 0x800F17C0 */
EntitySpawn g_stage54Area2Entities[2] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_PLAYER, 0x01, 0x00, 0, 0, 0, { 0, 0, 0, 0 }, 0, -1, 0, 0 }, /* MegaMan */
    { LIST_END },
};

/* 0x800F17E8 */
EntitySpawn *g_stage54AreaEntities[3] = {
    g_stage54Area0Entities,
    g_stage54Area1Entities,
    g_stage54Area2Entities,
};

void Roll_Ending_Init(Actor *self, void *scene);
void Roll_Ending_RunStep(struct Actor *self, void *context);
void RemoveActorFromDataState(Actor *self, void *context);

/* 0x800F1CD4 */
ActorDataFunc g_rollEndingStates[] = {
    Roll_Ending_Init,
    Roll_Ending_RunStep,
    RemoveActorFromDataState,
};

void Teisel_Ending_Init(Actor *self, void *scene);
void Teisel_Ending_RunStep(Actor *self, void *context);
void RemoveActorState(struct Actor *self);

/* 0x800F2124 */
Handler g_teiselEndingStates[] = {
    Teisel_Ending_Init,
    Teisel_Ending_RunStep,
    RemoveActorState,
};

void UpdateGrowingPulseGlow(Unit *self);
void StartGrowingPulseGlow(struct Unit *self);
void StartFadingScreenOverlay(struct Unit *self);
void DrawFadingScreenOverlay(struct Unit *self);
void DespawnUnit(Unit *unit);

/* 0x800F22D8 */
extern UnitFunc g_cutsceneLightEffectGrowingPulseGlowStates[];

/* 0x800F22FC */
extern UnitFunc g_cutsceneLightEffectFadingScreenOverlayStates[];

extern UnitFunc g_cutsceneLightEffectLensFlareStates[];
extern UnitFunc g_cutsceneLightEffectTravelingPulseGlowStates[];
extern UnitFunc g_cutsceneLightEffectSparkingGlowStates[];
extern UnitFunc g_cutsceneLightEffectSpinningStarFlashStates[];
extern UnitFunc g_cutsceneLightEffectAnimatedQuadStates[];

/* 0x800F2314 */
extern UnitFunc *g_cutsceneLightEffectStates[];

/* 0x800F14D4 */
SceneObjectFunc g_stage54EmptyObjectTypes[16] = { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 };

/* 0x800F1594 */
SmallEntityFunc g_stage54EmptySmallTypes[16] = { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 };

/* 0x800F18C0 */
AreaCamera g_stage54AreaCameras[3] = {
    { 0, 0, 160, 192, 2048, 80, 0 },
    { 0, 0, 160, 192, 2048, 80, 0 },
    { 0, 0, 160, 192, 2048, 80, 0 },
};

/* 0x800F19E4 */
uint32_t g_stage54FogLevels[32] = {
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 1, 1, 2, 2, 2, 3, 3, 4, 4, 5, 5, 6, 7, 7, 7, 7, 7, 7, 7, 7, 7,
};

/* clang-format off */
/* 0x800F1A64 */
MapRenderSettings g_stage54AreaDrawSettings[3] = {
    { { 0x40, 0x40, 0x40 }, 0, 13107, 24, 0, { 3584, 1792, 896 }, 1, { 3584, 1792, 896 }, 0, 1, 0, 0, 2560, 2816, 5632, 384 },
    { { 0x40, 0x40, 0x40 }, 0, 13107,  0, 0, { 3584, 1792, 896 }, 1, { 3584, 1792, 896 }, 0, 1, 0, 0, 2560, 2816, 5632, 384 },
    { { 0x40, 0x40, 0x40 }, 0, 13107,  0, 0, { 3584, 1792, 896 }, 1, { 3584, 1792, 896 }, 0, 1, 0, 0, 2560, 2816, 5632, 384 },
};
/* clang-format on */

/* 0x800F1AD0 */
MainDiscSegment g_stage54StageVoiceClipList[8] = {
    { 18, 0, 0, { { 0, 0, 4984 } } },   { 18, 0, 0, { { 0x1, 0, 11393 } } }, { 18, 0, 0, { { 0x2, 0, 7234 } } },
    { 18, 0, 0, { { 0x3, 0, 4459 } } }, { 18, 0, 0, { { 0x4, 0, 7108 } } },  { 18, 0, 0, { { 0x5, 0, 13437 } } },
    { 18, 0, 0, { { 0x6, 0, 4254 } } }, { 18, 0, 0, { { 0x7, 0, 31439 } } },
};

/* 0x800F1B10 */
MainDiscSegment g_stage54EmptyVoiceClipsHigh[1] = {
    { 0, 0, 0, { { 0, 0, 0 } } },
};

/* 0x800F6130 */
EntitySpawn g_stage54Event6FSpawn1[2] = {
    { ENTITY_ACTIVE, 0, SPAWN_ACTOR, 0x02, 0x85, 0, 0, 0, { 0, 0, 0, 0 }, -72, -872, -152, 2048 },
    { ENTITY_ACTIVE, 1, SPAWN_ACTOR, 0x02, 0x0B, 0, 0, 0, { 0, 0, 0, 0 }, 688, -640, -656, 1024 },
};

/* 0x800F6158 */
EntitySpawn g_stage54Event6FSpawn2[1] = {
    { ENTITY_ACTIVE, 2, SPAWN_UNIT, 0x08, 0x19, 0, 1, 0, { 107, 0, 188, 2 }, 0, 0, 0, 0 },
};

/* 0x800F616C */
EntitySpawn g_stage54Event6FSpawn3[1] = {
    { ENTITY_ACTIVE, 0, SPAWN_ACTOR, 0x02, 0x85, 0, 0, 0, { 1, 0, 0, 0 }, -512, 87, 10064, 1024 },
};

/* 0x800F6180 */
EntitySpawn g_stage54Event6FSpawn4[1] = {
    { ENTITY_ACTIVE, 1, SPAWN_ACTOR, 0x02, 0x72, 0, 0, 0, { 0, 0, 0, 0 }, 594, 0, -448, 2048 },
};

/* 0x800F6194 */
EntitySpawn g_stage54Event6FSpawn5[1] = {
    { ENTITY_ACTIVE, 2, SPAWN_ACTOR, 0x02, 0x1A, 0, 0, 0, { 0, 0, 0, 0 }, 512, -6, -456, 2048 },
};

/* 0x800F61A8 */
EntitySpawn g_stage54Event6FSpawn6[1] = {
    { ENTITY_ACTIVE, 3, SPAWN_ACTOR, 0x02, 0x16, 0, 0, 0, { 0, 0, 0, 0 }, 434, 2, -432, 2048 },
};

/* 0x800F61BC */
EntitySpawn g_stage54Event6FSpawn7[1] = {
    { ENTITY_ACTIVE, 4, SPAWN_ACTOR, 0x02, 0x0B, 0, 0, 0, { 1, 0, 0, 0 }, 848, -40, -560, 1024 },
};

/* 0x800F61D0 */
EntitySpawn g_stage54Event6FSpawn8[1] = {
    { ENTITY_ACTIVE, 5, SPAWN_MODEL, 0x0A, 0x51, 0, 0, 0, { 0, 0, 0, 0 }, 672, -112, -560, 1024 },
};

/* 0x800F61E4 */
EntitySpawn g_stage54Event6FSpawn9[1] = {
    { ENTITY_ACTIVE, 0, SPAWN_ACTOR, 0x02, 0x09, 0, 0, 0, { 0, 0, 0, 0 }, -57, 0, -575, 0 },
};

/* 0x800F61F8 */
EntitySpawn g_stage54Event6FSpawn10[1] = {
    { ENTITY_ACTIVE, 1, SPAWN_ACTOR, 0x02, 0x02, 0, 0, 0, { 0, 0, 0, 0 }, 42, 0, -575, 0 },
};

/* 0x800F620C */
EntitySpawn g_stage54Event6FSpawn11[1] = {
    { ENTITY_ACTIVE, 2, SPAWN_ACTOR, 0x02, 0x63, 0, 0, 0, { 0, 0, 0, 0 }, 0, 0, -720, 2048 },
};

/* 0x800F6220 */
EntitySpawn g_stage54Event6FSpawn12[1] = {
    { ENTITY_ACTIVE, 3, SPAWN_ACTOR, 0x02, 0x0B, 0, 0, 0, { 2, 0, 0, 0 }, 240, 32, -880, 1024 },
};

/* 0x800F6234 */
EntitySpawn g_stage54Event6FSpawn13[1] = {
    { ENTITY_ACTIVE, 4, SPAWN_ACTOR, 0x02, 0x84, 0, 0, 0, { 0, 1, 0, 0 }, 1680, -1024, 0, 0 },
};

/* 0x800F6248 */
EntitySpawn g_stage54Event6FSpawn14[1] = {
    { ENTITY_ACTIVE, 5, SPAWN_ACTOR, 0x02, 0x84, 0, 0, 0, { 3, 0, 0, 0 }, 1680, -840, 0, 0 },
};

/* The tables a load of their file puts back */
const FileTable g_fileTables_stage_stage_54_data[] = {
    {"DAT/ST54T.BIN", (void *)&g_stage54EmptyObjectTypes, sizeof(g_stage54EmptyObjectTypes)},
    {"DAT/ST54T.BIN", (void *)&g_stage54EmptySmallTypes, sizeof(g_stage54EmptySmallTypes)},
    {"DAT/ST54T.BIN", (void *)&g_stage54EmptyVoiceClipsHigh, sizeof(g_stage54EmptyVoiceClipsHigh)},
    {"DAT/ST54T.BIN", (void *)&g_stage54StageVoiceClipList, sizeof(g_stage54StageVoiceClipList)},
    {0},
};
