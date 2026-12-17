#include "background_layer_data.h"
#include "area_camera.h"
#include "auto_nav.h"
#include "entity.h"
#include "entity_pool_updates.h"
#include "entity_spawn.h"
#include "game_functions.h"
#include "game_globals.h"
#include "handler_tables.h"
#include "kimotoma_stage_loading.h"
#include "main_disc.h"
#include "map_render_settings.h"
#include "message_ids.h"
#include "player.h"
#include "scalar_types.h"
#include "staff_roll_steps.h"
#include "stage_tables.h"
#include "state_tables.h"

void UpdateTownsperson(Actor *self);
void UpdateTownsperson_TalkingNpc(Actor *self);
void UpdateTownsperson_FlutterA_TalkingNpc(Actor *self);
void UpdateServbot_Common(Actor *self);
void UpdateLeopordo(Actor *self);
void UpdateMachineGunCannon(Actor *self);
void UpdateRisingSmoke(Model *self);
void UpdateLobbedShot(SceneObject *self);
void UpdateStraightBullet(SceneObject *self);
void UpdateExplosionFlash(Unit *self);
void UpdateKimotomaA_Area0_Story12(StageEventState *state);
void UpdateKimotomaA_CentralArea_Story12(StageEventState *state);
void UpdateKimotomaA_Area0_Story13To20(StageEventState *state);
void UpdateKimotomaA_CentralArea_Story13To20(StageEventState *state);
void RunDoorScene1(EventScene *scene);

/* 0x800F6340 in DAT/ST2901T.BIN */
ActorFunc g_kimotomaATownspersonSubtypes[] = {
    UpdateTownsperson,
};

/* 0x800F6344 in DAT/ST2901T.BIN */
ActorFunc g_kimotomaATownspersonTalkingNpcSubtypes[] = {
    UpdateTownsperson_TalkingNpc,
};

/* 0x800F6348 in DAT/ST2901T.BIN */
ActorFunc g_kimotomaAServbotSubtypes[] = {
    UpdateServbot_Common,
};

/* 0x800F634C in DAT/ST2901T.BIN */
ActorFunc g_kimotomaALeopordoSubtypes[] = {
    UpdateLeopordo,
};

/* 0x800F6350 in DAT/ST2901T.BIN */
ActorFunc g_kimotomaAMachineGunCannonSubtypes[] = {
    UpdateMachineGunCannon,
};

/* 0x800F63D8 in DAT/ST2901T.BIN */
ModelFunc g_kimotomaARisingSmokeSubtypes[] = {
    UpdateRisingSmoke,
};

/* 0x800F641C in DAT/ST2901T.BIN */
SceneObjectFunc g_kimotomaAObjectTypes[] = {
    0, 0, 0, 0, 0, 0, 0, UpdateLobbedShot, 0, UpdateStraightBullet, 0, 0, 0, 0, 0, 0,
};

/* 0x800F645C in DAT/ST2901T.BIN */
UnitFunc g_kimotomaAUnitTypes[] = {
    0, 0, 0, 0, 0, 0, 0, UpdateExplosionFlash, 0, 0, 0, 0, 0, 0, 0, 0,
};

/* 0x800F68D4 in DAT/ST2901T.BIN */
EventSceneStepFunc g_kimotomaAEventScenes[] = {
    0,
    RunDoorScene1,
};

/* 0x800F6C9C in DAT/ST2901T.BIN */
StageAreaUpdate g_kimotomaAAreaUpdatesStory12[] = {
    UpdateKimotomaA_Area0_Story12,
    UpdateKimotomaA_CentralArea_Story12,
};

/* 0x800F6CA4 in DAT/ST2901T.BIN */
StageAreaUpdate g_kimotomaAAreaUpdatesStory13To20[] = {
    UpdateKimotomaA_Area0_Story13To20,
    UpdateKimotomaA_CentralArea_Story13To20,
};

/* 0x800F6CAC in DAT/ST2901T.BIN */
StageAreaUpdate g_kimotomaAAreaUpdatesStory0To11[] = {
    DoNothing,
    DoNothing,
};

extern ActorFunc g_kimotomaATownspersonSubtypes[];
extern ActorFunc g_kimotomaATownspersonTalkingNpcSubtypes[];
extern ActorFunc g_kimotomaAServbotSubtypes[];
extern ActorFunc g_kimotomaALeopordoSubtypes[];
extern ActorFunc g_kimotomaAMachineGunCannonSubtypes[];
extern ModelFunc g_kimotomaARisingSmokeSubtypes[];

/* 0x800F6354 in DAT/ST2901T.BIN */
ActorFunc *g_kimotomaAActorTypes[32] = {
    g_kimotomaATownspersonSubtypes,           /* 0x00 */
    g_kimotomaATownspersonTalkingNpcSubtypes, /* 0x01 */
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,                                   /* 0x02..0x0A */
    g_kimotomaAServbotSubtypes,          /* 0x0B */
    0,                                   /* 0x0C */
    g_kimotomaALeopordoSubtypes,         /* 0x0D */
    0,                                   /* 0x0E */
    g_kimotomaAMachineGunCannonSubtypes, /* 0x0F */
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
    0 /* 0x10..0x1F */
};

/* 0x800F63D4 in DAT/ST29T.BIN */
/* Unused model type 0 has one null subtype. */
ModelFunc g_kimotomaAEmptyModelSubtypes[1] = { 0 };

/* 0x800F63DC in DAT/ST2901T.BIN */
ModelFunc *g_kimotomaAModelTypes[16] = {
    g_kimotomaAEmptyModelSubtypes, /* 0x00 */
    0,
    0,                              /* 0x01..0x02 */
    g_kimotomaARisingSmokeSubtypes, /* 0x03 */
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
    0 /* 0x04..0x0F */
};

/* clang-format off */
/* 0x800F6670 in DAT/ST29T.BIN */
EntitySpawn g_kimotomaAArea0Entities[2] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_PLAYER, 0x01, 0x00, 0, 0, 0, { 0, 0, 0, 0 }, 0, -1, -1024, 2048 },
    { LIST_END }
};

/* 0x800F6698 in DAT/ST29T.BIN */
EntitySpawn g_kimotomaAArea1Entities[2] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_PLAYER, 0x01, 0x00, 0, 0, 0, { 0, 0, 0, 0 }, 0, -1, -1024, 2048 },
    { LIST_END }
};

/* 0x800F66C0 in DAT/ST2901T.BIN */
EntitySpawn *g_kimotomaAAreaEntities[2] = { g_kimotomaAArea0Entities, g_kimotomaAArea1Entities };

/* 0x800F66C8 in DAT/ST29T.BIN */
GroupSpawn g_kimotomaASpawnGroup0[5] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x0D, 0, 0, 0, { 0, 0, 0, 0 }, -1024,    0,  256, 0, 1 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x0F, 0, 0, 0, { 0, 0, 0, 0 },  -336, -384,  256, 0, 2 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x0F, 0, 0, 0, { 0, 0, 0, 0 }, -1712, -384,  256, 0, 3 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x0F, 0, 0, 0, { 0, 0, 0, 0 },  1536, -384, -256, 0, 4 },
    { LIST_END }
};

/* 0x800F6740 in DAT/ST2901T.BIN */
GroupSpawn *g_kimotomaASpawnGroups[1] = { g_kimotomaASpawnGroup0 };

/* 0x800F6744 in DAT/ST29T.BIN */
SpawnTrigger g_kimotomaAAreas0To1SpawnTriggers[2] = {
    { 0, 0, 0, 0, -1, 1, 5, 4 },
    { LIST_END }
};

/* 0x800F6754 in DAT/ST2901T.BIN */
SpawnTrigger *g_kimotomaASpawnTriggers[2] = { g_kimotomaAAreas0To1SpawnTriggers, g_kimotomaAAreas0To1SpawnTriggers };

/* 0x800F675C in DAT/ST29T.BIN */
WalkRoutePoint g_kimotomaAWalkRoute0[8] = {
    { {  1,  7, -1, -1 }, -1536, 1152 },
    { {  0,  2, -1, -1 }, -1536, 2304 },
    { {  1,  3, -1, -1 },  -256, 2304 },
    { {  2,  4, -1, -1 },  -256, 1408 },
    { {  3,  5, -1, -1 },   768, 1408 },
    { {  4,  6, -1, -1 },   768, 2176 },
    { {  5,  7, -1, -1 },  1792, 2176 },
    { {  0,  6, -1, -1 },  1792, 1152 }
};

/* 0x800F679C in DAT/ST29T.BIN */
WalkRoutePoint g_kimotomaAWalkRoute1[4] = {
    { {  1,  3, -1, -1 }, -1280, -2048 },
    { {  0,  2, -1, -1 }, -1280,  -512 },
    { {  1,  3, -1, -1 },   512,  -512 },
    { {  0,  3, -1, -1 },     0, -2048 }
};

/* 0x800F67BC in DAT/ST29T.BIN */
WalkRoutePoint g_kimotomaAWalkRoute2[4] = {
    { {  1,  3, -1, -1 }, 1792, -1024 },
    { {  0,  2, -1, -1 }, 1152, -1024 },
    { {  1,  3, -1, -1 },  512, -2816 },
    { {  0,  3, -1, -1 }, 1792, -2816 }
};

/* 0x800F67DC in DAT/ST29T.BIN */
WalkRoutePoint g_kimotomaAWalkRoute3[4] = {
    { {  1,  3, -1, -1 }, -1024,  2048 },
    { {  0,  2, -1, -1 }, -1792,  2048 },
    { {  1,  3, -1, -1 }, -1792, -1280 },
    { {  0,  3, -1, -1 }, -1024, -1280 }
};

/* 0x800F67FC in DAT/ST2901T.BIN */
WalkRoutePoint *g_kimotomaAWalkRoutes[4] = { g_kimotomaAWalkRoute0, g_kimotomaAWalkRoute1, g_kimotomaAWalkRoute2,
                                             g_kimotomaAWalkRoute3 };

/* 0x800F680C in DAT/ST29T.BIN */
AreaDoor g_kimotomaAArea0Doors[3] = {
    { 0x00, 0, 0x02, 0, MESSAGE_DOOR_LOCKED, 0x29, 1, { 0, -384, 4064, 2048 }, { 256, -1, -3168, 2048 } },
    { 0x00, 0, 0x02, 0, MESSAGE_DOOR_LOCKED, 0x48, 1, { 0, 0, -4192, 0 },      { -1792, -610, 5632, 0 } },
    { LIST_END }
};

/* 0x800F6854 in DAT/ST29T.BIN */
AreaDoor g_kimotomaAArea1Doors[5] = {
    { 0x00, 0, 0x02, 0,  MESSAGE_DOOR_LOCKED, 0x29, 0, { 256, 0, -3424, 0 },       { 0, -385, 3776, 0 } },
    { 0x01, 0, 0x02, 0, MESSAGE_KIMOTOMA_A_UNDER_RECONSTRUCTION, 0x2A, 0, { -1280, 0, 4192, 2048 },   { 1024, -1, -384, 2048 } },
    { 0x01, 0, 0x02, 0, MESSAGE_KIMOTOMA_A_UNDER_RECONSTRUCTION, 0x2B, 0, { 1536, -384, 4192, 2048 }, { -512, -1, -288, 2048 } },
    { 0x00, 1, 0x12, 0,  MESSAGE_DOOR_LOCKED, 0x3C, 4, { 256, -384, 4208, 2048 },  { 0, 0, -2176, 2048 } },
    { LIST_END }
};

/* 0x800F68CC in DAT/ST2901T.BIN */
AreaDoor *g_kimotomaAAreaDoors[2] = { g_kimotomaAArea0Doors, g_kimotomaAArea1Doors };

/* 0x800F68F4 in DAT/ST2901T.BIN */
MapTileTextures g_kimotomaAMapTileTextures = {
    {
        { 0x00, 0xE0, 0x1F, 0xE0 }, { 0x00, 0x80, 0x1F, 0x80 }, { 0x20, 0x80, 0x3F, 0x80 }, { 0x40, 0x80, 0x5F, 0x80 },
        { 0x60, 0x80, 0x7F, 0x80 }, { 0x80, 0x80, 0x9F, 0x80 }, { 0xA0, 0x80, 0xBF, 0x80 }, { 0xC0, 0x80, 0xDF, 0x80 },
        { 0xE0, 0x80, 0xFF, 0x80 }, { 0x20, 0xE0, 0x3F, 0xE0 }, { 0x00, 0x00, 0x1F, 0x00 }, { 0x00, 0x00, 0x1F, 0x00 },
        { 0x00, 0x00, 0x1F, 0x00 }, { 0x00, 0x00, 0x1F, 0x00 }, { 0x00, 0x00, 0x1F, 0x00 }, { 0x00, 0x00, 0x1F, 0x00 },
        { 0x00, 0x00, 0x1F, 0x00 }, { 0x00, 0x00, 0x1F, 0x00 }, { 0x00, 0x00, 0x1F, 0x00 }, { 0x00, 0x00, 0x1F, 0x00 },
        { 0x00, 0x00, 0x1F, 0x00 }, { 0x00, 0x00, 0x1F, 0x00 }, { 0x00, 0x00, 0x1F, 0x00 }, { 0x00, 0x00, 0x1F, 0x00 },
        { 0x00, 0x00, 0x1F, 0x00 }, { 0x00, 0x00, 0x1F, 0x00 }, { 0x00, 0x00, 0x1F, 0x00 }, { 0x00, 0x00, 0x1F, 0x00 },
        { 0x00, 0x00, 0x1F, 0x00 }, { 0x00, 0x00, 0x1F, 0x00 }, { 0x00, 0x00, 0x1F, 0x00 }, { 0x00, 0x00, 0x1F, 0x00 }
    },
    {
        { 0x28, 0x29, 0x30, 0x31 }, { 0x00, 0x01, 0x08, 0x09 }, { 0x02, 0x03, 0x0A, 0x0B }, { 0x04, 0x05, 0x0C, 0x0D },
        { 0x10, 0x11, 0x18, 0x19 }, { 0x12, 0x13, 0x1A, 0x1B }, { 0x14, 0x15, 0x1C, 0x1D }, { 0x16, 0x17, 0x1E, 0x1F },
        { 0x27, 0x27, 0x27, 0x27 }, { 0x06, 0x07, 0x0E, 0x0F }, { 0x00, 0x00, 0x00, 0x00 }, { 0x00, 0x00, 0x00, 0x00 },
        { 0x00, 0x00, 0x00, 0x00 }, { 0x00, 0x00, 0x00, 0x00 }, { 0x00, 0x00, 0x00, 0x00 }, { 0x00, 0x00, 0x00, 0x00 },
        { 0x00, 0x00, 0x00, 0x00 }, { 0x00, 0x00, 0x00, 0x00 }, { 0x00, 0x00, 0x00, 0x00 }, { 0x00, 0x00, 0x00, 0x00 },
        { 0x00, 0x00, 0x00, 0x00 }, { 0x00, 0x00, 0x00, 0x00 }, { 0x00, 0x00, 0x00, 0x00 }, { 0x00, 0x00, 0x00, 0x00 },
        { 0x00, 0x00, 0x00, 0x00 }, { 0x00, 0x00, 0x00, 0x00 }, { 0x00, 0x00, 0x00, 0x00 }, { 0x00, 0x00, 0x00, 0x00 },
        { 0x00, 0x00, 0x00, 0x00 }, { 0x00, 0x00, 0x00, 0x00 }, { 0x00, 0x00, 0x00, 0x00 }, { 0x00, 0x00, 0x00, 0x00 }
    }
};

extern uint32_t g_kimotomaAAreas0To1Sky[];

/* 0x800F6668 in DAT/ST2901T.BIN and DAT/ST29T.BIN */
uint32_t *g_kimotomaABackdrops[2] = {
    g_kimotomaAAreas0To1Sky,
    g_kimotomaAAreas0To1Sky,
};

/* 0x800F6CB4 in DAT/ST2901T.BIN and DAT/ST29T.BIN */
StageAreaUpdate *g_kimotomaAAreaUpdates[21] = {
    g_kimotomaAAreaUpdatesStory0To11,
    g_kimotomaAAreaUpdatesStory0To11,
    g_kimotomaAAreaUpdatesStory0To11,
    g_kimotomaAAreaUpdatesStory0To11,
    g_kimotomaAAreaUpdatesStory0To11,
    g_kimotomaAAreaUpdatesStory0To11,
    g_kimotomaAAreaUpdatesStory0To11,
    g_kimotomaAAreaUpdatesStory0To11,
    g_kimotomaAAreaUpdatesStory0To11,
    g_kimotomaAAreaUpdatesStory0To11,
    g_kimotomaAAreaUpdatesStory0To11,
    g_kimotomaAAreaUpdatesStory0To11,
    g_kimotomaAAreaUpdatesStory12,
    g_kimotomaAAreaUpdatesStory13To20,
    g_kimotomaAAreaUpdatesStory13To20,
    g_kimotomaAAreaUpdatesStory13To20,
    g_kimotomaAAreaUpdatesStory13To20,
    g_kimotomaAAreaUpdatesStory13To20,
    g_kimotomaAAreaUpdatesStory13To20,
    g_kimotomaAAreaUpdatesStory13To20,
    g_kimotomaAAreaUpdatesStory13To20,
};

/* clang-format on */

/* 0x800F649C */
SmallEntityFunc g_kimotomaASmallTypes[] = {
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
};

/* 0x800F64DC */
BackgroundLayerSettings **g_kimotomaABackgroundLayers[] = {
    0,
    0,
};

/* 0x800F64E4 */
uint32_t g_kimotomaAAreas0To1Sky[97] = {
    0xF89870, 0xF89870, 0xF89870, 0xF89870, 0xF89870, 0xF89870, 0xF89870, 0xF89870, 0xF89870,   0xF89870, 0xF89870,
    0xF89870, 0xF89870, 0xF89870, 0xF89870, 0xF89870, 0xF89870, 0xF89870, 0xF89870, 0xF89870,   0xF89870, 0xF89870,
    0xF89870, 0xF89870, 0xF89870, 0xF89870, 0xF89870, 0xF89870, 0xF89870, 0xF89870, 0xF89870,   0xF89870, 0xF89870,
    0xF89870, 0xF89870, 0xF89870, 0xF89870, 0xF89870, 0xF89870, 0xF89870, 0xF89870, 0xF8F8EC,   0xF8F8EC, 0x506878,
    0x506878, 0x506878, 0x506878, 0x506878, 0x506878, 0x506878, 0x506878, 0x506878, 0x506878,   0x506878, 0x506878,
    0x506878, 0x506878, 0x506878, 0x506878, 0x506878, 0x506878, 0x506878, 0x506878, 0x506878,   0x506878, 0x506878,
    0x506878, 0x506878, 0x506878, 0x506878, 0x506878, 0x506878, 0x506878, 0x506878, 0x506878,   0x506878, 0x506878,
    0x506878, 0x506878, 0x506878, 0x506878, 0x506878, 0x506878, 0x506878, 0x506878, 0x506878,   0x506878, 0x506878,
    0x506878, 0x506878, 0x506878, 0x506878, 0x506878, 0x506878, 0x506878, 0x506878, 0xFFFFFFFF,
};

/* 0x800F68DC */
AreaCamera g_kimotomaAAreaCameras[2] = {
    { 0, 0, 160, 192, 2048, 80, 0 },
    { 0, 0, 160, 192, 2048, 80, 0 },
};

/* 0x800F69F4 */
uint32_t g_kimotomaAFogLevels[32] = {
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 1, 1, 2, 2, 2, 3, 3, 4, 4, 5, 5, 6, 7, 7, 7, 7, 7, 7, 7, 7, 7,
};

/* clang-format off */
/* 0x800F6A74 */
MapRenderSettings g_kimotomaAAreaDrawSettings[2] = {
    { { 0x40, 0x40, 0x40 }, 0, 13107, 4, 0, { 3584, 1792, 896 }, 1, { 3584, 1792, 896 }, 0, 1, 0, 0, 2560, 2816, 5632, 384 },
    { { 0x40, 0x40, 0x40 }, 0, 13107, 4, 0, { 2304, 1152, 576 }, 1, { 3584, 1792, 896 }, 0, 1, 0, 0, 1280, 1280, 2304, 384 },
};
/* clang-format on */

/* 0x800F6ABC */
/* An empty voice clip table; the stage setup sets g_stageVoiceClips to 0 instead. */
MainDiscSegment g_kimotomaAVoiceClips[1] = {
    { 0, 0, 0, { { 0, 0, 0 } } },
};

#if MML2_REGION_JP
/* 0x800F6AC4 */
MainDiscSegment g_kimotomaAVoiceClipsHigh[59] = {
    { 13, 0, 0, { { 0x80, 0, 352 } } },  { 13, 0, 352, { { 0x80, 0, 2464 } } },
    { 13, 0, 0, { { 0x81, 0, 1281 } } }, { 13, 0, 1280, { { 0x81, 0, 2913 } } },
    { 13, 0, 0, { { 0x82, 0, 1378 } } }, { 13, 0, 1376, { { 0x82, 0, 2210 } } },
    { 13, 0, 0, { { 0x83, 0, 707 } } },  { 13, 0, 704, { { 0x83, 0, 1635 } } },
    { 13, 0, 0, { { 0x84, 0, 1284 } } }, { 13, 0, 1280, { { 0x84, 0, 1636 } } },
    { 13, 0, 0, { { 0x85, 0, 773 } } },  { 13, 0, 768, { { 0x85, 0, 1829 } } },
    { 13, 0, 0, { { 0x86, 0, 1126 } } }, { 13, 0, 1120, { { 0x86, 0, 3238 } } },
    { 13, 0, 0, { { 0x87, 0, 871 } } },  { 13, 0, 864, { { 0x87, 0, 2823 } } },
    { 13, 0, 0, { { 0x88, 0, 2088 } } }, { 13, 0, 2080, { { 0x88, 0, 3240 } } },
    { 13, 0, 0, { { 0x89, 0, 681 } } },  { 13, 0, 672, { { 0x89, 0, 1097 } } },
    { 13, 0, 0, { { 0x8A, 0, 298 } } },  { 13, 0, 288, { { 0x8A, 0, 1290 } } },
    { 13, 0, 0, { { 0x8B, 0, 299 } } },  { 13, 0, 288, { { 0x8B, 0, 555 } } },
    { 13, 0, 0, { { 0x8C, 0, 364 } } },  { 13, 0, 352, { { 0x8C, 0, 556 } } },
    { 13, 0, 0, { { 0x8D, 0, 365 } } },  { 13, 0, 352, { { 0x8D, 0, 845 } } },
    { 13, 0, 0, { { 0x8E, 0, 974 } } },  { 13, 0, 960, { { 0x8E, 0, 1454 } } },
    { 13, 0, 0, { { 0x8F, 0, 463 } } },  { 13, 0, 448, { { 0x8F, 0, 911 } } },
    { 13, 0, 0, { { 0x90, 0, 368 } } },  { 13, 0, 352, { { 0x90, 0, 624 } } },
    { 13, 0, 0, { { 0x91, 0, 625 } } },  { 13, 0, 608, { { 0x91, 0, 1201 } } },
    { 13, 0, 0, { { 0x92, 0, 2002 } } }, { 13, 0, 1984, { { 0x92, 0, 2930 } } },
    { 13, 0, 0, { { 0x93, 0, 947 } } },  { 13, 0, 928, { { 0x93, 0, 1523 } } },
    { 13, 0, 0, { { 0x94, 0, 628 } } },  { 13, 0, 608, { { 0x94, 0, 1428 } } },
    { 13, 0, 0, { { 0x95, 0, 725 } } },  { 13, 0, 704, { { 0x95, 0, 1685 } } },
    { 13, 0, 0, { { 0x96, 0, 534 } } },  { 13, 0, 512, { { 0x96, 0, 918 } } },
    { 13, 0, 0, { { 0x97, 0, 631 } } },  { 13, 0, 608, { { 0x97, 0, 1655 } } },
    { 13, 0, 0, { { 0x98, 0, 888 } } },  { 13, 0, 864, { { 0x98, 0, 1720 } } },
    { 13, 0, 0, { { 0x99, 0, 537 } } },  { 13, 0, 512, { { 0x99, 0, 825 } } },
    { 13, 0, 0, { { 0x9A, 0, 602 } } },  { 13, 0, 576, { { 0x9A, 0, 1850 } } },
    { 13, 0, 0, { { 0x9B, 0, 283 } } },  { 13, 0, 256, { { 0x9B, 0, 955 } } },
    { 13, 0, 0, { { 0x9C, 0, 476 } } },  { 13, 0, 448, { { 0x9C, 0, 1244 } } },
    { 13, 0, 0, { { 0x9D, 0, 701 } } },
};
#else
/* 0x800F6AC4 */
MainDiscSegment g_kimotomaAVoiceClipsHigh[59] = {
    { 13, 0, 0, { { 0x80, 0, 352 } } },  { 13, 0, 352, { { 0x80, 0, 1792 } } },
    { 13, 0, 0, { { 0x81, 0, 1185 } } }, { 13, 0, 1184, { { 0x81, 0, 2785 } } },
    { 13, 0, 0, { { 0x82, 0, 1282 } } }, { 13, 0, 1280, { { 0x82, 0, 1794 } } },
    { 13, 0, 0, { { 0x83, 0, 643 } } },  { 13, 0, 640, { { 0x83, 0, 1251 } } },
    { 13, 0, 0, { { 0x84, 0, 1124 } } }, { 13, 0, 1120, { { 0x84, 0, 1412 } } },
    { 13, 0, 0, { { 0x85, 0, 773 } } },  { 13, 0, 768, { { 0x85, 0, 1477 } } },
    { 13, 0, 0, { { 0x86, 0, 838 } } },  { 13, 0, 832, { { 0x86, 0, 2630 } } },
    { 13, 0, 0, { { 0x87, 0, 519 } } },  { 13, 0, 512, { { 0x87, 0, 1959 } } },
    { 13, 0, 0, { { 0x88, 0, 1992 } } }, { 13, 0, 1984, { { 0x88, 0, 2760 } } },
    { 13, 0, 0, { { 0x89, 0, 489 } } },  { 13, 0, 480, { { 0x89, 0, 937 } } },
    { 13, 0, 0, { { 0x8A, 0, 298 } } },  { 13, 0, 288, { { 0x8A, 0, 970 } } },
    { 13, 0, 0, { { 0x8B, 0, 299 } } },  { 13, 0, 288, { { 0x8B, 0, 555 } } },
    { 13, 0, 0, { { 0x8C, 0, 300 } } },  { 13, 0, 288, { { 0x8C, 0, 492 } } },
    { 13, 0, 0, { { 0x8D, 0, 301 } } },  { 13, 0, 288, { { 0x8D, 0, 653 } } },
    { 13, 0, 0, { { 0x8E, 0, 942 } } },  { 13, 0, 928, { { 0x8E, 0, 1326 } } },
    { 13, 0, 0, { { 0x8F, 0, 463 } } },  { 13, 0, 448, { { 0x8F, 0, 815 } } },
    { 13, 0, 0, { { 0x90, 0, 368 } } },  { 13, 0, 352, { { 0x90, 0, 592 } } },
    { 13, 0, 0, { { 0x91, 0, 497 } } },  { 13, 0, 480, { { 0x91, 0, 945 } } },
    { 13, 0, 0, { { 0x92, 0, 1938 } } }, { 13, 0, 1920, { { 0x92, 0, 2674 } } },
    { 13, 0, 0, { { 0x93, 0, 755 } } },  { 13, 0, 736, { { 0x93, 0, 1299 } } },
    { 13, 0, 0, { { 0x94, 0, 596 } } },  { 13, 0, 576, { { 0x94, 0, 1236 } } },
    { 13, 0, 0, { { 0x95, 0, 693 } } },  { 13, 0, 672, { { 0x95, 0, 1653 } } },
    { 13, 0, 0, { { 0x96, 0, 534 } } },  { 13, 0, 512, { { 0x96, 0, 790 } } },
    { 13, 0, 0, { { 0x97, 0, 599 } } },  { 13, 0, 576, { { 0x97, 0, 1623 } } },
    { 13, 0, 0, { { 0x98, 0, 856 } } },  { 13, 0, 832, { { 0x98, 0, 1656 } } },
    { 13, 0, 0, { { 0x99, 0, 537 } } },  { 13, 0, 512, { { 0x99, 0, 825 } } },
    { 13, 0, 0, { { 0x9A, 0, 602 } } },  { 13, 0, 576, { { 0x9A, 0, 1658 } } },
    { 13, 0, 0, { { 0x9B, 0, 283 } } },  { 13, 0, 256, { { 0x9B, 0, 795 } } },
    { 13, 0, 0, { { 0x9C, 0, 476 } } },  { 13, 0, 448, { { 0x9C, 0, 1116 } } },
    { 13, 0, 0, { { 0x9D, 0, 605 } } },
};
#endif

/* 0x800F6DBC */
AutoNavMarker g_kimotomaAEarlyAutoNavExits[50] = {
    { 0xBEAC0048, 0, 0 },  { 0xC46A0148, 0, 0 },  { 0x537D023C, 0, 0 },   { 0x80760029, 256, -3424 },
    { 42, -1280, 4192 },   { 43, 1536, 4192 },    { 1084, 256, 4208 },    { 297, 0, 4064 },
    { 328, 0, -4192 },     { 297, 1024, -608 },   { 298, -1024, 1120 },   { 554, 256, 1104 },
    { 810, -768, -80 },    { 42, 256, -1632 },    { 1066, 1104, 1280 },   { 59, 256, 1632 },
    { 42, 128, -464 },     { 42, 128, 464 },      { 298, -528, 768 },     { 297, -512, -608 },
    { 299, 96, 256 },      { 43, -3648, -1024 },  { 555, -2480, 768 },    { 811, 2456, 1280 },
    { 44, 4672, -768 },    { 299, -472, 256 },    { 811, 464, 636 },      { 299, 1488, 256 },
    { 555, -1488, 256 },   { 299, -608, 0 },      { 298, 256, -4192 },    { 315, -1792, 4192 },
    { 59, 256, -1632 },    { 60, 2144, 256 },     { 315, -3744, 1536 },   { 316, 3744, 1024 },
    { 60, -3744, 1024 },   { 572, 3072, -2720 },  { 38, 0, 0 },           { 316, -2048, 4256 },
    { 828, -2048, -4256 }, { 572, -512, 4256 },   { 1084, -1536, -4256 }, { 297, 0, -2752 },
    { 828, 0, 2720 },      { 260, 2816, -1744 },  { 328, 256, -256 },     { 41, -1792, 6400 },
    { 72, 11520, -768 },   { 80, -14080, -9264 },
};

/* 0x800F6F4C */
AutoNavMarker g_kimotomaALateAutoNavExits[50] = {
    { 0x637D033C, 0, 0 },  { 0xC46A0148, 0, 0 },  { 0x537D023C, 0, 0 }, { 0x80760029, 256, -3424 },
    { 42, -1280, 4192 },   { 43, 1536, 4192 },    { 1084, 256, 4208 },  { 297, 0, 4064 },
    { 328, 0, -4192 },     { 297, 1024, -608 },   { 298, -1024, 1120 }, { 554, 256, 1104 },
    { 810, -768, -80 },    { 42, 256, -1632 },    { 1066, 1104, 1280 }, { 59, 256, 1632 },
    { 42, 128, -464 },     { 42, 128, 464 },      { 298, -528, 768 },   { 297, -512, -608 },
    { 299, 96, 256 },      { 43, -3648, -1024 },  { 555, -2480, 768 },  { 811, 2456, 1280 },
    { 44, 4672, -768 },    { 299, -472, 256 },    { 811, 464, 636 },    { 299, 1488, 256 },
    { 555, -1488, 256 },   { 299, -608, 0 },      { 298, 256, -4192 },  { 315, -1792, 4192 },
    { 59, 256, -1632 },    { 60, 2144, 256 },     { 315, -3744, 1536 }, { 316, 3744, 1024 },
    { 60, -3744, 1024 },   { 572, 3072, -2720 },  { 38, 0, 0 },         { 316, -2048, 4256 },
    { 828, -2048, -4256 }, { 260, 208, 256 },     { 572, -512, 4256 },  { 1084, -1536, -4256 },
    { 297, 0, -2752 },     { 828, 0, 2720 },      { 328, 256, -256 },   { 41, -1792, 6400 },
    { 72, 11520, -768 },   { 80, -14080, -9264 },
};

/* 0x800F70DC */
uint32_t g_kimotomaAEarlyAutoNavAreas[25] = {
    0x1000104, 0x1010050, 0x1020026, 0x4030129, 0x2071029, 0x409102A, 0x30D112A, 0x110122A, 0x111132A,
    0x112142A, 0x213102B, 0x415112B, 0x219122B, 0x21B132B, 0x11D102C, 0x21E103B, 0x220113B, 0x222103C,
    0x224113C, 0x326123C, 0x229133C, 0x22B143C, 0x22D1048, 0x32F1148, 0x7E0FFFF,
};

/* 0x800F7140 */
uint32_t g_kimotomaALateAutoNavAreas[25] = {
    0x1000104, 0x1010050, 0x1020026, 0x4030129, 0x2071029, 0x409102A, 0x30D112A, 0x110122A, 0x111132A,
    0x112142A, 0x213102B, 0x415112B, 0x219122B, 0x21B132B, 0x11D102C, 0x21E103B, 0x220113B, 0x222103C,
    0x224113C, 0x326123C, 0x329133C, 0x22C143C, 0x12E1048, 0x32F1148, 0x7E0FFFF,
};

/* The tables a load of their file puts back */
const FileTable g_fileTables_stage_kimotoma_a_data[] = {
    {"DAT/ST2901T.BIN", (void *)&g_kimotomaAActorTypes, sizeof(g_kimotomaAActorTypes)},
    {"DAT/ST2901T.BIN", (void *)&g_kimotomaAArea0Doors, sizeof(g_kimotomaAArea0Doors)},
    {"DAT/ST2901T.BIN", (void *)&g_kimotomaAArea0Entities, sizeof(g_kimotomaAArea0Entities)},
    {"DAT/ST2901T.BIN", (void *)&g_kimotomaAArea1Doors, sizeof(g_kimotomaAArea1Doors)},
    {"DAT/ST2901T.BIN", (void *)&g_kimotomaAArea1Entities, sizeof(g_kimotomaAArea1Entities)},
    {"DAT/ST2901T.BIN", (void *)&g_kimotomaAAreaCameras, sizeof(g_kimotomaAAreaCameras)},
    {"DAT/ST2901T.BIN", (void *)&g_kimotomaAAreaDoors, sizeof(g_kimotomaAAreaDoors)},
    {"DAT/ST2901T.BIN", (void *)&g_kimotomaAAreaDrawSettings, sizeof(g_kimotomaAAreaDrawSettings)},
    {"DAT/ST2901T.BIN", (void *)&g_kimotomaAAreaEntities, sizeof(g_kimotomaAAreaEntities)},
    {"DAT/ST2901T.BIN", (void *)&g_kimotomaAAreaUpdates, sizeof(g_kimotomaAAreaUpdates)},
    {"DAT/ST2901T.BIN", (void *)&g_kimotomaAAreaUpdatesStory0To11, sizeof(g_kimotomaAAreaUpdatesStory0To11)},
    {"DAT/ST2901T.BIN", (void *)&g_kimotomaAAreaUpdatesStory12, sizeof(g_kimotomaAAreaUpdatesStory12)},
    {"DAT/ST2901T.BIN", (void *)&g_kimotomaAAreaUpdatesStory13To20, sizeof(g_kimotomaAAreaUpdatesStory13To20)},
    {"DAT/ST2901T.BIN", (void *)&g_kimotomaAAreas0To1Sky, sizeof(g_kimotomaAAreas0To1Sky)},
    {"DAT/ST2901T.BIN", (void *)&g_kimotomaAAreas0To1SpawnTriggers, sizeof(g_kimotomaAAreas0To1SpawnTriggers)},
    {"DAT/ST2901T.BIN", (void *)&g_kimotomaABackdrops, sizeof(g_kimotomaABackdrops)},
    {"DAT/ST2901T.BIN", (void *)&g_kimotomaABackgroundLayers, sizeof(g_kimotomaABackgroundLayers)},
    {"DAT/ST2901T.BIN", (void *)&g_kimotomaAEarlyAutoNavAreas, sizeof(g_kimotomaAEarlyAutoNavAreas)},
    {"DAT/ST2901T.BIN", (void *)&g_kimotomaAEarlyAutoNavExits, sizeof(g_kimotomaAEarlyAutoNavExits)},
    {"DAT/ST2901T.BIN", (void *)&g_kimotomaAEmptyModelSubtypes, sizeof(g_kimotomaAEmptyModelSubtypes)},
    {"DAT/ST2901T.BIN", (void *)&g_kimotomaAEventScenes, sizeof(g_kimotomaAEventScenes)},
    {"DAT/ST2901T.BIN", (void *)&g_kimotomaAFogLevels, sizeof(g_kimotomaAFogLevels)},
    {"DAT/ST2901T.BIN", (void *)&g_kimotomaALateAutoNavAreas, sizeof(g_kimotomaALateAutoNavAreas)},
    {"DAT/ST2901T.BIN", (void *)&g_kimotomaALateAutoNavExits, sizeof(g_kimotomaALateAutoNavExits)},
    {"DAT/ST2901T.BIN", (void *)&g_kimotomaALeopordoSubtypes, sizeof(g_kimotomaALeopordoSubtypes)},
    {"DAT/ST2901T.BIN", (void *)&g_kimotomaAMachineGunCannonSubtypes, sizeof(g_kimotomaAMachineGunCannonSubtypes)},
    {"DAT/ST2901T.BIN", (void *)&g_kimotomaAMapTileTextures, sizeof(g_kimotomaAMapTileTextures)},
    {"DAT/ST2901T.BIN", (void *)&g_kimotomaAModelTypes, sizeof(g_kimotomaAModelTypes)},
    {"DAT/ST2901T.BIN", (void *)&g_kimotomaAObjectTypes, sizeof(g_kimotomaAObjectTypes)},
    {"DAT/ST2901T.BIN", (void *)&g_kimotomaARisingSmokeSubtypes, sizeof(g_kimotomaARisingSmokeSubtypes)},
    {"DAT/ST2901T.BIN", (void *)&g_kimotomaAServbotSubtypes, sizeof(g_kimotomaAServbotSubtypes)},
    {"DAT/ST2901T.BIN", (void *)&g_kimotomaASmallTypes, sizeof(g_kimotomaASmallTypes)},
    {"DAT/ST2901T.BIN", (void *)&g_kimotomaASpawnGroup0, sizeof(g_kimotomaASpawnGroup0)},
    {"DAT/ST2901T.BIN", (void *)&g_kimotomaASpawnGroups, sizeof(g_kimotomaASpawnGroups)},
    {"DAT/ST2901T.BIN", (void *)&g_kimotomaASpawnTriggers, sizeof(g_kimotomaASpawnTriggers)},
    {"DAT/ST2901T.BIN", (void *)&g_kimotomaATownspersonSubtypes, sizeof(g_kimotomaATownspersonSubtypes)},
    {"DAT/ST2901T.BIN", (void *)&g_kimotomaATownspersonTalkingNpcSubtypes, sizeof(g_kimotomaATownspersonTalkingNpcSubtypes)},
    {"DAT/ST2901T.BIN", (void *)&g_kimotomaAUnitTypes, sizeof(g_kimotomaAUnitTypes)},
    {"DAT/ST2901T.BIN", (void *)&g_kimotomaAVoiceClips, sizeof(g_kimotomaAVoiceClips)},
    {"DAT/ST2901T.BIN", (void *)&g_kimotomaAVoiceClipsHigh, sizeof(g_kimotomaAVoiceClipsHigh)},
    {"DAT/ST2901T.BIN", (void *)&g_kimotomaAWalkRoute0, sizeof(g_kimotomaAWalkRoute0)},
    {"DAT/ST2901T.BIN", (void *)&g_kimotomaAWalkRoute1, sizeof(g_kimotomaAWalkRoute1)},
    {"DAT/ST2901T.BIN", (void *)&g_kimotomaAWalkRoute2, sizeof(g_kimotomaAWalkRoute2)},
    {"DAT/ST2901T.BIN", (void *)&g_kimotomaAWalkRoute3, sizeof(g_kimotomaAWalkRoute3)},
    {"DAT/ST2901T.BIN", (void *)&g_kimotomaAWalkRoutes, sizeof(g_kimotomaAWalkRoutes)},
    {"DAT/ST29T.BIN", (void *)&g_kimotomaAActorTypes, sizeof(g_kimotomaAActorTypes)},
    {"DAT/ST29T.BIN", (void *)&g_kimotomaAArea0Doors, sizeof(g_kimotomaAArea0Doors)},
    {"DAT/ST29T.BIN", (void *)&g_kimotomaAArea0Entities, sizeof(g_kimotomaAArea0Entities)},
    {"DAT/ST29T.BIN", (void *)&g_kimotomaAArea1Doors, sizeof(g_kimotomaAArea1Doors)},
    {"DAT/ST29T.BIN", (void *)&g_kimotomaAArea1Entities, sizeof(g_kimotomaAArea1Entities)},
    {"DAT/ST29T.BIN", (void *)&g_kimotomaAAreaCameras, sizeof(g_kimotomaAAreaCameras)},
    {"DAT/ST29T.BIN", (void *)&g_kimotomaAAreaDoors, sizeof(g_kimotomaAAreaDoors)},
    {"DAT/ST29T.BIN", (void *)&g_kimotomaAAreaDrawSettings, sizeof(g_kimotomaAAreaDrawSettings)},
    {"DAT/ST29T.BIN", (void *)&g_kimotomaAAreaEntities, sizeof(g_kimotomaAAreaEntities)},
    {"DAT/ST29T.BIN", (void *)&g_kimotomaAAreaUpdates, sizeof(g_kimotomaAAreaUpdates)},
    {"DAT/ST29T.BIN", (void *)&g_kimotomaAAreaUpdatesStory0To11, sizeof(g_kimotomaAAreaUpdatesStory0To11)},
    {"DAT/ST29T.BIN", (void *)&g_kimotomaAAreaUpdatesStory12, sizeof(g_kimotomaAAreaUpdatesStory12)},
    {"DAT/ST29T.BIN", (void *)&g_kimotomaAAreaUpdatesStory13To20, sizeof(g_kimotomaAAreaUpdatesStory13To20)},
    {"DAT/ST29T.BIN", (void *)&g_kimotomaAAreas0To1Sky, sizeof(g_kimotomaAAreas0To1Sky)},
    {"DAT/ST29T.BIN", (void *)&g_kimotomaAAreas0To1SpawnTriggers, sizeof(g_kimotomaAAreas0To1SpawnTriggers)},
    {"DAT/ST29T.BIN", (void *)&g_kimotomaABackdrops, sizeof(g_kimotomaABackdrops)},
    {"DAT/ST29T.BIN", (void *)&g_kimotomaABackgroundLayers, sizeof(g_kimotomaABackgroundLayers)},
    {"DAT/ST29T.BIN", (void *)&g_kimotomaAEarlyAutoNavAreas, sizeof(g_kimotomaAEarlyAutoNavAreas)},
    {"DAT/ST29T.BIN", (void *)&g_kimotomaAEarlyAutoNavExits, sizeof(g_kimotomaAEarlyAutoNavExits)},
    {"DAT/ST29T.BIN", (void *)&g_kimotomaAEmptyModelSubtypes, sizeof(g_kimotomaAEmptyModelSubtypes)},
    {"DAT/ST29T.BIN", (void *)&g_kimotomaAEventScenes, sizeof(g_kimotomaAEventScenes)},
    {"DAT/ST29T.BIN", (void *)&g_kimotomaAFogLevels, sizeof(g_kimotomaAFogLevels)},
    {"DAT/ST29T.BIN", (void *)&g_kimotomaALateAutoNavAreas, sizeof(g_kimotomaALateAutoNavAreas)},
    {"DAT/ST29T.BIN", (void *)&g_kimotomaALateAutoNavExits, sizeof(g_kimotomaALateAutoNavExits)},
    {"DAT/ST29T.BIN", (void *)&g_kimotomaALeopordoSubtypes, sizeof(g_kimotomaALeopordoSubtypes)},
    {"DAT/ST29T.BIN", (void *)&g_kimotomaAMachineGunCannonSubtypes, sizeof(g_kimotomaAMachineGunCannonSubtypes)},
    {"DAT/ST29T.BIN", (void *)&g_kimotomaAMapTileTextures, sizeof(g_kimotomaAMapTileTextures)},
    {"DAT/ST29T.BIN", (void *)&g_kimotomaAModelTypes, sizeof(g_kimotomaAModelTypes)},
    {"DAT/ST29T.BIN", (void *)&g_kimotomaAObjectTypes, sizeof(g_kimotomaAObjectTypes)},
    {"DAT/ST29T.BIN", (void *)&g_kimotomaARisingSmokeSubtypes, sizeof(g_kimotomaARisingSmokeSubtypes)},
    {"DAT/ST29T.BIN", (void *)&g_kimotomaAServbotSubtypes, sizeof(g_kimotomaAServbotSubtypes)},
    {"DAT/ST29T.BIN", (void *)&g_kimotomaASmallTypes, sizeof(g_kimotomaASmallTypes)},
    {"DAT/ST29T.BIN", (void *)&g_kimotomaASpawnGroup0, sizeof(g_kimotomaASpawnGroup0)},
    {"DAT/ST29T.BIN", (void *)&g_kimotomaASpawnGroups, sizeof(g_kimotomaASpawnGroups)},
    {"DAT/ST29T.BIN", (void *)&g_kimotomaASpawnTriggers, sizeof(g_kimotomaASpawnTriggers)},
    {"DAT/ST29T.BIN", (void *)&g_kimotomaATownspersonSubtypes, sizeof(g_kimotomaATownspersonSubtypes)},
    {"DAT/ST29T.BIN", (void *)&g_kimotomaATownspersonTalkingNpcSubtypes, sizeof(g_kimotomaATownspersonTalkingNpcSubtypes)},
    {"DAT/ST29T.BIN", (void *)&g_kimotomaAUnitTypes, sizeof(g_kimotomaAUnitTypes)},
    {"DAT/ST29T.BIN", (void *)&g_kimotomaAVoiceClips, sizeof(g_kimotomaAVoiceClips)},
    {"DAT/ST29T.BIN", (void *)&g_kimotomaAVoiceClipsHigh, sizeof(g_kimotomaAVoiceClipsHigh)},
    {"DAT/ST29T.BIN", (void *)&g_kimotomaAWalkRoute0, sizeof(g_kimotomaAWalkRoute0)},
    {"DAT/ST29T.BIN", (void *)&g_kimotomaAWalkRoute1, sizeof(g_kimotomaAWalkRoute1)},
    {"DAT/ST29T.BIN", (void *)&g_kimotomaAWalkRoute2, sizeof(g_kimotomaAWalkRoute2)},
    {"DAT/ST29T.BIN", (void *)&g_kimotomaAWalkRoute3, sizeof(g_kimotomaAWalkRoute3)},
    {"DAT/ST29T.BIN", (void *)&g_kimotomaAWalkRoutes, sizeof(g_kimotomaAWalkRoutes)},
    {0},
};
