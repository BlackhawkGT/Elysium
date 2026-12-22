#include "area_camera.h"
#include "area_signal.h"
#include "background_layer_data.h"
#include "callback_adapters.h"
#include "callbacks.h"
#include "entity.h"
#include "entity_pool_updates.h"
#include "entity_spawn.h"
#include "falling_debris.h"
#include "flag_names.h"
#include "game_functions.h"
#include "game_globals.h"
#include "handler_tables.h"
#include "kimotoma_e_placement.h"
#include "kimotoma_e_stage.h"
#include "main_disc.h"
#include "map_render_settings.h"
#include "message_ids.h"
#include "message_trigger_controllers.h"
#include "player.h"
#include "scalar_types.h"
#include "staff_roll_steps.h"
#include "stage_data.h"
#include "stage_tables.h"
#include "state_tables.h"

void UpdateTownsperson(Actor *self);
void UpdateTownsperson_KimotomaEVariant1(Actor *self);
void UpdateServbot_Common(Actor *self);
void UpdateServbot(Actor *self);
void UpdateLeopordo(Actor *self);
void UpdateLeopordo_Variant1(Actor *self);
void UpdateRecoillessBattery(Actor *self);
void UpdateRisingSmoke(Model *self);
void UpdateItemPickup(Model *self);
void UpdateRisingGlow(Model *self);
void UpdateGroundShockwave(Model *self);
void UpdateKimotomaTruck(Model *self);
void UpdateExplosionBlast(SceneObject *self);
void UpdateExplosionBlast_SulphurBottomDeck(SceneObject *self);
void UpdateExplosionBlast_PokteVillage(SceneObject *self);
void UpdateExplosionBlast_PokteCavernsB(SceneObject *self);
void UpdateExplosionBlast_MotherZoneF(SceneObject *self);
void UpdateExplosionBlast_MotherZoneD(SceneObject *self);
void UpdateExplosionBlast_MotherZoneA(SceneObject *self);
void UpdateExplosionBlast_MandaRuinsC(SceneObject *self);
void UpdateExplosionBlast_MandaRuinsA(SceneObject *self);
void UpdateExplosionBlast_KimotomaE(SceneObject *self);
void UpdateExplosionBlast_KimotomaC(SceneObject *self);
void UpdateExplosionBlast_DefenseAreaB(SceneObject *self);
void UpdateExplosionBlast_DefenseAreaA(SceneObject *self);
void UpdateExplosionBlast_AbandonedMine(SceneObject *self);
void UpdateLobbedShot(SceneObject *self);
void UpdateStraightBullet(SceneObject *self);
void UpdateBlastRing(Unit *self);
void UpdateExplosionFlash(Unit *self);
void UpdateKimotomaESpawner(SmallEntity *self);
void RunDoorScene1(EventScene *scene);

/* 0x800FCC94 */
ActorFunc g_kimotomaETownspersonSubtypes[] = {
    UpdateTownsperson,
    UpdateTownsperson_KimotomaEVariant1,
};

/* 0x800FCC9C */
ActorFunc g_kimotomaEServbotSubtypes[] = {
    UpdateServbot_Common,
    UpdateServbot,
};

/* 0x800FCCA4 */
ActorFunc g_kimotomaELeopordoSubtypes[] = {
    UpdateLeopordo,
    UpdateLeopordo_Variant1,
};

/* 0x800FCCAC */
ActorFunc g_kimotomaERecoillessBatterySubtypes[] = {
    UpdateRecoillessBattery,
};

/* 0x800FCD38 */
ModelFunc g_kimotomaERisingSmokeSubtypes[] = {
    UpdateRisingSmoke,
};

/* 0x800FCD3C */
ModelFunc g_kimotomaEModelType08Subtypes[] = {
    UpdateItemPickup,
};

/* 0x800FCD40 */
ModelFunc g_kimotomaEModelType0FSubtypes[] = {
    UpdateRisingGlow,
};

/* 0x800FCD44 */
ModelFunc g_kimotomaEModelType11Subtypes[] = {
    UpdateGroundShockwave,
};

/* 0x800FCD50 */
ModelFunc g_kimotomaEModelType49Subtypes[] = {
    UpdateKimotomaTruck,
};

/* 0x800FCE94 */
SceneObjectFunc g_kimotomaEObjectTypes[] = {
    0, 0, 0, UpdateExplosionBlast_KimotomaE, 0, 0, 0, UpdateLobbedShot, 0, UpdateStraightBullet, 0, 0, 0, 0, 0, 0,
};

/* 0x800FCED4 */
UnitFunc g_kimotomaEUnitTypes[] = {
    0,
    0,
    0,
    UpdateBlastRing,
    0,
    0,
    0,
    UpdateExplosionFlash,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    UpdateFallingDebris_KimotomaE,
    0,
    0,
    0,
};

/* 0x800FCF54 */
SmallEntityFunc g_kimotomaESmallTypes[] = {
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, UpdateKimotomaESpawner, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, UpdateMessageTrigger,   0, 0, 0, 0,
};

/* 0x800FD564 */
EventSceneStepFunc g_kimotomaEEventScenes[] = {
    0, RunDoorScene1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
};

void UpdateKimotomaEProps(Model *self);

/* 0x800FCD34 */
ModelFunc g_kimotomaEPropsSubtypes[] = {
    UpdateKimotomaEProps,
};

void UpdateGlowWall(Model *self);
void UpdateDamagedShipSmoke(Model *self);

/* 0x800FCD48 */
ModelFunc g_kimotomaEModelType1CSubtypes[] = {
    UpdateGlowWall,
};

/* 0x800FCD4C */
ModelFunc g_kimotomaEModelType26Subtypes[] = {
    UpdateDamagedShipSmoke,
};

/* 0x800FCCB0 */
ActorFunc *g_kimotomaEActorTypes[32] = {
    /* 0x00 */ g_kimotomaETownspersonSubtypes,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    /* 0x08 */ 0,
    0,
    0,
    g_kimotomaEServbotSubtypes,
    0,
    g_kimotomaELeopordoSubtypes,
    0,
    0,
    /* 0x10 */ 0,
    0,
    g_kimotomaERecoillessBatterySubtypes,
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
    0
};

/* 0x800FCD30 */
/* Unused model type 0 has one null subtype. */
ModelFunc g_kimotomaEEmptyModelSubtypes[1] = { 0 };

/* 0x800FCD54 */
ModelFunc *g_kimotomaEModelTypes[80] = {
    /* 0x00 */ g_kimotomaEEmptyModelSubtypes,
    g_kimotomaEPropsSubtypes,
    0,
    g_kimotomaERisingSmokeSubtypes,
    0,
    0,
    0,
    0,
    /* 0x08 */ g_kimotomaEModelType08Subtypes,
    0,
    0,
    0,
    0,
    0,
    0,
    g_kimotomaEModelType0FSubtypes,
    /* 0x10 */ 0,
    g_kimotomaEModelType11Subtypes,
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
    g_kimotomaEModelType1CSubtypes,
    0,
    0,
    0,
    /* 0x20 */ 0,
    0,
    0,
    0,
    0,
    0,
    g_kimotomaEModelType26Subtypes,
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
    g_kimotomaEModelType49Subtypes,
    0,
    0,
    0,
    0,
    0,
    0
};

/* 0x800FCFDC */
uint32_t g_kimotomaEArea0Sky[97] = {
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

/* 0x800FD160 */
uint32_t *g_kimotomaEBackdrops[2] = { g_kimotomaEArea0Sky, g_kimotomaEArea0Sky };

/* clang-format off */
/* 0x800FD168 */
EntitySpawn g_kimotomaEArea0Entities[2] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_PLAYER, 0x01, 0x00, 0, 0, 0, { 0, 0, 0, 0 }, 256, -1, -3584, 2048 }, /* MegaMan */
    { LIST_END },
};
/* clang-format on */

/* 0x800FD190 */
EntitySpawn g_kimotomaEArea1Entities[2] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_PLAYER, 0x01, 0x00, 0, 0, 0, { 0, 0, 0, 0 }, 0, -1, 0, 0 }, /* MegaMan */
    { LIST_END },
};

/* 0x800FD1B8 */
EntitySpawn *g_kimotomaEAreaEntities[2] = { g_kimotomaEArea0Entities, g_kimotomaEArea1Entities };

/* 0x800FD3F4 */
SpawnTrigger g_kimotomaEArea0SpawnTriggers[1] = {
    { LIST_END },
};

/* 0x800FD3FC */
SpawnTrigger *g_kimotomaESpawnTriggers[2] = { g_kimotomaEArea0SpawnTriggers, g_kimotomaEArea0SpawnTriggers };

/* 0x800FD404 */
WalkRoutePoint g_kimotomaEWalkRoute0[4] = {
    { { 1, -1, -1, -1 }, -1280, 1152 }, /* 0 */
    { { 0, 2, 3, -1 }, -256, 1152 },    /* 1 */
    { { 1, -1, -1, -1 }, -256, 640 },   /* 2 */
    { { 1, -1, -1, -1 }, 0, 1792 },     /* 3 */
};

/* 0x800FD424 */
WalkRoutePoint g_kimotomaEWalkRoute1[5] = {
    { { 1, 3, -1, -1 }, 1664, 640 },  /* 0 */
    { { 0, 2, 4, -1 }, 1024, 640 },   /* 1 */
    { { 1, -1, -1, -1 }, 256, 768 },  /* 2 */
    { { 0, 4, -1, -1 }, 1664, 1408 }, /* 3 */
    { { 3, 1, -1, -1 }, 1024, 1408 }, /* 4 */
};

/* 0x800FD44C */
WalkRoutePoint g_kimotomaEWalkRoute2[7] = {
    { { 1, 5, -1, -1 }, 768, 256 },     /* 0 */
    { { 0, 2, 6, -1 }, 768, -768 },     /* 1 */
    { { 1, 3, -1, -1 }, 768, -1280 },   /* 2 */
    { { 2, 4, 6, -1 }, 256, -1280 },    /* 3 */
    { { 3, -1, -1, -1 }, -256, -1280 }, /* 4 */
    { { 0, -1, -1, -1 }, 0, 256 },      /* 5 */
    { { 1, 3, -1, -1 }, 256, -768 },    /* 6 */
};

/* 0x800FD484 */
WalkRoutePoint g_kimotomaEWalkRoute3[7] = {
    { { 1, 5, -1, -1 }, -1280, 256 },   /* 0 */
    { { 0, 2, -1, -1 }, -1280, -640 },  /* 1 */
    { { 1, 3, 4, -1 }, -1280, -896 },   /* 2 */
    { { 2, 4, -1, -1 }, -1280, -1280 }, /* 3 */
    { { 2, 3, -1, -1 }, -384, -1280 },  /* 4 */
    { { 0, 6, -1, -1 }, -256, 128 },    /* 5 */
    { { 5, -1, -1, -1 }, -256, -384 },  /* 6 */
};

/* 0x800FD4BC */
WalkRoutePoint *g_kimotomaEWalkRoutes[4] = { g_kimotomaEWalkRoute0, g_kimotomaEWalkRoute1, g_kimotomaEWalkRoute2,
                                             g_kimotomaEWalkRoute3 };

/* 0x800FD4CC */
AreaDoor g_kimotomaEArea0Doors[3] = {
    { 0x00, 0, 2, 0, MESSAGE_DOOR_LOCKED, 0x2A, 1, { 256, 0, -4192, 0 }, { 256, -1, 1376, 0 } },
    { 0x00, 0, 2, 0, MESSAGE_DOOR_LOCKED, 0x3B, 1, { -1792, 0, 4192, 2048 }, { 256, -1, -1344, 2048 } },
    { LIST_END },
};

/* 0x800FD514 */
AreaDoor g_kimotomaEArea1Doors[3] = {
    { 0x00, 0, 2, 0, MESSAGE_DOOR_LOCKED, 0x3B, 0, { 256, 0, -1632, 0 }, { -1792, -1, 3968, 0 } },
    { 0x00, 0, 3, 0, MESSAGE_DOOR_LOCKED, 0x3C, 0, { 2144, 0, 256, 3072 }, { -3552, -1, 1536, 3072 } },
    { LIST_END },
};

/* 0x800FD55C */
AreaDoor *g_kimotomaEAreaDoors[2] = { g_kimotomaEArea0Doors, g_kimotomaEArea1Doors };

/* 0x800FD5BC */
MapTileTextures g_kimotomaEMapTileTextures = {
    { { 0x00, 0x80, 0x1F, 0x80 }, { 0x20, 0x80, 0x3F, 0x80 }, { 0x20, 0xE0, 0x3F, 0xE0 }, { 0x40, 0x80, 0x5F, 0x80 },
      { 0x00, 0xE0, 0x1F, 0xE0 }, { 0x40, 0xE0, 0x5F, 0xE0 }, { 0x60, 0xE0, 0x7F, 0xE0 }, { 0x80, 0xE0, 0x9F, 0xE0 },
      { 0x60, 0x80, 0x7F, 0x80 }, { 0xA0, 0xE0, 0xBF, 0xE0 }, { 0x00, 0x00, 0x1F, 0x00 }, { 0x00, 0x00, 0x1F, 0x00 },
      { 0x00, 0x00, 0x1F, 0x00 }, { 0x00, 0x00, 0x1F, 0x00 }, { 0x00, 0x00, 0x1F, 0x00 }, { 0x00, 0x00, 0x1F, 0x00 },
      { 0x00, 0x00, 0x1F, 0x00 }, { 0x00, 0x00, 0x1F, 0x00 }, { 0x00, 0x00, 0x1F, 0x00 }, { 0x00, 0x00, 0x1F, 0x00 },
      { 0x00, 0x00, 0x1F, 0x00 }, { 0x00, 0x00, 0x1F, 0x00 }, { 0x00, 0x00, 0x1F, 0x00 }, { 0x00, 0x00, 0x1F, 0x00 },
      { 0x00, 0x00, 0x1F, 0x00 }, { 0x00, 0x00, 0x1F, 0x00 }, { 0x00, 0x00, 0x1F, 0x00 }, { 0x00, 0x00, 0x1F, 0x00 },
      { 0x00, 0x00, 0x1F, 0x00 }, { 0x00, 0x00, 0x1F, 0x00 }, { 0x00, 0x00, 0x1F, 0x00 }, { 0x00, 0x00, 0x1F, 0x00 } },
    { { 0x00, 0x01, 0x08, 0x09 }, { 0x02, 0x03, 0x0A, 0x0B }, { 0x06, 0x07, 0x0E, 0x0F }, { 0x04, 0x05, 0x0C, 0x0D },
      { 0x28, 0x29, 0x30, 0x31 }, { 0x2A, 0x2B, 0x32, 0x33 }, { 0x2C, 0x2D, 0x34, 0x35 }, { 0x2E, 0x2F, 0x36, 0x37 },
      { 0x10, 0x11, 0x18, 0x19 }, { 0x12, 0x13, 0x1A, 0x1B }, { 0x00, 0x00, 0x00, 0x00 }, { 0x00, 0x00, 0x00, 0x00 },
      { 0x00, 0x00, 0x00, 0x00 }, { 0x00, 0x00, 0x00, 0x00 }, { 0x00, 0x00, 0x00, 0x00 }, { 0x00, 0x00, 0x00, 0x00 },
      { 0x00, 0x00, 0x00, 0x00 }, { 0x00, 0x00, 0x00, 0x00 }, { 0x00, 0x00, 0x00, 0x00 }, { 0x00, 0x00, 0x00, 0x00 },
      { 0x00, 0x00, 0x00, 0x00 }, { 0x00, 0x00, 0x00, 0x00 }, { 0x00, 0x00, 0x00, 0x00 }, { 0x00, 0x00, 0x00, 0x00 },
      { 0x00, 0x00, 0x00, 0x00 }, { 0x00, 0x00, 0x00, 0x00 }, { 0x00, 0x00, 0x00, 0x00 }, { 0x00, 0x00, 0x00, 0x00 },
      { 0x00, 0x00, 0x00, 0x00 }, { 0x00, 0x00, 0x00, 0x00 }, { 0x00, 0x00, 0x00, 0x00 }, { 0x00, 0x00, 0x00, 0x00 } }
};

extern GroupSpawn g_kimotomaESpawnGroup0[];
extern GroupSpawn g_kimotomaESpawnGroup1[];
extern GroupSpawn g_kimotomaESpawnGroup2[];

/* 0x800FD3E8 */
GroupSpawn *g_kimotomaESpawnGroups[3] = {
    g_kimotomaESpawnGroup0,
    g_kimotomaESpawnGroup1,
    g_kimotomaESpawnGroup2,
};

extern StageAreaUpdate g_emptyTwoAreaUpdates[];
extern StageAreaUpdate g_kimotomaEAreaUpdatesStory12[];

/* 0x800FDA3C */
StageAreaUpdate *g_kimotomaEStageAreaEvents[] = {
    g_emptyTwoAreaUpdates,         g_emptyTwoAreaUpdates, g_emptyTwoAreaUpdates, g_emptyTwoAreaUpdates,
    g_emptyTwoAreaUpdates,         g_emptyTwoAreaUpdates, g_emptyTwoAreaUpdates, g_emptyTwoAreaUpdates,
    g_emptyTwoAreaUpdates,         g_emptyTwoAreaUpdates, g_emptyTwoAreaUpdates, g_emptyTwoAreaUpdates,
    g_kimotomaEAreaUpdatesStory12, g_emptyTwoAreaUpdates, g_emptyTwoAreaUpdates, g_emptyTwoAreaUpdates,
    g_emptyTwoAreaUpdates,         g_emptyTwoAreaUpdates, g_emptyTwoAreaUpdates, g_emptyTwoAreaUpdates,
    g_emptyTwoAreaUpdates,
};

void Townsperson_LookAtPlayerWhenNear(Actor *self);
void Townsperson_IdleAndTurnRandomly(Actor *self);
void Townsperson_StandStill(Actor *actor);

/* 0x800FE564 */
extern ActorFunc g_townspersonIdleKinds[];

/* 0x800FCFD4 */
BackgroundLayerSettings **g_kimotomaEBackgroundLayers[] = {
    0,
    0,
};

/* clang-format off */
/* 0x800FD1C0 */
GroupSpawn g_kimotomaESpawnGroup0[7] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x12, 0, 0, 0, { 0, 1, 0, 0 }, -960, 0, -1536, 1040, 1 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x12, 0, 0, 0, { 0, 0, 0, 0 }, -960, 0, 512, 1024, 2 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x12, 0, 0, 0, { 0, 255, 0, 0 }, -960, 0, 2560, 1024, 3 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x0D, 0, 0, 0, { 0, 0, 0, 0 }, -1792, 0, 3904, 0, STAGE_FLAG_KIMOTOMA_E_LEOPORDO_1_DESTROYED },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x0D, 0, 0, 0, { 0, 0, 0, 0 }, -1344, 0, 3584, 0, STAGE_FLAG_KIMOTOMA_E_LEOPORDO_2_DESTROYED },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x0D, 0, 0, 0, { 0, 0, 0, 0 }, -2240, 0, 3584, 0, STAGE_FLAG_KIMOTOMA_E_LEOPORDO_3_DESTROYED },
    { LIST_END },
};
/* clang-format on */

/* 0x800FD268 */
GroupSpawn g_kimotomaESpawnGroup1[4] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_MODEL, 0x02, 0x01, 0, 0, 0, { 0, 0, 0, 0 }, 2176, 0, -3456, 0, 0 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_MODEL, 0x02, 0x01, 0, 0, 0, { 0, 0, 0, 0 }, 1920, 0, -3200, 65184, 0 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_MODEL, 0x02, 0x01, 0, 0, 0, { 0, 0, 0, 0 }, 1664, 0, -2816, 65280, 0 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_MODEL, 0x02, 0x01, 0, 0, 0, { 0, 0, 0, 0 }, 1536, 0, -2432, 464, 0 },
};

/* 0x800FD2C8 */
GroupSpawn g_kimotomaESpawnGroup2[12] = {
    { ENTITY_ACTIVE, 0, SPAWN_SMALL, 0x06, 0x0A, 0, 1, 0, { 0, 0, 0, 0 }, -2304, 0, -1792, 0, 16 },
    { ENTITY_ACTIVE, 0, SPAWN_SMALL, 0x06, 0x0A, 0, 1, 0, { 0, 0, 0, 0 }, -1280, 0, -1792, 0, 17 },
    { ENTITY_ACTIVE, 0, SPAWN_SMALL, 0x06, 0x0A, 0, 1, 0, { 0, 0, 0, 0 }, -2304, 0, 256, 0, 19 },
    { ENTITY_ACTIVE, 0, SPAWN_SMALL, 0x06, 0x0A, 0, 1, 0, { 0, 0, 0, 0 }, -1792, 0, 768, 0, 20 },
    { ENTITY_ACTIVE, 0, SPAWN_SMALL, 0x06, 0x0A, 0, 1, 0, { 0, 0, 0, 0 }, -1280, 0, 256, 0, 21 },
    { ENTITY_ACTIVE, 0, SPAWN_SMALL, 0x06, 0x0A, 0, 1, 0, { 0, 0, 0, 0 }, -2304, 0, 768, 0, 22 },
    { ENTITY_ACTIVE, 0, SPAWN_SMALL, 0x06, 0x0A, 0, 1, 0, { 0, 0, 0, 0 }, -1280, 0, 768, 0, 23 },
    { ENTITY_ACTIVE, 0, SPAWN_SMALL, 0x06, 0x0A, 0, 1, 0, { 0, 0, 0, 0 }, -1792, 0, 1792, 0, 24 },
    { ENTITY_ACTIVE, 0, SPAWN_SMALL, 0x06, 0x0A, 0, 1, 0, { 0, 0, 0, 0 }, -2304, 0, 2304, 0, 25 },
    { ENTITY_ACTIVE, 0, SPAWN_SMALL, 0x06, 0x0A, 0, 1, 0, { 0, 0, 0, 0 }, -1280, 0, 2304, 0, 26 },
    { ENTITY_ACTIVE, 0, SPAWN_SMALL, 0x06, 0x0A, 0, 1, 0, { 0, 0, 0, 0 }, -1792, 0, 2816, 0, 27 },
    { LIST_END },
};

/* 0x800FD5A4 */
AreaCamera g_kimotomaEAreaCameras[2] = {
    { 0, 0, 160, 192, 2048, 80, 0 },
    { 0, 0, 160, 192, 2048, 80, 0 },
};

/* 0x800FD6BC */
uint32_t g_kimotomaEFogLevels[32] = {
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 1, 1, 2, 2, 2, 3, 3, 4, 4, 5, 5, 6, 7, 7, 7, 7, 7, 7, 7, 7, 7,
};

/* 0x800FD73C */
MapRenderSettings g_kimotomaEAreaDrawSettings[2] = {
    { { 0x40, 0x40, 0x40 },
      0,
      13107,
      4,
      0,
      { 2560, 1280, 640 },
      1,
      { 3584, 1792, 896 },
      0,
      1,
      0,
      0,
      1792,
      1280,
      2304,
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
};

#if MML2_REGION_JP
/* 0x800FD784 */
MainDiscSegment g_kimotomaEVoiceClips[26] = {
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
/* 0x800FD784 */
MainDiscSegment g_kimotomaEVoiceClips[26] = {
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
/* 0x800FD854 */
MainDiscSegment g_kimotomaEVoiceClipsHigh[59] = {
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
/* 0x800FD854 */
MainDiscSegment g_kimotomaEVoiceClipsHigh[59] = {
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
/* 0x800FDE78 */
KimotomaEArea0Spawns g_kimotomaEArea0Spawns = {
    { { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_MODEL, 0x0A, 0x49, 0, 1, 0, { 0, 0, 0, 0 }, 1408, 0, 2560, 3072 },
      { ENTITY_ACTIVE | ENTITY_VISIBLE, 1, SPAWN_ACTOR, 0x02, 0x00, 1, 1, 0, { 0, 0, 0, 0 }, 1664, 0, 2176, 0 } },
    { ENTITY_ACTIVE, 2, SPAWN_SMALL, 0x02, 0x1B, 0, 14, 0, { MESSAGE_KIMOTOMA_E_NEED_TRUCK_TO_RAM, 0, 12, 0 }, 1800, 0, 0, 0x5CE },
    { ENTITY_ACTIVE, 3, SPAWN_SMALL, 0x02, 0x1B, 0, 15, 0, { MESSAGE_KIMOTOMA_E_FIND_TRUCK_DRIVER, 0, 12, 4 }, 1408, 0, 2560, 0x5CF },
    { ENTITY_ACTIVE, 4, SPAWN_SMALL, 0x02, 0x0A, 0, 0, 0, { 0, 0, 0, 0 }, 0, 0, 0, 0 }
};
/* clang-format on */

/* clang-format off */
/* 0x800FDEDC */
KimotomaEPlacementData g_kimotomaEPlacementData = {
    { { { 1, 0x58C },
        { 2, 0x58D },
        { 3, 0x58E },
        { STAGE_FLAG_KIMOTOMA_E_LEOPORDO_1_DESTROYED, 0x58F },
        { STAGE_FLAG_KIMOTOMA_E_LEOPORDO_2_DESTROYED, 0x590 },
        { STAGE_FLAG_KIMOTOMA_E_LEOPORDO_3_DESTROYED, 0x591 },
        { 16, 0x592 },
        { 17, 0x593 },
        { 19, 0x595 },
        { 20, 0x596 },
        { 21, 0x597 },
        { 22, 0x598 },
        { 23, 0x599 },
        { 24, 0x59A },
        { 25, 0x59B },
        { 26, 0x59C },
        { 27, 0x59D } },
      { { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x0B, 1, 0, 0, { 0, 17, 1, MESSAGE_KIMOTOMA_E_SERVBOT_WHERE_IS_KEY }, -1024, -1, 1280, 1024 },
        { ENTITY_ACTIVE | ENTITY_VISIBLE, 1, SPAWN_ACTOR, 0x02, 0x0B, 1, 0, 0, { 1, 21, 0, MESSAGE_KIMOTOMA_E_SERVBOT_LOST_KEY }, 1664, -1, 640, 1024 },
        { ENTITY_ACTIVE | ENTITY_VISIBLE, 2, SPAWN_ACTOR, 0x02, 0x00, 0, 38, 0, { 2, 16, 1, MESSAGE_KIMOTOMA_E_SHOPS_STILL_OPEN }, 768, -1, 256, 3840 },
        { ENTITY_ACTIVE | ENTITY_VISIBLE, 3, SPAWN_ACTOR, 0x02, 0x00, 0, 36, 0, { 3, 16, 3, MESSAGE_KIMOTOMA_E_SERVBOTS_LOOKING_FOR_KEY }, -1280, -1, 256, 768 },
        { ENTITY_ACTIVE | ENTITY_VISIBLE, 4, SPAWN_ACTOR, 0x02, 0x00, 0, 72, 0, { 0, 138, 0, MESSAGE_KIMOTOMA_E_OPEN_FIRST_SHOP }, 256, -24, -560, 0 },
        { ENTITY_ACTIVE | ENTITY_VISIBLE, 5, SPAWN_ACTOR, 0x02, 0x00, 0, 71, 0, { 0, 138, 0, MESSAGE_KIMOTOMA_E_OPEN_SECOND_SHOP }, -768, -1, -608, 0 },
        { ENTITY_ACTIVE | ENTITY_VISIBLE, 6, SPAWN_MODEL, 0x0A, 0x08, 0, 0, 0, { 236, 3, 2, 60 }, -1216, -32, 1760, 0 },
        { ENTITY_ACTIVE, 7, SPAWN_SMALL, 0x02, 0x1B, 0, 14, 0, { MESSAGE_KIMOTOMA_E_KEEP_LOOKING, 0, 12, 0 }, 900, 0, 0, 0x5D0 },
        { ENTITY_ACTIVE, 8, SPAWN_SMALL, 0x02, 0x1B, 0, 15, 0, { MESSAGE_KIMOTOMA_E_LOOK_AROUND, 0, 12, 2 }, -1216, -32, 1760, 0x5D1 } } }
};
/* clang-format on */

/* 0x800FE744 */
uint8_t g_servbotTwoWayTurnChoices[8] = {
    4, 1, 4, 1, 4, 4, 4, 1,
};

/* 0x800FE74C */
uint8_t g_servbotThreeWayTurnChoices[8] = {
    1, 2, 3, 2, 1, 2, 3, 2,
};

/* 0x800FEDF0 */
int16_t g_kimotomaEGlowWallFirstSpot[4] = {
    -2560,
    -16,
    -512,
    0,
};

/* 0x800FEDF8 */
int16_t g_kimotomaEGlowWallSecondSpot[8] = {
    -2560, -16, 1536, 0, 1791, 3839, 4111, -1,
};

void InitializeKimotomaESpawner(SmallEntity *self);
void KimotomaE_RunSpawnerKind(SmallEntity *self);
void KimotomaE_RunSpawnerKind_SpawnGlowWallsInTurn(SmallEntity *spawner);
void KimotomaE_RunSpawnerKind_OpenCellWhenSteppedOnOrHit(SmallEntity *spawner);

/* 0x800FEDE0 in DAT/ST3BT.BIN */
SmallEntityFunc g_kimotomaESpawnerStates[] = {
    InitializeKimotomaESpawner,
    KimotomaE_RunSpawnerKind,
};

/* 0x800FEDE8 in DAT/ST3BT.BIN */
SmallEntityFunc g_kimotomaESpawnerVariants[] = {
    KimotomaE_RunSpawnerKind_SpawnGlowWallsInTurn,
    KimotomaE_RunSpawnerKind_OpenCellWhenSteppedOnOrHit,
};
