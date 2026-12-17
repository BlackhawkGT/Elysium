#include "area_camera.h"
#include "auto_nav.h"
#include "background_layer_data.h"
#include "callbacks.h"
#include "entity.h"
#include "entity_spawn.h"
#include "game_functions.h"
#include "game_globals.h"
#include "handler_tables.h"
#include "map_render_settings.h"
#include "message_ids.h"
#include "player.h"
#include "pokte_plains.h"
#include "scalar_types.h"
#include "scene_event_steps.h"
#include "scene_script.h"
#include "stage_tables.h"
#include "state_tables.h"
#include "townsperson_pokte.h"

void UpdateTownsperson_TalkingNpc(Actor *self);
void UpdateTownsperson_FlutterA_TalkingNpc(Actor *self);
void UpdateServbot(Actor *self);
void UpdateBola_Pokte(Actor *self);
void UpdateFlutter(Actor *self);
void UpdateKlaymoor_Pokte(Actor *self);
void RunDoorScene0(EventScene *scene);
void RunDoorScene2(EventScene *scene);
void RunEventScene9(EventScene *scene);
void RunEventScene13(EventScene *scene);

/* 0x800F14C8 */
ActorFunc g_poktePlainsTownspersonSubtypes[] = {
    UpdateTownsperson_Pokte,
};

/* 0x800F14CC */
ActorFunc g_poktePlainsTownspersonTalkingNpcSubtypes[] = {
    UpdateTownsperson_TalkingNpc,
};

/* 0x800F14D0 */
ActorFunc g_poktePlainsServbotSubtypes[] = {
    UpdateServbot,
};

/* 0x800F14D4 */
ActorFunc g_poktePlainsBolaSubtypes[] = {
    UpdateBola_Pokte,
};

/* 0x800F14D8 */
ActorFunc g_poktePlainsFlutterSubtypes[] = {
    UpdateFlutter,
};

/* 0x800F14DC */
ActorFunc g_poktePlainsKlaymoorSubtypes[] = {
    UpdateKlaymoor_Pokte,
};

/* 0x800F1B40 */
EventSceneStepFunc g_poktePlainsEventScenes[] = {
    RunDoorScene0, 0, RunDoorScene2, 0, 0, 0, 0, 0, 0, RunEventScene9, 0, 0, 0, RunEventScene13, 0, 0,
};

extern BackgroundLayer80x48 g_pokteLayer0;

/* 0x800F14E0 */
ActorFunc *g_poktePlainsActorTypes[64] = {
    g_poktePlainsTownspersonSubtypes,           /* 0x00 */
    g_poktePlainsTownspersonTalkingNpcSubtypes, /* 0x01 */
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,                            /* 0x02..0x0A */
    g_poktePlainsServbotSubtypes, /* 0x0B */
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
    0,                         /* 0x0C..0x23 */
    g_poktePlainsBolaSubtypes, /* 0x24 */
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
    0,                            /* 0x25..0x2F */
    g_poktePlainsFlutterSubtypes, /* 0x30 */
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,                             /* 0x31..0x39 */
    g_poktePlainsKlaymoorSubtypes, /* 0x3A */
    0,
    0,
    0,
    0,
    0 /* 0x3B..0x3F */
};

/* 0x800F15E0 */
/* Unused model type 0 has one null subtype. */
ModelFunc g_poktePlainsEmptyModelSubtypes[1] = { 0 };

/* 0x800F15E4 */
ModelFunc *g_poktePlainsModelTypes[32] = {
    g_poktePlainsEmptyModelSubtypes, /* 0x00 */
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
    0 /* 0x01..0x1F */
};

/* 0x800F8530 */
BackgroundLayerSettings *g_pokteLayers[16] = {
    &g_pokteLayer0.settings, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
};

/* 0x800F1724 */
BackgroundLayerSettings **g_poktePlainsBackgroundLayers[3] = { g_pokteLayers, g_pokteLayers, 0 };

/* clang-format off */
/* 0x800F1944 */
GroupSpawn g_poktePlainsSpawnGroup0[1] = {
    { LIST_END }
};

/* 0x800F195C */
GroupSpawn *g_poktePlainsSpawnGroups[1] = { g_poktePlainsSpawnGroup0 };

/* 0x800F1960 */
SpawnTrigger g_poktePlainsAreas0To2SpawnTriggers[2] = {
    { 0, 0, 0, 0, -1, 1, 5, 4 },
    { LIST_END },
};

/* 0x800F197C */
WalkRoutePoint g_poktePlainsWalkRoute0[2] = {
    { {  1, -1, -1, -1 }, -2048, -512 },
    { {  0, -1, -1, -1 }, -2048, 1024 }
};

/* 0x800F198C */
WalkRoutePoint g_poktePlainsWalkRoute1[2] = {
    { {  1, -1, -1, -1 }, -1280, 1536 },
    { {  0, -1, -1, -1 }, -4096, 1280 }
};

/* 0x800F199C */
WalkRoutePoint g_poktePlainsWalkRoute2[3] = {
    { {  1, -1, -1, -1 }, -4096, -512 },
    { {  2, -1, -1, -1 }, -5696, 1536 },
    { {  0, -1, -1, -1 }, -5248, 1792 }
};

/* 0x800F19B4 */
WalkRoutePoint g_poktePlainsWalkRoute3[3] = {
    { {  1,  2, -1, -1 }, 256, -7040 },
    { {  0,  2, -1, -1 }, 512, -6912 },
    { {  0,  1, -1, -1 },   0, -6912 }
};

/* 0x800F19CC */
WalkRoutePoint g_poktePlainsWalkRoute4And6And7[3] = {
    { {  1,  2, -1, -1 }, 2560, 6144 },
    { {  0,  2, -1, -1 }, 3328, 6144 },
    { {  0,  1, -1, -1 }, 2560, 5376 }
};

/* 0x800F19E4 */
WalkRoutePoint g_poktePlainsWalkRoute5[5] = {
    { {  1,  2,  3, -1 }, -5504,  1536 },
    { {  0,  2,  3, -1 }, -2560,  1536 },
    { {  0,  1,  3,  4 }, -3328, -1536 },
    { {  1,  2,  3, -1 }, -5888,  -512 },
    { {  2, -1, -1, -1 },  -256, -6784 }
};

/* 0x800F1A0C */
WalkRoutePoint *g_poktePlainsWalkRoutes[8] = { g_poktePlainsWalkRoute0,         g_poktePlainsWalkRoute1,
                                               g_poktePlainsWalkRoute2,         g_poktePlainsWalkRoute3,
                                               g_poktePlainsWalkRoute4And6And7, g_poktePlainsWalkRoute5,
                                               g_poktePlainsWalkRoute4And6And7, g_poktePlainsWalkRoute4And6And7 };

/* 0x800F1A2C */
AreaDoor g_poktePlainsArea0Doors[4] = {
    { 0x00, 0, 0x00, 0, MESSAGE_DOOR_LOCKED, 0x25, 0, { -3840, -768, 2816, 2048 }, { -256, -1, -3584, 2048 } },
    { 0x00, 0, 0x00, 0, MESSAGE_DOOR_LOCKED, 0x04, 1, { 6352, 0, 5376, 3072 },     { 192, -1, -384, 1024 } },
    { 0x00, 1, 0x00, 0, MESSAGE_DOOR_LOCKED, 0x4E, 0, { 256, 0, -7216, 0 },     { 0, -1, -3584, 2048 } },
    { LIST_END }
};

/* 0x800F1A8C */
AreaDoor g_poktePlainsArea1Doors[4] = {
    { 0x00, 0, 0x00, 0, MESSAGE_DOOR_LOCKED, 0x25, 0, { -1280, -1408, -256, 0 }, { -256, -1, 4096, 0 } },
    { 0x00, 1, 0x00, 0, MESSAGE_DOOR_LOCKED, 0x24, 2, { 3584, -640, 640, 0 },    { 0, -1, 384, 0 } },
    { 0x00, 0, 0x00, 0, MESSAGE_DOOR_LOCKED, 0x32, 0, { -1536, -704, 3392, 2048 },  { -128, -65, -352, 2048 } },
    { LIST_END }
};

/* 0x800F1AEC */
AreaDoor g_poktePlainsArea2Doors[3] = {
    { 0x01, 0, 0x00, 0, MESSAGE_DOOR_LOCKED, 0x12, 0, { 0, -64, -272, 0 }, { 0, -273, -3072, 2048 } },
    { 0x00, 2, 0x00, 0, MESSAGE_DOOR_LOCKED, 0x24, 1, { 0, 0, 576, 2048 },    { 3584, -641, 768, 2048 } },
    { LIST_END }
};

/* 0x800F1B34 */
AreaDoor *g_poktePlainsAreaDoors[3] = { g_poktePlainsArea0Doors, g_poktePlainsArea1Doors, g_poktePlainsArea2Doors };

/* 0x800F1BA4 */
MapTileTextures g_poktePlainsMapTileTextures = {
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

/* 0x800F4910 */
BackgroundLayer80x48 g_pokteLayer0 = {
    { 0x03, 6, 80, 48, 0x1D, 0x1800, 0, 0, 656, 0x06808080, 0x00, 0, { 0, 0, 0, 0, 0 } },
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
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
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
        BG_TILE(0x40, 0x40, 0x7800), BG_TILE(0x20, 0x00, 0x7800), BG_NO_TILE(0x7800),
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
        BG_TILE(0x00, 0x20, 0x7800), BG_TILE(0x20, 0x20, 0x7800), BG_NO_TILE(0x7800),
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
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_TILE(0x40, 0x00, 0x7800),
        BG_TILE(0x60, 0x00, 0x7800), BG_TILE(0x80, 0x00, 0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_TILE(0xA0, 0x20, 0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_TILE(0x40, 0x00, 0x7800), BG_TILE(0x60, 0x00, 0x7800),
        BG_TILE(0x80, 0x00, 0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_TILE(0x40, 0x00, 0x7800), BG_TILE(0x60, 0x00, 0x7800),
        BG_TILE(0x80, 0x00, 0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800)
        },
        {
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_TILE(0xA0, 0x20, 0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_TILE(0x40, 0x20, 0x7800),
        BG_TILE(0x60, 0x20, 0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_TILE(0xA0, 0x20, 0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_TILE(0x60, 0x40, 0x7800),
        BG_TILE(0xA0, 0x40, 0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_TILE(0x40, 0x00, 0x7800),
        BG_TILE(0x60, 0x00, 0x7800), BG_TILE(0x80, 0x00, 0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_TILE(0x40, 0x20, 0x7800), BG_TILE(0x60, 0x20, 0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_TILE(0xA0, 0x20, 0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_TILE(0x40, 0x20, 0x7800), BG_TILE(0x60, 0x20, 0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800)
        },
        {
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_TILE(0x60, 0x40, 0x7800), BG_TILE(0xA0, 0x40, 0x7800), BG_TILE(0x40, 0x00, 0x7800),
        BG_TILE(0x60, 0x00, 0x7800), BG_TILE(0x80, 0x00, 0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_TILE(0x60, 0x40, 0x7800),
        BG_TILE(0xA0, 0x40, 0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_TILE(0x40, 0x00, 0x7800), BG_TILE(0x60, 0x00, 0x7800), BG_TILE(0x80, 0x00, 0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_TILE(0x40, 0x20, 0x7800),
        BG_TILE(0x60, 0x20, 0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_TILE(0x60, 0x40, 0x7800), BG_TILE(0xA0, 0x40, 0x7800),
        BG_TILE(0x40, 0x00, 0x7800), BG_TILE(0x60, 0x00, 0x7800), BG_TILE(0x80, 0x00, 0x7800),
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
        BG_TILE(0x40, 0x00, 0x7800), BG_TILE(0x60, 0x00, 0x7800), BG_TILE(0x80, 0x00, 0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_TILE(0x40, 0x20, 0x7800),
        BG_TILE(0x60, 0x20, 0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_TILE(0x40, 0x20, 0x7800), BG_TILE(0x60, 0x20, 0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_TILE(0x40, 0x40, 0x7800), BG_TILE(0x20, 0x00, 0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_TILE(0x40, 0x20, 0x7800), BG_TILE(0x60, 0x20, 0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_TILE(0xA0, 0x20, 0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_TILE(0x40, 0x00, 0x7800), BG_TILE(0x60, 0x00, 0x7800), BG_TILE(0x80, 0x00, 0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800)
        },
        {
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_TILE(0x40, 0x20, 0x7800), BG_TILE(0x60, 0x20, 0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_TILE(0x40, 0x00, 0x7800), BG_TILE(0x60, 0x00, 0x7800), BG_TILE(0x80, 0x00, 0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_TILE(0x40, 0x00, 0x7800), BG_TILE(0x60, 0x00, 0x7800), BG_TILE(0x80, 0x00, 0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_TILE(0x00, 0x20, 0x7800), BG_TILE(0x20, 0x20, 0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_TILE(0x60, 0x40, 0x7800),
        BG_TILE(0xA0, 0x40, 0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_TILE(0x40, 0x20, 0x7800), BG_TILE(0x60, 0x20, 0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800)
        },
        {
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_TILE(0x40, 0x40, 0x7800), BG_TILE(0x20, 0x00, 0x7800), BG_NO_TILE(0x7800),
        BG_TILE(0x40, 0x20, 0x7800), BG_TILE(0x60, 0x20, 0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_TILE(0x40, 0x20, 0x7800), BG_TILE(0x60, 0x20, 0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_TILE(0x40, 0x00, 0x7800), BG_TILE(0x60, 0x00, 0x7800), BG_TILE(0x80, 0x00, 0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_TILE(0xA0, 0x20, 0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_TILE(0x40, 0x00, 0x7800), BG_TILE(0x60, 0x00, 0x7800), BG_TILE(0x80, 0x00, 0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_TILE(0xA0, 0x20, 0x7800), BG_NO_TILE(0x7800)
        },
        {
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_TILE(0x00, 0x20, 0x7800), BG_TILE(0x20, 0x20, 0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_TILE(0x40, 0x20, 0x7800), BG_TILE(0x60, 0x20, 0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_TILE(0x60, 0x40, 0x7800), BG_TILE(0xA0, 0x40, 0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_TILE(0x40, 0x20, 0x7800), BG_TILE(0x60, 0x20, 0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_TILE(0x60, 0x40, 0x7800),
        BG_TILE(0xA0, 0x40, 0x7800), BG_NO_TILE(0x7800)
        },
        {
        BG_TILE(0x00, 0x40, 0x7800), BG_TILE(0x20, 0x40, 0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_TILE(0x80, 0x40, 0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_TILE(0xE0, 0x40, 0x7800), BG_TILE(0x00, 0x40, 0x7800),
        BG_TILE(0x20, 0x40, 0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_TILE(0x80, 0x40, 0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_TILE(0xE0, 0x40, 0x7800), BG_TILE(0x00, 0x40, 0x7800), BG_TILE(0x20, 0x40, 0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_TILE(0x80, 0x40, 0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_TILE(0xE0, 0x40, 0x7800),
        BG_TILE(0x00, 0x40, 0x7800), BG_TILE(0x20, 0x40, 0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_TILE(0x80, 0x40, 0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_TILE(0xE0, 0x40, 0x7800), BG_TILE(0x00, 0x40, 0x7800),
        BG_TILE(0x20, 0x40, 0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_TILE(0x80, 0x40, 0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_TILE(0xE0, 0x40, 0x7800), BG_TILE(0x00, 0x40, 0x7800), BG_TILE(0x20, 0x40, 0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_TILE(0x80, 0x40, 0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_TILE(0xE0, 0x40, 0x7800),
        BG_TILE(0x00, 0x40, 0x7800), BG_TILE(0x20, 0x40, 0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_TILE(0x80, 0x40, 0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_TILE(0xE0, 0x40, 0x7800), BG_TILE(0x00, 0x40, 0x7800),
        BG_TILE(0x20, 0x40, 0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_TILE(0x80, 0x40, 0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_TILE(0xE0, 0x40, 0x7800), BG_TILE(0x00, 0x40, 0x7800), BG_TILE(0x20, 0x40, 0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_TILE(0x80, 0x40, 0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_TILE(0xE0, 0x40, 0x7800),
        BG_TILE(0x00, 0x40, 0x7800), BG_TILE(0x20, 0x40, 0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_TILE(0x80, 0x40, 0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_TILE(0xE0, 0x40, 0x7800)
        },
        {
        BG_TILE(0x00, 0x60, 0x7800), BG_TILE(0x20, 0x60, 0x7800), BG_TILE(0x40, 0x60, 0x7800),
        BG_TILE(0x60, 0x60, 0x7800), BG_TILE(0x80, 0x60, 0x7800), BG_TILE(0xA0, 0x60, 0x7800),
        BG_TILE(0xC0, 0x60, 0x7800), BG_TILE(0xE0, 0x60, 0x7800), BG_TILE(0x00, 0x60, 0x7800),
        BG_TILE(0x20, 0x60, 0x7800), BG_TILE(0x40, 0x60, 0x7800), BG_TILE(0x60, 0x60, 0x7800),
        BG_TILE(0x80, 0x60, 0x7800), BG_TILE(0xA0, 0x60, 0x7800), BG_TILE(0xC0, 0x60, 0x7800),
        BG_TILE(0xE0, 0x60, 0x7800), BG_TILE(0x00, 0x60, 0x7800), BG_TILE(0x20, 0x60, 0x7800),
        BG_TILE(0x40, 0x60, 0x7800), BG_TILE(0x60, 0x60, 0x7800), BG_TILE(0x80, 0x60, 0x7800),
        BG_TILE(0xA0, 0x60, 0x7800), BG_TILE(0xC0, 0x60, 0x7800), BG_TILE(0xE0, 0x60, 0x7800),
        BG_TILE(0x00, 0x60, 0x7800), BG_TILE(0x20, 0x60, 0x7800), BG_TILE(0x40, 0x60, 0x7800),
        BG_TILE(0x60, 0x60, 0x7800), BG_TILE(0x80, 0x60, 0x7800), BG_TILE(0xA0, 0x60, 0x7800),
        BG_TILE(0xC0, 0x60, 0x7800), BG_TILE(0xE0, 0x60, 0x7800), BG_TILE(0x00, 0x60, 0x7800),
        BG_TILE(0x20, 0x60, 0x7800), BG_TILE(0x40, 0x60, 0x7800), BG_TILE(0x60, 0x60, 0x7800),
        BG_TILE(0x80, 0x60, 0x7800), BG_TILE(0xA0, 0x60, 0x7800), BG_TILE(0xC0, 0x60, 0x7800),
        BG_TILE(0xE0, 0x60, 0x7800), BG_TILE(0x00, 0x60, 0x7800), BG_TILE(0x20, 0x60, 0x7800),
        BG_TILE(0x40, 0x60, 0x7800), BG_TILE(0x60, 0x60, 0x7800), BG_TILE(0x80, 0x60, 0x7800),
        BG_TILE(0xA0, 0x60, 0x7800), BG_TILE(0xC0, 0x60, 0x7800), BG_TILE(0xE0, 0x60, 0x7800),
        BG_TILE(0x00, 0x60, 0x7800), BG_TILE(0x20, 0x60, 0x7800), BG_TILE(0x40, 0x60, 0x7800),
        BG_TILE(0x60, 0x60, 0x7800), BG_TILE(0x80, 0x60, 0x7800), BG_TILE(0xA0, 0x60, 0x7800),
        BG_TILE(0xC0, 0x60, 0x7800), BG_TILE(0xE0, 0x60, 0x7800), BG_TILE(0x00, 0x60, 0x7800),
        BG_TILE(0x20, 0x60, 0x7800), BG_TILE(0x40, 0x60, 0x7800), BG_TILE(0x60, 0x60, 0x7800),
        BG_TILE(0x80, 0x60, 0x7800), BG_TILE(0xA0, 0x60, 0x7800), BG_TILE(0xC0, 0x60, 0x7800),
        BG_TILE(0xE0, 0x60, 0x7800), BG_TILE(0x00, 0x60, 0x7800), BG_TILE(0x20, 0x60, 0x7800),
        BG_TILE(0x40, 0x60, 0x7800), BG_TILE(0x60, 0x60, 0x7800), BG_TILE(0x80, 0x60, 0x7800),
        BG_TILE(0xA0, 0x60, 0x7800), BG_TILE(0xC0, 0x60, 0x7800), BG_TILE(0xE0, 0x60, 0x7800),
        BG_TILE(0x00, 0x60, 0x7800), BG_TILE(0x20, 0x60, 0x7800), BG_TILE(0x40, 0x60, 0x7800),
        BG_TILE(0x60, 0x60, 0x7800), BG_TILE(0x80, 0x60, 0x7800), BG_TILE(0xA0, 0x60, 0x7800),
        BG_TILE(0xC0, 0x60, 0x7800), BG_TILE(0xE0, 0x60, 0x7800)
        },
        {
        BG_TILE(0x00, 0x80, 0x7800), BG_TILE(0x20, 0x80, 0x7800), BG_TILE(0x40, 0x80, 0x7800),
        BG_TILE(0x60, 0x80, 0x7800), BG_TILE(0x80, 0x80, 0x7800), BG_TILE(0xA0, 0x80, 0x7800),
        BG_TILE(0xC0, 0x80, 0x7800), BG_TILE(0xE0, 0x80, 0x7800), BG_TILE(0x00, 0x80, 0x7800),
        BG_TILE(0x20, 0x80, 0x7800), BG_TILE(0x40, 0x80, 0x7800), BG_TILE(0x60, 0x80, 0x7800),
        BG_TILE(0x80, 0x80, 0x7800), BG_TILE(0xA0, 0x80, 0x7800), BG_TILE(0xC0, 0x80, 0x7800),
        BG_TILE(0xE0, 0x80, 0x7800), BG_TILE(0x00, 0x80, 0x7800), BG_TILE(0x20, 0x80, 0x7800),
        BG_TILE(0x40, 0x80, 0x7800), BG_TILE(0x60, 0x80, 0x7800), BG_TILE(0x80, 0x80, 0x7800),
        BG_TILE(0xA0, 0x80, 0x7800), BG_TILE(0xC0, 0x80, 0x7800), BG_TILE(0xE0, 0x80, 0x7800),
        BG_TILE(0x00, 0x80, 0x7800), BG_TILE(0x20, 0x80, 0x7800), BG_TILE(0x40, 0x80, 0x7800),
        BG_TILE(0x60, 0x80, 0x7800), BG_TILE(0x80, 0x80, 0x7800), BG_TILE(0xA0, 0x80, 0x7800),
        BG_TILE(0xC0, 0x80, 0x7800), BG_TILE(0xE0, 0x80, 0x7800), BG_TILE(0x00, 0x80, 0x7800),
        BG_TILE(0x20, 0x80, 0x7800), BG_TILE(0x40, 0x80, 0x7800), BG_TILE(0x60, 0x80, 0x7800),
        BG_TILE(0x80, 0x80, 0x7800), BG_TILE(0xA0, 0x80, 0x7800), BG_TILE(0xC0, 0x80, 0x7800),
        BG_TILE(0xE0, 0x80, 0x7800), BG_TILE(0x00, 0x80, 0x7800), BG_TILE(0x20, 0x80, 0x7800),
        BG_TILE(0x40, 0x80, 0x7800), BG_TILE(0x60, 0x80, 0x7800), BG_TILE(0x80, 0x80, 0x7800),
        BG_TILE(0xA0, 0x80, 0x7800), BG_TILE(0xC0, 0x80, 0x7800), BG_TILE(0xE0, 0x80, 0x7800),
        BG_TILE(0x00, 0x80, 0x7800), BG_TILE(0x20, 0x80, 0x7800), BG_TILE(0x40, 0x80, 0x7800),
        BG_TILE(0x60, 0x80, 0x7800), BG_TILE(0x80, 0x80, 0x7800), BG_TILE(0xA0, 0x80, 0x7800),
        BG_TILE(0xC0, 0x80, 0x7800), BG_TILE(0xE0, 0x80, 0x7800), BG_TILE(0x00, 0x80, 0x7800),
        BG_TILE(0x20, 0x80, 0x7800), BG_TILE(0x40, 0x80, 0x7800), BG_TILE(0x60, 0x80, 0x7800),
        BG_TILE(0x80, 0x80, 0x7800), BG_TILE(0xA0, 0x80, 0x7800), BG_TILE(0xC0, 0x80, 0x7800),
        BG_TILE(0xE0, 0x80, 0x7800), BG_TILE(0x00, 0x80, 0x7800), BG_TILE(0x20, 0x80, 0x7800),
        BG_TILE(0x40, 0x80, 0x7800), BG_TILE(0x60, 0x80, 0x7800), BG_TILE(0x80, 0x80, 0x7800),
        BG_TILE(0xA0, 0x80, 0x7800), BG_TILE(0xC0, 0x80, 0x7800), BG_TILE(0xE0, 0x80, 0x7800),
        BG_TILE(0x00, 0x80, 0x7800), BG_TILE(0x20, 0x80, 0x7800), BG_TILE(0x40, 0x80, 0x7800),
        BG_TILE(0x60, 0x80, 0x7800), BG_TILE(0x80, 0x80, 0x7800), BG_TILE(0xA0, 0x80, 0x7800),
        BG_TILE(0xC0, 0x80, 0x7800), BG_TILE(0xE0, 0x80, 0x7800)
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
        BG_TILE(0x00, 0x40, 0x7800), BG_TILE(0x20, 0x40, 0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_TILE(0x80, 0x40, 0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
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
        BG_TILE(0x00, 0x60, 0x7800), BG_TILE(0x20, 0x60, 0x7800), BG_TILE(0x40, 0x60, 0x7800),
        BG_TILE(0x60, 0x60, 0x7800), BG_TILE(0x80, 0x60, 0x7800), BG_TILE(0xA0, 0x60, 0x7800),
        BG_TILE(0xC0, 0x60, 0x7800), BG_TILE(0xE0, 0x60, 0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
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
        BG_TILE(0x00, 0x80, 0x7800), BG_TILE(0x20, 0x80, 0x7800), BG_TILE(0x40, 0x80, 0x7800),
        BG_TILE(0x60, 0x80, 0x7800), BG_TILE(0x80, 0x80, 0x7800), BG_TILE(0xA0, 0x80, 0x7800),
        BG_TILE(0xC0, 0x80, 0x7800), BG_TILE(0xE0, 0x80, 0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
        BG_NO_TILE(0x7800), BG_NO_TILE(0x7800), BG_NO_TILE(0x7800),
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

extern EntitySpawn g_poktePlainsArea0StartEntities[];
extern EntitySpawn g_poktePlainsArea1Entities[];
extern EntitySpawn g_poktePlainsArea2Entities[];
extern uint32_t g_poktePlainsAreas0To1Sky[];

/* 0x800F18B4 */
uint32_t *g_poktePlainsBackdrops[3] = {
    g_poktePlainsAreas0To1Sky,
    g_poktePlainsAreas0To1Sky,
    0,
};

/* 0x800F1938 */
EntitySpawn *g_poktePlainsAreaEntities[3] = {
    g_poktePlainsArea0StartEntities,
    g_poktePlainsArea1Entities,
    g_poktePlainsArea2Entities,
};

/* 0x800F1970 */
SpawnTrigger *g_poktePlainsSpawnTriggers[3] = {
    g_poktePlainsAreas0To2SpawnTriggers,
    g_poktePlainsAreas0To2SpawnTriggers,
    g_poktePlainsAreas0To2SpawnTriggers,
};

/* clang-format on */

void MandaEvent56_StartEntityDescent(EventScene *scene);
void MandaEvent56_LowerEntityToLanding(EventScene *scene);
void MandaEvent56_RemoveEntityAndFinish(EventScene *scene);

/* 0x800F4904 */
EventSceneStepFunc g_mandaEvent56Steps[] = {
    MandaEvent56_StartEntityDescent,
    MandaEvent56_LowerEntityToLanding,
    MandaEvent56_RemoveEntityAndFinish,
};

void UpdatePoktePlainsArea0_Story3(StageEventState *state);

/* 0x800F2054 */
StageAreaUpdate g_poktePlainsAreaUpdatesStory3[] = {
    UpdatePoktePlainsArea0_Story3,
    DoNothing,
    DoNothing,
};

extern StageAreaUpdate g_ninoShipDockAndPoktePlainsEarlyAreaUpdates[];
extern StageAreaUpdate g_poktePlainsAreaUpdatesStory4[];
extern StageAreaUpdate g_poktePlainsAreaUpdatesStory5To20[];

/* 0x800F2078 */
StageAreaUpdate *g_poktePlainsStageAreaEvents[] = {
    g_ninoShipDockAndPoktePlainsEarlyAreaUpdates,
    g_ninoShipDockAndPoktePlainsEarlyAreaUpdates,
    g_ninoShipDockAndPoktePlainsEarlyAreaUpdates,
    g_poktePlainsAreaUpdatesStory3,
    g_poktePlainsAreaUpdatesStory4,
    g_poktePlainsAreaUpdatesStory5To20,
    g_poktePlainsAreaUpdatesStory5To20,
    g_poktePlainsAreaUpdatesStory5To20,
    g_poktePlainsAreaUpdatesStory5To20,
    g_poktePlainsAreaUpdatesStory5To20,
    g_poktePlainsAreaUpdatesStory5To20,
    g_poktePlainsAreaUpdatesStory5To20,
    g_poktePlainsAreaUpdatesStory5To20,
    g_poktePlainsAreaUpdatesStory5To20,
    g_poktePlainsAreaUpdatesStory5To20,
    g_poktePlainsAreaUpdatesStory5To20,
    g_poktePlainsAreaUpdatesStory5To20,
    g_poktePlainsAreaUpdatesStory5To20,
    g_poktePlainsAreaUpdatesStory5To20,
    g_poktePlainsAreaUpdatesStory5To20,
    g_poktePlainsAreaUpdatesStory5To20,
};

void Servbot_WaitForPlayerInFront(Actor *self);
void Servbot_IdleRandomly(Actor *self);
void Servbot_HoldStill(Actor *self);

/* 0x800F4530 */
extern ActorFunc g_servbotIdleBehaviors[];

void Townsperson_LookAtPlayerWhenNear(Actor *self);
void Townsperson_IdleAndTurnRandomly(Actor *self);
void Townsperson_StandStill(Actor *actor);

/* 0x800F2594 */
extern ActorFunc g_townspersonIdleKinds[];

/* 0x800F1664 */
SceneObjectFunc g_poktePlainsObjectTypes[] = {
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
};

/* 0x800F16A4 */
UnitFunc g_poktePlainsUnitTypes[] = {
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
};

/* 0x800F16E4 */
SmallEntityFunc g_poktePlainsSmallTypes[] = {
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
};

/* 0x800F1730 */
uint32_t g_poktePlainsAreas0To1Sky[97] = {
    0xD8E8B8, 0xD8E8B8, 0xD8E8B8, 0xD8E8B8, 0xD8E8B8, 0xD8E8B8, 0xD8E8B8, 0xD8E8B8, 0xD8E8B8,   0xD8E8B8, 0xD8E8B8,
    0xD8E8B8, 0xD8E8B8, 0xD8E8B8, 0xD8E8B8, 0xD8E8B8, 0xD8E8B8, 0xD8E8B8, 0xD8E8B8, 0xD8E8B8,   0xD8E8B8, 0xD8E8B8,
    0xD8E8B8, 0xD8E8B8, 0xD8E8B8, 0xD8E8B8, 0xD8E8B8, 0xD8E8B8, 0xD8E8B8, 0xD8E8B8, 0xD8E8B8,   0xD8E8B8, 0xD8E8B8,
    0xD8E8B8, 0xD8E8B8, 0xD8E8B8, 0xD8E8B8, 0xD8E8B8, 0xD8E8B8, 0xD8E8B8, 0xD8E8B8, 0xD8E8B8,   0xD8E8B8, 0xD8E8B8,
    0xD8E8B8, 0xD8E8B8, 0xD8E8B8, 0xD8E8B8, 0xD8E8B8, 0x409080, 0x409080, 0x409080, 0x409080,   0x409080, 0x409080,
    0x409080, 0x409080, 0x409080, 0x409080, 0x409080, 0x409080, 0x409080, 0x409080, 0x409080,   0x409080, 0x409080,
    0x409080, 0x409080, 0x409080, 0x409080, 0x409080, 0x409080, 0x409080, 0x409080, 0x409080,   0x409080, 0x409080,
    0x409080, 0x409080, 0x409080, 0x409080, 0x409080, 0x409080, 0x409080, 0x409080, 0x409080,   0x409080, 0x409080,
    0x409080, 0x409080, 0x409080, 0x409080, 0x409080, 0x409080, 0x409080, 0x409080, 0xFFFFFFFF,
};

/* 0x800F18C0 */
EntitySpawn g_poktePlainsArea0StartEntities[2] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_PLAYER, 0x01, 0x00, 0, 0, 0, { 0, 0, 0, 0 }, 6144, -1, 5376, 1024 },
    { LIST_END },
};

/* 0x800F18E8 */
EntitySpawn g_poktePlainsArea1Entities[2] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_PLAYER, 0x01, 0x00, 0, 0, 0, { 0, 0, 0, 0 }, -1280, -1, 512, 2048 },
    { LIST_END },
};

/* 0x800F1910 */
EntitySpawn g_poktePlainsArea2Entities[2] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_PLAYER, 0x01, 0x00, 0, 0, 0, { 0, 0, 0, 0 }, 0, -1, 0, 0 },
    { LIST_END },
};

/* 0x800F1B80 */
AreaCamera g_poktePlainsAreaCameras[3] = {
    { 0, 0, 160, 192, 2048, 80, 0 },
    { 0, 0, 160, 192, 2048, 80, 0 },
    { 0, 0, 160, 192, 2048, 80, 0 },
};

/* 0x800F1CA4 */
uint32_t g_poktePlainsAreaFogLevels[3][32] = {
    { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 1, 1, 1, 2, 2, 2, 2, 3, 4, 5, 6, 7, 7, 7, 7, 7, 7, 7, 7, 7 },
    { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 1, 1, 1, 2, 2, 2, 2, 3, 4, 5, 6, 7, 7, 7, 7, 7, 7, 7, 7, 7 },
    { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 },
};

/* 0x800F1E24 */
MapRenderSettings g_poktePlainsAreaDrawSettings[3] = {
    { { 0x40, 0x40, 0x40 },
      0,
      13107,
      4,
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
      0,
      2,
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

#if MML2_REGION_JP
/* 0x800F1E90 */
MainDiscSegment g_poktePlainsVoiceClips[23] = {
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
/* 0x800F1E90 */
MainDiscSegment g_poktePlainsVoiceClips[23] = {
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
/* 0x800F1F48 */
MainDiscSegment g_poktePlainsVoiceClipsHigh[32] = {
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
/* 0x800F1F48 */
MainDiscSegment g_poktePlainsVoiceClipsHigh[32] = {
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

/* 0x800F21E4 */
AutoNavMarker g_poktePlainsAutoNavExits[22] = {
    { 0x9B950024, 0, 0 },    { 0x7C690025, 448, 0 },     { 0x77740025, -448, 0 }, { 0xB4880024, 0, 0 },
    { 0x57870224, 0, 0 },    { 0x517D0124, -128, -464 }, { 0x104, 6352, 5376 },   { 0x25, -3840, 2816 },
    { 0x4E, 256, -7216 },    { 0x224, 3584, 640 },       { 0x25, -1280, -256 },   { 0x32, -1536, 3392 },
    { 0x124, 0, 576 },       { 0x12, 0, -272 },          { 0x24, -256, -4352 },   { 0x124, -256, 4864 },
    { 0x125, -2944, -1536 }, { 0x225, 2432, 1024 },      { 0x325, -2944, 2560 },  { 0x425, 2432, -1536 },
    { 0x25, 448, 0 },        { 0x25, -448, 0 },
};

/* 0x800F2294 */
uint32_t g_poktePlainsAutoNavAreas[13] = {
    0x1000104, 0x1010125, 0x1020225, 0x103004E, 0x1040012, 0x1050032, 0x3061024,
    0x3091124, 0x20C1224, 0x50E1025, 0x1141325, 0x1151425, 0x7A8FFFF,
};

/* 0x800F4584 */
extern uint8_t g_servbotTwoWayTurnChoices[8];

/* 0x800F458C */
extern uint8_t g_servbotThreeWayTurnChoices[8];

/* 0x800F46A8 */
extern signed char g_quadrantDirections[5];

/* 0x800F46AD - unused bytes */
extern uint8_t g_quadrantDirectionsPadding;
extern uint16_t g_quadrantDirectionsPadding2;

/* 0x800F48C8 */
SceneWord g_mandaEvent56CameraScript[11] = {
    0, 0x4000000, 0x11000000, 0x1000000, 0xC00000, 0x1000000, 0x14000000, 0x10000000, 0xFE700000, 0xC000000, 0xFFFFFFFF,
};

/* The tables a load of their file puts back */
const FileTable g_fileTables_stage_pokte_plains_data[] = {
    {"DAT/ST24T.BIN", (void *)&g_pokteLayer0, sizeof(g_pokteLayer0)},
    {"DAT/ST24T.BIN", (void *)&g_pokteLayers, sizeof(g_pokteLayers)},
    {"DAT/ST24T.BIN", (void *)&g_poktePlainsStageAreaEvents, sizeof(g_poktePlainsStageAreaEvents)},
    {"DAT/ST2502T.BIN", (void *)&g_pokteLayer0, sizeof(g_pokteLayer0)},
    {"DAT/ST2502T.BIN", (void *)&g_pokteLayers, sizeof(g_pokteLayers)},
    {"DAT/ST25T.BIN", (void *)&g_pokteLayer0, sizeof(g_pokteLayer0)},
    {"DAT/ST25T.BIN", (void *)&g_pokteLayers, sizeof(g_pokteLayers)},
    {0},
};
