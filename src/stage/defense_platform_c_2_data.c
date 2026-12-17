#include "background_layer_data.h"
#include "defense_platform_loading.h"
#include "entity.h"
#include "entity_pool_updates.h"
#include "entity_spawn.h"
#include "game_functions.h"
#include "game_globals.h"
#include "handler_tables.h"
#include "stage_tables.h"
#include "state_tables.h"
#include "walk_routes.h"

#include "player.h"
#include "map_rooms.h"
#include "menu_data.h"
#include "scalar_types.h"
#include "weapon.h"
#include "main_disc.h"
#include "message_ids.h"
void UpdateTownsperson(Actor *self);
void UpdateTownsperson_TalkingNpc(Actor *self);
void UpdateTownsperson_FlutterA_TalkingNpc(Actor *self);
void UpdateBirdbot_DefensePlatformC(Actor *self);
void UpdateRoll_Variant0(Actor *self);
void UpdateGunTurret(Actor *self);
void UpdateWeaponDevelopmentPreview(Actor *self);
void UpdateExaminableObject(Model *self);
void UpdateGlydeDracheAce_RuminoaCity(Model *self);
void UpdateRollWorkshop(Model *self);
void UpdateAttachedGlow(Unit *self);
void RunDoorScene0(EventScene *scene);
void RunDoorScene2(EventScene *scene);
void RunEventScene8(EventScene *scene);

/* 0x800F5140 in DAT/ST1902T.BIN */
ActorFunc g_defensePlatformCTownspersonSubtypes[] = {
    UpdateTownsperson,
};

/* 0x800F5144 in DAT/ST1902T.BIN */
ActorFunc g_defensePlatformCTownspersonTalkingNpcSubtypes[] = {
    UpdateTownsperson_TalkingNpc,
};

/* 0x800F5148 in DAT/ST1902T.BIN */
ActorFunc g_defensePlatformCBirdbotSubtypes[] = {
    UpdateBirdbot_DefensePlatformC,
};

/* 0x800F514C in DAT/ST1902T.BIN */
ActorFunc g_defensePlatformCRollSubtypes[] = {
    UpdateRoll_Variant0,
};

/* 0x800F5150 in DAT/ST1902T.BIN */
ActorFunc g_defensePlatformCGunTurretSubtypes[] = {
    UpdateGunTurret,
};

/* 0x800F5154 in DAT/ST1902T.BIN */
ActorFunc g_defensePlatformCWeaponDevelopmentPreviewSubtypes[] = {
    UpdateWeaponDevelopmentPreview,
};

/* 0x800F52F0 in DAT/ST1902T.BIN */
ModelFunc g_defensePlatformCExaminableObjectSubtypes[] = {
    UpdateExaminableObject,
};

/* 0x800F52F4 in DAT/ST1902T.BIN */
ModelFunc g_defensePlatformCGlydeDracheAceSubtypes[] = {
    UpdateGlydeDracheAce_RuminoaCity,
};

/* 0x800F52F8 in DAT/ST1902T.BIN */
ModelFunc g_defensePlatformCRollWorkshopSubtypes[] = {
    UpdateRollWorkshop,
};

/* 0x800F53EC in DAT/ST1902T.BIN */
UnitFunc g_defensePlatformCUnitTypes[] = {
    0, 0, 0, 0, 0, 0, UpdateAttachedGlow,
};

/* 0x800F5950 in DAT/ST1902T.BIN */
EventSceneStepFunc g_defensePlatformCEventScenes[] = {
    RunDoorScene0, 0, RunDoorScene2, 0, 0, 0, 0, 0, RunEventScene8,
};

/* 0x800F5158 in DAT/ST1902T.BIN */
ActorFunc *g_defensePlatformCActorTypes[102] = {
    g_defensePlatformCTownspersonSubtypes,           /* 0x00 */
    g_defensePlatformCTownspersonTalkingNpcSubtypes, /* 0x01 */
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
    0,                                 /* 0x02..0x2C */
    g_defensePlatformCBirdbotSubtypes, /* 0x2D */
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
    0,
    0,
    0,
    0,
    0,                                   /* 0x2E..0x5F */
    g_defensePlatformCRollSubtypes,      /* 0x60 */
    0,                                   /* 0x61 */
    g_defensePlatformCGunTurretSubtypes, /* 0x62 */
    0,
    0,                                                 /* 0x63..0x64 */
    g_defensePlatformCWeaponDevelopmentPreviewSubtypes /* 0x65 */
};

/* 0x800F52FC in DAT/ST1902T.BIN */
ModelFunc *g_defensePlatformCModelTypes[59] = {
    g_defensePlatformCExaminableObjectSubtypes, /* 0x00 */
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
    0,                                        /* 0x01..0x1A */
    g_defensePlatformCGlydeDracheAceSubtypes, /* 0x1B */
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
    0,                                     /* 0x1C..0x39 */
    g_defensePlatformCRollWorkshopSubtypes /* 0x3A */
};

/* clang-format off */
/* 0x800F5700 in DAT/ST19T.BIN */
GroupSpawn g_defensePlatformCSpawnGroup0[1] = {
    { LIST_END }
};

/* 0x800F5718 in DAT/ST1902T.BIN */
GroupSpawn *g_defensePlatformCSpawnGroups[1] = { g_defensePlatformCSpawnGroup0 };

/* 0x800F571C in DAT/ST19T.BIN */
SpawnTrigger g_defensePlatformCAreas0To3SpawnTriggers[2] = {
    { 0, 0, 0, 0, -1, 1, 5, 4 },
    { LIST_END }
};

/* 0x800F572C in DAT/ST1902T.BIN */
SpawnTrigger *g_defensePlatformCSpawnTriggers[4] = { g_defensePlatformCAreas0To3SpawnTriggers,
                                                     g_defensePlatformCAreas0To3SpawnTriggers,
                                                     g_defensePlatformCAreas0To3SpawnTriggers,
                                                     g_defensePlatformCAreas0To3SpawnTriggers };

extern WalkRoutePoint g_defensePlatformCWalkRoute0And1And2[];

/* 0x800F576C in DAT/ST1902T.BIN and DAT/ST19T.BIN */
WalkRoutePoint *g_defensePlatformCWalkRoutes[3] = {
    g_defensePlatformCWalkRoute0And1And2,
    g_defensePlatformCWalkRoute0And1And2,
    g_defensePlatformCWalkRoute0And1And2,
};

/* 0x800F541C in DAT/ST19T.BIN */
uint32_t g_defensePlatformCAreas2To3Sky[97] = {
    0x00FFA878, 0x00FFA878, 0x00FFA878, 0x00FFA878, 0x00FFA878, 0x00FFA878, 0x00FFA878, 0x00FFA878, 0x00FFA878,
    0x00FFA878, 0x00FFA878, 0x00FFA878, 0x00FFA878, 0x00FFA878, 0x00FFA878, 0x00FFA878, 0x00FFA878, 0x00FFA878,
    0x00FFA878, 0x00FFA878, 0x00FFA878, 0x00FFB080, 0x00FFB080, 0x00FFB882, 0x00FFB882, 0x00FFC088, 0x00FFC088,
    0x00FFC88E, 0x00FFC88E, 0x00FFD097, 0x00FFD097, 0x00FFD8A0, 0x00FFD8A0, 0x00FFD8A0, 0x00FFD8A0, 0x00FFD8A0,
    0x00FFD8A0, 0x00FFD8A0, 0x00FFD8A0, 0x00FFD8A0, 0x00FFD8A0, 0x00FFD8A0, 0x00FFD8A0, 0x00FFD8A0, 0x00FFD8A0,
    0x00FFD8A0, 0x00FFD8A0, 0x00FFD8A0, 0x00FFD8A0, 0x00FFD8A0, 0x00FFD8A0, 0x00FFD8A0, 0x00FFD8A0, 0x00FFD8A0,
    0x00FFD8A0, 0x00FFD8A0, 0x00FFD8A0, 0x00FFD8A0, 0x00FFD8A0, 0x00FFD8A0, 0x00FFD8A0, 0x00FFD8A0, 0x00FFD8A0,
    0x00FFD8A0, 0x00FFD8A0, 0x00FFD8A0, 0x00FFD8A0, 0x00FFD8A0, 0x00FFD8A0, 0x00FFD8A0, 0x00FFD8A0, 0x00FFD8A0,
    0x00FFD8A0, 0x00FFD8A0, 0x00FFD8A0, 0x00FFD8A0, 0x00FFD8A0, 0x00FFD8A0, 0x00FFD8A0, 0x00FFD8A0, 0x00FFD8A0,
    0x00FFD8A0, 0x00FFD8A0, 0x00FFD8A0, 0x00FFD8A0, 0x00FFD8A0, 0x00FFD8A0, 0x00FFD8A0, 0x00FFD8A0, 0x00FFD8A0,
    0x00FFD8A0, 0x00FFD8A0, 0x00FFD8A0, 0x00FFD8A0, 0x00FFD8A0, 0x00FFD8A0, 0xFFFFFFFF
};

/* 0x800F55A0 in DAT/ST1902T.BIN */
uint32_t *g_defensePlatformCBackdrops[4] = { 0, 0, g_defensePlatformCAreas2To3Sky, g_defensePlatformCAreas2To3Sky };

/* 0x800F55B0 in DAT/ST19T.BIN */
EntitySpawn g_defensePlatformCArea0Entities[6] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_PLAYER, 0x01, 0x00, 0,  0, 0, { 0, 0, 0, 0 },      768, -2049,  1856,     0 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR,  0x02, 0x00, 0, 62, 0, { 0, 128, 0, MESSAGE_DEFENSE_PLATFORM_C_GUNNER_TALK }, -1152,    -1,  1408, 64512 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR,  0x02, 0x00, 0, 61, 0, { 1, 128, 1, MESSAGE_DEFENSE_PLATFORM_C_RED_LIGHT_GUARD_TALK }, -1408,    -1, -1024, 64128 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR,  0x02, 0x00, 0,  0, 0, { 2, 128, 2, MESSAGE_DEFENSE_PLATFORM_C_DIGGER_TALK },  1408,    -1,  -128,  1024 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR,  0x02, 0x62, 0,  3, 0, { 0, 0, 0, 0 },    -1536, -2048,  1280,     0 },
    { LIST_END }
};

/* 0x800F5628 in DAT/ST19T.BIN */
EntitySpawn g_defensePlatformCArea1Entities[6] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_PLAYER, 0x01, 0x00, 0,  0, 0, { 0, 0, 0, 0 },     -768,  0,  1280,    0 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR,  0x02, 0x00, 0, 46, 0, { 0, 16, 0, MESSAGE_DEFENSE_PLATFORM_C_WORRIED_WIFE_TALK },    640, -1,   640,  512 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR,  0x02, 0x00, 0, 52, 0, { 1, 129, 2, MESSAGE_DEFENSE_PLATFORM_C_KID_TALK_1 },   640, -1,  -896, 1024 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR,  0x02, 0x00, 0, 51, 0, { 2, 129, 1, MESSAGE_DEFENSE_PLATFORM_C_KID_TALK_2 },   416, -1, -1008, 2624 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_MODEL,  0x01, 0x00, 0,  0, 0, { 138, 0, 54, 0 }, -1112, -1, -1112,    0 },
    { LIST_END }
};

/* 0x800F56A0 in DAT/ST19T.BIN */
EntitySpawn g_defensePlatformCArea2Entities[2] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_PLAYER, 0x01, 0x00, 0, 0, 0, { 0, 0, 0, 0 }, 0, -1, 0, 0 },
    { LIST_END }
};

/* 0x800F56C8 in DAT/ST19T.BIN */
EntitySpawn g_defensePlatformCArea3Entities[2] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_PLAYER, 0x01, 0x00, 0, 0, 0, { 0, 0, 0, 0 }, 0, -1, 0, 0 },
    { LIST_END }
};

/* 0x800F56F0 in DAT/ST1902T.BIN */
EntitySpawn *g_defensePlatformCAreaEntities[4] = { g_defensePlatformCArea0Entities, g_defensePlatformCArea1Entities,
                                                   g_defensePlatformCArea2Entities, g_defensePlatformCArea3Entities };

/* 0x800F5778 in DAT/ST19T.BIN */
AreaDoor g_defensePlatformCArea0Doors[6] = {
    { 0x01, 1, 0x00, 0, MESSAGE_DOOR_LOCKED, 0x16, 0, { -2016, -2048, -1424, 1024 }, { 1376, -2048, -1408, 1024 } },
    { 0x02, 2, 0x00, 0, MESSAGE_DOOR_LOCKED, 0x15, 0, { 2016, -2048, 400, 3072 },    { -1536, -2048, 1792, 3072 } },
    { 0x03, 0, 0x00, 0, MESSAGE_DOOR_LOCKED, 0x17, 0, { -624, -2048, -2016, 0 },  { -2464, -2048, 2976, 0 } },
    { 0x04, 0, 0x00, 0, MESSAGE_DOOR_LOCKED, 0x18, 2, { 768, -2048, 1928, 2048 },    { -512, 0, 640, 0 } },
    { 0x05, 0, 0x00, 0, MESSAGE_DOOR_LOCKED, 0x19, 1, { -768, -2048, 1928, 2048 },   { -768, 0, 1280, 0 } },
    { LIST_END }
};

/* 0x800F5808 in DAT/ST19T.BIN */
AreaDoor g_defensePlatformCArea1Doors[11] = {
    { 0x00, 1, 0x00, 0, MESSAGE_DOOR_LOCKED, 0x19, 0, { -768, 0, 1444, 2048 },   { -768, -2048, 1664, 0 } },
    { 0x00, 4, 0x00, 0, MESSAGE_DOOR_LOCKED, 0x1A, 0, { 1472, 0, 272, 3072 },    { -352, 0, -128, 3072 } },
    { 0x00, 7, 0x00, 0, MESSAGE_DOOR_LOCKED, 0x1B, 0, { -1600, 0, 720, 1024 },   { 128, 0, 320, 1024 } },
    { 0x00, 5, 0x00, 0, MESSAGE_DOOR_LOCKED, 0x1B, 3, { -720, 0, -1600, 0 },  { 128, 0, 256, 0 } },
    { 0x00, 8, 0x00, 0, MESSAGE_DOOR_LOCKED, 0x1A, 1, { -1600, 0, -720, 1024 },  { 256, 0, 0, 1024 } },
    { 0x00, 3, 0x00, 0, MESSAGE_DOOR_LOCKED, 0x1B, 1, { 80, 0, 1472, 2048 },     { 0, 0, -512, 2048 } },
    { 0x00, 0, 0x00, 0, MESSAGE_DOOR_LOCKED, 0x35, 0, { 160, 512, -160, 0 },  { 0, -768, -1792, 2048 } },
    { 0x00, 0, 0x00, 0, MESSAGE_DOOR_LOCKED, 0x35, 0, { -160, 512, -160, 0 }, { 0, -768, -1792, 2048 } },
    { 0x00, 0, 0x00, 0, MESSAGE_DOOR_LOCKED, 0x35, 0, { 160, 512, 160, 0 },   { 0, -768, -1792, 2048 } },
    { 0x00, 0, 0x00, 0, MESSAGE_DOOR_LOCKED, 0x35, 0, { -160, 512, 160, 0 },  { 0, -768, -1792, 2048 } },
    { LIST_END }
};

/* 0x800F5910 in DAT/ST19T.BIN */
AreaDoor g_defensePlatformCArea2NoDoors[1] = {
    { LIST_END }
};

/* 0x800F5928 in DAT/ST19T.BIN */
AreaDoor g_defensePlatformCArea3NoDoors[1] = {
    { LIST_END }
};

/* 0x800F5940 in DAT/ST1902T.BIN */
AreaDoor *g_defensePlatformCAreaDoors[4] = { g_defensePlatformCArea0Doors, g_defensePlatformCArea1Doors,
                                             g_defensePlatformCArea2NoDoors, g_defensePlatformCArea3NoDoors };

/* clang-format on */

/* 0x800F53E8 */
SceneObjectFunc g_defensePlatformCObjectTypes[] = {
    0,
};

/* 0x800F5408 */
SmallEntityFunc g_defensePlatformCSmallTypes[] = {
    0,
};

/* 0x800F573C */
WalkRoutePoint g_defensePlatformCWalkRoute0And1And2[6] = {
    { { 1, 5, -1, -1 }, 512, 640 },    { { 0, 2, -1, -1 }, -768, 640 }, { { 1, 3, 4, -1 }, -768, -768 },
    { { 2, 4, -1, -1 }, -1280, -768 }, { { 3, 5, 2, -1 }, -1152, 896 }, { { 4, 0, -1, -1 }, 512, 1024 },
};

#if MML2_REGION_JP
/* 0x800F5D34 */
MainDiscSegment g_defensePlatformCVoiceClips[19] = {
    { 5, 0, 0, { { 0, 0, 4128 } } },        { 5, 0, 4128, { { 0, 0, 5520 } } },
    { 5, 0, 5520, { { 0, 0, 11280 } } },    { 5, 0, 0, { { 0x1, 0, 4329 } } },
    { 5, 0, 4328, { { 0x1, 0, 6617 } } },   { 5, 0, 6616, { { 0x1, 0, 9441 } } },
    { 5, 0, 0, { { 0x2, 0, 3394 } } },      { 5, 0, 3392, { { 0x2, 0, 5762 } } },
    { 5, 0, 5760, { { 0x2, 0, 10498 } } },  { 5, 0, 0, { { 0x3, 0, 4619 } } },
    { 5, 0, 4616, { { 0x3, 0, 5523 } } },   { 5, 0, 0, { { 0x4, 0, 6092 } } },
    { 5, 0, 0, { { 0x5, 0, 11317 } } },     { 5, 0, 0, { { 0x6, 0, 4662 } } },
    { 5, 0, 4656, { { 0x6, 0, 12254 } } },  { 5, 0, 0, { { 0x7, 0, 6503 } } },
    { 5, 0, 6496, { { 0x7, 0, 10303 } } },  { 5, 0, 10296, { { 0x7, 0, 11287 } } },
    { 5, 0, 11280, { { 0x7, 0, 13943 } } },
};
#else
/* 0x800F5D34 */
MainDiscSegment g_defensePlatformCVoiceClips[19] = {
    { 5, 0, 0, { { 0, 0, 4128 } } },        { 5, 0, 4128, { { 0, 0, 5520 } } },
    { 5, 0, 5520, { { 0, 0, 11280 } } },    { 5, 0, 0, { { 0x1, 0, 4329 } } },
    { 5, 0, 4328, { { 0x1, 0, 6617 } } },   { 5, 0, 6616, { { 0x1, 0, 9441 } } },
    { 5, 0, 0, { { 0x2, 0, 3394 } } },      { 5, 0, 3392, { { 0x2, 0, 5762 } } },
    { 5, 0, 5760, { { 0x2, 0, 10498 } } },  { 5, 0, 0, { { 0x3, 0, 4619 } } },
    { 5, 0, 4616, { { 0x3, 0, 5563 } } },   { 5, 0, 0, { { 0x4, 0, 6092 } } },
    { 5, 0, 0, { { 0x5, 0, 11317 } } },     { 5, 0, 0, { { 0x6, 0, 4662 } } },
    { 5, 0, 4656, { { 0x6, 0, 12254 } } },  { 5, 0, 0, { { 0x7, 0, 6503 } } },
    { 5, 0, 6496, { { 0x7, 0, 10383 } } },  { 5, 0, 10376, { { 0x7, 0, 11367 } } },
    { 5, 0, 11360, { { 0x7, 0, 14023 } } },
};
#endif

#if MML2_REGION_JP
/* 0x800F5DCC */
MainDiscSegment g_defensePlatformCVoiceClipsHigh[49] = {
    { 6, 0, 0, { { 0x80, 0, 1600 } } },    { 6, 0, 1600, { { 0x80, 0, 2592 } } }, { 6, 0, 0, { { 0x81, 0, 705 } } },
    { 6, 0, 704, { { 0x81, 0, 1089 } } },  { 6, 0, 0, { { 0x82, 0, 770 } } },     { 6, 0, 768, { { 0x82, 0, 1090 } } },
    { 6, 0, 0, { { 0x83, 0, 259 } } },     { 6, 0, 256, { { 0x83, 0, 579 } } },   { 6, 0, 0, { { 0x84, 0, 484 } } },
    { 6, 0, 480, { { 0x84, 0, 740 } } },   { 6, 0, 0, { { 0x85, 0, 229 } } },     { 6, 0, 224, { { 0x85, 0, 453 } } },
    { 6, 0, 0, { { 0x86, 0, 198 } } },     { 6, 0, 192, { { 0x86, 0, 806 } } },   { 6, 0, 0, { { 0x87, 0, 839 } } },
    { 6, 0, 832, { { 0x87, 0, 1127 } } },  { 6, 0, 0, { { 0x88, 0, 680 } } },     { 6, 0, 672, { { 0x88, 0, 1224 } } },
    { 6, 0, 0, { { 0x89, 0, 809 } } },     { 6, 0, 800, { { 0x89, 0, 1449 } } },  { 6, 0, 0, { { 0x8A, 0, 138 } } },
    { 6, 0, 128, { { 0x8A, 0, 266 } } },   { 6, 0, 0, { { 0x8B, 0, 171 } } },     { 6, 0, 160, { { 0x8B, 0, 331 } } },
    { 6, 0, 0, { { 0x8C, 0, 844 } } },     { 6, 0, 832, { { 0x8C, 0, 1644 } } },  { 6, 0, 0, { { 0x8D, 0, 589 } } },
    { 6, 0, 576, { { 0x8D, 0, 1613 } } },  { 6, 0, 0, { { 0x8E, 0, 1518 } } },    { 6, 0, 1504, { { 0x8E, 0, 2062 } } },
    { 6, 0, 0, { { 0x8F, 0, 1039 } } },    { 6, 0, 1024, { { 0x8F, 0, 2863 } } }, { 6, 0, 0, { { 0x90, 0, 464 } } },
    { 6, 0, 448, { { 0x90, 0, 944 } } },   { 6, 0, 0, { { 0x91, 0, 273 } } },     { 6, 0, 256, { { 0x91, 0, 497 } } },
    { 6, 0, 0, { { 0x92, 0, 658 } } },     { 6, 0, 640, { { 0x92, 0, 1202 } } },  { 6, 0, 0, { { 0x93, 0, 1107 } } },
    { 6, 0, 1088, { { 0x93, 0, 2099 } } }, { 6, 0, 0, { { 0x94, 0, 852 } } },     { 6, 0, 832, { { 0x94, 0, 3092 } } },
    { 6, 0, 0, { { 0x95, 0, 501 } } },     { 6, 0, 480, { { 0x95, 0, 1749 } } },  { 6, 0, 0, { { 0x96, 0, 1686 } } },
    { 6, 0, 1664, { { 0x96, 0, 2262 } } }, { 6, 0, 0, { { 0x97, 0, 919 } } },     { 6, 0, 896, { { 0x97, 0, 2135 } } },
    { 6, 0, 0, { { 0x98, 0, 632 } } },
};
#else
/* 0x800F5DCC */
MainDiscSegment g_defensePlatformCVoiceClipsHigh[49] = {
    { 6, 0, 0, { { 0x80, 0, 1376 } } },    { 6, 0, 1376, { { 0x80, 0, 2240 } } }, { 6, 0, 0, { { 0x81, 0, 641 } } },
    { 6, 0, 640, { { 0x81, 0, 897 } } },   { 6, 0, 0, { { 0x82, 0, 738 } } },     { 6, 0, 736, { { 0x82, 0, 962 } } },
    { 6, 0, 0, { { 0x83, 0, 259 } } },     { 6, 0, 256, { { 0x83, 0, 579 } } },   { 6, 0, 0, { { 0x84, 0, 356 } } },
    { 6, 0, 352, { { 0x84, 0, 612 } } },   { 6, 0, 0, { { 0x85, 0, 197 } } },     { 6, 0, 192, { { 0x85, 0, 421 } } },
    { 6, 0, 0, { { 0x86, 0, 166 } } },     { 6, 0, 160, { { 0x86, 0, 774 } } },   { 6, 0, 0, { { 0x87, 0, 679 } } },
    { 6, 0, 672, { { 0x87, 0, 967 } } },   { 6, 0, 0, { { 0x88, 0, 456 } } },     { 6, 0, 448, { { 0x88, 0, 872 } } },
    { 6, 0, 0, { { 0x89, 0, 809 } } },     { 6, 0, 800, { { 0x89, 0, 1353 } } },  { 6, 0, 0, { { 0x8A, 0, 138 } } },
    { 6, 0, 128, { { 0x8A, 0, 266 } } },   { 6, 0, 0, { { 0x8B, 0, 171 } } },     { 6, 0, 160, { { 0x8B, 0, 331 } } },
    { 6, 0, 0, { { 0x8C, 0, 748 } } },     { 6, 0, 736, { { 0x8C, 0, 1388 } } },  { 6, 0, 0, { { 0x8D, 0, 525 } } },
    { 6, 0, 512, { { 0x8D, 0, 1453 } } },  { 6, 0, 0, { { 0x8E, 0, 1166 } } },    { 6, 0, 1152, { { 0x8E, 0, 1614 } } },
    { 6, 0, 0, { { 0x8F, 0, 719 } } },     { 6, 0, 704, { { 0x8F, 0, 2191 } } },  { 6, 0, 0, { { 0x90, 0, 464 } } },
    { 6, 0, 448, { { 0x90, 0, 944 } } },   { 6, 0, 0, { { 0x91, 0, 273 } } },     { 6, 0, 256, { { 0x91, 0, 497 } } },
    { 6, 0, 0, { { 0x92, 0, 594 } } },     { 6, 0, 576, { { 0x92, 0, 1042 } } },  { 6, 0, 0, { { 0x93, 0, 1043 } } },
    { 6, 0, 1024, { { 0x93, 0, 1811 } } }, { 6, 0, 0, { { 0x94, 0, 852 } } },     { 6, 0, 832, { { 0x94, 0, 2516 } } },
    { 6, 0, 0, { { 0x95, 0, 469 } } },     { 6, 0, 448, { { 0x95, 0, 1301 } } },  { 6, 0, 0, { { 0x96, 0, 1206 } } },
    { 6, 0, 1184, { { 0x96, 0, 1782 } } }, { 6, 0, 0, { { 0x97, 0, 631 } } },     { 6, 0, 608, { { 0x97, 0, 1687 } } },
    { 6, 0, 0, { { 0x98, 0, 504 } } },
};
#endif

/* 0x800FFC28 */
uint16_t g_birdbotBlinkParts[10] = {
    1, 12, 1, 12, 9, 13, 10, 14, 11, 15,
};

/* 0x800FFE08 */
extern signed char g_quadrantDirections[5];

/* 0x800FFE0D - unused bytes */
extern uint8_t g_quadrantDirectionsPadding;
extern uint16_t g_quadrantDirectionsPadding2;

/* 0x80101344 */
WeaponUpgradeCosts g_crusherUpgradeCosts[3] = {
    { { 100000, 75000, 0, 0, 100000 } },
    { { 1000000, 95000, 0, 0, 800000 } },
    { { 3000000, 115000, 0, 0, 3000000 } },
};

/* 0x80101380 */
WeaponUpgradeCosts g_busterCannonUpgradeCosts[3] = {
    { { 30000, 30000, 30000, 0, 0 } },
    { { 50000, 60000, 50000, 0, 0 } },
    { { 500000, 120000, 60000, 0, 0 } },
};

/* 0x801013BC */
WeaponUpgradeCosts g_hyperShellUpgradeCosts[3] = {
    { { 60000, 30000, 25000, 0, 10000 } },
    { { 100000, 60000, 75000, 0, 50000 } },
    { { 200000, 120000, 120000, 0, 100000 } },
};

/* 0x801013F8 */
WeaponUpgradeCosts g_homingMissileUpgradeCosts[3] = {
    { { 10000, 15000, 5000, 10000, 10000 } },
    { { 120000, 30000, 30000, 30000, 30000 } },
    { { 1000000, 500000, 60000, 100000, 1000000 } },
};

/* 0x80101434 */
WeaponUpgradeCosts g_groundCrawlerUpgradeCosts[3] = {
    { { 2000, 3000, 1000, 1500, 5000 } },
    { { 4000, 5000, 1500, 2500, 7500 } },
    { { 6000, 7000, 2000, 3500, 18000 } },
};

/* 0x80101470 */
WeaponUpgradeCosts g_vacuumArmUpgradeCosts[3] = {
    { { 0, 1000, 1000, 0, 1000 } },
    { { 0, 10000, 2000, 0, 2000 } },
    { { 0, 100000, 4000, 0, 5000 } },
};

/* 0x801014AC */
WeaponUpgradeCosts g_reflectorArmUpgradeCosts[3] = {
    { { 5000, 4000, 2000, 3000, 0 } },
    { { 7000, 5500, 3000, 4500, 0 } },
    { { 35000, 7000, 5000, 6000, 0 } },
};

/* 0x801014E8 */
WeaponUpgradeCosts g_shieldArmUpgradeCosts[3] = {
    { { 7500, 12000, 8000, 30000, 0 } },
    { { 9000, 15000, 10000, 50000, 0 } },
    { { 12000, 18000, 11500, 150000, 0 } },
};

/* 0x80101524 */
WeaponUpgradeCosts g_bladeArmUpgradeCosts[3] = {
    { { 100000, 10000, 50000, 0, 0 } },
    { { 300000, 50000, 200000, 0, 0 } },
    { { 500000, 200000, 600000, 0, 0 } },
};

/* 0x80101560 */
WeaponUpgradeCosts g_shiningLaserUpgradeCosts[3] = {
    { { 50000, 100000, 100000, 0, 0 } },
    { { 500000, 1000000, 500000, 0, 0 } },
    { { 5000000, 9999999, 1000000, 0, 0 } },
};

/* 0x8010159C */
WeaponUpgradeCosts g_machineGunArmUpgradeCosts[3] = {
    { { 3000, 5000, 1000, 2000, 0 } },
    { { 30000, 15000, 5000, 20000, 0 } },
    { { 100000, 25000, 10000, 50000, 0 } },
};

/* 0x801015D8 */
WeaponUpgradeCosts g_spreadBusterUpgradeCosts[3] = {
    { { 10000, 10000, 6500, 5000, 100000 } },
    { { 20000, 15000, 8000, 7500, 0 } },
    { { 30000, 18000, 10000, 9000, 0 } },
};

/* 0x80101614 */
WeaponUpgradeCosts g_aquaBlasterUpgradeCosts[3] = {
    { { 0, 0, 0, 0, 0 } },
    { { 0, 0, 0, 0, 0 } },
    { { 0, 0, 0, 0, 0 } },
};

/* 0x80101650 */
WeaponUpgradeCosts g_hunterSeekerUpgradeCosts[3] = {
    { { 10000, 10000, 0, 0, 10000 } },
    { { 15000, 20000, 0, 0, 100000 } },
    { { 30000, 30000, 0, 0, 500000 } },
};

/* 0x8010168C */
WeaponUpgradeCosts g_drillArmUpgradeCosts[3] = {
    { { 1000, 1000, 1000, 0, 0 } },
    { { 2000, 1500, 2000, 0, 0 } },
    { { 3000, 2000, 3000, 0, 0 } },
};

/* 0x80101928 */
PaddedShortVector g_weaponPreviewInsetPoint = { 0, 0, 664, 0 };

/* 0x80101930 */
EntitySpawn g_defensePlatformCWeaponDevelopmentSpawn[1] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x60, 0, 1, 0, { 0, 0, 1, 11 }, 160, -1, -49, 1232 },
};

/* 0x80101B84 */
extern MapSpriteEntry g_ninoIslandRoom0MapSprites[13];

/* 0x80101BEC */
extern MapSpriteEntry g_ninoIslandRoom1MapSprites[9];

/* 0x80101CB4 */
extern MapSpriteEntry g_ninoIslandRoom3And4MapSprites[17];

/* 0x80101D3C */
extern MapSpriteEntry g_ninoIslandRoom5MapSprites[2];

/* 0x80101D4C */
extern MapSpriteEntry g_ninoIslandRoom6MapSprites[5];

/* 0x80101D74 */
extern MapSpriteEntry g_ninoIslandRoom7To14MapSprites[5];

/* 0x80101F94 */
WeaponDevelopmentMenu g_defensePlatformCWeaponDevelopmentMenu = { 0 };

/* 0x80101FCC - unused bytes after the menu, which its clears never reach */
uint8_t g_unusedDefensePlatformCWeaponDevelopmentMenuBytes[8] = { 0, 0, 0, 0, 0, 0, 0, 0 };

/* The tables a load of their file puts back */
const FileTable g_fileTables_stage_defense_platform_c_2_data[] = {
    {"DAT/ST04T.BIN", (void *)&g_aquaBlasterUpgradeCosts, sizeof(g_aquaBlasterUpgradeCosts)},
    {"DAT/ST04T.BIN", (void *)&g_bladeArmUpgradeCosts, sizeof(g_bladeArmUpgradeCosts)},
    {"DAT/ST04T.BIN", (void *)&g_busterCannonUpgradeCosts, sizeof(g_busterCannonUpgradeCosts)},
    {"DAT/ST04T.BIN", (void *)&g_crusherUpgradeCosts, sizeof(g_crusherUpgradeCosts)},
    {"DAT/ST04T.BIN", (void *)&g_drillArmUpgradeCosts, sizeof(g_drillArmUpgradeCosts)},
    {"DAT/ST04T.BIN", (void *)&g_groundCrawlerUpgradeCosts, sizeof(g_groundCrawlerUpgradeCosts)},
    {"DAT/ST04T.BIN", (void *)&g_homingMissileUpgradeCosts, sizeof(g_homingMissileUpgradeCosts)},
    {"DAT/ST04T.BIN", (void *)&g_hunterSeekerUpgradeCosts, sizeof(g_hunterSeekerUpgradeCosts)},
    {"DAT/ST04T.BIN", (void *)&g_hyperShellUpgradeCosts, sizeof(g_hyperShellUpgradeCosts)},
    {"DAT/ST04T.BIN", (void *)&g_machineGunArmUpgradeCosts, sizeof(g_machineGunArmUpgradeCosts)},
    {"DAT/ST04T.BIN", (void *)&g_reflectorArmUpgradeCosts, sizeof(g_reflectorArmUpgradeCosts)},
    {"DAT/ST04T.BIN", (void *)&g_shieldArmUpgradeCosts, sizeof(g_shieldArmUpgradeCosts)},
    {"DAT/ST04T.BIN", (void *)&g_shiningLaserUpgradeCosts, sizeof(g_shiningLaserUpgradeCosts)},
    {"DAT/ST04T.BIN", (void *)&g_spreadBusterUpgradeCosts, sizeof(g_spreadBusterUpgradeCosts)},
    {"DAT/ST04T.BIN", (void *)&g_vacuumArmUpgradeCosts, sizeof(g_vacuumArmUpgradeCosts)},
    {"DAT/ST04T.BIN", (void *)&g_weaponPreviewInsetPoint, sizeof(g_weaponPreviewInsetPoint)},
    {"DAT/ST1703T.BIN", (void *)&g_birdbotBlinkParts, sizeof(g_birdbotBlinkParts)},
    {"DAT/ST1704T.BIN", (void *)&g_birdbotBlinkParts, sizeof(g_birdbotBlinkParts)},
    {"DAT/ST1706T.BIN", (void *)&g_birdbotBlinkParts, sizeof(g_birdbotBlinkParts)},
    {"DAT/ST17T.BIN", (void *)&g_birdbotBlinkParts, sizeof(g_birdbotBlinkParts)},
    {"DAT/ST1802T.BIN", (void *)&g_birdbotBlinkParts, sizeof(g_birdbotBlinkParts)},
    {"DAT/ST1804T.BIN", (void *)&g_birdbotBlinkParts, sizeof(g_birdbotBlinkParts)},
    {"DAT/ST18T.BIN", (void *)&g_birdbotBlinkParts, sizeof(g_birdbotBlinkParts)},
    {"DAT/ST1902T.BIN", (void *)&g_aquaBlasterUpgradeCosts, sizeof(g_aquaBlasterUpgradeCosts)},
    {"DAT/ST1902T.BIN", (void *)&g_birdbotBlinkParts, sizeof(g_birdbotBlinkParts)},
    {"DAT/ST1902T.BIN", (void *)&g_bladeArmUpgradeCosts, sizeof(g_bladeArmUpgradeCosts)},
    {"DAT/ST1902T.BIN", (void *)&g_busterCannonUpgradeCosts, sizeof(g_busterCannonUpgradeCosts)},
    {"DAT/ST1902T.BIN", (void *)&g_crusherUpgradeCosts, sizeof(g_crusherUpgradeCosts)},
    {"DAT/ST1902T.BIN", (void *)&g_defensePlatformCActorTypes, sizeof(g_defensePlatformCActorTypes)},
    {"DAT/ST1902T.BIN", (void *)&g_defensePlatformCArea0Doors, sizeof(g_defensePlatformCArea0Doors)},
    {"DAT/ST1902T.BIN", (void *)&g_defensePlatformCArea0Entities, sizeof(g_defensePlatformCArea0Entities)},
    {"DAT/ST1902T.BIN", (void *)&g_defensePlatformCArea1Doors, sizeof(g_defensePlatformCArea1Doors)},
    {"DAT/ST1902T.BIN", (void *)&g_defensePlatformCArea1Entities, sizeof(g_defensePlatformCArea1Entities)},
    {"DAT/ST1902T.BIN", (void *)&g_defensePlatformCArea2Entities, sizeof(g_defensePlatformCArea2Entities)},
    {"DAT/ST1902T.BIN", (void *)&g_defensePlatformCArea2NoDoors, sizeof(g_defensePlatformCArea2NoDoors)},
    {"DAT/ST1902T.BIN", (void *)&g_defensePlatformCArea3Entities, sizeof(g_defensePlatformCArea3Entities)},
    {"DAT/ST1902T.BIN", (void *)&g_defensePlatformCArea3NoDoors, sizeof(g_defensePlatformCArea3NoDoors)},
    {"DAT/ST1902T.BIN", (void *)&g_defensePlatformCAreaDoors, sizeof(g_defensePlatformCAreaDoors)},
    {"DAT/ST1902T.BIN", (void *)&g_defensePlatformCAreaEntities, sizeof(g_defensePlatformCAreaEntities)},
    {"DAT/ST1902T.BIN", (void *)&g_defensePlatformCAreas0To3SpawnTriggers, sizeof(g_defensePlatformCAreas0To3SpawnTriggers)},
    {"DAT/ST1902T.BIN", (void *)&g_defensePlatformCAreas2To3Sky, sizeof(g_defensePlatformCAreas2To3Sky)},
    {"DAT/ST1902T.BIN", (void *)&g_defensePlatformCBackdrops, sizeof(g_defensePlatformCBackdrops)},
    {"DAT/ST1902T.BIN", (void *)&g_defensePlatformCBirdbotSubtypes, sizeof(g_defensePlatformCBirdbotSubtypes)},
    {"DAT/ST1902T.BIN", (void *)&g_defensePlatformCEventScenes, sizeof(g_defensePlatformCEventScenes)},
    {"DAT/ST1902T.BIN", (void *)&g_defensePlatformCExaminableObjectSubtypes, sizeof(g_defensePlatformCExaminableObjectSubtypes)},
    {"DAT/ST1902T.BIN", (void *)&g_defensePlatformCGlydeDracheAceSubtypes, sizeof(g_defensePlatformCGlydeDracheAceSubtypes)},
    {"DAT/ST1902T.BIN", (void *)&g_defensePlatformCGunTurretSubtypes, sizeof(g_defensePlatformCGunTurretSubtypes)},
    {"DAT/ST1902T.BIN", (void *)&g_defensePlatformCModelTypes, sizeof(g_defensePlatformCModelTypes)},
    {"DAT/ST1902T.BIN", (void *)&g_defensePlatformCObjectTypes, sizeof(g_defensePlatformCObjectTypes)},
    {"DAT/ST1902T.BIN", (void *)&g_defensePlatformCRollSubtypes, sizeof(g_defensePlatformCRollSubtypes)},
    {"DAT/ST1902T.BIN", (void *)&g_defensePlatformCRollWorkshopSubtypes, sizeof(g_defensePlatformCRollWorkshopSubtypes)},
    {"DAT/ST1902T.BIN", (void *)&g_defensePlatformCSmallTypes, sizeof(g_defensePlatformCSmallTypes)},
    {"DAT/ST1902T.BIN", (void *)&g_defensePlatformCSpawnGroup0, sizeof(g_defensePlatformCSpawnGroup0)},
    {"DAT/ST1902T.BIN", (void *)&g_defensePlatformCSpawnGroups, sizeof(g_defensePlatformCSpawnGroups)},
    {"DAT/ST1902T.BIN", (void *)&g_defensePlatformCSpawnTriggers, sizeof(g_defensePlatformCSpawnTriggers)},
    {"DAT/ST1902T.BIN", (void *)&g_defensePlatformCTownspersonSubtypes, sizeof(g_defensePlatformCTownspersonSubtypes)},
    {"DAT/ST1902T.BIN", (void *)&g_defensePlatformCTownspersonTalkingNpcSubtypes, sizeof(g_defensePlatformCTownspersonTalkingNpcSubtypes)},
    {"DAT/ST1902T.BIN", (void *)&g_defensePlatformCUnitTypes, sizeof(g_defensePlatformCUnitTypes)},
    {"DAT/ST1902T.BIN", (void *)&g_defensePlatformCVoiceClips, sizeof(g_defensePlatformCVoiceClips)},
    {"DAT/ST1902T.BIN", (void *)&g_defensePlatformCVoiceClipsHigh, sizeof(g_defensePlatformCVoiceClipsHigh)},
    {"DAT/ST1902T.BIN", (void *)&g_defensePlatformCWalkRoute0And1And2, sizeof(g_defensePlatformCWalkRoute0And1And2)},
    {"DAT/ST1902T.BIN", (void *)&g_defensePlatformCWalkRoutes, sizeof(g_defensePlatformCWalkRoutes)},
    {"DAT/ST1902T.BIN", (void *)&g_defensePlatformCWeaponDevelopmentMenu, sizeof(g_defensePlatformCWeaponDevelopmentMenu)},
    {"DAT/ST1902T.BIN", (void *)&g_defensePlatformCWeaponDevelopmentPreviewSubtypes, sizeof(g_defensePlatformCWeaponDevelopmentPreviewSubtypes)},
    {"DAT/ST1902T.BIN", (void *)&g_defensePlatformCWeaponDevelopmentSpawn, sizeof(g_defensePlatformCWeaponDevelopmentSpawn)},
    {"DAT/ST1902T.BIN", (void *)&g_drillArmUpgradeCosts, sizeof(g_drillArmUpgradeCosts)},
    {"DAT/ST1902T.BIN", (void *)&g_groundCrawlerUpgradeCosts, sizeof(g_groundCrawlerUpgradeCosts)},
    {"DAT/ST1902T.BIN", (void *)&g_homingMissileUpgradeCosts, sizeof(g_homingMissileUpgradeCosts)},
    {"DAT/ST1902T.BIN", (void *)&g_hunterSeekerUpgradeCosts, sizeof(g_hunterSeekerUpgradeCosts)},
    {"DAT/ST1902T.BIN", (void *)&g_hyperShellUpgradeCosts, sizeof(g_hyperShellUpgradeCosts)},
    {"DAT/ST1902T.BIN", (void *)&g_machineGunArmUpgradeCosts, sizeof(g_machineGunArmUpgradeCosts)},
    {"DAT/ST1902T.BIN", (void *)&g_reflectorArmUpgradeCosts, sizeof(g_reflectorArmUpgradeCosts)},
    {"DAT/ST1902T.BIN", (void *)&g_shieldArmUpgradeCosts, sizeof(g_shieldArmUpgradeCosts)},
    {"DAT/ST1902T.BIN", (void *)&g_shiningLaserUpgradeCosts, sizeof(g_shiningLaserUpgradeCosts)},
    {"DAT/ST1902T.BIN", (void *)&g_spreadBusterUpgradeCosts, sizeof(g_spreadBusterUpgradeCosts)},
    {"DAT/ST1902T.BIN", (void *)&g_unusedDefensePlatformCWeaponDevelopmentMenuBytes, sizeof(g_unusedDefensePlatformCWeaponDevelopmentMenuBytes)},
    {"DAT/ST1902T.BIN", (void *)&g_vacuumArmUpgradeCosts, sizeof(g_vacuumArmUpgradeCosts)},
    {"DAT/ST1902T.BIN", (void *)&g_weaponPreviewInsetPoint, sizeof(g_weaponPreviewInsetPoint)},
    {"DAT/ST19T.BIN", (void *)&g_aquaBlasterUpgradeCosts, sizeof(g_aquaBlasterUpgradeCosts)},
    {"DAT/ST19T.BIN", (void *)&g_birdbotBlinkParts, sizeof(g_birdbotBlinkParts)},
    {"DAT/ST19T.BIN", (void *)&g_bladeArmUpgradeCosts, sizeof(g_bladeArmUpgradeCosts)},
    {"DAT/ST19T.BIN", (void *)&g_busterCannonUpgradeCosts, sizeof(g_busterCannonUpgradeCosts)},
    {"DAT/ST19T.BIN", (void *)&g_crusherUpgradeCosts, sizeof(g_crusherUpgradeCosts)},
    {"DAT/ST19T.BIN", (void *)&g_defensePlatformCActorTypes, sizeof(g_defensePlatformCActorTypes)},
    {"DAT/ST19T.BIN", (void *)&g_defensePlatformCArea0Doors, sizeof(g_defensePlatformCArea0Doors)},
    {"DAT/ST19T.BIN", (void *)&g_defensePlatformCArea0Entities, sizeof(g_defensePlatformCArea0Entities)},
    {"DAT/ST19T.BIN", (void *)&g_defensePlatformCArea1Doors, sizeof(g_defensePlatformCArea1Doors)},
    {"DAT/ST19T.BIN", (void *)&g_defensePlatformCArea1Entities, sizeof(g_defensePlatformCArea1Entities)},
    {"DAT/ST19T.BIN", (void *)&g_defensePlatformCArea2Entities, sizeof(g_defensePlatformCArea2Entities)},
    {"DAT/ST19T.BIN", (void *)&g_defensePlatformCArea2NoDoors, sizeof(g_defensePlatformCArea2NoDoors)},
    {"DAT/ST19T.BIN", (void *)&g_defensePlatformCArea3Entities, sizeof(g_defensePlatformCArea3Entities)},
    {"DAT/ST19T.BIN", (void *)&g_defensePlatformCArea3NoDoors, sizeof(g_defensePlatformCArea3NoDoors)},
    {"DAT/ST19T.BIN", (void *)&g_defensePlatformCAreaDoors, sizeof(g_defensePlatformCAreaDoors)},
    {"DAT/ST19T.BIN", (void *)&g_defensePlatformCAreaEntities, sizeof(g_defensePlatformCAreaEntities)},
    {"DAT/ST19T.BIN", (void *)&g_defensePlatformCAreas0To3SpawnTriggers, sizeof(g_defensePlatformCAreas0To3SpawnTriggers)},
    {"DAT/ST19T.BIN", (void *)&g_defensePlatformCAreas2To3Sky, sizeof(g_defensePlatformCAreas2To3Sky)},
    {"DAT/ST19T.BIN", (void *)&g_defensePlatformCBackdrops, sizeof(g_defensePlatformCBackdrops)},
    {"DAT/ST19T.BIN", (void *)&g_defensePlatformCBirdbotSubtypes, sizeof(g_defensePlatformCBirdbotSubtypes)},
    {"DAT/ST19T.BIN", (void *)&g_defensePlatformCEventScenes, sizeof(g_defensePlatformCEventScenes)},
    {"DAT/ST19T.BIN", (void *)&g_defensePlatformCExaminableObjectSubtypes, sizeof(g_defensePlatformCExaminableObjectSubtypes)},
    {"DAT/ST19T.BIN", (void *)&g_defensePlatformCGlydeDracheAceSubtypes, sizeof(g_defensePlatformCGlydeDracheAceSubtypes)},
    {"DAT/ST19T.BIN", (void *)&g_defensePlatformCGunTurretSubtypes, sizeof(g_defensePlatformCGunTurretSubtypes)},
    {"DAT/ST19T.BIN", (void *)&g_defensePlatformCModelTypes, sizeof(g_defensePlatformCModelTypes)},
    {"DAT/ST19T.BIN", (void *)&g_defensePlatformCObjectTypes, sizeof(g_defensePlatformCObjectTypes)},
    {"DAT/ST19T.BIN", (void *)&g_defensePlatformCRollSubtypes, sizeof(g_defensePlatformCRollSubtypes)},
    {"DAT/ST19T.BIN", (void *)&g_defensePlatformCRollWorkshopSubtypes, sizeof(g_defensePlatformCRollWorkshopSubtypes)},
    {"DAT/ST19T.BIN", (void *)&g_defensePlatformCSmallTypes, sizeof(g_defensePlatformCSmallTypes)},
    {"DAT/ST19T.BIN", (void *)&g_defensePlatformCSpawnGroup0, sizeof(g_defensePlatformCSpawnGroup0)},
    {"DAT/ST19T.BIN", (void *)&g_defensePlatformCSpawnGroups, sizeof(g_defensePlatformCSpawnGroups)},
    {"DAT/ST19T.BIN", (void *)&g_defensePlatformCSpawnTriggers, sizeof(g_defensePlatformCSpawnTriggers)},
    {"DAT/ST19T.BIN", (void *)&g_defensePlatformCTownspersonSubtypes, sizeof(g_defensePlatformCTownspersonSubtypes)},
    {"DAT/ST19T.BIN", (void *)&g_defensePlatformCTownspersonTalkingNpcSubtypes, sizeof(g_defensePlatformCTownspersonTalkingNpcSubtypes)},
    {"DAT/ST19T.BIN", (void *)&g_defensePlatformCUnitTypes, sizeof(g_defensePlatformCUnitTypes)},
    {"DAT/ST19T.BIN", (void *)&g_defensePlatformCVoiceClips, sizeof(g_defensePlatformCVoiceClips)},
    {"DAT/ST19T.BIN", (void *)&g_defensePlatformCVoiceClipsHigh, sizeof(g_defensePlatformCVoiceClipsHigh)},
    {"DAT/ST19T.BIN", (void *)&g_defensePlatformCWalkRoute0And1And2, sizeof(g_defensePlatformCWalkRoute0And1And2)},
    {"DAT/ST19T.BIN", (void *)&g_defensePlatformCWalkRoutes, sizeof(g_defensePlatformCWalkRoutes)},
    {"DAT/ST19T.BIN", (void *)&g_defensePlatformCWeaponDevelopmentMenu, sizeof(g_defensePlatformCWeaponDevelopmentMenu)},
    {"DAT/ST19T.BIN", (void *)&g_defensePlatformCWeaponDevelopmentPreviewSubtypes, sizeof(g_defensePlatformCWeaponDevelopmentPreviewSubtypes)},
    {"DAT/ST19T.BIN", (void *)&g_defensePlatformCWeaponDevelopmentSpawn, sizeof(g_defensePlatformCWeaponDevelopmentSpawn)},
    {"DAT/ST19T.BIN", (void *)&g_drillArmUpgradeCosts, sizeof(g_drillArmUpgradeCosts)},
    {"DAT/ST19T.BIN", (void *)&g_groundCrawlerUpgradeCosts, sizeof(g_groundCrawlerUpgradeCosts)},
    {"DAT/ST19T.BIN", (void *)&g_homingMissileUpgradeCosts, sizeof(g_homingMissileUpgradeCosts)},
    {"DAT/ST19T.BIN", (void *)&g_hunterSeekerUpgradeCosts, sizeof(g_hunterSeekerUpgradeCosts)},
    {"DAT/ST19T.BIN", (void *)&g_hyperShellUpgradeCosts, sizeof(g_hyperShellUpgradeCosts)},
    {"DAT/ST19T.BIN", (void *)&g_machineGunArmUpgradeCosts, sizeof(g_machineGunArmUpgradeCosts)},
    {"DAT/ST19T.BIN", (void *)&g_reflectorArmUpgradeCosts, sizeof(g_reflectorArmUpgradeCosts)},
    {"DAT/ST19T.BIN", (void *)&g_shieldArmUpgradeCosts, sizeof(g_shieldArmUpgradeCosts)},
    {"DAT/ST19T.BIN", (void *)&g_shiningLaserUpgradeCosts, sizeof(g_shiningLaserUpgradeCosts)},
    {"DAT/ST19T.BIN", (void *)&g_spreadBusterUpgradeCosts, sizeof(g_spreadBusterUpgradeCosts)},
    {"DAT/ST19T.BIN", (void *)&g_unusedDefensePlatformCWeaponDevelopmentMenuBytes, sizeof(g_unusedDefensePlatformCWeaponDevelopmentMenuBytes)},
    {"DAT/ST19T.BIN", (void *)&g_vacuumArmUpgradeCosts, sizeof(g_vacuumArmUpgradeCosts)},
    {"DAT/ST19T.BIN", (void *)&g_weaponPreviewInsetPoint, sizeof(g_weaponPreviewInsetPoint)},
    {0},
};
