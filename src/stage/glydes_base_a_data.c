#include "background_layer_data.h"
#include "area_camera.h"
#include "area_signal.h"
#include "callback_adapters.h"
#include "entity.h"
#include "entity_pool_updates.h"
#include "entity_spawn.h"
#include "game_functions.h"
#include "game_globals.h"
#include "glyde_drache_variant3.h"
#include "glydes_base_events.h"
#include "glydes_base_stage.h"
#include "handler_tables.h"
#include "main_disc.h"
#include "map_render_settings.h"
#include "message_trigger_controllers.h"
#include "mutti_gun_collision_tables.h"
#include "player.h"
#include "position_spot.h"
#include "race_time_display.h"
#include "scalar_types.h"
#include "stage_tables.h"
#include "state_tables.h"
#include "callbacks.h"
#include "message_ids.h"

void UpdateBirdbot_Variant0(Actor *self);
void UpdateBirdbot_Variant1(Actor *self);
void UpdateBirdbot_GlydesBaseA_Variant2(Actor *self);
void UpdateBirdbot_Variant3(Actor *self);
void UpdateGlydeTank_GlydesBase(Actor *self);
void UpdateGlydeTochka(Actor *self);
void UpdateGlydeMachineGun(Actor *self);
void UpdateShu(Actor *self);
void UpdateRisingSmoke(Model *self);
void UpdateGlydeDracheAce(Model *self);
void UpdateGlydeDracheAce_Variant2(Model *self);
void UpdateGlydeBomb(Model *self);
void UpdateGlydesBaseGateKey(Model *self);
void UpdateLobbedShot(SceneObject *self);
void UpdateStraightBullet(SceneObject *self);
void UpdateBazookaRocket(SceneObject *self);
void UpdateExplosionFlash(Unit *self);
void UpdateCrumbleDust(SmallEntity *self);
void RunDoorScene0(EventScene *scene);
void RunDoorScene6(EventScene *scene);

/* 0x80101030 in DAT/ST3001T.BIN */
ActorFunc g_glydesBaseABirdbotSubtypes[] = {
    UpdateBirdbot_Variant0,
    UpdateBirdbot_Variant1,
    UpdateBirdbot_GlydesBaseA_Variant2,
    UpdateBirdbot_Variant3,
};

/* 0x80101040 in DAT/ST3001T.BIN */
ActorFunc g_glydesBaseAGlydeTankSubtypes[] = {
    0,
    UpdateGlydeTank_GlydesBase,
};

/* 0x80101048 in DAT/ST3001T.BIN */
ActorFunc g_glydesBaseAGlydeTochkaSubtypes[] = {
    UpdateGlydeTochka,
};

/* 0x8010104C in DAT/ST3001T.BIN */
ActorFunc g_glydesBaseAGlydeMachineGunSubtypes[] = {
    UpdateGlydeMachineGun,
};

/* 0x80101050 in DAT/ST3001T.BIN */
ActorFunc g_glydesBaseAShuSubtypes[] = {
    UpdateShu,
};

/* 0x80101220 in DAT/ST3001T.BIN */
ModelFunc g_glydesBaseARisingSmokeSubtypes[] = {
    UpdateRisingSmoke,
};

/* 0x80101224 in DAT/ST3001T.BIN */
ModelFunc g_glydesBaseAModelType1BSubtypes[] = {
    UpdateGlydeDracheAce,
    UpdateGlydeDracheAce,
    UpdateGlydeDracheAce_Variant2,
    UpdateGlydeDracheAce_Variant3,
};

/* 0x80101234 in DAT/ST3001T.BIN */
ModelFunc g_glydesBaseAModelType22Subtypes[] = {
    UpdateGlydeBomb,
};

/* 0x80101238 in DAT/ST3001T.BIN */
ModelFunc g_glydesBaseAGateKeySubtypes[] = {
    UpdateGlydesBaseGateKey,
};

/* 0x80101348 in DAT/ST3001T.BIN */
SceneObjectFunc g_glydesBaseAObjectTypes[] = {
    0, 0, 0, 0, 0, 0, 0, UpdateLobbedShot, 0, UpdateStraightBullet, 0, 0, 0, 0, 0, 0, UpdateBazookaRocket,
};

/* 0x8010138C in DAT/ST3001T.BIN */
UnitFunc g_glydesBaseAUnitTypes[] = {
    0, 0, 0, 0, 0, 0, 0, UpdateExplosionFlash,
};

/* 0x801013AC in DAT/ST3001T.BIN */
SmallEntityFunc g_glydesBaseASmallTypes[] = {
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    UpdateCrumbleDust,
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
    UpdateMessageTrigger,
    0,
    0,
    0,
    0,
    0,
    0,
    UpdateElapsedTimeDisplay,
};

/* 0x80101D28 in DAT/ST3001T.BIN */
EventSceneStepFunc g_glydesBaseAEventScenes[] = {
    RunDoorScene0, 0, 0, 0, 0, 0, RunDoorScene6,
};

void UpdateGlydesBaseA_Area0(StageEventState *state);
void UpdateGlydesBaseA_Area1(StageEventState *state);
void UpdateGlydesBaseA_Area2(StageEventState *state);

/* 0x8010216C in DAT/ST3001T.BIN */
StageAreaUpdate g_glydesBaseAAreaUpdates[] = {
    UpdateGlydesBaseA_Area0, UpdateGlydesBaseA_Area1, UpdateGlydesBaseA_Area2, UpdateGlydesBaseA_Area3, DoNothing,
};

/* 0x8010218C */
PositionSpot g_glydesBaseItemSpots[3] = {
    { 0, 0, 1280, 0 },
    { -256, 0, 1280, 0 },
    { -1024, 0, 1024, 0 },
};

/* 0x80102180 */
uint8_t g_glydesBaseScene25Shown = 0;

/* 0x80102184 */
Actor *g_glydesBaseShu = 0;

/* 0x80102188 */
uint8_t g_glydesBaseHintShown = 0;

/* 0x8010102C in DAT/ST30T.BIN */
/* Unused actor type 0 has one null subtype. */
ActorFunc g_glydesBaseAEmptyActorSubtypes[1] = { 0 };

/* 0x80101054 in DAT/ST3001T.BIN */
ActorFunc *g_glydesBaseAActorTypes[114] = {
    g_glydesBaseAEmptyActorSubtypes, /* 0x00 */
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
    0,                            /* 0x01..0x2C */
    g_glydesBaseABirdbotSubtypes, /* 0x2D */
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
    0,                                /* 0x2E..0x3F */
    g_glydesBaseAGlydeTankSubtypes,   /* 0x40 */
    g_glydesBaseAGlydeTochkaSubtypes, /* 0x41 */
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
    0,                                    /* 0x42..0x56 */
    g_glydesBaseAGlydeMachineGunSubtypes, /* 0x57 */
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
    0,                       /* 0x58..0x70 */
    g_glydesBaseAShuSubtypes /* 0x71 */
};

/* 0x8010121C in DAT/ST30T.BIN */
/* Unused model type 0 has one null subtype. */
ModelFunc g_glydesBaseAEmptyModelSubtypes[1] = { 0 };

/* 0x8010123C in DAT/ST3001T.BIN */
ModelFunc *g_glydesBaseAModelTypes[67] = {
    g_glydesBaseAEmptyModelSubtypes, /* 0x00 */
    0,
    0,                                /* 0x01..0x02 */
    g_glydesBaseARisingSmokeSubtypes, /* 0x03 */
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
    0,                                /* 0x04..0x1A */
    g_glydesBaseAModelType1BSubtypes, /* 0x1B */
    0,
    0,
    0,
    0,
    0,
    0,                                /* 0x1C..0x21 */
    g_glydesBaseAModelType22Subtypes, /* 0x22 */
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
    0,                           /* 0x23..0x41 */
    g_glydesBaseAGateKeySubtypes /* 0x42 */
};

/* clang-format off */
/* 0x801016C0 in DAT/ST30T.BIN */
GroupSpawn g_glydesBaseASpawnGroup0[7] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x2D, 3, 0, 0, { 0, 0, 0, 0 }, -1016, -1300, 2384, 2730, 0 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x2D, 3, 0, 0, { 0, 0, 0, 0 }, -1080, -1300, 2504, 2730, 0 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x2D, 3, 0, 0, { 0, 0, 0, 0 }, -1016, -1300, 2224, 3413, 0 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x2D, 3, 0, 0, { 0, 0, 0, 0 }, -1080, -1300, 2104, 3413, 0 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x2D, 3, 0, 0, { 0, 0, 0, 0 }, -1208, -1300, 2032,    0, 0 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x2D, 3, 0, 0, { 0, 0, 0, 0 }, -1352, -1300, 2032,    0, 0 },
    { LIST_END }
};

/* 0x80101768 in DAT/ST30T.BIN */
GroupSpawn g_glydesBaseASpawnGroup1[2] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x2D, 3, 1, 0, { 0, 0, 0, 0 }, -1080, -1300, 2104, 3413, 0 },
    { LIST_END }
};

/* 0x80101798 in DAT/ST30T.BIN */
GroupSpawn g_glydesBaseASpawnGroup2[13] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x40, 1, 0, 0, { 0, 0, 0, 0 }, -1024,    0,   512, 2048, 0 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x40, 1, 0, 0, { 0, 0, 0, 0 },     0,    0,  -512, 2048, 0 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x40, 1, 0, 0, { 0, 0, 0, 0 }, -1536,    0, -1536, 2048, 0 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x2D, 1, 0, 0, { 0, 0, 0, 0 },  1152,    0,   128, 2048, 0 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x2D, 1, 0, 0, { 0, 0, 0, 0 },   896,    0,  -128, 2048, 0 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x2D, 1, 0, 0, { 0, 0, 0, 0 },   896,    0,   128, 2048, 0 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x2D, 1, 0, 0, { 0, 0, 0, 0 },  1664,    0,   384, 2048, 0 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x57, 0, 0, 0, { 0, 0, 0, 0 }, -2560, -640,   512, 3072, 0 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x57, 0, 0, 0, { 0, 0, 0, 0 }, -2432, -640,  2560, 3072, 0 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x57, 0, 0, 0, { 0, 0, 0, 0 }, -2432, -640, -1024, 3072, 0 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x57, 0, 0, 0, { 0, 0, 0, 0 }, -1536, -640, -2432, 2048, 0 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x57, 0, 0, 0, { 0, 0, 0, 0 },  1408, -640,  -512, 1024, 0 },
    { LIST_END }
};

/* 0x801018D0 in DAT/ST30T.BIN */
GroupSpawn g_glydesBaseASpawnGroup3[13] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x40, 1, 1, 0, { 0, 0, 0, 0 }, -2304,     0,   256, 3072, 0 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x40, 1, 1, 0, { 0, 0, 0, 0 }, -2304,     0,   768, 3072, 0 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_MODEL, 0x02, 0x1B, 1, 3, 0, { 0, 0, 0, 0 }, -1024, -1664,     0, 2048, 0 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x2D, 1, 0, 0, { 0, 0, 0, 0 },  -512,     0,  3200,    0, 0 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x2D, 1, 0, 0, { 0, 0, 0, 0 },  -384,     0,  2688,    0, 0 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x2D, 1, 0, 0, { 0, 0, 0, 0 },  -640,     0,  2176,    0, 0 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x2D, 1, 0, 0, { 0, 0, 0, 0 },  -896,     0,  2048,    0, 0 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x57, 0, 0, 0, { 0, 0, 0, 0 }, -2560,  -640,   512, 3072, 0 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x57, 0, 0, 0, { 0, 0, 0, 0 }, -2432,  -640,  2560, 3072, 0 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x57, 0, 0, 0, { 0, 0, 0, 0 }, -2432,  -640, -1024, 3072, 0 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x57, 0, 0, 0, { 0, 0, 0, 0 }, -1536,  -640, -2432, 2048, 0 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x57, 0, 0, 0, { 0, 0, 0, 0 },  1408,  -640,  -512, 1024, 0 },
    { LIST_END }
};

/* 0x80101A08 in DAT/ST30T.BIN */
GroupSpawn g_glydesBaseASpawnGroup4[16] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_MODEL, 0x02, 0x1B, 3, 0, 0, { 1, 2, 0, 0 },  1792, -256, 1792, 2048, 0 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_MODEL, 0x02, 0x1B, 3, 0, 0, { 1, 2, 0, 0 },  1792, -256,  768, 2048, 0 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_MODEL, 0x02, 0x1B, 3, 0, 0, { 1, 2, 0, 0 },   768, -256, 1792, 2048, 0 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_MODEL, 0x02, 0x1B, 3, 0, 0, { 1, 2, 0, 0 },   768, -256,  768, 2048, 0 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_MODEL, 0x02, 0x1B, 3, 0, 0, { 1, 2, 0, 0 },  -256, -256, 1792, 2048, 0 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_MODEL, 0x02, 0x1B, 3, 0, 0, { 1, 2, 0, 0 },  -256, -256,  768, 2048, 0 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_MODEL, 0x02, 0x1B, 3, 0, 0, { 1, 2, 0, 0 }, -1280, -256, 1792, 2048, 0 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_MODEL, 0x02, 0x1B, 3, 0, 0, { 1, 2, 0, 0 }, -1280, -256,  768, 2048, 0 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x57, 0, 0, 0, { 0, 0, 0, 0 },  2944, -640,  768, 1024, 0 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x57, 0, 0, 0, { 0, 0, 0, 0 },  2944, -640, 2304, 1024, 0 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x57, 0, 0, 0, { 0, 0, 0, 0 },  -256, -640, -896, 2048, 0 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x57, 0, 0, 0, { 0, 0, 0, 0 }, -2944, -640,  768, 3072, 0 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x57, 0, 0, 0, { 0, 0, 0, 0 }, -2944, -640, 2304, 3072, 0 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x57, 0, 0, 0, { 0, 0, 0, 0 }, -1792, -640, 2944,    0, 0 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x57, 0, 0, 0, { 0, 0, 0, 0 },   768, -640, 2944,    0, 0 },
    { LIST_END }
};

/* 0x80101B88 in DAT/ST30T.BIN */
GroupSpawn g_glydesBaseASpawnGroup5[3] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x41, 0, 0, 0, { 10, 0, 0, 0 }, -1680, -512, 1168, 3584, 0 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x41, 0, 0, 0, { 10, 0, 0, 0 },  -144, -512, 2704, 3584, 0 },
    { LIST_END }
};

/* 0x80101BD0 in DAT/ST3001T.BIN */
GroupSpawn *g_glydesBaseASpawnGroups[6] = { g_glydesBaseASpawnGroup0, g_glydesBaseASpawnGroup1,
                                            g_glydesBaseASpawnGroup2, g_glydesBaseASpawnGroup3,
                                            g_glydesBaseASpawnGroup4, g_glydesBaseASpawnGroup5 };

/* 0x80101BE8 in DAT/ST30T.BIN */
SpawnTrigger g_glydesBaseAAreas0To4SpawnTriggers[2] = {
    { 0, 0, 0, 0, -1, 1, 5, 4 },
    { LIST_END }
};

/* 0x80101BF8 in DAT/ST3001T.BIN */
SpawnTrigger *g_glydesBaseASpawnTriggers[5] = {
    g_glydesBaseAAreas0To4SpawnTriggers, g_glydesBaseAAreas0To4SpawnTriggers, g_glydesBaseAAreas0To4SpawnTriggers,
    g_glydesBaseAAreas0To4SpawnTriggers, g_glydesBaseAAreas0To4SpawnTriggers };

uint32_t g_glydesBaseAAreas0To3Sky[97] = {
    0x00F89870, 0x00F89870, 0x00F89870, 0x00F89870, 0x00F89870, 0x00F89870, 0x00F89870, 0x00F89870, 0x00F89870,
    0x00F89870, 0x00F89870, 0x00F89870, 0x00F89870, 0x00F89870, 0x00F89870, 0x00F89870, 0x00F89870, 0x00F89870,
    0x00F89870, 0x00F89870, 0x00F89870, 0x00F89870, 0x00F89870, 0x00F89870, 0x00F89870, 0x00F89870, 0x00F89870,
    0x00F89870, 0x00F89870, 0x00F89870, 0x00F89870, 0x00F89870, 0x00F89870, 0x00F89870, 0x00F89870, 0x00F89870,
    0x00F89870, 0x00F89870, 0x00F89870, 0x00F89870, 0x00F89870, 0x00F8F8EC, 0x00F8F8EC, 0x00506878, 0x00506878,
    0x00506878, 0x00506878, 0x00506878, 0x00506878, 0x00506878, 0x00506878, 0x00506878, 0x00506878, 0x00506878,
    0x00506878, 0x00506878, 0x00506878, 0x00506878, 0x00506878, 0x00506878, 0x00506878, 0x00506878, 0x00506878,
    0x00506878, 0x00506878, 0x00506878, 0x00506878, 0x00506878, 0x00506878, 0x00506878, 0x00506878, 0x00506878,
    0x00506878, 0x00506878, 0x00506878, 0x00506878, 0x00506878, 0x00506878, 0x00506878, 0x00506878, 0x00506878,
    0x00506878, 0x00506878, 0x00506878, 0x00506878, 0x00506878, 0x00506878, 0x00506878, 0x00506878, 0x00506878,
    0x00506878, 0x00506878, 0x00506878, 0x00506878, 0x00506878, 0x00506878, 0xFFFFFFFF
};

/* 0x801015D0 in DAT/ST3001T.BIN */
uint32_t *g_glydesBaseABackdrops[5] = {
    g_glydesBaseAAreas0To3Sky,
    g_glydesBaseAAreas0To3Sky,
    g_glydesBaseAAreas0To3Sky,
    g_glydesBaseAAreas0To3Sky,
    0,
};

EntitySpawn g_glydesBaseAArea0Entities[2] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_PLAYER, 0x01, 0x00, 0, 0, 0, { 0, 0, 0, 0 }, -256, -1, 2816, 0 },
    { LIST_END }
};

EntitySpawn g_glydesBaseAArea1Entities[2] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_PLAYER, 0x01, 0x00, 0, 0, 0, { 0, 0, 0, 0 }, 0, -1, 0, 2048 },
    { LIST_END }
};

EntitySpawn g_glydesBaseAArea2Entities[2] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_PLAYER, 0x01, 0x00, 0, 0, 0, { 0, 0, 0, 0 }, 0, -1, 0, 2048 },
    { LIST_END }
};

EntitySpawn g_glydesBaseAArea3Entities[2] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_PLAYER, 0x01, 0x00, 0, 0, 0, { 0, 0, 0, 0 }, 0, -1, 0, 0 },
    { LIST_END }
};

EntitySpawn g_glydesBaseAArea4Entities[2] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_PLAYER, 0x01, 0x00, 0, 0, 0, { 0, 0, 0, 0 }, 0, -1, 0, 0 },
    { LIST_END }
};

/* 0x801016AC in DAT/ST3001T.BIN */
EntitySpawn *g_glydesBaseAAreaEntities[5] = {
    g_glydesBaseAArea0Entities,
    g_glydesBaseAArea1Entities,
    g_glydesBaseAArea2Entities,
    g_glydesBaseAArea3Entities,
    g_glydesBaseAArea4Entities,
};

AreaDoor g_glydesBaseAArea0Doors[3] = {
    { 0x00, 0, 0x00, 0, MESSAGE_DOOR_LOCKED, 0x1F, 0, { 1792, 0, 3024, 2048 },  { 6400, -512, -480, 2048 } },
    { 0x01, 0, 0x00, 0, MESSAGE_DOOR_LOCKED, 0x30, 1, { -2992, 0, 1536, 1024 }, { 1456, 0, 2048, 1024 } },
    { LIST_END }
};

AreaDoor g_glydesBaseAArea1Doors[3] = {
    { 0x01, 0, 0x00, 0, MESSAGE_DOOR_LOCKED, 0x30, 0, { 1456, 0, 2048, 3072 }, { -2992, 0, 1536, 3072 } },
    { 0x02, 0, 0x00, 0, MESSAGE_DOOR_LOCKED, 0x30, 2, { -1024, 0, -432, 0 },   { -1024, 0, 3504, 0 } },
    { LIST_END }
};

AreaDoor g_glydesBaseAArea2Doors[3] = {
    { 0x02, 0, 0x00, 0, MESSAGE_DOOR_LOCKED, 0x30, 1, { -1024, 0, 3504, 2048 }, { -1024, 0, -432, 2048 } },
    { 0x03, 0, 0x00, 0, MESSAGE_DOOR_LOCKED, 0x31, 0, { 1456, 0, 0, 3072 },     { -2992, 0, 0, 3072 } },
    { LIST_END }
};

AreaDoor g_glydesBaseAArea3NoDoors[1] = {
    { LIST_END }
};

AreaDoor g_glydesBaseAArea4NoDoors[1] = {
    { LIST_END }
};

/* 0x80101D14 in DAT/ST3001T.BIN */
AreaDoor *g_glydesBaseAAreaDoors[5] = { g_glydesBaseAArea0Doors, g_glydesBaseAArea1Doors, g_glydesBaseAArea2Doors,
                                        g_glydesBaseAArea3NoDoors, g_glydesBaseAArea4NoDoors };

/* clang-format on */

void Birdbot_SpinningFall(Actor *self);
void Birdbot_BackAwayZigzag(Actor *self);
void Birdbot_DashAtPlayer(Actor *self);
void Birdbot_TurnQuarter(Actor *self);
void Birdbot_Fall(Actor *self);
void Birdbot_HopAndFall(Actor *self);

/* 0x801021CC */
extern ActorFunc g_birdbotPilotSteps[6];

/* 0x801021E4 in DAT/ST3001T.BIN */
extern uint8_t g_unusedBirdbotWanderTimes[16];

void BazookaRocket_Init(SceneObject *self);
void BazookaRocket_FlyAndHit(struct SceneObject *self);

/* 0x8010298C */
extern SceneObjectFunc g_bazookaRocketStates[];

void CrumbleDust_Variant0(SmallEntity *self);
void SpawnBrokenMapPieceAndDrawGrid(SmallEntity *self);

/* 0x801029A0 */
SmallEntityFunc g_crumbleDustVariants[] = {
    CrumbleDust_Variant0,
    SpawnBrokenMapPieceAndDrawGrid,
};

void Birdbot_InitVariant0(Actor *self);
void BirdbotPilot_RunStepUntilLifted(Actor *self);
void Birdbot_RunVariant0State(Actor *self);

/* 0x801021BC */
extern ActorFunc g_birdbotVariant0States[];

/* 0x801021C8 in DAT/ST3001T.BIN */
extern uint8_t g_unusedBirdbotBytes[4];

/* 0x80101438 */
BackgroundLayerSettings **g_glydesBaseABackgroundLayers[] = {
    0, 0, 0, 0, 0,
};

/* 0x80101D44 */
AreaCamera g_glydesBaseAAreaCameras[5] = {
    { 0, 0, 160, 192, 2048, 80, 0 }, { 0, 0, 160, 192, 2048, 80, 0 }, { 0, 0, 160, 192, 2048, 80, 0 },
    { 0, 0, 160, 192, 2048, 80, 0 }, { 0, 0, 160, 192, 2048, 80, 0 },
};

/* 0x80101D80 */
MapTileTextures g_glydesBaseAMapTileTextures = {
    { { 64, 0, 95, 0 },       { 32, 64, 63, 64 },     { 64, 32, 95, 32 },     { 96, 32, 127, 32 },
      { 128, 32, 159, 32 },   { 224, 32, 255, 32 },   { 96, 0, 127, 0 },      { 96, 0, 127, 0 },
      { 128, 64, 159, 64 },   { 32, 128, 63, 128 },   { 64, 96, 95, 96 },     { 96, 96, 127, 96 },
      { 224, 96, 255, 96 },   { 192, 96, 223, 96 },   { 192, 64, 223, 64 },   { 224, 64, 255, 64 },
      { 192, 128, 223, 128 }, { 160, 160, 191, 160 }, { 64, 128, 95, 128 },   { 96, 128, 127, 128 },
      { 192, 128, 223, 128 }, { 224, 128, 255, 128 }, { 32, 224, 63, 224 },   { 64, 224, 95, 224 },
      { 96, 224, 127, 224 },  { 128, 224, 159, 224 }, { 160, 224, 191, 224 }, { 192, 224, 223, 224 },
      { 224, 224, 255, 224 }, { 192, 160, 223, 160 }, { 224, 160, 255, 160 }, { 160, 128, 191, 128 } },
    { { 192, 1, 136, 9 },   { 16, 80, 208, 144 }, { 6, 3, 4, 5 },     { 5, 0, 0, 8 },     { 6, 70, 134, 198 },
      { 0, 136, 130, 129 }, { 3, 67, 195, 131 },  { 3, 3, 3, 3 },     { 16, 16, 17, 32 }, { 17, 32, 32, 17 },
      { 0, 24, 24, 25 },    { 25, 17, 32, 17 },   { 28, 29, 29, 0 },  { 32, 17, 17, 28 }, { 25, 17, 18, 19 },
      { 17, 89, 18, 19 },   { 38, 38, 38, 38 },   { 88, 8, 43, 44 },  { 130, 129, 1, 2 }, { 130, 197, 1, 5 },
      { 34, 34, 34, 35 },   { 34, 36, 34, 35 },   { 17, 17, 51, 51 }, { 52, 52, 53, 53 }, { 17, 17, 17, 48 },
      { 48, 49, 49, 50 },   { 50, 53, 53, 53 },   { 53, 56, 53, 53 }, { 17, 17, 54, 17 }, { 55, 54, 56, 55 },
      { 53, 53, 53, 53 },   { 36, 100, 228, 164 } }
};

/* 0x80101E80 */
uint32_t g_glydesBaseAFogLevels[32] = {
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 1, 1, 2, 2, 2, 3, 3, 4, 4, 5, 5, 6, 7, 7, 7, 7, 7, 7, 7, 7, 7,
};

/* clang-format off */
/* 0x80101F00 */
MapRenderSettings g_glydesBaseAAreaDrawSettings[5] = {
    { { 0x40, 0x40, 0x40 }, 0, 13107, 4, 0, { 3584, 1792, 896 }, 1, { 3584, 1792, 896 }, 0, 1, 0, 0, 2560, 2816, 5632, 384 },
    { { 0x40, 0x40, 0x40 }, 0, 13107, 4, 0, { 3584, 1792, 896 }, 1, { 3584, 1792, 896 }, 0, 1, 0, 0, 2560, 2816, 5632, 384 },
    { { 0x40, 0x40, 0x40 }, 0, 13107, 4, 0, { 3584, 1792, 896 }, 1, { 3584, 1792, 896 }, 0, 1, 0, 0, 2560, 2816, 5632, 384 },
    { { 0x40, 0x40, 0x40 }, 0, 13107, 4, 0, { 3584, 1792, 896 }, 1, { 3584, 1792, 896 }, 0, 1, 0, 0, 2560, 2816, 5632, 384 },
    { { 0x40, 0x40, 0x40 }, 0, 13107, 4, 2, { 3584, 1792, 896 }, 1, { 3584, 1792, 896 }, 0, 1, 0, 0, 2560, 2816, 5632, 384 },
};
/* clang-format on */

#if MML2_REGION_JP
/* 0x80101FB4 */
MainDiscSegment g_glydesBaseAVoiceClips[26] = {
    { 4, 0, 0, { { 0, 0, 5720 } } },        { 4, 0, 5720, { { 0, 0, 16864 } } },
    { 4, 0, 0, { { 0x1, 0, 2129 } } },      { 4, 0, 2128, { { 0x1, 0, 4297 } } },
    { 4, 0, 4296, { { 0x1, 0, 5937 } } },   { 4, 0, 5936, { { 0x1, 0, 10713 } } },
    { 4, 0, 0, { { 0x2, 0, 2946 } } },      { 4, 0, 2944, { { 0x2, 0, 4178 } } },
    { 4, 0, 4176, { { 0x2, 0, 8346 } } },   { 4, 0, 0, { { 0x3, 0, 4411 } } },
    { 4, 0, 4408, { { 0x3, 0, 14779 } } },  { 4, 0, 0, { { 0x4, 0, 1316 } } },
    { 4, 0, 1312, { { 0x4, 0, 3892 } } },   { 4, 0, 3888, { { 0x4, 0, 5652 } } },
    { 4, 0, 5648, { { 0x4, 0, 7612 } } },   { 4, 0, 0, { { 0x5, 0, 3925 } } },
    { 4, 0, 3920, { { 0x5, 0, 4909 } } },   { 4, 0, 4904, { { 0x5, 0, 5933 } } },
    { 4, 0, 5928, { { 0x5, 0, 9205 } } },   { 4, 0, 9200, { { 0x5, 0, 13125 } } },
    { 4, 0, 0, { { 0x6, 0, 990 } } },       { 4, 0, 984, { { 0x6, 0, 12750 } } },
    { 4, 0, 0, { { 0x7, 0, 15927 } } },     { 4, 0, 15920, { { 0x7, 0, 16703 } } },
    { 4, 0, 16696, { { 0x7, 0, 19031 } } }, { 4, 0, 19024, { { 0x7, 0, 19807 } } },
};
#else
/* 0x80101FB4 */
MainDiscSegment g_glydesBaseAVoiceClips[26] = {
    { 4, 0, 0, { { 0, 0, 5920 } } },        { 4, 0, 5920, { { 0, 0, 17064 } } },
    { 4, 0, 0, { { 0x1, 0, 2209 } } },      { 4, 0, 2208, { { 0x1, 0, 4417 } } },
    { 4, 0, 4416, { { 0x1, 0, 6057 } } },   { 4, 0, 6056, { { 0x1, 0, 10833 } } },
    { 4, 0, 0, { { 0x2, 0, 2946 } } },      { 4, 0, 2944, { { 0x2, 0, 4010 } } },
    { 4, 0, 4008, { { 0x2, 0, 8178 } } },   { 4, 0, 0, { { 0x3, 0, 4411 } } },
    { 4, 0, 4408, { { 0x3, 0, 14779 } } },  { 4, 0, 0, { { 0x4, 0, 1316 } } },
    { 4, 0, 1312, { { 0x4, 0, 3892 } } },   { 4, 0, 3888, { { 0x4, 0, 5652 } } },
    { 4, 0, 5648, { { 0x4, 0, 7612 } } },   { 4, 0, 0, { { 0x5, 0, 3925 } } },
    { 4, 0, 3920, { { 0x5, 0, 4909 } } },   { 4, 0, 4904, { { 0x5, 0, 5933 } } },
    { 4, 0, 5928, { { 0x5, 0, 9205 } } },   { 4, 0, 9200, { { 0x5, 0, 13125 } } },
    { 4, 0, 0, { { 0x6, 0, 990 } } },       { 4, 0, 984, { { 0x6, 0, 12750 } } },
    { 4, 0, 0, { { 0x7, 0, 15927 } } },     { 4, 0, 15920, { { 0x7, 0, 16703 } } },
    { 4, 0, 16696, { { 0x7, 0, 19031 } } }, { 4, 0, 19024, { { 0x7, 0, 19807 } } },
};
#endif

#if MML2_REGION_JP
/* 0x80102084 */
MainDiscSegment g_glydesBaseAVoiceClipsHigh[23] = {
    { 3, 0, 0, { { 0x80, 0, 800 } } },  { 3, 0, 0, { { 0x81, 0, 289 } } },  { 3, 0, 0, { { 0x82, 0, 962 } } },
    { 3, 0, 0, { { 0x83, 0, 1251 } } }, { 3, 0, 0, { { 0x84, 0, 1092 } } }, { 3, 0, 0, { { 0x85, 0, 677 } } },
    { 3, 0, 0, { { 0x86, 0, 1382 } } }, { 3, 0, 0, { { 0x87, 0, 455 } } },  { 3, 0, 0, { { 0x88, 0, 648 } } },
    { 3, 0, 0, { { 0x89, 0, 1097 } } }, { 3, 0, 0, { { 0x8A, 0, 682 } } },  { 3, 0, 0, { { 0x8B, 0, 459 } } },
    { 3, 0, 0, { { 0x8D, 0, 621 } } },  { 3, 0, 0, { { 0x8E, 0, 846 } } },  { 3, 0, 0, { { 0x8F, 0, 303 } } },
    { 3, 0, 0, { { 0x90, 0, 688 } } },  { 3, 0, 0, { { 0x91, 0, 561 } } },  { 3, 0, 0, { { 0x92, 0, 818 } } },
    { 3, 0, 0, { { 0x93, 0, 659 } } },  { 3, 0, 0, { { 0x94, 0, 148 } } },  { 3, 0, 0, { { 0x95, 0, 149 } } },
    { 3, 0, 0, { { 0x96, 0, 182 } } },  { 3, 0, 0, { { 0x97, 0, 183 } } },
};
#else
/* 0x80102084 */
MainDiscSegment g_glydesBaseAVoiceClipsHigh[23] = {
    { 3, 0, 0, { { 0x80, 0, 640 } } },  { 3, 0, 0, { { 0x81, 0, 257 } } }, { 3, 0, 0, { { 0x82, 0, 802 } } },
    { 3, 0, 0, { { 0x83, 0, 1155 } } }, { 3, 0, 0, { { 0x84, 0, 836 } } }, { 3, 0, 0, { { 0x85, 0, 677 } } },
    { 3, 0, 0, { { 0x86, 0, 1254 } } }, { 3, 0, 0, { { 0x87, 0, 423 } } }, { 3, 0, 0, { { 0x88, 0, 520 } } },
    { 3, 0, 0, { { 0x89, 0, 969 } } },  { 3, 0, 0, { { 0x8A, 0, 458 } } }, { 3, 0, 0, { { 0x8B, 0, 363 } } },
    { 3, 0, 0, { { 0x8D, 0, 621 } } },  { 3, 0, 0, { { 0x8E, 0, 686 } } }, { 3, 0, 0, { { 0x8F, 0, 303 } } },
    { 3, 0, 0, { { 0x90, 0, 464 } } },  { 3, 0, 0, { { 0x91, 0, 433 } } }, { 3, 0, 0, { { 0x92, 0, 818 } } },
    { 3, 0, 0, { { 0x93, 0, 563 } } },  { 3, 0, 0, { { 0x94, 0, 148 } } }, { 3, 0, 0, { { 0x95, 0, 149 } } },
    { 3, 0, 0, { { 0x96, 0, 182 } } },  { 3, 0, 0, { { 0x97, 0, 183 } } },
};
#endif

/* 0x8010213C */
uint8_t g_glydesBaseACellZones[32] = {
    2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2,
};

/* 0x8010215C */
AreaSignal g_glydesBaseAAreaSignals[2] = {
    { 0x12D0020, 0, 0 },
    { 0xFFFF, 0, 0 },
};

/* 0x801023E0 */
uint8_t g_glydesBaseAGlydeTankCooldownTimes[8] = {
    24, 20, 16, 24, 32, 28, 28, 20,
};

/* 0x801023E8 */
uint8_t g_glydesBaseAGlydeTankBurstTimes[8] = {
    12, 16, 16, 12, 16, 8, 16, 8,
};

/* 0x801033E0 */
int16_t g_glydesBaseCountdown = 0;

/* 0x801033E6 */
uint16_t g_glydesBaseEnemiesLeft = 0;

/* 0x80102C0C */
extern signed char g_quadrantDirections[5];

/* 0x80102C11 - unused bytes */
#if MML2_REGION_JP
extern uint8_t g_quadrantDirectionsPadding;
uint16_t g_glydesBaseAQuadrantDirectionsPadding2 = 0x27BD;
#else
extern uint8_t g_quadrantDirectionsPadding;
uint16_t g_glydesBaseAQuadrantDirectionsPadding2 = 0;
#endif

/* 0x80102C70 */
extern signed char g_areaTransitionSceneDirections[8];

/* The tables a load of their file puts back */
const FileTable g_fileTables_stage_glydes_base_a_data[] = {
    {"DAT/ST2502T.BIN", (void *)&g_crumbleDustVariants, sizeof(g_crumbleDustVariants)},
    {"DAT/ST25T.BIN", (void *)&g_crumbleDustVariants, sizeof(g_crumbleDustVariants)},
    {"DAT/ST2AT.BIN", (void *)&g_crumbleDustVariants, sizeof(g_crumbleDustVariants)},
    {"DAT/ST2BT.BIN", (void *)&g_crumbleDustVariants, sizeof(g_crumbleDustVariants)},
    {"DAT/ST3001T.BIN", (void *)&g_crumbleDustVariants, sizeof(g_crumbleDustVariants)},
    {"DAT/ST3001T.BIN", (void *)&g_glydesBaseAActorTypes, sizeof(g_glydesBaseAActorTypes)},
    {"DAT/ST3001T.BIN", (void *)&g_glydesBaseAArea0Doors, sizeof(g_glydesBaseAArea0Doors)},
    {"DAT/ST3001T.BIN", (void *)&g_glydesBaseAArea0Entities, sizeof(g_glydesBaseAArea0Entities)},
    {"DAT/ST3001T.BIN", (void *)&g_glydesBaseAArea1Doors, sizeof(g_glydesBaseAArea1Doors)},
    {"DAT/ST3001T.BIN", (void *)&g_glydesBaseAArea1Entities, sizeof(g_glydesBaseAArea1Entities)},
    {"DAT/ST3001T.BIN", (void *)&g_glydesBaseAArea2Doors, sizeof(g_glydesBaseAArea2Doors)},
    {"DAT/ST3001T.BIN", (void *)&g_glydesBaseAArea2Entities, sizeof(g_glydesBaseAArea2Entities)},
    {"DAT/ST3001T.BIN", (void *)&g_glydesBaseAArea3Entities, sizeof(g_glydesBaseAArea3Entities)},
    {"DAT/ST3001T.BIN", (void *)&g_glydesBaseAArea3NoDoors, sizeof(g_glydesBaseAArea3NoDoors)},
    {"DAT/ST3001T.BIN", (void *)&g_glydesBaseAArea4Entities, sizeof(g_glydesBaseAArea4Entities)},
    {"DAT/ST3001T.BIN", (void *)&g_glydesBaseAArea4NoDoors, sizeof(g_glydesBaseAArea4NoDoors)},
    {"DAT/ST3001T.BIN", (void *)&g_glydesBaseAAreaCameras, sizeof(g_glydesBaseAAreaCameras)},
    {"DAT/ST3001T.BIN", (void *)&g_glydesBaseAAreaDoors, sizeof(g_glydesBaseAAreaDoors)},
    {"DAT/ST3001T.BIN", (void *)&g_glydesBaseAAreaDrawSettings, sizeof(g_glydesBaseAAreaDrawSettings)},
    {"DAT/ST3001T.BIN", (void *)&g_glydesBaseAAreaEntities, sizeof(g_glydesBaseAAreaEntities)},
    {"DAT/ST3001T.BIN", (void *)&g_glydesBaseAAreaSignals, sizeof(g_glydesBaseAAreaSignals)},
    {"DAT/ST3001T.BIN", (void *)&g_glydesBaseAAreaUpdates, sizeof(g_glydesBaseAAreaUpdates)},
    {"DAT/ST3001T.BIN", (void *)&g_glydesBaseAAreas0To3Sky, sizeof(g_glydesBaseAAreas0To3Sky)},
    {"DAT/ST3001T.BIN", (void *)&g_glydesBaseAAreas0To4SpawnTriggers, sizeof(g_glydesBaseAAreas0To4SpawnTriggers)},
    {"DAT/ST3001T.BIN", (void *)&g_glydesBaseABackdrops, sizeof(g_glydesBaseABackdrops)},
    {"DAT/ST3001T.BIN", (void *)&g_glydesBaseABackgroundLayers, sizeof(g_glydesBaseABackgroundLayers)},
    {"DAT/ST3001T.BIN", (void *)&g_glydesBaseABirdbotSubtypes, sizeof(g_glydesBaseABirdbotSubtypes)},
    {"DAT/ST3001T.BIN", (void *)&g_glydesBaseACellZones, sizeof(g_glydesBaseACellZones)},
    {"DAT/ST3001T.BIN", (void *)&g_glydesBaseAEmptyActorSubtypes, sizeof(g_glydesBaseAEmptyActorSubtypes)},
    {"DAT/ST3001T.BIN", (void *)&g_glydesBaseAEmptyModelSubtypes, sizeof(g_glydesBaseAEmptyModelSubtypes)},
    {"DAT/ST3001T.BIN", (void *)&g_glydesBaseAEventScenes, sizeof(g_glydesBaseAEventScenes)},
    {"DAT/ST3001T.BIN", (void *)&g_glydesBaseAFogLevels, sizeof(g_glydesBaseAFogLevels)},
    {"DAT/ST3001T.BIN", (void *)&g_glydesBaseAGateKeySubtypes, sizeof(g_glydesBaseAGateKeySubtypes)},
    {"DAT/ST3001T.BIN", (void *)&g_glydesBaseAGlydeMachineGunSubtypes, sizeof(g_glydesBaseAGlydeMachineGunSubtypes)},
    {"DAT/ST3001T.BIN", (void *)&g_glydesBaseAGlydeTankBurstTimes, sizeof(g_glydesBaseAGlydeTankBurstTimes)},
    {"DAT/ST3001T.BIN", (void *)&g_glydesBaseAGlydeTankCooldownTimes, sizeof(g_glydesBaseAGlydeTankCooldownTimes)},
    {"DAT/ST3001T.BIN", (void *)&g_glydesBaseAGlydeTankSubtypes, sizeof(g_glydesBaseAGlydeTankSubtypes)},
    {"DAT/ST3001T.BIN", (void *)&g_glydesBaseAGlydeTochkaSubtypes, sizeof(g_glydesBaseAGlydeTochkaSubtypes)},
    {"DAT/ST3001T.BIN", (void *)&g_glydesBaseAMapTileTextures, sizeof(g_glydesBaseAMapTileTextures)},
    {"DAT/ST3001T.BIN", (void *)&g_glydesBaseAModelType1BSubtypes, sizeof(g_glydesBaseAModelType1BSubtypes)},
    {"DAT/ST3001T.BIN", (void *)&g_glydesBaseAModelType22Subtypes, sizeof(g_glydesBaseAModelType22Subtypes)},
    {"DAT/ST3001T.BIN", (void *)&g_glydesBaseAModelTypes, sizeof(g_glydesBaseAModelTypes)},
    {"DAT/ST3001T.BIN", (void *)&g_glydesBaseAObjectTypes, sizeof(g_glydesBaseAObjectTypes)},
    {"DAT/ST3001T.BIN", (void *)&g_glydesBaseAQuadrantDirectionsPadding2, sizeof(g_glydesBaseAQuadrantDirectionsPadding2)},
    {"DAT/ST3001T.BIN", (void *)&g_glydesBaseARisingSmokeSubtypes, sizeof(g_glydesBaseARisingSmokeSubtypes)},
    {"DAT/ST3001T.BIN", (void *)&g_glydesBaseAShuSubtypes, sizeof(g_glydesBaseAShuSubtypes)},
    {"DAT/ST3001T.BIN", (void *)&g_glydesBaseASmallTypes, sizeof(g_glydesBaseASmallTypes)},
    {"DAT/ST3001T.BIN", (void *)&g_glydesBaseASpawnGroup0, sizeof(g_glydesBaseASpawnGroup0)},
    {"DAT/ST3001T.BIN", (void *)&g_glydesBaseASpawnGroup1, sizeof(g_glydesBaseASpawnGroup1)},
    {"DAT/ST3001T.BIN", (void *)&g_glydesBaseASpawnGroup2, sizeof(g_glydesBaseASpawnGroup2)},
    {"DAT/ST3001T.BIN", (void *)&g_glydesBaseASpawnGroup3, sizeof(g_glydesBaseASpawnGroup3)},
    {"DAT/ST3001T.BIN", (void *)&g_glydesBaseASpawnGroup4, sizeof(g_glydesBaseASpawnGroup4)},
    {"DAT/ST3001T.BIN", (void *)&g_glydesBaseASpawnGroup5, sizeof(g_glydesBaseASpawnGroup5)},
    {"DAT/ST3001T.BIN", (void *)&g_glydesBaseASpawnGroups, sizeof(g_glydesBaseASpawnGroups)},
    {"DAT/ST3001T.BIN", (void *)&g_glydesBaseASpawnTriggers, sizeof(g_glydesBaseASpawnTriggers)},
    {"DAT/ST3001T.BIN", (void *)&g_glydesBaseAUnitTypes, sizeof(g_glydesBaseAUnitTypes)},
    {"DAT/ST3001T.BIN", (void *)&g_glydesBaseAVoiceClips, sizeof(g_glydesBaseAVoiceClips)},
    {"DAT/ST3001T.BIN", (void *)&g_glydesBaseAVoiceClipsHigh, sizeof(g_glydesBaseAVoiceClipsHigh)},
    {"DAT/ST3001T.BIN", (void *)&g_glydesBaseCountdown, sizeof(g_glydesBaseCountdown)},
    {"DAT/ST3001T.BIN", (void *)&g_glydesBaseEnemiesLeft, sizeof(g_glydesBaseEnemiesLeft)},
    {"DAT/ST3001T.BIN", (void *)&g_glydesBaseHintShown, sizeof(g_glydesBaseHintShown)},
    {"DAT/ST3001T.BIN", (void *)&g_glydesBaseItemSpots, sizeof(g_glydesBaseItemSpots)},
    {"DAT/ST3001T.BIN", (void *)&g_glydesBaseScene25Shown, sizeof(g_glydesBaseScene25Shown)},
    {"DAT/ST3001T.BIN", (void *)&g_glydesBaseShu, sizeof(g_glydesBaseShu)},
    {"DAT/ST30T.BIN", (void *)&g_crumbleDustVariants, sizeof(g_crumbleDustVariants)},
    {"DAT/ST30T.BIN", (void *)&g_glydesBaseAActorTypes, sizeof(g_glydesBaseAActorTypes)},
    {"DAT/ST30T.BIN", (void *)&g_glydesBaseAArea0Doors, sizeof(g_glydesBaseAArea0Doors)},
    {"DAT/ST30T.BIN", (void *)&g_glydesBaseAArea0Entities, sizeof(g_glydesBaseAArea0Entities)},
    {"DAT/ST30T.BIN", (void *)&g_glydesBaseAArea1Doors, sizeof(g_glydesBaseAArea1Doors)},
    {"DAT/ST30T.BIN", (void *)&g_glydesBaseAArea1Entities, sizeof(g_glydesBaseAArea1Entities)},
    {"DAT/ST30T.BIN", (void *)&g_glydesBaseAArea2Doors, sizeof(g_glydesBaseAArea2Doors)},
    {"DAT/ST30T.BIN", (void *)&g_glydesBaseAArea2Entities, sizeof(g_glydesBaseAArea2Entities)},
    {"DAT/ST30T.BIN", (void *)&g_glydesBaseAArea3Entities, sizeof(g_glydesBaseAArea3Entities)},
    {"DAT/ST30T.BIN", (void *)&g_glydesBaseAArea3NoDoors, sizeof(g_glydesBaseAArea3NoDoors)},
    {"DAT/ST30T.BIN", (void *)&g_glydesBaseAArea4Entities, sizeof(g_glydesBaseAArea4Entities)},
    {"DAT/ST30T.BIN", (void *)&g_glydesBaseAArea4NoDoors, sizeof(g_glydesBaseAArea4NoDoors)},
    {"DAT/ST30T.BIN", (void *)&g_glydesBaseAAreaCameras, sizeof(g_glydesBaseAAreaCameras)},
    {"DAT/ST30T.BIN", (void *)&g_glydesBaseAAreaDoors, sizeof(g_glydesBaseAAreaDoors)},
    {"DAT/ST30T.BIN", (void *)&g_glydesBaseAAreaDrawSettings, sizeof(g_glydesBaseAAreaDrawSettings)},
    {"DAT/ST30T.BIN", (void *)&g_glydesBaseAAreaEntities, sizeof(g_glydesBaseAAreaEntities)},
    {"DAT/ST30T.BIN", (void *)&g_glydesBaseAAreaSignals, sizeof(g_glydesBaseAAreaSignals)},
    {"DAT/ST30T.BIN", (void *)&g_glydesBaseAAreaUpdates, sizeof(g_glydesBaseAAreaUpdates)},
    {"DAT/ST30T.BIN", (void *)&g_glydesBaseAAreas0To3Sky, sizeof(g_glydesBaseAAreas0To3Sky)},
    {"DAT/ST30T.BIN", (void *)&g_glydesBaseAAreas0To4SpawnTriggers, sizeof(g_glydesBaseAAreas0To4SpawnTriggers)},
    {"DAT/ST30T.BIN", (void *)&g_glydesBaseABackdrops, sizeof(g_glydesBaseABackdrops)},
    {"DAT/ST30T.BIN", (void *)&g_glydesBaseABackgroundLayers, sizeof(g_glydesBaseABackgroundLayers)},
    {"DAT/ST30T.BIN", (void *)&g_glydesBaseABirdbotSubtypes, sizeof(g_glydesBaseABirdbotSubtypes)},
    {"DAT/ST30T.BIN", (void *)&g_glydesBaseACellZones, sizeof(g_glydesBaseACellZones)},
    {"DAT/ST30T.BIN", (void *)&g_glydesBaseAEmptyActorSubtypes, sizeof(g_glydesBaseAEmptyActorSubtypes)},
    {"DAT/ST30T.BIN", (void *)&g_glydesBaseAEmptyModelSubtypes, sizeof(g_glydesBaseAEmptyModelSubtypes)},
    {"DAT/ST30T.BIN", (void *)&g_glydesBaseAEventScenes, sizeof(g_glydesBaseAEventScenes)},
    {"DAT/ST30T.BIN", (void *)&g_glydesBaseAFogLevels, sizeof(g_glydesBaseAFogLevels)},
    {"DAT/ST30T.BIN", (void *)&g_glydesBaseAGateKeySubtypes, sizeof(g_glydesBaseAGateKeySubtypes)},
    {"DAT/ST30T.BIN", (void *)&g_glydesBaseAGlydeMachineGunSubtypes, sizeof(g_glydesBaseAGlydeMachineGunSubtypes)},
    {"DAT/ST30T.BIN", (void *)&g_glydesBaseAGlydeTankBurstTimes, sizeof(g_glydesBaseAGlydeTankBurstTimes)},
    {"DAT/ST30T.BIN", (void *)&g_glydesBaseAGlydeTankCooldownTimes, sizeof(g_glydesBaseAGlydeTankCooldownTimes)},
    {"DAT/ST30T.BIN", (void *)&g_glydesBaseAGlydeTankSubtypes, sizeof(g_glydesBaseAGlydeTankSubtypes)},
    {"DAT/ST30T.BIN", (void *)&g_glydesBaseAGlydeTochkaSubtypes, sizeof(g_glydesBaseAGlydeTochkaSubtypes)},
    {"DAT/ST30T.BIN", (void *)&g_glydesBaseAMapTileTextures, sizeof(g_glydesBaseAMapTileTextures)},
    {"DAT/ST30T.BIN", (void *)&g_glydesBaseAModelType1BSubtypes, sizeof(g_glydesBaseAModelType1BSubtypes)},
    {"DAT/ST30T.BIN", (void *)&g_glydesBaseAModelType22Subtypes, sizeof(g_glydesBaseAModelType22Subtypes)},
    {"DAT/ST30T.BIN", (void *)&g_glydesBaseAModelTypes, sizeof(g_glydesBaseAModelTypes)},
    {"DAT/ST30T.BIN", (void *)&g_glydesBaseAObjectTypes, sizeof(g_glydesBaseAObjectTypes)},
    {"DAT/ST30T.BIN", (void *)&g_glydesBaseAQuadrantDirectionsPadding2, sizeof(g_glydesBaseAQuadrantDirectionsPadding2)},
    {"DAT/ST30T.BIN", (void *)&g_glydesBaseARisingSmokeSubtypes, sizeof(g_glydesBaseARisingSmokeSubtypes)},
    {"DAT/ST30T.BIN", (void *)&g_glydesBaseAShuSubtypes, sizeof(g_glydesBaseAShuSubtypes)},
    {"DAT/ST30T.BIN", (void *)&g_glydesBaseASmallTypes, sizeof(g_glydesBaseASmallTypes)},
    {"DAT/ST30T.BIN", (void *)&g_glydesBaseASpawnGroup0, sizeof(g_glydesBaseASpawnGroup0)},
    {"DAT/ST30T.BIN", (void *)&g_glydesBaseASpawnGroup1, sizeof(g_glydesBaseASpawnGroup1)},
    {"DAT/ST30T.BIN", (void *)&g_glydesBaseASpawnGroup2, sizeof(g_glydesBaseASpawnGroup2)},
    {"DAT/ST30T.BIN", (void *)&g_glydesBaseASpawnGroup3, sizeof(g_glydesBaseASpawnGroup3)},
    {"DAT/ST30T.BIN", (void *)&g_glydesBaseASpawnGroup4, sizeof(g_glydesBaseASpawnGroup4)},
    {"DAT/ST30T.BIN", (void *)&g_glydesBaseASpawnGroup5, sizeof(g_glydesBaseASpawnGroup5)},
    {"DAT/ST30T.BIN", (void *)&g_glydesBaseASpawnGroups, sizeof(g_glydesBaseASpawnGroups)},
    {"DAT/ST30T.BIN", (void *)&g_glydesBaseASpawnTriggers, sizeof(g_glydesBaseASpawnTriggers)},
    {"DAT/ST30T.BIN", (void *)&g_glydesBaseAUnitTypes, sizeof(g_glydesBaseAUnitTypes)},
    {"DAT/ST30T.BIN", (void *)&g_glydesBaseAVoiceClips, sizeof(g_glydesBaseAVoiceClips)},
    {"DAT/ST30T.BIN", (void *)&g_glydesBaseAVoiceClipsHigh, sizeof(g_glydesBaseAVoiceClipsHigh)},
    {"DAT/ST30T.BIN", (void *)&g_glydesBaseCountdown, sizeof(g_glydesBaseCountdown)},
    {"DAT/ST30T.BIN", (void *)&g_glydesBaseEnemiesLeft, sizeof(g_glydesBaseEnemiesLeft)},
    {"DAT/ST30T.BIN", (void *)&g_glydesBaseHintShown, sizeof(g_glydesBaseHintShown)},
    {"DAT/ST30T.BIN", (void *)&g_glydesBaseItemSpots, sizeof(g_glydesBaseItemSpots)},
    {"DAT/ST30T.BIN", (void *)&g_glydesBaseScene25Shown, sizeof(g_glydesBaseScene25Shown)},
    {"DAT/ST30T.BIN", (void *)&g_glydesBaseShu, sizeof(g_glydesBaseShu)},
    {"DAT/ST31T.BIN", (void *)&g_crumbleDustVariants, sizeof(g_crumbleDustVariants)},
    {"DAT/ST36T.BIN", (void *)&g_crumbleDustVariants, sizeof(g_crumbleDustVariants)},
    {"DAT/ST37T.BIN", (void *)&g_crumbleDustVariants, sizeof(g_crumbleDustVariants)},
    {"DAT/ST38T.BIN", (void *)&g_crumbleDustVariants, sizeof(g_crumbleDustVariants)},
    {"DAT/ST4DT.BIN", (void *)&g_crumbleDustVariants, sizeof(g_crumbleDustVariants)},
    {"DAT/ST4ET.BIN", (void *)&g_crumbleDustVariants, sizeof(g_crumbleDustVariants)},
    {0},
};
