#include "background_layer_data.h"
#include "abandoned_mine.h"
#include "area_signal.h"
#include "callback_adapters.h"
#include "entity.h"
#include "entity_pool_updates.h"
#include "entity_spawn.h"
#include "game_functions.h"
#include "game_globals.h"
#include "handler_tables.h"
#include "message_ids.h"
#include "message_trigger_controllers.h"
#include "stage_tables.h"
#include "state_tables.h"
#include "stage_palette_fades.h"

#include "player.h"
#include "callbacks.h"
#include "treasure_chest_contents.h"
#include "area_camera.h"
#include "map_render_settings.h"
#include "scalar_types.h"
#include "scene_script.h"
#include "area_door.h"
void UpdateJumpingHorokko(Actor *self);
void UpdateGiwan(Actor *self);
void UpdateFingerii(Actor *self);
void UpdateTreasureChest(Actor *self);
void UpdateTreasureChest_Tutorial(Actor *self);
void UpdateMimic_AbandonedMine(Actor *self);
void UpdateRoll_AbandonedMine(Actor *self);
void UpdateFloatingTreasure(Actor *self);
void UpdateRisingSmoke(Model *self);
void UpdateGroundShockwave(Model *self);
void UpdateRuinsElevator(Model *self);
void UpdateExplosionBlast_AbandonedMine(SceneObject *self);
void UpdateFingeriiEnergyBall(SceneObject *self);
void UpdateLobbedShot(SceneObject *self);
void UpdateBlastRing(Unit *self);
void UpdateFingeriiChargeArcs(Unit *self);
void UpdateAttachedGlow(Unit *self);
void UpdateFingeriiEnergyRing(Unit *self);
void UpdateRisingSpriteStream(Unit *self);
void UpdateSightCheck(SmallEntity *self);
void UpdateLockedDoorPaletteFades(SmallEntity *self);
void RunDoorScene6(EventScene *scene);
void RunEventScene13(EventScene *scene);
void RunEventScene14(EventScene *scene);

/* 0x800FF4B8 */
ActorFunc g_abandonedMineJumpingHorokkoSubtypes[] = {
    UpdateJumpingHorokko,
};

/* 0x800FF4BC */
ActorFunc g_abandonedMineGiwanSubtypes[] = {
    UpdateGiwan,
};

/* 0x800FF4C0 */
ActorFunc g_abandonedMineFingeriiSubtypes[] = {
    UpdateFingerii,
};

/* 0x800FF4C4 */
ActorFunc g_abandonedMineTreasureChestSubtypes[] = {
    UpdateTreasureChest,
    UpdateMimic_AbandonedMine,
};

/* 0x800FF4D4 */
ActorFunc g_abandonedMineRollSubtypes[] = {
    UpdateRoll_AbandonedMine,
    UpdateRoll_AbandonedMine,
};

/* 0x800FF4DC */
ActorFunc g_abandonedMineFloatingTreasureSubtypes[] = {
    UpdateFloatingTreasure,
};

/* 0x800FF6A0 */
ModelFunc g_abandonedMineRisingSmokeSubtypes[] = {
    UpdateRisingSmoke,
};

/* 0x800FF6A4 */
ModelFunc g_abandonedMineGroundShockwaveSubtypes[] = {
    UpdateGroundShockwave,
};

/* 0x800FF6A8 */
ModelFunc g_abandonedMineRuinsElevatorSubtypes[] = {
    UpdateRuinsElevator,
};

/* 0x800FF714 */
SceneObjectFunc g_abandonedMineObjectTypes[] = {
    0, 0, 0, UpdateExplosionBlast_AbandonedMine, UpdateFingeriiEnergyBall, 0, 0, UpdateLobbedShot,
};

/* 0x800FF734 */
UnitFunc g_abandonedMineUnitTypes[] = {
    0,
    0,
    0,
    UpdateBlastRing,
    UpdateFingeriiChargeArcs,
    0,
    UpdateAttachedGlow,
    0,
    0,
    0,
    0,
    0,
    0,
    UpdateFingeriiEnergyRing,
    0,
    0,
    0,
    0,
    0,
    UpdateRisingSpriteStream,
};

/* 0x800FF784 */
SmallEntityFunc g_abandonedMineSmallTypes[] = {
    0, 0,
    0, 0,
    0, 0,
    0, UpdateSightCheck,
    0, 0,
    0, 0,
    0, 0,
    0, 0,
    0, 0,
    0, 0,
    0, UpdateLockedDoorPaletteFades,
    0, 0,
    0, 0,
    0, UpdateMessageTrigger,
};

/* 0x80100388 */
EventSceneStepFunc g_abandonedMineEventScenes[] = {
    0, 0, 0, 0, 0, 0, RunDoorScene6, 0, 0, 0, 0, 0, 0, RunEventScene13, RunEventScene14,
};

void UpdateJoe(Actor *self);

/* 0x800FF4CC */
ActorFunc g_abandonedMineJoeSubtypes[] = {
    UpdateJoe,
    UpdateJoe,
};

extern ActorFunc g_abandonedMineJumpingHorokkoSubtypes[];
extern ActorFunc g_abandonedMineGiwanSubtypes[];
extern ActorFunc g_abandonedMineFingeriiSubtypes[];
extern ActorFunc g_abandonedMineTreasureChestSubtypes[];
extern ActorFunc g_abandonedMineJoeSubtypes[];
extern ActorFunc g_abandonedMineRollSubtypes[];
extern ActorFunc g_abandonedMineFloatingTreasureSubtypes[];
extern ModelFunc g_abandonedMineRisingSmokeSubtypes[];
extern ModelFunc g_abandonedMineGroundShockwaveSubtypes[];
extern ModelFunc g_abandonedMineRuinsElevatorSubtypes[];

/* 0x800FF4E0 */
ActorFunc *g_abandonedMineActorTypes[112] = {
    0,
    0,
    0,
    0,
    0,                                     /* 0x00..0x04 */
    g_abandonedMineJumpingHorokkoSubtypes, /* 0x05 */
    0,                                     /* 0x06 */
    g_abandonedMineGiwanSubtypes,          /* 0x07 */
    g_abandonedMineFingeriiSubtypes,       /* 0x08 */
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,                                    /* 0x09..0x14 */
    g_abandonedMineTreasureChestSubtypes, /* 0x15 */
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,                          /* 0x16..0x54 */
    g_abandonedMineJoeSubtypes, /* 0x55 */
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,                           /* 0x56..0x5F */
    g_abandonedMineRollSubtypes, /* 0x60 */
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,                                      /* 0x61..0x6E */
    g_abandonedMineFloatingTreasureSubtypes /* 0x6F */
};

/* 0x800FF6AC */
ModelFunc *g_abandonedMineModelTypes[26] = {
    0,
    0,
    0,                                  /* 0x00..0x02 */
    g_abandonedMineRisingSmokeSubtypes, /* 0x03 */
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,                                      /* 0x04..0x10 */
    g_abandonedMineGroundShockwaveSubtypes, /* 0x11 */
    0,
    0,
    0,
    0,
    0,
    0,
    0,                                   /* 0x12..0x18 */
    g_abandonedMineRuinsElevatorSubtypes /* 0x19 */
};

/* clang-format off */
/* 0x800FFEF8 */
SpawnTrigger g_abandonedMineNoSpawnTriggers[1] = {
    { LIST_END }
};

/* 0x800FFF00 */
SpawnTrigger g_abandonedMineArea2SpawnTriggers[3] = {
    { 0, 0, 0, 0,                    -6, -3, 2, 1 },
    { 0, 0, 0, SPAWN_TRIGGER_MIRROR, -6,  2, 2, 1 },
    { LIST_END }
};

/* 0x800FFF18 */
SpawnTrigger g_abandonedMineArea3SpawnTriggers[3] = {
    { 0, 0, 1, 0,                    -9, -2, 2, 1 },
    { 0, 0, 1, SPAWN_TRIGGER_MIRROR, 10,  0, 1, 2 },
    { LIST_END }
};

/* 0x800FFF30 */
SpawnTrigger g_abandonedMineArea4SpawnTriggers[2] = {
    { 0, 0, 2, 0, -2, 8, 1, 2 },
    { LIST_END }
};

/* 0x800FFF40 */
SpawnTrigger g_abandonedMineArea5SpawnTriggers[6] = {
    { 0, 0, 3, 0,  13, -1, 1, 2 },
    { 0, 0, 3, 0,   7, -1, 1, 2 },
    { 0, 0, 3, 0,  -7, -9, 1, 2 },
    { 0, 0, 3, 0,  -7,  7, 1, 2 },
    { 0, 0, 4, 0, -13, -1, 1, 2 },
    { LIST_END }
};

/* 0x800FFF70 */
SpawnTrigger g_abandonedMineArea6SpawnTriggers[2] = {
    { 0, 0, 5, 0, 0, 0, 1, 2 },
    { LIST_END }
};

/* 0x800FFF80 */
SpawnTrigger g_abandonedMineArea7SpawnTriggers[2] = {
    { 0, 0, 6, 0, 1, 0, 1, 2 },
    { LIST_END }
};

/* 0x800FFF90 */
SpawnTrigger *g_abandonedMineSpawnTriggers[13] = { g_abandonedMineNoSpawnTriggers,    g_abandonedMineNoSpawnTriggers,
                                                   g_abandonedMineArea2SpawnTriggers, g_abandonedMineArea3SpawnTriggers,
                                                   g_abandonedMineArea4SpawnTriggers, g_abandonedMineArea5SpawnTriggers,
                                                   g_abandonedMineArea6SpawnTriggers, g_abandonedMineArea7SpawnTriggers,
                                                   g_abandonedMineNoSpawnTriggers,    g_abandonedMineNoSpawnTriggers,
                                                   g_abandonedMineNoSpawnTriggers,    g_abandonedMineNoSpawnTriggers,
                                                   g_abandonedMineNoSpawnTriggers };

extern GroupSpawn g_abandonedMineSpawnGroup0[];
extern GroupSpawn g_abandonedMineSpawnGroup1[];
extern GroupSpawn g_abandonedMineSpawnGroup2[];
extern GroupSpawn g_abandonedMineSpawnGroup3[];
extern GroupSpawn g_abandonedMineSpawnGroup4[];
extern GroupSpawn g_abandonedMineSpawnGroup5[];
extern GroupSpawn g_abandonedMineSpawnGroup6[];
extern GroupSpawn g_abandonedMineSpawnGroup7[];
extern GroupSpawn g_abandonedMineSpawnGroup8[];

/* 0x800FFED4 */
GroupSpawn *g_abandonedMineSpawnGroups[9] = {
    g_abandonedMineSpawnGroup0,
    g_abandonedMineSpawnGroup1,
    g_abandonedMineSpawnGroup2,
    g_abandonedMineSpawnGroup3,
    g_abandonedMineSpawnGroup4,
    g_abandonedMineSpawnGroup5,
    g_abandonedMineSpawnGroup6,
    g_abandonedMineSpawnGroup7,
    g_abandonedMineSpawnGroup8,
};

/* 0x801007B4 */
PaletteFadeKey g_abandonedMinePaletteFade0Keys[2] = {
    { 0xA0, 0x00, 30, 0 },
    { 0xA1, 0x00, 30, PALETTE_FADE_JUMP | 0 },
};
/* clang-format on */

/* clang-format off */
/* 0x801007BC */
PaletteFadeKey g_abandonedMinePaletteFade1Keys[2] = {
    { 0xD0, 0x00, 30, 0 },
    { 0xD1, 0x00, 30, PALETTE_FADE_JUMP | 0 },
};
/* clang-format on */

/* 0x801007C4 */
StagePaletteFade g_abandonedMinePaletteFades[2] = {
    { g_abandonedMinePaletteFade0Keys, 0 },
    { g_abandonedMinePaletteFade1Keys, 0 },
};

/* clang-format off */
EntitySpawn g_abandonedMineArea0Entities[2] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_PLAYER, 0x01, 0x00, 0, 0, 0, { 0, 0, 0, 0 }, -2304, -1, 512, 3072 },
    { LIST_END }
};

EntitySpawn g_abandonedMineArea1Entities[3] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_PLAYER, 0x01, 0x00, 0, 0, 0, { 0, 0, 0, 0 }, -4096, -1, -1024, 2048 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_MODEL,  0x00, 0x19, 0, 0, 0, { 7, 1, 0, 0 },  5120,  0,     0, 1024 },
    { LIST_END }
};

EntitySpawn g_abandonedMineArea2Entities[2] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_PLAYER, 0x01, 0x00, 0, 0, 0, { 0, 0, 0, 0 }, -2560, -1, -512, 2048 },
    { LIST_END }
};

EntitySpawn g_abandonedMineArea3Entities[2] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_PLAYER, 0x01, 0x00, 0, 0, 0, { 0, 0, 0, 0 }, -4096, -1, -512, 2048 },
    { LIST_END }
};

EntitySpawn g_abandonedMineArea4Entities[3] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_PLAYER, 0x01, 0x00, 0,  0, 0, { 0, 0, 0, 0 }, -512, -1,  4608, 3072 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR,  0x00, 0x15, 0, 70, 0, { 0, 0, 0, 0 },  512, -1, -3584, 2048 },
    { LIST_END }
};

EntitySpawn g_abandonedMineArea5Entities[3] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_PLAYER, 0x01, 0x00, 0, 0, 0, { 0, 0, 0, 0 }, 7168, -1, 0, 1024 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_MODEL,  0x00, 0x19, 0, 0, 0, { 6, 0, 0, 0 }, 7168,  0, 0, 1024 },
    { LIST_END }
};

EntitySpawn g_abandonedMineArea6Entities[4] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_PLAYER, 0x01, 0x00, 0, 0, 0, { 0, 0, 0, 0 },    0, -1,    0, 1024 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR,  0x00, 0x15, 0, 5, 0, { 0, 0, 0, 0 }, -768, -1,  640, 3072 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR,  0x00, 0x15, 0, 6, 0, { 0, 0, 0, 0 }, -768, -1, -640, 3072 },
    { LIST_END }
};

EntitySpawn g_abandonedMineArea7Entities[3] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_PLAYER, 0x01, 0x00, 0,  0, 0, { 0, 0, 0, 0 },  512, -1, 0, 1024 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR,  0x00, 0x15, 0, 71, 0, { 0, 0, 0, 0 }, -512, -1, 0, 3072 },
    { LIST_END }
};

EntitySpawn g_abandonedMineArea8Entities[3] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_PLAYER, 0x01, 0x00, 0, 0, 0, { 0, 0, 0, 0 },  512, -1, 0, 1024 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR,  0x00, 0x15, 0, 7, 0, { 0, 0, 0, 0 }, -512, -1, 0, 1024 },
    { LIST_END }
};

EntitySpawn g_abandonedMineArea9Entities[3] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_PLAYER, 0x01, 0x00, 0, 0, 0, { 0, 0, 0, 0 },     0, -1, 0, 1024 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_MODEL,  0x00, 0x19, 0, 0, 0, { 8, 1, 0, 0 }, -1024,  0, 0, 3072 },
    { LIST_END }
};

EntitySpawn g_abandonedMineArea10Entities[3] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_PLAYER, 0x01, 0x00, 0, 0, 0, { 0, 0, 0, 0 }, -1024, -1, 0, 3072 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_MODEL,  0x00, 0x19, 0, 0, 0, { 7, 0, 0, 0 }, -1024,  0, 0, 3072 },
    { LIST_END }
};

EntitySpawn g_abandonedMineArea11StartEntities[3] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_PLAYER,   0x01, 0x00, 0, 0, 0, { 0, 0, 0, 0 }, -1024, -1, 0, 3072 },
    { ENTITY_ACTIVE,                  0, SPAWN_COMMON_UNIT, 0x00, 0x02, 0, 0, 0, { 1, 0, 0, 0 },     0,  0, 0,    0 },
    { LIST_END }
};

EntitySpawn g_abandonedMineArea12Entities[3] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_PLAYER, 0x01, 0x00, 0, 0, 0, { 0, 0, 0, 0 }, -2560, -1, 0, 3072 },
    { ENTITY_ACTIVE,                  0, SPAWN_SMALL,  0x00, 0x15, 0, 0, 0, { 0, 0, 0, 0 },     0,  0, 0,    0 },
    { LIST_END }
};

/* 0x800FFB40 */
EntitySpawn *g_abandonedMineAreaEntities[13] = { g_abandonedMineArea0Entities,  g_abandonedMineArea1Entities,
                                                 g_abandonedMineArea2Entities,  g_abandonedMineArea3Entities,
                                                 g_abandonedMineArea4Entities,  g_abandonedMineArea5Entities,
                                                 g_abandonedMineArea6Entities,  g_abandonedMineArea7Entities,
                                                 g_abandonedMineArea8Entities,  g_abandonedMineArea9Entities,
                                                 g_abandonedMineArea10Entities, g_abandonedMineArea11StartEntities,
                                                 g_abandonedMineArea12Entities };

/* JP 0x800FFB74; US 0x800FFB9C */
AreaDoor g_abandonedMineNoDoors[1] = {
    { LIST_END },
};

AreaDoor g_abandonedMineArea0Doors[3] = {
    { 0x00, 0, 0x00, 0, MESSAGE_DOOR_LOCKED, 0x0F, 1, { 3072, 0, 3008, 2048 },    { -4096, 0, -1472, 2048 } },
    { 0x00, 0, 0x00, 0, MESSAGE_DOOR_LOCKED, 0x0D, 0, { -2816, -128, 512, 1024 }, { 12288, -1666, -2304, 1024 } },
    { LIST_END }
};

AreaDoor g_abandonedMineArea1Doors[4] = {
    { 0x00, 0, 0x00, 0, MESSAGE_DOOR_LOCKED, 0x0F, 0, { -4096, 0, -1472, 0 }, { 3072, 0, 3008, 0 } },
    { 0x00, 0, 0x00, 0, MESSAGE_DOOR_LOCKED, 0x0F, 2, { 0, 0, 1472, 2048 },      { -2560, 0, -1472, 2048 } },
    { 0x00, 0, 0x00, 0, MESSAGE_DOOR_LOCKED, 0x0F, 5, { 5120, 0, 0, 1024 },      { 7168, 0, 0, 1024 } },
    { LIST_END }
};

AreaDoor g_abandonedMineArea2Doors[3] = {
    { 0x00, 0, 0x00, 0, MESSAGE_DOOR_LOCKED, 0x0F, 1, { -2560, 0, -1472, 0 }, { 0, 0, 1472, 0 } },
    { 0x00, 0, 0x00, 0, MESSAGE_DOOR_LOCKED, 0x0F, 3, { -2560, 0, 1472, 2048 },  { -4096, 0, -960, 2048 } },
    { LIST_END }
};

AreaDoor g_abandonedMineArea3Doors[3] = {
    { 0x00, 0, 0x00, 0, MESSAGE_DOOR_LOCKED, 0x0F, 2, { -4096, 0, -960, 0 }, { -2560, 0, 1472, 0 } },
    { 0x00, 0, 0x00, 0, MESSAGE_DOOR_LOCKED, 0x0F, 4, { 5568, 0, 512, 3072 },   { -960, 0, 4608, 3072 } },
    { LIST_END }
};

AreaDoor g_abandonedMineArea4Doors[2] = {
    { 0x00, 0, 0x00, 0, MESSAGE_DOOR_LOCKED, 0x0F, 3, { -960, 0, 4608, 1024 }, { 5568, 0, 512, 1024 } },
    { LIST_END }
};

AreaDoor g_abandonedMineArea5Doors[6] = {
    { 0x00, 0, 0x00, 0, MESSAGE_DOOR_LOCKED, 0x0F, 6, { 3648, 0, 0, 1024 },      { 448, 0, 0, 1024 } },
    { 0x00, 0, 0x00, 0, MESSAGE_DOOR_LOCKED, 0x0F, 7, { -3520, 0, -4096, 1024 }, { 960, 0, 0, 1024 } },
    { 0x00, 0, 0x00, 0, MESSAGE_DOOR_LOCKED, 0x0F, 8, { -3520, 0, 4096, 1024 },  { 960, 0, 0, 1024 } },
    { 0x00, 0, 0x00, 0, MESSAGE_DOOR_LOCKED, 0x0F, 9, { -6592, 0, 0, 1024 },     { 448, 0, 0, 1024 } },
    { 0x00, 0, 0x00, 0, MESSAGE_DOOR_LOCKED, 0x0F, 1, { 7168, 0, 0, 3072 },      { 5120, 0, 0, 1024 } },
    { LIST_END }
};

AreaDoor g_abandonedMineArea6Doors[2] = {
    { 0x00, 0, 0x00, 0, MESSAGE_DOOR_LOCKED, 0x0F, 5, { 448, 0, 0, 3072 }, { 3648, 0, 0, 3072 } },
    { LIST_END }
};

AreaDoor g_abandonedMineArea7Doors[2] = {
    { 0x00, 0, 0x00, 0, MESSAGE_DOOR_LOCKED, 0x0F, 5, { 960, 0, 0, 3072 }, { -3520, 0, -4096, 3072 } },
    { LIST_END }
};

AreaDoor g_abandonedMineArea8Doors[2] = {
    { 0x00, 0, 0x00, 0, MESSAGE_DOOR_LOCKED, 0x0F, 5, { 960, 0, 0, 3072 }, { -3520, 0, 4096, 3072 } },
    { LIST_END }
};

AreaDoor g_abandonedMineArea9Doors[3] = {
    { 0x00, 0, 0x00, 0, MESSAGE_DOOR_LOCKED, 0x0F,  5, { 448, 0, 0, 3072 },   { -6592, 0, 0, 3072 } },
    { 0x00, 0, 0x00, 0, MESSAGE_DOOR_LOCKED, 0x0F, 10, { -1024, 0, 0, 1024 }, { -1024, 0, 0, 3072 } },
    { LIST_END }
};

AreaDoor g_abandonedMineArea10Doors[3] = {
    { 0x00, 0, 0x00, 0, MESSAGE_DOOR_LOCKED, 0x0F, 11, { 448, 0, 0, 3072 },   { -1472, 0, 0, 3072 } },
    { 0x00, 0, 0x00, 0, MESSAGE_DOOR_LOCKED, 0x0F,  9, { -1024, 0, 0, 3072 }, { -1024, 0, 0, 3072 } },
    { LIST_END }
};

AreaDoor g_abandonedMineArea11Doors[3] = {
    { 0x00, 0, 0x00, 0, MESSAGE_DOOR_LOCKED, 0x0F, 10, { -1472, 0, 0, 1024 }, { 448, 0, 0, 1024 } },
    { 0x00, 0, 0x00, 0, MESSAGE_DOOR_LOCKED, 0x0F, 12, { 1472, 0, 0, 3072 },  { -3008, 0, 0, 3072 } },
    { LIST_END }
};

AreaDoor g_abandonedMineArea12Doors[2] = {
    { 0x00, 0, 0x00, 0, MESSAGE_DOOR_LOCKED, 0x0F, 11, { -3008, 0, 0, 1024 }, { 1472, 0, 0, 1024 } },
    { LIST_END }
};

/* 0x80100354 */
AreaDoor *g_abandonedMineAreaDoors[13] = {
    g_abandonedMineArea0Doors, g_abandonedMineArea1Doors, g_abandonedMineArea2Doors,  g_abandonedMineArea3Doors,
    g_abandonedMineArea4Doors, g_abandonedMineArea5Doors, g_abandonedMineArea6Doors,  g_abandonedMineArea7Doors,
    g_abandonedMineArea8Doors, g_abandonedMineArea9Doors, g_abandonedMineArea10Doors, g_abandonedMineArea11Doors,
    g_abandonedMineArea12Doors
};

/* clang-format on */

extern StageAreaUpdate g_abandonedMineAreaScriptsStory0[];
extern StageAreaUpdate g_abandonedMineAreaScriptsStory1To20[];

/* 0x801008F4 */
StageAreaUpdate *g_abandonedMineStageAreaEvents[] = {
    g_abandonedMineAreaScriptsStory0,     g_abandonedMineAreaScriptsStory1To20, g_abandonedMineAreaScriptsStory1To20,
    g_abandonedMineAreaScriptsStory1To20, g_abandonedMineAreaScriptsStory1To20, g_abandonedMineAreaScriptsStory1To20,
    g_abandonedMineAreaScriptsStory1To20, g_abandonedMineAreaScriptsStory1To20, g_abandonedMineAreaScriptsStory1To20,
    g_abandonedMineAreaScriptsStory1To20, g_abandonedMineAreaScriptsStory1To20, g_abandonedMineAreaScriptsStory1To20,
    g_abandonedMineAreaScriptsStory1To20, g_abandonedMineAreaScriptsStory1To20, g_abandonedMineAreaScriptsStory1To20,
    g_abandonedMineAreaScriptsStory1To20, g_abandonedMineAreaScriptsStory1To20, g_abandonedMineAreaScriptsStory1To20,
    g_abandonedMineAreaScriptsStory1To20, g_abandonedMineAreaScriptsStory1To20, g_abandonedMineAreaScriptsStory1To20,
};

extern const TreasureChestContents g_treasureChestContents0[];

/* 0x80100E30 */
const TreasureChestContents *g_treasureChestContents[1] = {
    g_treasureChestContents0,
};

/* 0x800FF7F4 */
BackgroundLayerSettings **g_abandonedMineBackgroundLayers[] = {
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
};

/* 0x800FF828 */
uint32_t *g_abandonedMineBackdrops[] = {
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
};

/* clang-format off */
/* 0x800FFB8C */
GroupSpawn g_abandonedMineSpawnGroup0[3] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, SPAWN_TURNS_WHEN_MIRRORED, SPAWN_ACTOR, 0x02, 0x05, 0, 2, 1, { 0, 0, 0, 0 }, -3042, -1, -58, 0, 1 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, SPAWN_TURNS_WHEN_MIRRORED, SPAWN_ACTOR, 0x02, 0x05, 0, 2, 1, { 0, 0, 0, 0 }, -2304, -1, 720, 0, 2 },
    { LIST_END },
};
/* clang-format on */

/* clang-format off */
/* 0x800FFBD4 */
GroupSpawn g_abandonedMineSpawnGroup1[2] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, SPAWN_TURNS_WHEN_MIRRORED, SPAWN_ACTOR, 0x02, 0x05, 0, 2, 1, { 0, 0, 0, 0 }, 668, -1, -43, 1024, 8 },
    { LIST_END },
};
/* clang-format on */

/* 0x800FFC04 */
GroupSpawn g_abandonedMineSpawnGroup2[3] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x05, 0, 2, 1, { 0, 0, 0, 0 }, 367, -1, 3976, 1024, 16 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x05, 0, 2, 1, { 0, 0, 0, 0 }, 757, -1, 5538, 1024, 17 },
    { LIST_END },
};

/* clang-format off */
/* 0x800FFC4C */
GroupSpawn g_abandonedMineSpawnGroup3[8] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x08, 0, 1, 0, { 0, 0, 1, 1 }, 5120, -1, -4096, 2048, 24 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x08, 0, 1, 0, { 0, 0, 1, 1 }, 5120, -1, 4096, 0, 25 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x08, 0, 1, 0, { 0, 0, 1, 1 }, -2048, -1, -4096, 3072, 26 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x08, 0, 1, 0, { 0, 0, 1, 1 }, -2048, -1, 4096, 3072, 27 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, SPAWN_TURNS_WHEN_MIRRORED, SPAWN_ACTOR, 0x02, 0x05, 0, 3, 1, { 0, 2, 0, 0 }, -5120, -1, 0, 3072, 28 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, SPAWN_TURNS_WHEN_MIRRORED, SPAWN_ACTOR, 0x02, 0x05, 0, 3, 1, { 0, 2, 0, 0 }, -4608, -1, 0, 3072, 29 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, SPAWN_TURNS_WHEN_MIRRORED, SPAWN_ACTOR, 0x02, 0x05, 0, 3, 1, { 0, 2, 0, 0 }, -4096, -1, 0, 3072, 30 },
    { LIST_END },
};
/* clang-format on */

/* clang-format off */
/* 0x800FFD0C */
GroupSpawn g_abandonedMineSpawnGroup4[8] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x08, 0, 1, 0, { 0, 0, 1, 1 }, 5120, -1, -4096, 1024, 24 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x08, 0, 1, 0, { 0, 0, 1, 1 }, 5120, -1, 4096, 1024, 25 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x08, 0, 1, 0, { 0, 0, 1, 1 }, -2048, -1, -4096, 2048, 26 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x08, 0, 1, 0, { 0, 0, 1, 1 }, -2048, -1, 4096, 0, 27 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, SPAWN_TURNS_WHEN_MIRRORED, SPAWN_ACTOR, 0x02, 0x05, 0, 3, 1, { 0, 2, 0, 0 }, -4608, -1, 0, 1024, 28 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, SPAWN_TURNS_WHEN_MIRRORED, SPAWN_ACTOR, 0x02, 0x05, 0, 3, 1, { 0, 2, 0, 0 }, -4096, -1, 0, 1024, 29 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, SPAWN_TURNS_WHEN_MIRRORED, SPAWN_ACTOR, 0x02, 0x05, 0, 3, 1, { 0, 2, 0, 0 }, -3584, -1, 0, 1024, 30 },
    { LIST_END },
};
/* clang-format on */

/* 0x800FFDCC */
GroupSpawn g_abandonedMineSpawnGroup5[2] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x05, 0, 2, 1, { 0, 0, 0, 0 }, -324, -1, -1172, 2048, 32 },
    { LIST_END },
};

/* 0x800FFDFC */
GroupSpawn g_abandonedMineSpawnGroup6[1] = {
    { LIST_END },
};

/* 0x800FFE14 */
GroupSpawn g_abandonedMineSpawnGroup7[4] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x05, 0, 4, 1, { 0, 0, 0, 0 }, 512, -608, 0, 1024, 64 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x05, 0, 4, 1, { 0, 0, 0, 0 }, 512, -584, -256, 1024, 65 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x05, 0, 4, 1, { 0, 0, 0, 0 }, 512, -592, 256, 1024, 65 },
    { LIST_END },
};

/* 0x800FFE74 */
GroupSpawn g_abandonedMineSpawnGroup8[4] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x05, 0, 4, 1, { 0, 0, 0, 0 }, 0, -1, 0, 3072, 64 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x05, 0, 4, 1, { 0, 0, 0, 0 }, 0, -1, -256, 3072, 65 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x05, 0, 4, 1, { 0, 0, 0, 0 }, 0, -1, 256, 3072, 65 },
    { LIST_END },
};

/* 0x801003C4 */
AreaCamera g_abandonedMineAreaCameras[13] = {
    { 0, 0, 160, 192, 2048, 80, 0 }, { 0, 0, 160, 192, 2048, 80, 0 }, { 0, 0, 160, 192, 2048, 80, 0 },
    { 0, 0, 160, 192, 2048, 80, 0 }, { 0, 0, 160, 192, 2048, 80, 0 }, { 0, 0, 160, 192, 2048, 80, 0 },
    { 0, 0, 160, 192, 2048, 80, 0 }, { 0, 0, 160, 192, 2048, 80, 0 }, { 0, 0, 160, 192, 2048, 80, 0 },
    { 0, 0, 160, 192, 2048, 80, 0 }, { 0, 0, 160, 192, 2048, 80, 0 }, { 0, 0, 160, 192, 2048, 80, 0 },
    { 0, 0, 160, 192, 2048, 80, 0 },
};

/* 0x80100460 */
MapTileTextures g_abandonedMineMapTileTextures = {
    { { 0, 0, 31, 0 }, { 0, 0, 31, 0 }, { 0, 0, 31, 0 }, { 0, 0, 31, 0 }, { 0, 0, 31, 0 }, { 0, 0, 31, 0 },
      { 0, 0, 31, 0 }, { 0, 0, 31, 0 }, { 0, 0, 31, 0 }, { 0, 0, 31, 0 }, { 0, 0, 31, 0 }, { 0, 0, 31, 0 },
      { 0, 0, 31, 0 }, { 0, 0, 31, 0 }, { 0, 0, 31, 0 }, { 0, 0, 31, 0 }, { 0, 0, 31, 0 }, { 0, 0, 31, 0 },
      { 0, 0, 31, 0 }, { 0, 0, 31, 0 }, { 0, 0, 31, 0 }, { 0, 0, 31, 0 }, { 0, 0, 31, 0 }, { 0, 0, 31, 0 },
      { 0, 0, 31, 0 }, { 0, 0, 31, 0 }, { 0, 0, 31, 0 }, { 0, 0, 31, 0 }, { 0, 0, 31, 0 }, { 0, 0, 31, 0 },
      { 0, 0, 31, 0 }, { 0, 0, 31, 0 } },
    { { 0, 0, 0, 0 }, { 0, 0, 0, 0 }, { 0, 0, 0, 0 }, { 0, 0, 0, 0 }, { 0, 0, 0, 0 }, { 0, 0, 0, 0 }, { 0, 0, 0, 0 },
      { 0, 0, 0, 0 }, { 0, 0, 0, 0 }, { 0, 0, 0, 0 }, { 0, 0, 0, 0 }, { 0, 0, 0, 0 }, { 0, 0, 0, 0 }, { 0, 0, 0, 0 },
      { 0, 0, 0, 0 }, { 0, 0, 0, 0 }, { 0, 0, 0, 0 }, { 0, 0, 0, 0 }, { 0, 0, 0, 0 }, { 0, 0, 0, 0 }, { 0, 0, 0, 0 },
      { 0, 0, 0, 0 }, { 0, 0, 0, 0 }, { 0, 0, 0, 0 }, { 0, 0, 0, 0 }, { 0, 0, 0, 0 }, { 0, 0, 0, 0 }, { 0, 0, 0, 0 },
      { 0, 0, 0, 0 }, { 0, 0, 0, 0 }, { 0, 0, 0, 0 }, { 0, 0, 0, 0 } }
};

/* 0x80100560 */
uint32_t g_abandonedMineAreaFogLevels[32] = {
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
};

/* clang-format off */
/* 0x801005E0 */
MapRenderSettings g_abandonedMineAreaDrawSettings[13] = {
    { { 0x00, 0x00, 0x00 }, 0, 1280, 4, 1, { 1536, 1024, 512 }, 80, { 3584, 1792, 896 }, 0, 1, 0, 0, 1024, 1024, 1280, 384 },
    { { 0x00, 0x00, 0x00 }, 0, 1280, 4, 1, { 1536, 1024, 512 }, 80, { 3584, 1792, 896 }, 0, 1, 0, 0, 1024, 1024, 1280, 384 },
    { { 0x00, 0x00, 0x00 }, 0, 1280, 4, 1, { 1536, 1024, 512 }, 80, { 3584, 1792, 896 }, 0, 1, 0, 0, 1024, 1024, 1280, 384 },
    { { 0x00, 0x00, 0x00 }, 0, 1280, 4, 1, { 1536, 1024, 512 }, 80, { 3584, 1792, 896 }, 0, 1, 0, 0, 1024, 1024, 1280, 384 },
    { { 0x00, 0x00, 0x00 }, 0, 1280, 4, 1, { 1536, 1024, 512 }, 80, { 3584, 1792, 896 }, 0, 1, 0, 0, 1024, 1024, 1280, 384 },
    { { 0x00, 0x00, 0x00 }, 0, 1280, 4, 1, { 1536, 1024, 512 }, 80, { 3584, 1792, 896 }, 0, 1, 0, 0, 1024, 1024, 1280, 384 },
    { { 0x00, 0x00, 0x00 }, 0, 1280, 4, 1, { 1536, 1024, 512 }, 80, { 3584, 1792, 896 }, 0, 1, 0, 0, 1024, 1024, 1280, 384 },
    { { 0x00, 0x00, 0x00 }, 0, 1280, 4, 1, { 1536, 1024, 512 }, 80, { 3584, 1792, 896 }, 0, 1, 0, 0, 1024, 1024, 1280, 384 },
    { { 0x00, 0x00, 0x00 }, 0, 1280, 4, 1, { 1536, 1024, 512 }, 80, { 3584, 1792, 896 }, 0, 1, 0, 0, 1024, 1024, 1280, 384 },
    { { 0x00, 0x00, 0x00 }, 0, 1280, 4, 1, { 1536, 1024, 512 }, 80, { 3584, 1792, 896 }, 0, 1, 0, 0, 1024, 1024, 1280, 384 },
    { { 0x00, 0x00, 0x00 }, 0, 1280, 4, 1, { 1536, 1024, 512 }, 80, { 3584, 1792, 896 }, 0, 1, 0, 0, 1024, 1024, 1280, 384 },
    { { 0x00, 0x00, 0x00 }, 0, 1280, 4, 1, { 1536, 1024, 512 }, 80, { 3584, 1792, 896 }, 0, 1, 0, 0, 1024, 1024, 1280, 384 },
    { { 0x00, 0x00, 0x00 }, 0, 1280, 4, 129, { 1536, 1024, 512 }, 80, { 3584, 1792, 896 }, 0, 1, 0, 0, 1024, 1024, 1280, 384 },
};
/* clang-format on */

/* 0x801007D4 */
AreaSignal g_abandonedMineAreaSignals[3] = {
    { 0x3150020, 0, 0 },
    { 0x4150020, 0, 0 },
    { 0xFFFF, 0, 0 },
};

/* clang-format off */
/* 0x801007EC */
EntitySpawn g_abandonedMineArea0StartEntities[2] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x60, 0, 0, 0, { 1, 0, 32, MESSAGE_ABANDONED_MINE_JUST_UP_AHEAD }, -2048, -1, 512, 3072 },
    { ENTITY_ACTIVE, 1, SPAWN_SMALL, 0x00, 0x1B, 0, 0, 0, { MESSAGE_ABANDONED_MINE_THIS_WAY, 0, 0, 0 }, 0, 0, 0, 0xFFFF },
};
/* clang-format on */

/* clang-format off */
/* 0x80100814 */
EntitySpawn g_abandonedMineArea1FirstVisitEntity[1] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x60, 0, 0, 0, { 2, 0, 32, MESSAGE_ABANDONED_MINE_JUST_UP_AHEAD }, -4000, -1, -1376, 2048 },
};
/* clang-format on */

/* clang-format off */
/* 0x80100828 */
EntitySpawn g_abandonedMineArea1ReturnEntity[1] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 1, SPAWN_ACTOR, 0x02, 0x60, 0, 0, 0, { 0, 0, 1, MESSAGE_ABANDONED_MINE_HOW_WAS_IT }, 4783, -1, 80, 656 },
};
/* clang-format on */

/* clang-format off */
/* 0x8010083C */
EntitySpawn g_abandonedMineArea1LaterEntity[1] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 2, SPAWN_ACTOR, 0x02, 0x60, 0, 0, 0, { 0, 0, 0, MESSAGE_ABANDONED_MINE_HOW_WAS_IT }, 4783, -1, 80, 3072 },
};
/* clang-format on */

/* clang-format off */
/* 0x80100850 */
EntitySpawn g_abandonedMineArea11Entities[3] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x00, 0x6F, 0, 0, 0, { 0, 32, 16, MESSAGE_ABANDONED_MINE_BIG_REFRACTOR_BEHIND_BARRIER }, 0, -288, 0, 0 },
    { ENTITY_ACTIVE, 1, SPAWN_UNIT, 0x08, 0x13, 0, 0, 0, { 115, 0, 66, 3 }, -4, -160, 0, 0 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 2, SPAWN_ACTOR, 0x02, 0x55, 0, 0, 0, { 0, 2, 0, MESSAGE_ABANDONED_MINE_BLEEDING_BADLY }, -560, -1, 1376, 0 },
};
/* clang-format on */

/* 0x80100BD0 */
const TreasureChestContents g_treasureChestContents0[76] = {
    { 0x3E4, MESSAGE_MANDA_RUINS_A_FOUND_BLUE_CARD_KEY, 5 << 24 },
    { 0x280, MESSAGE_MANDA_RUINS_C_FOUND_NORMAL_HELMET, 6 << 24 | 0x3B9 },
    { 0x281, MESSAGE_MANDA_RUINS_C_FOUND_RUSTED_MINE, 6 << 24 | 0x41B },
    { 0x3EF, MESSAGE_CALINCA_RUINS_A_FOUND_BLUE_BARRIER_KEY, 5 << 24 },
    { 0x3F0, MESSAGE_CALINCA_RUINS_B_FOUND_RED_BARRIER_KEY, 5 << 24 },
    { 0x2B1, MESSAGE_ABANDONED_MINE_FOUND_100_ZENNY, 2 << 24 },
    { 0x2B2, MESSAGE_ABANDONED_MINE_FOUND_300_ZENNY, 2 << 24 },
    { 0x2B3, MESSAGE_ABANDONED_MINE_FOUND_OLD_HOVERJETS, 6 << 24 | 0x40A },
    { 0, 0, 2 << 24 },
    { 0, 0, 2 << 24 },
    { 0x386, 0x1C, 1 << 24 | 0x06 },
    { 0x3B2, MESSAGE_TUTORIAL_FOUND_ACCESSORY_PACK_ALPHA, 3 << 24 },
    { 0x2C6, MESSAGE_SAUL_KADA_RUINS_B_FOUND_AUTOFIRE_UNIT_OMEGA, 3 << 24 | 0x3AA },
    { 0x2C3, MESSAGE_SAUL_KADA_RUINS_B_FOUND_MECHANIC_NOTES_5, 6 << 24 | 0x42F },
    { 0x2C4, MESSAGE_SAUL_KADA_RUINS_C_FOUND_SOFT_BALL, 6 << 24 | 0x42A },
    { 0x2C0, MESSAGE_SAUL_KADA_RUINS_C_FOUND_30000_ZENNY, 2 << 24 },
    { 0x2C1, MESSAGE_SAUL_KADA_RUINS_C_FOUND_24000_ZENNY, 2 << 24 },
    { 0x2C5, MESSAGE_SAUL_KADA_RUINS_E_FOUND_MECHANIC_NOTES_4, 6 << 24 | 0x42C },
    { 0x2C2, MESSAGE_SAUL_KADA_RUINS_E_FOUND_15000_ZENNY, 2 << 24 },
    { 0, 0, 2 << 24 },
    { 0x2D0, MESSAGE_POKTE_CAVERNS_A_FOUND_BOMB_SCHEMATIC, 6 << 24 | 0x420 },
    { 0x2D1, MESSAGE_POKTE_CAVERNS_A_FOUND_MECHANIC_NOTES_2, 6 << 24 | 0x422 },
    { 0x2D2, MESSAGE_POKTE_CAVERNS_A_FOUND_2800_ZENNY, 2 << 24 },
    { 0x2D3, MESSAGE_POKTE_CAVERNS_A_FOUND_2500_ZENNY, 2 << 24 },
    { 0x2D4, MESSAGE_POKTE_CAVERNS_A_FOUND_4000_ZENNY, 2 << 24 },
    { 0x282, MESSAGE_MANDA_RUINS_B_FOUND_10000_ZENNY, 2 << 24 },
    { 0x283, MESSAGE_MANDA_RUINS_B_FOUND_5000_ZENNY, 2 << 24 },
    { 0x284, MESSAGE_MANDA_RUINS_B_FOUND_2000_ZENNY, 2 << 24 },
    { 0x285, MESSAGE_MANDA_RUINS_B_FOUND_8000_ZENNY, 2 << 24 },
    { 0x286, MESSAGE_MANDA_RUINS_B_FOUND_THICK_PIPE, 6 << 24 | 0x421 },
    { 0x287, MESSAGE_MANDA_RUINS_B_FOUND_4000_ZENNY, 2 << 24 },
    { 0x288, MESSAGE_MANDA_RUINS_B_FOUND_2000_ZENNY_2, 2 << 24 },
    { 0x289, MESSAGE_MANDA_RUINS_B_FOUND_6000_ZENNY, 2 << 24 },
    { 0x2D6, MESSAGE_GUILD_RUINS_FOUND_6000_ZENNY, 2 << 24 },
    { 0x2D7, MESSAGE_GUILD_RUINS_FOUND_12000_ZENNY, 2 << 24 },
    { 0x2C8, MESSAGE_KIMOTOMA_CAVERNS_FOUND_18000_ZENNY, 2 << 24 },
    { 0x2C9, MESSAGE_KIMOTOMA_CAVERNS_FOUND_MECHANIC_NOTES_6, 6 << 24 | 0x434 },
    { 0x2CA, MESSAGE_KIMOTOMA_CAVERNS_FOUND_15000_ZENNY, 2 << 24 },
    { 0x2A0, MESSAGE_NINO_RUINS_B_FOUND_2500_ZENNY, 2 << 24 },
    { 0x2A1, MESSAGE_NINO_RUINS_B_FOUND_5000_ZENNY, 2 << 24 },
    { 0x2A2, MESSAGE_NINO_RUINS_B_FOUND_MECHANIC_NOTES_3, 6 << 24 | 0x427 },
    { 0x2A3, MESSAGE_NINO_RUINS_B_FOUND_12500_ZENNY, 2 << 24 },
    { 0x2A4, MESSAGE_NINO_RUINS_C_FOUND_POWER_BLASTER, 3 << 24 | 0x3A3 },
    { 0x2A5, MESSAGE_NINO_RUINS_C_FOUND_20000_ZENNY, 2 << 24 },
    { 0x2A6, MESSAGE_NINO_RUINS_D_FOUND_4000_ZENNY, 2 << 24 },
    { 0x2A7, MESSAGE_NINO_RUINS_D_FOUND_RANGE_BOOSTER_ALPHA, 3 << 24 | 0x39C },
    { 0x2A8, MESSAGE_NINO_RUINS_D_FOUND_SOWER, 6 << 24 | 0x426 },
    { 0x3EA, MESSAGE_NINO_RUINS_D_FOUND_ITEM, 5 << 24 },
    { 0x2A9, MESSAGE_NINO_RUINS_D_FOUND_20000_ZENNY, 2 << 24 },
    { 0x2E6, MESSAGE_KITO_CAVERNS_FOUND_RUSTY_BAZOOKA, 6 << 24 | 0x431 },
    { 0x2EA, MESSAGE_KITO_CAVERNS_FOUND_3000_ZENNY, 2 << 24 },
    { 0x2EB, MESSAGE_KITO_CAVERNS_FOUND_SNIPER_UNIT, 3 << 24 | 0x3A4 },
    { 0x2E9, MESSAGE_KITO_CAVERNS_FOUND_5000_ZENNY, 2 << 24 },
    { 0x290, MESSAGE_CALINCA_RUINS_A_FOUND_8000_ZENNY, 2 << 24 },
    { 0x291, MESSAGE_CALINCA_RUINS_A_FOUND_LASER_MANUAL, 6 << 24 | 0x425 },
    { 0x292, MESSAGE_CALINCA_RUINS_A_FOUND_30000_ZENNY, 2 << 24 },
    { 0x293, MESSAGE_CALINCA_RUINS_B_FOUND_10000_ZENNY, 2 << 24 },
    { 0x294, MESSAGE_CALINCA_RUINS_B_FOUND_SHIELD_GENERATOR, 6 << 24 | 0x42E },
    { 0x295, MESSAGE_CALINCA_RUINS_C_FOUND_50000_ZENNY, 2 << 24 },
    { 0x296, MESSAGE_CALINCA_RUINS_C_FOUND_TURBO_CHARGER_OMEGA, 6 << 24 | 0x39A },
    { 0x2F0, MESSAGE_DEFENSE_AREA_A_FOUND_40000_ZENNY, 2 << 24 },
    { 0x2F1, MESSAGE_DEFENSE_AREA_A_FOUND_ENERGIZER_PACK_OMEGA, 6 << 24 | 0x3B0 },
    { 0x2F2, MESSAGE_DEFENSE_AREA_A_FOUND_BOOSTER_PACK_OMEGA, 6 << 24 | 0x3AF },
    { 0x2F3, MESSAGE_DEFENSE_AREA_B_FOUND_SNIPER_UNIT_OMEGA, 6 << 24 | 0x3A9 },
    { 0x2F4, MESSAGE_DEFENSE_AREA_B_FOUND_10000_ZENNY, 6 << 24 | 0x3AE },
    { 0x2F5, MESSAGE_DEFENSE_AREA_B_FOUND_36000_ZENNY, 2 << 24 },
    { 0x2F6, MESSAGE_DEFENSE_AREA_B_FOUND_GIANT_REFRACTOR, 6 << 24 | 0x3E1 },
    { 0x8A, MESSAGE_CALINCA_TUNDRA_A_FOUND_SPIKE_CHIP, 6 << 24 | 0x40D },
    { 0x2F7, MESSAGE_ELYSIUM_FOUND_ITEM, 2 << 24 },
    { 0x2F8, MESSAGE_ELYSIUM_FOUND_60000_ZENNY, 6 << 24 | 0x3B2 },
    { 0x2B0, MESSAGE_ABANDONED_MINE_FOUND_BROKEN_MODEL_GUN, 6 << 24 | 0x417 },
    { 0x2B4, MESSAGE_ABANDONED_MINE_FOUND_500_ZENNY, 2 << 24 },
    { 0x2F9, MESSAGE_ELYSIUM_FOUND_GREEN_EYE, 6 << 24 | 0x424 },
    { 0x2FA, MESSAGE_MOTHER_ZONE_A_FOUND_100000_ZENNY, 2 << 24 },
    { 0x2FB, MESSAGE_MOTHER_ZONE_B_FOUND_150000_ZENNY, 2 << 24 },
    { 0x2FC, 0x11, 2 << 24 },
};

#if MML2_REGION_JP
/* 0x80100EB0 */
uint8_t g_abandonedMineMimicWakeSteps[8] = {
    0, 1, 2, 5, 6, 0, 71, 61,
};
#else
/* 0x80100EB0 */
uint8_t g_abandonedMineMimicWakeSteps[8] = {
    0, 1, 2, 5, 6, 128, 140, 29,
};
#endif

/* 0x801013E4 */
signed char g_areaTransitionSceneDirections[8] = {
    -1, 0, 1, 0, -1, 0, 0, 0,
};

/* 0x80101454 */
SceneWord g_eventScene14CameraScript0[10] = {
    SCENE_AT_FRAME(0),
    SCENE_FOCUS_ON_PLAYER(0, -112, 0),
    SCENE_CAMERA_ANGLE(0, 160, 288),
    SCENE_END,
};

/* 0x8010147C */
SceneWord g_eventScene14CameraScript1[10] = {
    SCENE_AT_FRAME(0),
    SCENE_FOCUS_ON_PLAYER(0, -112, 0),
    SCENE_CAMERA_ANGLE(1024, 160, 288),
    SCENE_END,
};

/* 0x801014A4 */
SceneWord g_eventScene14CameraScript2[10] = {
    SCENE_AT_FRAME(0),
    SCENE_FOCUS_ON_PLAYER(0, -112, 0),
    SCENE_CAMERA_ANGLE(2048, 160, 288),
    SCENE_END,
};

/* 0x801014CC */
SceneWord g_eventScene14CameraScript3[10] = {
    SCENE_AT_FRAME(0),
    SCENE_FOCUS_ON_PLAYER(0, -112, 0),
    SCENE_CAMERA_ANGLE(3072, 160, 288),
    SCENE_END,
};

/* clang-format off */
/* 0x801015C8 */
EntitySpawn g_abandonedMineEvent50Entities[2] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 1, SPAWN_MODEL, 0x08, 0x19, 0, 0, 0, { MESSAGE_ABANDONED_MINE_GO_TO_FLOOR_B2_ASK, 1, 0, MESSAGE_DOOR_LOCKED }, 5120, 0, 0, 1024 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 2, SPAWN_ACTOR, 0x02, 0x60, 0, 0, 0, { 0, 0, 0, MESSAGE_ABANDONED_MINE_HOW_WAS_IT }, 4783, -1, 80, 656 },
};
/* clang-format on */

/* 0x8010180C */
EntitySpawn g_abandonedMineEvent52Entity[1] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x07, 0, 0, 0, { 0, 0, 0, 0 }, 1536, 0, 0, 1024 },
};

/* clang-format off */
/* 0x80101924 */
EntitySpawn g_abandonedMineEvent54Slot0Spawn[1] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x55, 1, 0, 0, { 0, 2, 0, MESSAGE_ABANDONED_MINE_BLEEDING_BADLY }, -560, -1, 1376, 0 },
};
/* clang-format on */

/* clang-format off */
/* 0x80101938 */
EntitySpawn g_abandonedMineEvent54Slot1Spawn[1] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 1, SPAWN_ACTOR, 0x02, 0x60, 1, 0, 0, { 0, 0, 0, MESSAGE_ABANDONED_MINE_HOW_WAS_IT }, -608, -1, 1336, 3384 },
};
/* clang-format on */

/* The tables a load of their file puts back */
const FileTable g_fileTables_stage_abandoned_mine_data[] = {
    {"DAT/ST0BT.BIN", (void *)&g_eventScene14CameraScript0, sizeof(g_eventScene14CameraScript0)},
    {"DAT/ST0BT.BIN", (void *)&g_eventScene14CameraScript1, sizeof(g_eventScene14CameraScript1)},
    {"DAT/ST0BT.BIN", (void *)&g_eventScene14CameraScript2, sizeof(g_eventScene14CameraScript2)},
    {"DAT/ST0BT.BIN", (void *)&g_eventScene14CameraScript3, sizeof(g_eventScene14CameraScript3)},
    {"DAT/ST0FT.BIN", (void *)&g_abandonedMineMimicWakeSteps, sizeof(g_abandonedMineMimicWakeSteps)},
    {"DAT/ST0FT.BIN", (void *)&g_abandonedMineStageAreaEvents, sizeof(g_abandonedMineStageAreaEvents)},
    {"DAT/ST0FT.BIN", (void *)&g_areaTransitionSceneDirections, sizeof(g_areaTransitionSceneDirections)},
    {"DAT/ST0FT.BIN", (void *)&g_eventScene14CameraScript0, sizeof(g_eventScene14CameraScript0)},
    {"DAT/ST0FT.BIN", (void *)&g_eventScene14CameraScript1, sizeof(g_eventScene14CameraScript1)},
    {"DAT/ST0FT.BIN", (void *)&g_eventScene14CameraScript2, sizeof(g_eventScene14CameraScript2)},
    {"DAT/ST0FT.BIN", (void *)&g_eventScene14CameraScript3, sizeof(g_eventScene14CameraScript3)},
    {"DAT/ST12T.BIN", (void *)&g_areaTransitionSceneDirections, sizeof(g_areaTransitionSceneDirections)},
    {"DAT/ST12T.BIN", (void *)&g_eventScene14CameraScript0, sizeof(g_eventScene14CameraScript0)},
    {"DAT/ST12T.BIN", (void *)&g_eventScene14CameraScript1, sizeof(g_eventScene14CameraScript1)},
    {"DAT/ST12T.BIN", (void *)&g_eventScene14CameraScript2, sizeof(g_eventScene14CameraScript2)},
    {"DAT/ST12T.BIN", (void *)&g_eventScene14CameraScript3, sizeof(g_eventScene14CameraScript3)},
    {"DAT/ST13T.BIN", (void *)&g_areaTransitionSceneDirections, sizeof(g_areaTransitionSceneDirections)},
    {"DAT/ST13T.BIN", (void *)&g_eventScene14CameraScript0, sizeof(g_eventScene14CameraScript0)},
    {"DAT/ST13T.BIN", (void *)&g_eventScene14CameraScript1, sizeof(g_eventScene14CameraScript1)},
    {"DAT/ST13T.BIN", (void *)&g_eventScene14CameraScript2, sizeof(g_eventScene14CameraScript2)},
    {"DAT/ST13T.BIN", (void *)&g_eventScene14CameraScript3, sizeof(g_eventScene14CameraScript3)},
    {"DAT/ST14T.BIN", (void *)&g_areaTransitionSceneDirections, sizeof(g_areaTransitionSceneDirections)},
    {"DAT/ST14T.BIN", (void *)&g_eventScene14CameraScript0, sizeof(g_eventScene14CameraScript0)},
    {"DAT/ST14T.BIN", (void *)&g_eventScene14CameraScript1, sizeof(g_eventScene14CameraScript1)},
    {"DAT/ST14T.BIN", (void *)&g_eventScene14CameraScript2, sizeof(g_eventScene14CameraScript2)},
    {"DAT/ST14T.BIN", (void *)&g_eventScene14CameraScript3, sizeof(g_eventScene14CameraScript3)},
    {"DAT/ST26T.BIN", (void *)&g_areaTransitionSceneDirections, sizeof(g_areaTransitionSceneDirections)},
    {"DAT/ST26T.BIN", (void *)&g_eventScene14CameraScript0, sizeof(g_eventScene14CameraScript0)},
    {"DAT/ST26T.BIN", (void *)&g_eventScene14CameraScript1, sizeof(g_eventScene14CameraScript1)},
    {"DAT/ST26T.BIN", (void *)&g_eventScene14CameraScript2, sizeof(g_eventScene14CameraScript2)},
    {"DAT/ST26T.BIN", (void *)&g_eventScene14CameraScript3, sizeof(g_eventScene14CameraScript3)},
    {"DAT/ST27T.BIN", (void *)&g_areaTransitionSceneDirections, sizeof(g_areaTransitionSceneDirections)},
    {"DAT/ST27T.BIN", (void *)&g_eventScene14CameraScript0, sizeof(g_eventScene14CameraScript0)},
    {"DAT/ST27T.BIN", (void *)&g_eventScene14CameraScript1, sizeof(g_eventScene14CameraScript1)},
    {"DAT/ST27T.BIN", (void *)&g_eventScene14CameraScript2, sizeof(g_eventScene14CameraScript2)},
    {"DAT/ST27T.BIN", (void *)&g_eventScene14CameraScript3, sizeof(g_eventScene14CameraScript3)},
    {"DAT/ST28T.BIN", (void *)&g_areaTransitionSceneDirections, sizeof(g_areaTransitionSceneDirections)},
    {"DAT/ST2DT.BIN", (void *)&g_areaTransitionSceneDirections, sizeof(g_areaTransitionSceneDirections)},
    {"DAT/ST2DT.BIN", (void *)&g_eventScene14CameraScript0, sizeof(g_eventScene14CameraScript0)},
    {"DAT/ST2DT.BIN", (void *)&g_eventScene14CameraScript1, sizeof(g_eventScene14CameraScript1)},
    {"DAT/ST2DT.BIN", (void *)&g_eventScene14CameraScript2, sizeof(g_eventScene14CameraScript2)},
    {"DAT/ST2DT.BIN", (void *)&g_eventScene14CameraScript3, sizeof(g_eventScene14CameraScript3)},
    {"DAT/ST2ET.BIN", (void *)&g_areaTransitionSceneDirections, sizeof(g_areaTransitionSceneDirections)},
    {"DAT/ST2ET.BIN", (void *)&g_eventScene14CameraScript0, sizeof(g_eventScene14CameraScript0)},
    {"DAT/ST2ET.BIN", (void *)&g_eventScene14CameraScript1, sizeof(g_eventScene14CameraScript1)},
    {"DAT/ST2ET.BIN", (void *)&g_eventScene14CameraScript2, sizeof(g_eventScene14CameraScript2)},
    {"DAT/ST2ET.BIN", (void *)&g_eventScene14CameraScript3, sizeof(g_eventScene14CameraScript3)},
    {"DAT/ST2FT.BIN", (void *)&g_areaTransitionSceneDirections, sizeof(g_areaTransitionSceneDirections)},
    {"DAT/ST2FT.BIN", (void *)&g_eventScene14CameraScript0, sizeof(g_eventScene14CameraScript0)},
    {"DAT/ST2FT.BIN", (void *)&g_eventScene14CameraScript1, sizeof(g_eventScene14CameraScript1)},
    {"DAT/ST2FT.BIN", (void *)&g_eventScene14CameraScript2, sizeof(g_eventScene14CameraScript2)},
    {"DAT/ST2FT.BIN", (void *)&g_eventScene14CameraScript3, sizeof(g_eventScene14CameraScript3)},
    {"DAT/ST3001T.BIN", (void *)&g_areaTransitionSceneDirections, sizeof(g_areaTransitionSceneDirections)},
    {"DAT/ST30T.BIN", (void *)&g_areaTransitionSceneDirections, sizeof(g_areaTransitionSceneDirections)},
    {"DAT/ST31T.BIN", (void *)&g_areaTransitionSceneDirections, sizeof(g_areaTransitionSceneDirections)},
    {"DAT/ST3302T.BIN", (void *)&g_areaTransitionSceneDirections, sizeof(g_areaTransitionSceneDirections)},
    {"DAT/ST33T.BIN", (void *)&g_areaTransitionSceneDirections, sizeof(g_areaTransitionSceneDirections)},
    {"DAT/ST34T.BIN", (void *)&g_areaTransitionSceneDirections, sizeof(g_areaTransitionSceneDirections)},
    {"DAT/ST3501T.BIN", (void *)&g_areaTransitionSceneDirections, sizeof(g_areaTransitionSceneDirections)},
    {"DAT/ST3501T.BIN", (void *)&g_eventScene14CameraScript0, sizeof(g_eventScene14CameraScript0)},
    {"DAT/ST3501T.BIN", (void *)&g_eventScene14CameraScript1, sizeof(g_eventScene14CameraScript1)},
    {"DAT/ST3501T.BIN", (void *)&g_eventScene14CameraScript2, sizeof(g_eventScene14CameraScript2)},
    {"DAT/ST3501T.BIN", (void *)&g_eventScene14CameraScript3, sizeof(g_eventScene14CameraScript3)},
    {"DAT/ST35T.BIN", (void *)&g_areaTransitionSceneDirections, sizeof(g_areaTransitionSceneDirections)},
    {"DAT/ST35T.BIN", (void *)&g_eventScene14CameraScript0, sizeof(g_eventScene14CameraScript0)},
    {"DAT/ST35T.BIN", (void *)&g_eventScene14CameraScript1, sizeof(g_eventScene14CameraScript1)},
    {"DAT/ST35T.BIN", (void *)&g_eventScene14CameraScript2, sizeof(g_eventScene14CameraScript2)},
    {"DAT/ST35T.BIN", (void *)&g_eventScene14CameraScript3, sizeof(g_eventScene14CameraScript3)},
    {"DAT/ST36T.BIN", (void *)&g_areaTransitionSceneDirections, sizeof(g_areaTransitionSceneDirections)},
    {"DAT/ST36T.BIN", (void *)&g_eventScene14CameraScript0, sizeof(g_eventScene14CameraScript0)},
    {"DAT/ST36T.BIN", (void *)&g_eventScene14CameraScript1, sizeof(g_eventScene14CameraScript1)},
    {"DAT/ST36T.BIN", (void *)&g_eventScene14CameraScript2, sizeof(g_eventScene14CameraScript2)},
    {"DAT/ST36T.BIN", (void *)&g_eventScene14CameraScript3, sizeof(g_eventScene14CameraScript3)},
    {"DAT/ST37T.BIN", (void *)&g_areaTransitionSceneDirections, sizeof(g_areaTransitionSceneDirections)},
    {"DAT/ST37T.BIN", (void *)&g_eventScene14CameraScript0, sizeof(g_eventScene14CameraScript0)},
    {"DAT/ST37T.BIN", (void *)&g_eventScene14CameraScript1, sizeof(g_eventScene14CameraScript1)},
    {"DAT/ST37T.BIN", (void *)&g_eventScene14CameraScript2, sizeof(g_eventScene14CameraScript2)},
    {"DAT/ST37T.BIN", (void *)&g_eventScene14CameraScript3, sizeof(g_eventScene14CameraScript3)},
    {"DAT/ST38T.BIN", (void *)&g_areaTransitionSceneDirections, sizeof(g_areaTransitionSceneDirections)},
    {"DAT/ST38T.BIN", (void *)&g_eventScene14CameraScript0, sizeof(g_eventScene14CameraScript0)},
    {"DAT/ST38T.BIN", (void *)&g_eventScene14CameraScript1, sizeof(g_eventScene14CameraScript1)},
    {"DAT/ST38T.BIN", (void *)&g_eventScene14CameraScript2, sizeof(g_eventScene14CameraScript2)},
    {"DAT/ST38T.BIN", (void *)&g_eventScene14CameraScript3, sizeof(g_eventScene14CameraScript3)},
    {"DAT/ST3C01T.BIN", (void *)&g_eventScene14CameraScript0, sizeof(g_eventScene14CameraScript0)},
    {"DAT/ST3C01T.BIN", (void *)&g_eventScene14CameraScript1, sizeof(g_eventScene14CameraScript1)},
    {"DAT/ST3C01T.BIN", (void *)&g_eventScene14CameraScript2, sizeof(g_eventScene14CameraScript2)},
    {"DAT/ST3C01T.BIN", (void *)&g_eventScene14CameraScript3, sizeof(g_eventScene14CameraScript3)},
    {"DAT/ST3CT.BIN", (void *)&g_eventScene14CameraScript0, sizeof(g_eventScene14CameraScript0)},
    {"DAT/ST3CT.BIN", (void *)&g_eventScene14CameraScript1, sizeof(g_eventScene14CameraScript1)},
    {"DAT/ST3CT.BIN", (void *)&g_eventScene14CameraScript2, sizeof(g_eventScene14CameraScript2)},
    {"DAT/ST3CT.BIN", (void *)&g_eventScene14CameraScript3, sizeof(g_eventScene14CameraScript3)},
    {"DAT/ST40T.BIN", (void *)&g_eventScene14CameraScript0, sizeof(g_eventScene14CameraScript0)},
    {"DAT/ST40T.BIN", (void *)&g_eventScene14CameraScript1, sizeof(g_eventScene14CameraScript1)},
    {"DAT/ST40T.BIN", (void *)&g_eventScene14CameraScript2, sizeof(g_eventScene14CameraScript2)},
    {"DAT/ST40T.BIN", (void *)&g_eventScene14CameraScript3, sizeof(g_eventScene14CameraScript3)},
    {"DAT/ST41T.BIN", (void *)&g_areaTransitionSceneDirections, sizeof(g_areaTransitionSceneDirections)},
    {"DAT/ST41T.BIN", (void *)&g_eventScene14CameraScript0, sizeof(g_eventScene14CameraScript0)},
    {"DAT/ST41T.BIN", (void *)&g_eventScene14CameraScript1, sizeof(g_eventScene14CameraScript1)},
    {"DAT/ST41T.BIN", (void *)&g_eventScene14CameraScript2, sizeof(g_eventScene14CameraScript2)},
    {"DAT/ST41T.BIN", (void *)&g_eventScene14CameraScript3, sizeof(g_eventScene14CameraScript3)},
    {"DAT/ST42T.BIN", (void *)&g_areaTransitionSceneDirections, sizeof(g_areaTransitionSceneDirections)},
    {"DAT/ST42T.BIN", (void *)&g_eventScene14CameraScript0, sizeof(g_eventScene14CameraScript0)},
    {"DAT/ST42T.BIN", (void *)&g_eventScene14CameraScript1, sizeof(g_eventScene14CameraScript1)},
    {"DAT/ST42T.BIN", (void *)&g_eventScene14CameraScript2, sizeof(g_eventScene14CameraScript2)},
    {"DAT/ST42T.BIN", (void *)&g_eventScene14CameraScript3, sizeof(g_eventScene14CameraScript3)},
    {"DAT/ST43T.BIN", (void *)&g_areaTransitionSceneDirections, sizeof(g_areaTransitionSceneDirections)},
    {"DAT/ST43T.BIN", (void *)&g_eventScene14CameraScript0, sizeof(g_eventScene14CameraScript0)},
    {"DAT/ST43T.BIN", (void *)&g_eventScene14CameraScript1, sizeof(g_eventScene14CameraScript1)},
    {"DAT/ST43T.BIN", (void *)&g_eventScene14CameraScript2, sizeof(g_eventScene14CameraScript2)},
    {"DAT/ST43T.BIN", (void *)&g_eventScene14CameraScript3, sizeof(g_eventScene14CameraScript3)},
    {"DAT/ST44T.BIN", (void *)&g_areaTransitionSceneDirections, sizeof(g_areaTransitionSceneDirections)},
    {"DAT/ST44T.BIN", (void *)&g_eventScene14CameraScript0, sizeof(g_eventScene14CameraScript0)},
    {"DAT/ST44T.BIN", (void *)&g_eventScene14CameraScript1, sizeof(g_eventScene14CameraScript1)},
    {"DAT/ST44T.BIN", (void *)&g_eventScene14CameraScript2, sizeof(g_eventScene14CameraScript2)},
    {"DAT/ST44T.BIN", (void *)&g_eventScene14CameraScript3, sizeof(g_eventScene14CameraScript3)},
    {"DAT/ST45T.BIN", (void *)&g_areaTransitionSceneDirections, sizeof(g_areaTransitionSceneDirections)},
    {"DAT/ST45T.BIN", (void *)&g_eventScene14CameraScript0, sizeof(g_eventScene14CameraScript0)},
    {"DAT/ST45T.BIN", (void *)&g_eventScene14CameraScript1, sizeof(g_eventScene14CameraScript1)},
    {"DAT/ST45T.BIN", (void *)&g_eventScene14CameraScript2, sizeof(g_eventScene14CameraScript2)},
    {"DAT/ST45T.BIN", (void *)&g_eventScene14CameraScript3, sizeof(g_eventScene14CameraScript3)},
    {"DAT/ST4AT.BIN", (void *)&g_areaTransitionSceneDirections, sizeof(g_areaTransitionSceneDirections)},
    {"DAT/ST4CT.BIN", (void *)&g_areaTransitionSceneDirections, sizeof(g_areaTransitionSceneDirections)},
    {"DAT/ST4CT.BIN", (void *)&g_eventScene14CameraScript0, sizeof(g_eventScene14CameraScript0)},
    {"DAT/ST4CT.BIN", (void *)&g_eventScene14CameraScript1, sizeof(g_eventScene14CameraScript1)},
    {"DAT/ST4CT.BIN", (void *)&g_eventScene14CameraScript2, sizeof(g_eventScene14CameraScript2)},
    {"DAT/ST4CT.BIN", (void *)&g_eventScene14CameraScript3, sizeof(g_eventScene14CameraScript3)},
    {"DAT/ST4DT.BIN", (void *)&g_areaTransitionSceneDirections, sizeof(g_areaTransitionSceneDirections)},
    {"DAT/ST4DT.BIN", (void *)&g_eventScene14CameraScript0, sizeof(g_eventScene14CameraScript0)},
    {"DAT/ST4DT.BIN", (void *)&g_eventScene14CameraScript1, sizeof(g_eventScene14CameraScript1)},
    {"DAT/ST4DT.BIN", (void *)&g_eventScene14CameraScript2, sizeof(g_eventScene14CameraScript2)},
    {"DAT/ST4DT.BIN", (void *)&g_eventScene14CameraScript3, sizeof(g_eventScene14CameraScript3)},
    {"DAT/ST4ET.BIN", (void *)&g_areaTransitionSceneDirections, sizeof(g_areaTransitionSceneDirections)},
    {"DAT/ST4ET.BIN", (void *)&g_eventScene14CameraScript0, sizeof(g_eventScene14CameraScript0)},
    {"DAT/ST4ET.BIN", (void *)&g_eventScene14CameraScript1, sizeof(g_eventScene14CameraScript1)},
    {"DAT/ST4ET.BIN", (void *)&g_eventScene14CameraScript2, sizeof(g_eventScene14CameraScript2)},
    {"DAT/ST4ET.BIN", (void *)&g_eventScene14CameraScript3, sizeof(g_eventScene14CameraScript3)},
    {"DAT/ST4FT.BIN", (void *)&g_areaTransitionSceneDirections, sizeof(g_areaTransitionSceneDirections)},
    {"DAT/ST4FT.BIN", (void *)&g_eventScene14CameraScript0, sizeof(g_eventScene14CameraScript0)},
    {"DAT/ST4FT.BIN", (void *)&g_eventScene14CameraScript1, sizeof(g_eventScene14CameraScript1)},
    {"DAT/ST4FT.BIN", (void *)&g_eventScene14CameraScript2, sizeof(g_eventScene14CameraScript2)},
    {"DAT/ST4FT.BIN", (void *)&g_eventScene14CameraScript3, sizeof(g_eventScene14CameraScript3)},
    {"DAT/ST50T.BIN", (void *)&g_areaTransitionSceneDirections, sizeof(g_areaTransitionSceneDirections)},
    {"DAT/ST50T.BIN", (void *)&g_eventScene14CameraScript0, sizeof(g_eventScene14CameraScript0)},
    {"DAT/ST50T.BIN", (void *)&g_eventScene14CameraScript1, sizeof(g_eventScene14CameraScript1)},
    {"DAT/ST50T.BIN", (void *)&g_eventScene14CameraScript2, sizeof(g_eventScene14CameraScript2)},
    {"DAT/ST50T.BIN", (void *)&g_eventScene14CameraScript3, sizeof(g_eventScene14CameraScript3)},
    {"DAT/ST51T.BIN", (void *)&g_areaTransitionSceneDirections, sizeof(g_areaTransitionSceneDirections)},
    {"DAT/ST51T.BIN", (void *)&g_eventScene14CameraScript0, sizeof(g_eventScene14CameraScript0)},
    {"DAT/ST51T.BIN", (void *)&g_eventScene14CameraScript1, sizeof(g_eventScene14CameraScript1)},
    {"DAT/ST51T.BIN", (void *)&g_eventScene14CameraScript2, sizeof(g_eventScene14CameraScript2)},
    {"DAT/ST51T.BIN", (void *)&g_eventScene14CameraScript3, sizeof(g_eventScene14CameraScript3)},
    {"DAT/ST55T.BIN", (void *)&g_areaTransitionSceneDirections, sizeof(g_areaTransitionSceneDirections)},
    {"DAT/ST56T.BIN", (void *)&g_eventScene14CameraScript0, sizeof(g_eventScene14CameraScript0)},
    {"DAT/ST56T.BIN", (void *)&g_eventScene14CameraScript1, sizeof(g_eventScene14CameraScript1)},
    {"DAT/ST56T.BIN", (void *)&g_eventScene14CameraScript2, sizeof(g_eventScene14CameraScript2)},
    {"DAT/ST56T.BIN", (void *)&g_eventScene14CameraScript3, sizeof(g_eventScene14CameraScript3)},
    {"DAT/ST58T.BIN", (void *)&g_areaTransitionSceneDirections, sizeof(g_areaTransitionSceneDirections)},
    {"DAT/ST58T.BIN", (void *)&g_eventScene14CameraScript0, sizeof(g_eventScene14CameraScript0)},
    {"DAT/ST58T.BIN", (void *)&g_eventScene14CameraScript1, sizeof(g_eventScene14CameraScript1)},
    {"DAT/ST58T.BIN", (void *)&g_eventScene14CameraScript2, sizeof(g_eventScene14CameraScript2)},
    {"DAT/ST58T.BIN", (void *)&g_eventScene14CameraScript3, sizeof(g_eventScene14CameraScript3)},
    {0},
};
