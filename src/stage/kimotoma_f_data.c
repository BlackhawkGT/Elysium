#include "background_layer_data.h"
#include "message_ids.h"
#include "stage_data.h"
#include "area_camera.h"
#include "area_signal.h"
#include "auto_nav.h"
#include "callback_adapters.h"
#include "callbacks.h"
#include "entity.h"
#include "entity_spawn.h"
#include "game_functions.h"
#include "game_globals.h"
#include "handler_tables.h"
#include "kimotoma_f_spawns.h"
#include "main_disc.h"
#include "map_render_settings.h"
#include "message_trigger_controllers.h"
#include "player.h"
#include "scalar_types.h"
#include "scene_script.h"
#include "stage_tables.h"
#include "state_tables.h"
#include "walk_routes.h"

void UpdateTownsperson(Actor *self);
void UpdateTownsperson_TalkingNpc(Actor *self);
void UpdateTownsperson_FlutterA_TalkingNpc(Actor *self);
void UpdateServbot_Common(Actor *self);
void UpdateBonneTank(Actor *self);
void UpdateFlutter(Actor *self);
void UpdateTeisel_Kimotoma(Actor *self);
void UpdateBlitzkrieg(Actor *self);
void UpdateBlitzkrieg_Variant1(Actor *self);
void UpdateServbotMole(Actor *self);
void UpdateKimotomaFProps(Model *self);
void UpdateRisingSmoke(Model *self);
void UpdateBonneDrache_Kimotoma(Model *self);
void UpdateRuinsElevator(Model *self);
void UpdateKimotomaFounderStatue(Model *self);
void KimotomaFounderStatue_TalkWhenExamined(Model *self);
void UpdateBlitzkriegShockwave(Model *self);
void UpdateBlitzkriegThrownGoods(Model *self);
void UpdateRushMammooBeam_KimotomaF(SceneObject *self);
void UpdateHitGroupMuteTimer(SmallEntity *self);
void UpdateServbotMoleSpawner(SmallEntity *self);
void UpdateKimotomaMudPatch_KimotomaF(SmallEntity *self);
void RunDoorScene1(EventScene *scene);
void RunEventScene9(EventScene *scene);
void RunEventScene14(EventScene *scene);
void ServbotMoleSpawner_InitRandomTimer(SmallEntity *self);
void ServbotMoleSpawner_SpawnMoles(SmallEntity *self);
void DespawnSmallEntity(SmallEntity *self);

/* 0x800FD028 in DAT/ST3C01T.BIN */
ActorFunc g_kimotomaFTownspersonSubtypes[] = {
    UpdateTownsperson,
};

/* 0x800FD02C in DAT/ST3C01T.BIN */
ActorFunc g_kimotomaFTownspersonTalkingNpcSubtypes[] = {
    UpdateTownsperson_TalkingNpc,
};

/* 0x800FD030 in DAT/ST3C01T.BIN */
ActorFunc g_kimotomaFServbotSubtypes[] = {
    UpdateServbot_Common,
};

/* 0x800FD034 in DAT/ST3C01T.BIN */
ActorFunc g_kimotomaFBonneTankSubtypes[] = {
    UpdateBonneTank,
};

/* 0x800FD038 in DAT/ST3C01T.BIN */
ActorFunc g_kimotomaFFlutterSubtypes[] = {
    UpdateFlutter,
};

/* 0x800FD03C in DAT/ST3C01T.BIN */
ActorFunc g_kimotomaFTeiselSubtypes[] = {
    UpdateTeisel_Kimotoma,
};

/* 0x800FD040 in DAT/ST3C01T.BIN */
ActorFunc g_kimotomaFBlitzkriegSubtypes[] = {
    UpdateBlitzkrieg,
    UpdateBlitzkrieg_Variant1,
};

/* 0x800FD048 in DAT/ST3C01T.BIN */
ActorFunc g_kimotomaFServbotMoleSubtypes[] = {
    UpdateServbotMole,
};

/* 0x800FD234 in DAT/ST3C01T.BIN */
ModelFunc g_kimotomaFPropsSubtypes[] = {
    UpdateKimotomaFProps,
};

/* 0x800FD238 in DAT/ST3C01T.BIN */
ModelFunc g_kimotomaFRisingSmokeSubtypes[] = {
    UpdateRisingSmoke,
};

/* 0x800FD23C in DAT/ST3C01T.BIN */
ModelFunc g_kimotomaFModelType06Subtypes[] = {
    UpdateBonneDrache_Kimotoma,
};

/* 0x800FD240 in DAT/ST3C01T.BIN */
ModelFunc g_kimotomaFRuinsElevatorSubtypes[] = {
    UpdateRuinsElevator,
};

/* 0x800FD244 in DAT/ST3C01T.BIN */
ModelFunc g_kimotomaFFounderStatueSubtypes[] = {
    UpdateKimotomaFounderStatue,
    KimotomaFounderStatue_TalkWhenExamined,
};

/* 0x800FD24C in DAT/ST3C01T.BIN */
ModelFunc g_kimotomaFModelType53Subtypes[] = {
    UpdateBlitzkriegThrownGoods,
    UpdateBlitzkriegThrownGoods,
};

/* 0x800FD3D8 in DAT/ST3C01T.BIN */
SceneObjectFunc g_kimotomaFObjectTypes[] = {
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, UpdateRushMammooBeam_KimotomaF,
};

/* 0x800FD498 in DAT/ST3C01T.BIN */
SmallEntityFunc g_kimotomaFSmallTypes[] = {
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    UpdateHitGroupMuteTimer,
    0,
    0,
    UpdateMessageTrigger,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    UpdateServbotMoleSpawner,
    UpdateKimotomaMudPatch_KimotomaF,
};

/* 0x800FD9FC in DAT/ST3C01T.BIN */
EventSceneStepFunc g_kimotomaFEventScenes[] = {
    0, RunDoorScene1, 0, 0, 0, 0, 0, 0, 0, RunEventScene9, 0, 0, 0, 0, RunEventScene14, 0,
};

/* 0x801014E0 in DAT/ST3C01T.BIN */
SmallEntityFunc g_servbotMoleSpawnerStates[] = {
    ServbotMoleSpawner_InitRandomTimer,
    ServbotMoleSpawner_SpawnMoles,
    DespawnSmallEntity,
};

/* 0x800FD04C in DAT/ST3C01T.BIN */
ActorFunc *g_kimotomaFActorTypes[121] = {
    /* 0x00 */ g_kimotomaFTownspersonSubtypes,
    g_kimotomaFTownspersonTalkingNpcSubtypes,
    0,
    0,
    0,
    0,
    0,
    0,
    /* 0x08 */ 0,
    0,
    0,
    g_kimotomaFServbotSubtypes,
    g_kimotomaFBonneTankSubtypes,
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
    /* 0x30 */ g_kimotomaFFlutterSubtypes,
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
    0,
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
    g_kimotomaFTeiselSubtypes,
    g_kimotomaFBlitzkriegSubtypes,
    0,
    0,
    0,
    0,
    /* 0x78 */ g_kimotomaFServbotMoleSubtypes
};

/* 0x800FD550 in DAT/ST3CT.BIN */
uint32_t g_kimotomaFArea0Sky[97] = {
    0x00F89870, 0x00F89870, /* band 0 */
    0x00F89870, 0x00F89870, /* band 1 */
    0x00F89870, 0x00F89870, /* band 2 */
    0x00F89870, 0x00F89870, /* band 3 */
    0x00F89870, 0x00F89870, /* band 4 */
    0x00F89870, 0x00F89870, /* band 5 */
    0x00F89870, 0x00F89870, /* band 6 */
    0x00F89870, 0x00F89870, /* band 7 */
    0x00F89870, 0x00F89870, /* band 8 */
    0x00F89870, 0x00F89870, /* band 9 */
    0x00F89870, 0x00F89870, /* band 10 */
    0x00F89870, 0x00F89870, /* band 11 */
    0x00F89870, 0x00F89870, /* band 12 */
    0x00F89870, 0x00F89870, /* band 13 */
    0x00F89870, 0x00F89870, /* band 14 */
    0x00F89870, 0x00F89870, /* band 15 */
    0x00F89870, 0x00F89870, /* band 16 */
    0x00F89870, 0x00F89870, /* band 17 */
    0x00F89870, 0x00F89870, /* band 18 */
    0x00F89870, 0x00F89870, /* band 19 */
    0x00F89870, 0x00F8F8EC, /* band 20 */
    0x00F8F8EC, 0x00506878, /* band 21 */
    0x00506878, 0x00506878, /* band 22 */
    0x00506878, 0x00506878, /* band 23 */
    0x00506878, 0x00506878, /* band 24 */
    0x00506878, 0x00506878, /* band 25 */
    0x00506878, 0x00506878, /* band 26 */
    0x00506878, 0x00506878, /* band 27 */
    0x00506878, 0x00506878, /* band 28 */
    0x00506878, 0x00506878, /* band 29 */
    0x00506878, 0x00506878, /* band 30 */
    0x00506878, 0x00506878, /* band 31 */
    0x00506878, 0x00506878, /* band 32 */
    0x00506878, 0x00506878, /* band 33 */
    0x00506878, 0x00506878, /* band 34 */
    0x00506878, 0x00506878, /* band 35 */
    0x00506878, 0x00506878, /* band 36 */
    0x00506878, 0x00506878, /* band 37 */
    0x00506878, 0x00506878, /* band 38 */
    0x00506878, 0x00506878, /* band 39 */
    0x00506878, 0x00506878, /* band 40 */
    0x00506878, 0x00506878, /* band 41 */
    0x00506878, 0x00506878, /* band 42 */
    0x00506878, 0x00506878, /* band 43 */
    0x00506878, 0x00506878, /* band 44 */
    0x00506878, 0x00506878, /* band 45 */
    0x00506878, 0x00506878, /* band 46 */
    0x00506878, 0x00506878, /* band 47 */
    0xFFFFFFFF              /* end */
};

/* 0x800FD6D4 in DAT/ST3C01T.BIN */
uint32_t *g_kimotomaFBackdrops[5] = { g_kimotomaFArea0Sky, g_kimotomaFArea0Sky, g_kimotomaFArea0Sky,
                                      g_kimotomaFArea0Sky, g_kimotomaFArea0Sky };

/* 0x800FD7EC in DAT/ST3CT.BIN */
GroupSpawn g_kimotomaFSpawnGroup0[1] = {
    { LIST_END },
};

/* 0x800FD804 in DAT/ST3C01T.BIN */
GroupSpawn *g_kimotomaFSpawnGroups[1] = { g_kimotomaFSpawnGroup0 };

/* 0x800FD808 */
SpawnTrigger g_kimotomaFArea0SpawnTriggers[2] = {
    { 0, 0, 0, 0, -1, 1, 5, 4 },
    { LIST_END },
};

/* 0x800FD850 in DAT/ST3CT.BIN */
AreaDoor g_kimotomaFArea0Doors[3] = {
    { 0x00, 0, 0x03, 0, MESSAGE_DOOR_LOCKED, 0x3B, 1, { -3744, 0, 1536, 1024 }, { 1920, -1, 256, 1024 } },
    { 0x00, 0, 0x03, 0, MESSAGE_DOOR_LOCKED, 0x3C, 1, { 3744, 0, -1536, 3072 }, { -3520, -1, 1024, 3072 } },
    { LIST_END }
};

/* clang-format off */
/* 0x800FD898 in DAT/ST3CT.BIN */
AreaDoor g_kimotomaFArea1Doors[3] = {
    { 0x01, 0, 0x03, 0, MESSAGE_KIMOTOMA_F_UNDER_RECONSTRUCTION, 0x3C, 0, { -3744, 0, 1024, 1024 }, { 3520, -1, -1536, 1024 } },
    { 0x02, 1, 0x03, 0,  MESSAGE_DOOR_LOCKED, 0x3C, 2, { 3072, 0, -2720, 0 }, { -2048, -1, 4032, 0 } },
    { LIST_END }
};

/* 0x800FD8E0 in DAT/ST3CT.BIN */
AreaDoor g_kimotomaFArea2Doors[4] = {
    { 0x01, 0, 0x03, 0, MESSAGE_DOOR_LOCKED, 0x3C, 1, { -2048, 0, 4256, 2048 },  { 3072, -1, -2496, 2048 } },
    { 0x02, 0, 0x03, 0, MESSAGE_DOOR_LOCKED, 0x3C, 3, { -2048, 0, -4256, 0 }, { -512, -1, 4064, 0 } },
    { 0x00, 0, 0x00, 0, MESSAGE_DOOR_LOCKED, 0x26, 0, { 0, -192, 0, 0 },      { 0, 0, -4096, 2048 } },
    { LIST_END }
};

/* 0x800FD940 in DAT/ST3CT.BIN */
AreaDoor g_kimotomaFArea3Doors[4] = {
    { 0x00, 0, 0x03, 0, MESSAGE_DOOR_LOCKED, 0x3C, 2, { -512, 0, 4256, 2048 },   { -2048, -1, -4096, 2048 } },
    { 0x00, 0, 0x03, 0, MESSAGE_DOOR_LOCKED, 0x3C, 4, { -1536, 0, -4256, 0 }, { 0, -1, 2496, 0 } },
    { 0x00, 0, 0x00, 0, MESSAGE_DOOR_LOCKED, 0x04, 1, { 208, 0, 256, 3072 },     { 192, -1, -384, 1024 } },
    { LIST_END }
};

/* 0x800FD9A0 in DAT/ST3CT.BIN */
AreaDoor g_kimotomaFArea4Doors[3] = {
    { 0x00, 0, 0x03, 0, MESSAGE_DOOR_LOCKED, 0x3C, 3, { 0, 0, 2720, 2048 },  { -1536, -1, -4000, 2048 } },
    { 0x00, 2, 0x12, 0, MESSAGE_DOOR_LOCKED, 0x29, 1, { 0, 0, -2752, 0 }, { 256, -400, 3648, 0 } },
    { LIST_END }
};
/* clang-format on */

/* 0x800FD9E8 in DAT/ST3C01T.BIN */
AreaDoor *g_kimotomaFAreaDoors[5] = { g_kimotomaFArea0Doors, g_kimotomaFArea1Doors, g_kimotomaFArea2Doors,
                                      g_kimotomaFArea3Doors, g_kimotomaFArea4Doors };

/* 0x800FDA78 in DAT/ST3C01T.BIN */
MapTileTextures g_kimotomaFMapTileTextures = {
    { { 0x40, 0xE0, 0x5F, 0xE0 }, { 0x00, 0x80, 0x1F, 0x80 }, { 0x20, 0x80, 0x3F, 0x80 }, { 0x60, 0x80, 0x7F, 0x80 },
      { 0x80, 0x80, 0x9F, 0x80 }, { 0xA0, 0x80, 0xBF, 0x80 }, { 0xC0, 0x80, 0xDF, 0x80 }, { 0x00, 0xE0, 0x1F, 0xE0 },
      { 0x00, 0x00, 0x1F, 0x00 }, { 0x00, 0x00, 0x1F, 0x00 }, { 0x00, 0x00, 0x1F, 0x00 }, { 0x00, 0x00, 0x1F, 0x00 },
      { 0x00, 0x00, 0x1F, 0x00 }, { 0x00, 0x00, 0x1F, 0x00 }, { 0x00, 0x00, 0x1F, 0x00 }, { 0x00, 0x00, 0x1F, 0x00 },
      { 0x00, 0x00, 0x1F, 0x00 }, { 0x00, 0x00, 0x1F, 0x00 }, { 0x00, 0x00, 0x1F, 0x00 }, { 0x00, 0x00, 0x1F, 0x00 },
      { 0x00, 0x00, 0x1F, 0x00 }, { 0x00, 0x00, 0x1F, 0x00 }, { 0x00, 0x00, 0x1F, 0x00 }, { 0x00, 0x00, 0x1F, 0x00 },
      { 0x00, 0x00, 0x1F, 0x00 }, { 0x00, 0x00, 0x1F, 0x00 }, { 0x00, 0x00, 0x1F, 0x00 }, { 0x00, 0x00, 0x1F, 0x00 },
      { 0x00, 0x00, 0x1F, 0x00 }, { 0x00, 0x00, 0x1F, 0x00 }, { 0x00, 0x00, 0x1F, 0x00 }, { 0x00, 0x00, 0x1F, 0x00 } },
    { { 0x2A, 0x2B, 0x32, 0x33 }, { 0x00, 0x01, 0x08, 0x09 }, { 0x02, 0x03, 0x0A, 0x0B }, { 0x10, 0x11, 0x18, 0x19 },
      { 0x12, 0x13, 0x1A, 0x1B }, { 0x14, 0x15, 0x1C, 0x1D }, { 0x16, 0x17, 0x1E, 0x1F }, { 0x28, 0x29, 0x30, 0x31 },
      { 0x00, 0x00, 0x00, 0x00 }, { 0x00, 0x00, 0x00, 0x00 }, { 0x00, 0x00, 0x00, 0x00 }, { 0x00, 0x00, 0x00, 0x00 },
      { 0x00, 0x00, 0x00, 0x00 }, { 0x00, 0x00, 0x00, 0x00 }, { 0x00, 0x00, 0x00, 0x00 }, { 0x00, 0x00, 0x00, 0x00 },
      { 0x00, 0x00, 0x00, 0x00 }, { 0x00, 0x00, 0x00, 0x00 }, { 0x00, 0x00, 0x00, 0x00 }, { 0x00, 0x00, 0x00, 0x00 },
      { 0x00, 0x00, 0x00, 0x00 }, { 0x00, 0x00, 0x00, 0x00 }, { 0x00, 0x00, 0x00, 0x00 }, { 0x00, 0x00, 0x00, 0x00 },
      { 0x00, 0x00, 0x00, 0x00 }, { 0x00, 0x00, 0x00, 0x00 }, { 0x00, 0x00, 0x00, 0x00 }, { 0x00, 0x00, 0x00, 0x00 },
      { 0x00, 0x00, 0x00, 0x00 }, { 0x00, 0x00, 0x00, 0x00 }, { 0x00, 0x00, 0x00, 0x00 }, { 0x00, 0x00, 0x00, 0x00 } }
};

extern EntitySpawn g_kimotomaFArea0Entities[];
extern EntitySpawn g_kimotomaFArea1Entities[];
extern EntitySpawn g_kimotomaFArea2Entities[];
extern EntitySpawn g_kimotomaFArea3Entities[];
extern EntitySpawn g_kimotomaFArea4Entities[];
extern ModelFunc g_kimotomaFEmptyModelSubtypes[];
extern ModelFunc g_kimotomaFModelType5DSubtypes[];
extern WalkRoutePoint g_kimotomaFWalkRoute0[];

/* 0x800FD260 in DAT/ST3C01T.BIN and DAT/ST3CT.BIN */
ModelFunc *g_kimotomaFModelTypes[94] = {
    g_kimotomaFEmptyModelSubtypes,
    g_kimotomaFPropsSubtypes,
    0,
    g_kimotomaFRisingSmokeSubtypes,
    0,
    0,
    g_kimotomaFModelType06Subtypes,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    g_kimotomaFRuinsElevatorSubtypes,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    g_kimotomaFFounderStatueSubtypes,
    0,
    0,
    g_kimotomaFModelType53Subtypes,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    g_kimotomaFModelType5DSubtypes,
};

/* 0x800FD7D8 in DAT/ST3C01T.BIN and DAT/ST3CT.BIN */
EntitySpawn *g_kimotomaFAreaEntities[5] = {
    g_kimotomaFArea0Entities, g_kimotomaFArea1Entities, g_kimotomaFArea2Entities,
    g_kimotomaFArea3Entities, g_kimotomaFArea4Entities,
};

/* 0x800FD818 in DAT/ST3C01T.BIN and DAT/ST3CT.BIN */
SpawnTrigger *g_kimotomaFSpawnTriggers[5] = {
    g_kimotomaFArea0SpawnTriggers, g_kimotomaFArea0SpawnTriggers, g_kimotomaFArea0SpawnTriggers,
    g_kimotomaFArea0SpawnTriggers, g_kimotomaFArea0SpawnTriggers,
};

/* 0x800FD84C in DAT/ST3C01T.BIN and DAT/ST3CT.BIN */
WalkRoutePoint *g_kimotomaFWalkRoutes[1] = {
    g_kimotomaFWalkRoute0,
};

/* 0x800FD254 */
ModelFunc g_kimotomaFModelType5DSubtypes[] = {
    UpdateBlitzkriegShockwave,
    UpdateBlitzkriegShockwave,
    UpdateBlitzkriegShockwave,
};

extern StageAreaUpdate g_emptyFiveAreaUpdates[];
extern StageAreaUpdate g_kimotomaFAreaUpdatesStory12[];
extern StageAreaUpdate g_kimotomaFAreaUpdatesStory13To20[];

/* 0x800FE3E4 */
StageAreaUpdate *g_kimotomaFStageAreaEvents[] = {
    g_emptyFiveAreaUpdates,
    g_emptyFiveAreaUpdates,
    g_emptyFiveAreaUpdates,
    g_emptyFiveAreaUpdates,
    g_emptyFiveAreaUpdates,
    g_emptyFiveAreaUpdates,
    g_emptyFiveAreaUpdates,
    g_emptyFiveAreaUpdates,
    g_emptyFiveAreaUpdates,
    g_emptyFiveAreaUpdates,
    g_emptyFiveAreaUpdates,
    g_emptyFiveAreaUpdates,
    g_kimotomaFAreaUpdatesStory12,
    g_kimotomaFAreaUpdatesStory13To20,
    g_kimotomaFAreaUpdatesStory13To20,
    g_kimotomaFAreaUpdatesStory13To20,
    g_kimotomaFAreaUpdatesStory13To20,
    g_kimotomaFAreaUpdatesStory13To20,
    g_kimotomaFAreaUpdatesStory13To20,
    g_kimotomaFAreaUpdatesStory13To20,
    g_kimotomaFAreaUpdatesStory13To20,
};

void Teisel_Kimotoma_WaitForCue1(Actor *self, EventScene *scene);
void Teisel_Kimotoma_TalkUntilCue2(Actor *self, EventScene *scene);
void Teisel_Kimotoma_TalkUntilCue3(Actor *self, EventScene *scene);
void Teisel_Kimotoma_TalkUntilCue4(Actor *self, EventScene *scene);

/* 0x80100CB4 */
ActorSceneFunc g_teiselKimotomaRuinGateSceneSteps[] = {
    Teisel_Kimotoma_WaitForCue1,
    Teisel_Kimotoma_TalkUntilCue2,
    Teisel_Kimotoma_TalkUntilCue3,
    Teisel_Kimotoma_TalkUntilCue4,
    DoNothing,
};

void BlitzkriegShockwave_SpawnThreeWaves(Model *self);
void BlitzkriegShockwave_SpawnTwoWaves(Model *self);
void BlitzkriegShockwave_SpawnWavesAndExplosions(Model *self);

/* 0x80101464 */
ModelFunc g_blitzkriegShockwaveVariants[] = {
    BlitzkriegShockwave_SpawnThreeWaves,
    BlitzkriegShockwave_SpawnTwoWaves,
    BlitzkriegShockwave_SpawnWavesAndExplosions,
};

extern SceneObjectFunc g_blitzkriegMissileStates[];
extern SceneObjectFunc g_blitzkriegMissileLinkedModelStates[];

/* 0x80101494 */
SceneObjectFunc *g_kimotomaFStageObjectKindStates[] = {
    g_blitzkriegMissileStates,
    g_blitzkriegMissileLinkedModelStates,
};

/* 0x800FD230 */
ModelFunc g_kimotomaFEmptyModelSubtypes[1] = { 0 };

/* 0x800FD458 */
UnitFunc g_kimotomaFUnitTypes[] = {
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
};

/* 0x800FD53C */
BackgroundLayerSettings **g_kimotomaFBackgroundLayers[] = {
    0, 0, 0, 0, 0,
};

/* 0x800FD6E8 */
EntitySpawn g_kimotomaFArea0Entities[2] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_PLAYER, 0x01, 0x00, 0, 0, 0, { 0, 0, 0, 0 }, -3328, -1, 1536, 3072 },
    { LIST_END },
};

/* 0x800FD710 */
EntitySpawn g_kimotomaFArea1Entities[4] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_PLAYER, 0x01, 0x00, 0, 0, 0, { 0, 0, 0, 0 }, -3328, -1, 1024, 3072 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_MODEL, 0x02, 0x01, 0, 0, 0, { 0, 0, 0, 0 }, 3072, 0, -2688, 2048 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_MODEL, 0x02, 0x01, 0, 1, 0, { 0, 0, 0, 0 }, 3072, -128, -2688, 2048 },
    { LIST_END },
};

/* 0x800FD760 */
EntitySpawn g_kimotomaFArea2Entities[2] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_PLAYER, 0x01, 0x00, 0, 0, 0, { 0, 0, 0, 0 }, -2048, -1, -4144, 2048 },
    { LIST_END },
};

/* 0x800FD788 */
EntitySpawn g_kimotomaFArea3Entities[2] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_PLAYER, 0x01, 0x00, 0, 0, 0, { 0, 0, 0, 0 }, 0, -1, -3072, 0 },
    { LIST_END },
};

/* 0x800FD7B0 */
EntitySpawn g_kimotomaFArea4Entities[2] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_PLAYER, 0x01, 0x00, 0, 0, 0, { 0, 0, 0, 0 }, 0, -1, 0, 0 },
    { LIST_END },
};

/* 0x800FD82C */
WalkRoutePoint g_kimotomaFWalkRoute0[4] = {
    { { 1, 3, -1, -1 }, -768, 896 },
    { { 0, 2, -1, -1 }, -768, 1792 },
    { { 1, 3, -1, -1 }, 1792, 1792 },
    { { 0, 3, -1, -1 }, 1792, 896 },
};

/* 0x800FDA3C */
AreaCamera g_kimotomaFAreaCameras[5] = {
    { 0, 0, 160, 192, 2048, 80, 0 }, { 0, 0, 160, 192, 2048, 80, 0 }, { 0, 0, 160, 192, 2048, 80, 0 },
    { 0, 0, 160, 192, 2048, 80, 0 }, { 0, 0, 160, 192, 2048, 80, 0 },
};

/* 0x800FDB78 */
uint32_t g_kimotomaFFogLevels[32] = {
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 1, 1, 2, 2, 2, 3, 3, 4, 4, 5, 5, 6, 7, 7, 7, 7, 7, 7, 7, 7, 7,
};

/* 0x800FDBF8 */
MapRenderSettings g_kimotomaFAreaDrawSettings[5] = {
    { { 0x40, 0x40, 0x40 },
      0,
      13107,
      0,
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

#if MML2_REGION_JP
/* 0x800FDCAC */
MainDiscSegment g_kimotomaFVoiceClips[23] = {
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
/* 0x800FDCAC */
MainDiscSegment g_kimotomaFVoiceClips[23] = {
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
/* 0x800FDD64 */
MainDiscSegment g_kimotomaFVoiceClipsHigh[59] = {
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
/* 0x800FDD64 */
MainDiscSegment g_kimotomaFVoiceClipsHigh[59] = {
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

/* clang-format off */
/* 0x800FE438 */
KimotomaFArea1Spawns g_kimotomaFArea1Spawns = {
    { { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x00, 0, 39, 0, { 0, 0, 0, MESSAGE_KIMOTOMA_F_TOO_DANGEROUS }, -768, 0, 896, 3072 },
      { ENTITY_ACTIVE | ENTITY_VISIBLE, 1, SPAWN_ACTOR, 0x02, 0x00, 0, 60, 0, { 0, 130, 0, MESSAGE_KIMOTOMA_F_THANKS_FOR_STATUE }, 256, -320, -768, 2048 } },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 2, SPAWN_MODEL, 0x0A, 0x50, 1, 0, 0, { 0, 0, 0, 0 }, 512, -416, -1536, 2048 },
    { { ENTITY_ACTIVE | ENTITY_VISIBLE, 3, SPAWN_ACTOR, 0x02, 0x01, 0, 0, 0, { 0, 0, 0, MESSAGE_DATA_MENU }, 3072, 0, 1280, 1024 },
      { ENTITY_ACTIVE, 4, SPAWN_SMALL, 0x02, 0x1B, 0, 15, 0, { MESSAGE_KIMOTOMA_F_ENERGY_BEHIND_WALL, 0, 12, 4 }, 3072, 0, -2048, 0x5D2 } }
};
/* clang-format on */

/* clang-format off */
/* 0x800FE49C */
EntitySpawn g_kimotomaRuinGateStory12Entities[3] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_MODEL, 0x08, 0x19, 0, 0, 0, { MESSAGE_KIMOTOMA_F_ENTER_RUINS_ASK, 1, 0, MESSAGE_DOOR_LOCKED }, 0, -192, 0, 2048 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x00, 0, 68, 0, { 0, 130, 0, MESSAGE_KIMOTOMA_F_NOTHING_FOR_A_NICE_GUY }, 3136, 0, 2048, 3072 },
    { ENTITY_ACTIVE, 3, SPAWN_SMALL, 0x02, 0x1B, 0, 0, 0, { MESSAGE_KIMOTOMA_F_FLUTTER_IN_CITY, 0, 12, 0 }, 0, 0, 0, 0x5D3 },
};
/* clang-format on */

/* clang-format off */
/* 0x800FE4D8 */
EntitySpawn g_kimotomaFLandingPadNpcs[2] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE | ENTITY_DRAWN_OFF_SCREEN, 0, SPAWN_ACTOR, 0x00, 0x30, 0, 0, 0, { 0, 0, 0, 0 }, 624, -960, -96, 2048 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 1, SPAWN_ACTOR, 0x02, 0x01, 0, 0, 0, { 0, 0, 0, MESSAGE_DATA_MENU }, 144, 0, 448, 1024 },
};
/* clang-format on */

/* 0x800FE500 */
AutoNavMarker g_kimotomaFEarlyAutoNavExits[50] = {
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

/* 0x800FE690 */
AutoNavMarker g_kimotomaRuinGateAutoNavExits[50] = {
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

/* 0x800FE820 */
uint32_t g_kimotomaFEarlyAutoNavAreas[25] = {
    0x1000104, 0x1010050, 0x1020026, 0x4030129, 0x2071029, 0x409102A, 0x30D112A, 0x110122A, 0x111132A,
    0x112142A, 0x213102B, 0x415112B, 0x219122B, 0x21B132B, 0x11D102C, 0x21E103B, 0x220113B, 0x222103C,
    0x224113C, 0x326123C, 0x229133C, 0x22B143C, 0x22D1048, 0x32F1148, 0x7E0FFFF,
};

/* 0x800FE884 */
uint32_t g_kimotomaRuinGateAutoNavTargets[25] = {
    0x1000104, 0x1010050, 0x1020026, 0x4030129, 0x2071029, 0x409102A, 0x30D112A, 0x110122A, 0x111132A,
    0x112142A, 0x213102B, 0x415112B, 0x219122B, 0x21B132B, 0x11D102C, 0x21E103B, 0x220113B, 0x222103C,
    0x224113C, 0x326123C, 0x329133C, 0x22C143C, 0x12E1048, 0x32F1148, 0x7E0FFFF,
};

/* 0x801014EC */
uint32_t g_kimotomaFFloorTestShape[3] = {
    0x50FFB0,
    0xFF80,
    0x50FFB0,
};

/* 0x801014F8 */
CellArea g_kimotomaFSpawnArea = {
    -9,
    -8,
    17,
    15,
};

/* 0x80101580 */
extern SceneWord g_eventScene14CameraScript0[10];

/* 0x801015A8 */
extern SceneWord g_eventScene14CameraScript1[10];

/* 0x801015D0 */
extern SceneWord g_eventScene14CameraScript2[10];

/* 0x801015F8 */
extern SceneWord g_eventScene14CameraScript3[10];

/* 0x80101818 */
ServbotMoleSpawnerData *g_servbotMoleSpawnerData = 0;

/* The tables a load of their file puts back */
const FileTable g_fileTables_stage_kimotoma_f_data[] = {
    {"DAT/ST3C01T.BIN", (void *)&g_blitzkriegShockwaveVariants, sizeof(g_blitzkriegShockwaveVariants)},
    {"DAT/ST3C01T.BIN", (void *)&g_kimotomaFActorTypes, sizeof(g_kimotomaFActorTypes)},
    {"DAT/ST3C01T.BIN", (void *)&g_kimotomaFArea0Doors, sizeof(g_kimotomaFArea0Doors)},
    {"DAT/ST3C01T.BIN", (void *)&g_kimotomaFArea0Entities, sizeof(g_kimotomaFArea0Entities)},
    {"DAT/ST3C01T.BIN", (void *)&g_kimotomaFArea0Sky, sizeof(g_kimotomaFArea0Sky)},
    {"DAT/ST3C01T.BIN", (void *)&g_kimotomaFArea0SpawnTriggers, sizeof(g_kimotomaFArea0SpawnTriggers)},
    {"DAT/ST3C01T.BIN", (void *)&g_kimotomaFArea1Doors, sizeof(g_kimotomaFArea1Doors)},
    {"DAT/ST3C01T.BIN", (void *)&g_kimotomaFArea1Entities, sizeof(g_kimotomaFArea1Entities)},
    {"DAT/ST3C01T.BIN", (void *)&g_kimotomaFArea1Spawns, sizeof(g_kimotomaFArea1Spawns)},
    {"DAT/ST3C01T.BIN", (void *)&g_kimotomaFArea2Doors, sizeof(g_kimotomaFArea2Doors)},
    {"DAT/ST3C01T.BIN", (void *)&g_kimotomaFArea2Entities, sizeof(g_kimotomaFArea2Entities)},
    {"DAT/ST3C01T.BIN", (void *)&g_kimotomaFArea3Doors, sizeof(g_kimotomaFArea3Doors)},
    {"DAT/ST3C01T.BIN", (void *)&g_kimotomaFArea3Entities, sizeof(g_kimotomaFArea3Entities)},
    {"DAT/ST3C01T.BIN", (void *)&g_kimotomaFArea4Doors, sizeof(g_kimotomaFArea4Doors)},
    {"DAT/ST3C01T.BIN", (void *)&g_kimotomaFArea4Entities, sizeof(g_kimotomaFArea4Entities)},
    {"DAT/ST3C01T.BIN", (void *)&g_kimotomaFAreaCameras, sizeof(g_kimotomaFAreaCameras)},
    {"DAT/ST3C01T.BIN", (void *)&g_kimotomaFAreaDoors, sizeof(g_kimotomaFAreaDoors)},
    {"DAT/ST3C01T.BIN", (void *)&g_kimotomaFAreaDrawSettings, sizeof(g_kimotomaFAreaDrawSettings)},
    {"DAT/ST3C01T.BIN", (void *)&g_kimotomaFAreaEntities, sizeof(g_kimotomaFAreaEntities)},
    {"DAT/ST3C01T.BIN", (void *)&g_kimotomaFBackdrops, sizeof(g_kimotomaFBackdrops)},
    {"DAT/ST3C01T.BIN", (void *)&g_kimotomaFBackgroundLayers, sizeof(g_kimotomaFBackgroundLayers)},
    {"DAT/ST3C01T.BIN", (void *)&g_kimotomaFBlitzkriegSubtypes, sizeof(g_kimotomaFBlitzkriegSubtypes)},
    {"DAT/ST3C01T.BIN", (void *)&g_kimotomaFBonneTankSubtypes, sizeof(g_kimotomaFBonneTankSubtypes)},
    {"DAT/ST3C01T.BIN", (void *)&g_kimotomaFEarlyAutoNavAreas, sizeof(g_kimotomaFEarlyAutoNavAreas)},
    {"DAT/ST3C01T.BIN", (void *)&g_kimotomaFEarlyAutoNavExits, sizeof(g_kimotomaFEarlyAutoNavExits)},
    {"DAT/ST3C01T.BIN", (void *)&g_kimotomaFEmptyModelSubtypes, sizeof(g_kimotomaFEmptyModelSubtypes)},
    {"DAT/ST3C01T.BIN", (void *)&g_kimotomaFEventScenes, sizeof(g_kimotomaFEventScenes)},
    {"DAT/ST3C01T.BIN", (void *)&g_kimotomaFFloorTestShape, sizeof(g_kimotomaFFloorTestShape)},
    {"DAT/ST3C01T.BIN", (void *)&g_kimotomaFFlutterSubtypes, sizeof(g_kimotomaFFlutterSubtypes)},
    {"DAT/ST3C01T.BIN", (void *)&g_kimotomaFFogLevels, sizeof(g_kimotomaFFogLevels)},
    {"DAT/ST3C01T.BIN", (void *)&g_kimotomaFFounderStatueSubtypes, sizeof(g_kimotomaFFounderStatueSubtypes)},
    {"DAT/ST3C01T.BIN", (void *)&g_kimotomaFLandingPadNpcs, sizeof(g_kimotomaFLandingPadNpcs)},
    {"DAT/ST3C01T.BIN", (void *)&g_kimotomaFMapTileTextures, sizeof(g_kimotomaFMapTileTextures)},
    {"DAT/ST3C01T.BIN", (void *)&g_kimotomaFModelType06Subtypes, sizeof(g_kimotomaFModelType06Subtypes)},
    {"DAT/ST3C01T.BIN", (void *)&g_kimotomaFModelType53Subtypes, sizeof(g_kimotomaFModelType53Subtypes)},
    {"DAT/ST3C01T.BIN", (void *)&g_kimotomaFModelType5DSubtypes, sizeof(g_kimotomaFModelType5DSubtypes)},
    {"DAT/ST3C01T.BIN", (void *)&g_kimotomaFModelTypes, sizeof(g_kimotomaFModelTypes)},
    {"DAT/ST3C01T.BIN", (void *)&g_kimotomaFObjectTypes, sizeof(g_kimotomaFObjectTypes)},
    {"DAT/ST3C01T.BIN", (void *)&g_kimotomaFPropsSubtypes, sizeof(g_kimotomaFPropsSubtypes)},
    {"DAT/ST3C01T.BIN", (void *)&g_kimotomaFRisingSmokeSubtypes, sizeof(g_kimotomaFRisingSmokeSubtypes)},
    {"DAT/ST3C01T.BIN", (void *)&g_kimotomaFRuinsElevatorSubtypes, sizeof(g_kimotomaFRuinsElevatorSubtypes)},
    {"DAT/ST3C01T.BIN", (void *)&g_kimotomaFServbotMoleSubtypes, sizeof(g_kimotomaFServbotMoleSubtypes)},
    {"DAT/ST3C01T.BIN", (void *)&g_kimotomaFServbotSubtypes, sizeof(g_kimotomaFServbotSubtypes)},
    {"DAT/ST3C01T.BIN", (void *)&g_kimotomaFSmallTypes, sizeof(g_kimotomaFSmallTypes)},
    {"DAT/ST3C01T.BIN", (void *)&g_kimotomaFSpawnArea, sizeof(g_kimotomaFSpawnArea)},
    {"DAT/ST3C01T.BIN", (void *)&g_kimotomaFSpawnGroup0, sizeof(g_kimotomaFSpawnGroup0)},
    {"DAT/ST3C01T.BIN", (void *)&g_kimotomaFSpawnGroups, sizeof(g_kimotomaFSpawnGroups)},
    {"DAT/ST3C01T.BIN", (void *)&g_kimotomaFSpawnTriggers, sizeof(g_kimotomaFSpawnTriggers)},
    {"DAT/ST3C01T.BIN", (void *)&g_kimotomaFStageAreaEvents, sizeof(g_kimotomaFStageAreaEvents)},
    {"DAT/ST3C01T.BIN", (void *)&g_kimotomaFStageObjectKindStates, sizeof(g_kimotomaFStageObjectKindStates)},
    {"DAT/ST3C01T.BIN", (void *)&g_kimotomaFTeiselSubtypes, sizeof(g_kimotomaFTeiselSubtypes)},
    {"DAT/ST3C01T.BIN", (void *)&g_kimotomaFTownspersonSubtypes, sizeof(g_kimotomaFTownspersonSubtypes)},
    {"DAT/ST3C01T.BIN", (void *)&g_kimotomaFTownspersonTalkingNpcSubtypes, sizeof(g_kimotomaFTownspersonTalkingNpcSubtypes)},
    {"DAT/ST3C01T.BIN", (void *)&g_kimotomaFUnitTypes, sizeof(g_kimotomaFUnitTypes)},
    {"DAT/ST3C01T.BIN", (void *)&g_kimotomaFVoiceClips, sizeof(g_kimotomaFVoiceClips)},
    {"DAT/ST3C01T.BIN", (void *)&g_kimotomaFVoiceClipsHigh, sizeof(g_kimotomaFVoiceClipsHigh)},
    {"DAT/ST3C01T.BIN", (void *)&g_kimotomaFWalkRoute0, sizeof(g_kimotomaFWalkRoute0)},
    {"DAT/ST3C01T.BIN", (void *)&g_kimotomaFWalkRoutes, sizeof(g_kimotomaFWalkRoutes)},
    {"DAT/ST3C01T.BIN", (void *)&g_kimotomaRuinGateAutoNavExits, sizeof(g_kimotomaRuinGateAutoNavExits)},
    {"DAT/ST3C01T.BIN", (void *)&g_kimotomaRuinGateAutoNavTargets, sizeof(g_kimotomaRuinGateAutoNavTargets)},
    {"DAT/ST3C01T.BIN", (void *)&g_kimotomaRuinGateStory12Entities, sizeof(g_kimotomaRuinGateStory12Entities)},
    {"DAT/ST3C01T.BIN", (void *)&g_servbotMoleSpawnerData, sizeof(g_servbotMoleSpawnerData)},
    {"DAT/ST3C01T.BIN", (void *)&g_servbotMoleSpawnerStates, sizeof(g_servbotMoleSpawnerStates)},
    {"DAT/ST3C01T.BIN", (void *)&g_teiselKimotomaRuinGateSceneSteps, sizeof(g_teiselKimotomaRuinGateSceneSteps)},
    {"DAT/ST3CT.BIN", (void *)&g_blitzkriegShockwaveVariants, sizeof(g_blitzkriegShockwaveVariants)},
    {"DAT/ST3CT.BIN", (void *)&g_kimotomaFActorTypes, sizeof(g_kimotomaFActorTypes)},
    {"DAT/ST3CT.BIN", (void *)&g_kimotomaFArea0Doors, sizeof(g_kimotomaFArea0Doors)},
    {"DAT/ST3CT.BIN", (void *)&g_kimotomaFArea0Entities, sizeof(g_kimotomaFArea0Entities)},
    {"DAT/ST3CT.BIN", (void *)&g_kimotomaFArea0Sky, sizeof(g_kimotomaFArea0Sky)},
    {"DAT/ST3CT.BIN", (void *)&g_kimotomaFArea0SpawnTriggers, sizeof(g_kimotomaFArea0SpawnTriggers)},
    {"DAT/ST3CT.BIN", (void *)&g_kimotomaFArea1Doors, sizeof(g_kimotomaFArea1Doors)},
    {"DAT/ST3CT.BIN", (void *)&g_kimotomaFArea1Entities, sizeof(g_kimotomaFArea1Entities)},
    {"DAT/ST3CT.BIN", (void *)&g_kimotomaFArea1Spawns, sizeof(g_kimotomaFArea1Spawns)},
    {"DAT/ST3CT.BIN", (void *)&g_kimotomaFArea2Doors, sizeof(g_kimotomaFArea2Doors)},
    {"DAT/ST3CT.BIN", (void *)&g_kimotomaFArea2Entities, sizeof(g_kimotomaFArea2Entities)},
    {"DAT/ST3CT.BIN", (void *)&g_kimotomaFArea3Doors, sizeof(g_kimotomaFArea3Doors)},
    {"DAT/ST3CT.BIN", (void *)&g_kimotomaFArea3Entities, sizeof(g_kimotomaFArea3Entities)},
    {"DAT/ST3CT.BIN", (void *)&g_kimotomaFArea4Doors, sizeof(g_kimotomaFArea4Doors)},
    {"DAT/ST3CT.BIN", (void *)&g_kimotomaFArea4Entities, sizeof(g_kimotomaFArea4Entities)},
    {"DAT/ST3CT.BIN", (void *)&g_kimotomaFAreaCameras, sizeof(g_kimotomaFAreaCameras)},
    {"DAT/ST3CT.BIN", (void *)&g_kimotomaFAreaDoors, sizeof(g_kimotomaFAreaDoors)},
    {"DAT/ST3CT.BIN", (void *)&g_kimotomaFAreaDrawSettings, sizeof(g_kimotomaFAreaDrawSettings)},
    {"DAT/ST3CT.BIN", (void *)&g_kimotomaFAreaEntities, sizeof(g_kimotomaFAreaEntities)},
    {"DAT/ST3CT.BIN", (void *)&g_kimotomaFBackdrops, sizeof(g_kimotomaFBackdrops)},
    {"DAT/ST3CT.BIN", (void *)&g_kimotomaFBackgroundLayers, sizeof(g_kimotomaFBackgroundLayers)},
    {"DAT/ST3CT.BIN", (void *)&g_kimotomaFBlitzkriegSubtypes, sizeof(g_kimotomaFBlitzkriegSubtypes)},
    {"DAT/ST3CT.BIN", (void *)&g_kimotomaFBonneTankSubtypes, sizeof(g_kimotomaFBonneTankSubtypes)},
    {"DAT/ST3CT.BIN", (void *)&g_kimotomaFEarlyAutoNavAreas, sizeof(g_kimotomaFEarlyAutoNavAreas)},
    {"DAT/ST3CT.BIN", (void *)&g_kimotomaFEarlyAutoNavExits, sizeof(g_kimotomaFEarlyAutoNavExits)},
    {"DAT/ST3CT.BIN", (void *)&g_kimotomaFEmptyModelSubtypes, sizeof(g_kimotomaFEmptyModelSubtypes)},
    {"DAT/ST3CT.BIN", (void *)&g_kimotomaFEventScenes, sizeof(g_kimotomaFEventScenes)},
    {"DAT/ST3CT.BIN", (void *)&g_kimotomaFFloorTestShape, sizeof(g_kimotomaFFloorTestShape)},
    {"DAT/ST3CT.BIN", (void *)&g_kimotomaFFlutterSubtypes, sizeof(g_kimotomaFFlutterSubtypes)},
    {"DAT/ST3CT.BIN", (void *)&g_kimotomaFFogLevels, sizeof(g_kimotomaFFogLevels)},
    {"DAT/ST3CT.BIN", (void *)&g_kimotomaFFounderStatueSubtypes, sizeof(g_kimotomaFFounderStatueSubtypes)},
    {"DAT/ST3CT.BIN", (void *)&g_kimotomaFLandingPadNpcs, sizeof(g_kimotomaFLandingPadNpcs)},
    {"DAT/ST3CT.BIN", (void *)&g_kimotomaFMapTileTextures, sizeof(g_kimotomaFMapTileTextures)},
    {"DAT/ST3CT.BIN", (void *)&g_kimotomaFModelType06Subtypes, sizeof(g_kimotomaFModelType06Subtypes)},
    {"DAT/ST3CT.BIN", (void *)&g_kimotomaFModelType53Subtypes, sizeof(g_kimotomaFModelType53Subtypes)},
    {"DAT/ST3CT.BIN", (void *)&g_kimotomaFModelType5DSubtypes, sizeof(g_kimotomaFModelType5DSubtypes)},
    {"DAT/ST3CT.BIN", (void *)&g_kimotomaFModelTypes, sizeof(g_kimotomaFModelTypes)},
    {"DAT/ST3CT.BIN", (void *)&g_kimotomaFObjectTypes, sizeof(g_kimotomaFObjectTypes)},
    {"DAT/ST3CT.BIN", (void *)&g_kimotomaFPropsSubtypes, sizeof(g_kimotomaFPropsSubtypes)},
    {"DAT/ST3CT.BIN", (void *)&g_kimotomaFRisingSmokeSubtypes, sizeof(g_kimotomaFRisingSmokeSubtypes)},
    {"DAT/ST3CT.BIN", (void *)&g_kimotomaFRuinsElevatorSubtypes, sizeof(g_kimotomaFRuinsElevatorSubtypes)},
    {"DAT/ST3CT.BIN", (void *)&g_kimotomaFServbotMoleSubtypes, sizeof(g_kimotomaFServbotMoleSubtypes)},
    {"DAT/ST3CT.BIN", (void *)&g_kimotomaFServbotSubtypes, sizeof(g_kimotomaFServbotSubtypes)},
    {"DAT/ST3CT.BIN", (void *)&g_kimotomaFSmallTypes, sizeof(g_kimotomaFSmallTypes)},
    {"DAT/ST3CT.BIN", (void *)&g_kimotomaFSpawnArea, sizeof(g_kimotomaFSpawnArea)},
    {"DAT/ST3CT.BIN", (void *)&g_kimotomaFSpawnGroup0, sizeof(g_kimotomaFSpawnGroup0)},
    {"DAT/ST3CT.BIN", (void *)&g_kimotomaFSpawnGroups, sizeof(g_kimotomaFSpawnGroups)},
    {"DAT/ST3CT.BIN", (void *)&g_kimotomaFSpawnTriggers, sizeof(g_kimotomaFSpawnTriggers)},
    {"DAT/ST3CT.BIN", (void *)&g_kimotomaFStageAreaEvents, sizeof(g_kimotomaFStageAreaEvents)},
    {"DAT/ST3CT.BIN", (void *)&g_kimotomaFStageObjectKindStates, sizeof(g_kimotomaFStageObjectKindStates)},
    {"DAT/ST3CT.BIN", (void *)&g_kimotomaFTeiselSubtypes, sizeof(g_kimotomaFTeiselSubtypes)},
    {"DAT/ST3CT.BIN", (void *)&g_kimotomaFTownspersonSubtypes, sizeof(g_kimotomaFTownspersonSubtypes)},
    {"DAT/ST3CT.BIN", (void *)&g_kimotomaFTownspersonTalkingNpcSubtypes, sizeof(g_kimotomaFTownspersonTalkingNpcSubtypes)},
    {"DAT/ST3CT.BIN", (void *)&g_kimotomaFUnitTypes, sizeof(g_kimotomaFUnitTypes)},
    {"DAT/ST3CT.BIN", (void *)&g_kimotomaFVoiceClips, sizeof(g_kimotomaFVoiceClips)},
    {"DAT/ST3CT.BIN", (void *)&g_kimotomaFVoiceClipsHigh, sizeof(g_kimotomaFVoiceClipsHigh)},
    {"DAT/ST3CT.BIN", (void *)&g_kimotomaFWalkRoute0, sizeof(g_kimotomaFWalkRoute0)},
    {"DAT/ST3CT.BIN", (void *)&g_kimotomaFWalkRoutes, sizeof(g_kimotomaFWalkRoutes)},
    {"DAT/ST3CT.BIN", (void *)&g_kimotomaRuinGateAutoNavExits, sizeof(g_kimotomaRuinGateAutoNavExits)},
    {"DAT/ST3CT.BIN", (void *)&g_kimotomaRuinGateAutoNavTargets, sizeof(g_kimotomaRuinGateAutoNavTargets)},
    {"DAT/ST3CT.BIN", (void *)&g_kimotomaRuinGateStory12Entities, sizeof(g_kimotomaRuinGateStory12Entities)},
    {"DAT/ST3CT.BIN", (void *)&g_servbotMoleSpawnerData, sizeof(g_servbotMoleSpawnerData)},
    {"DAT/ST3CT.BIN", (void *)&g_servbotMoleSpawnerStates, sizeof(g_servbotMoleSpawnerStates)},
    {"DAT/ST3CT.BIN", (void *)&g_teiselKimotomaRuinGateSceneSteps, sizeof(g_teiselKimotomaRuinGateSceneSteps)},
    {0},
};
