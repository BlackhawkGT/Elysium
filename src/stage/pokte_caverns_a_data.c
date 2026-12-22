#include "area_camera.h"
#include "area_signal.h"
#include "background_layer_data.h"
#include "callback_adapters.h"
#include "callbacks.h"
#include "entity.h"
#include "entity_pool_updates.h"
#include "entity_spawn.h"
#include "flag_names.h"
#include "game_functions.h"
#include "game_globals.h"
#include "handler_tables.h"
#include "map_render_settings.h"
#include "map_rooms.h"
#include "message_ids.h"
#include "miitan_callbacks.h"
#include "player.h"
#include "pokte_caverns.h"
#include "saul_kada_group_triggers.h"
#include "scalar_types.h"
#include "scene_script.h"
#include "spawner_initializers.h"
#include "stage_tables.h"
#include "state_tables.h"
#include "treasure_chest_contents.h"

void UpdateGolbesh(Actor *self);
void UpdateFingerii(Actor *self);
void UpdateTreasureChest(Actor *self);
void UpdateTreasureChest_Tutorial(Actor *self);
void UpdateMimic(Actor *self);
void UpdateMimic_AbandonedMine(Actor *self);
void UpdateMirumijee(Actor *self);
void UpdateFrongel_Variant1(Actor *self);
void UpdateMiroc(Actor *self);
void UpdateBouncingDebris(Model *self);
void UpdateRuinsElevator(Model *self);
void UpdateFingeriiEnergyBall(SceneObject *self);
void UpdateFlameSpray(SceneObject *self);
void UpdateLobbedShot(SceneObject *self);
void UpdateGroundDebris(Unit *self);
void UpdateFingeriiChargeArcs(Unit *self);
void UpdateAttachedGlow(Unit *self);
void UpdateFingeriiEnergyRing(Unit *self);
void RunDoorScene6(EventScene *scene);
void RunEventScene14(EventScene *scene);

/* 0x800FF29C */
ActorFunc g_pokteCavernsAGolbeshSubtypes[] = {
    UpdateGolbesh,
};

/* 0x800FF2A0 */
ActorFunc g_pokteCavernsAFingeriiSubtypes[] = {
    UpdateFingerii,
};

/* 0x800FF2A4 */
ActorFunc g_pokteCavernsATreasureChestSubtypes[] = {
    UpdateTreasureChest,
    UpdateMimic,
};

/* 0x800FF2AC */
ActorFunc g_pokteCavernsAMirumijeeSubtypes[] = {
    UpdateMirumijee,
};

/* 0x800FF2B0 */
ActorFunc g_pokteCavernsAFrongelSubtypes[] = {
    UpdateFrongel_Variant1,
};

/* 0x800FF2B4 */
ActorFunc g_pokteCavernsAMirocSubtypes[] = {
    UpdateMiroc,
};

/* 0x800FF438 */
ModelFunc g_pokteCavernsAMiitanSubtypes[] = {
    UpdateMiitan,
};

/* 0x800FF43C */
ModelFunc g_pokteCavernsABouncingDebrisSubtypes[] = {
    UpdateBouncingDebris,
};

/* 0x800FF440 */
ModelFunc g_pokteCavernsARuinsElevatorSubtypes[] = {
    UpdateRuinsElevator,
};

/* 0x800FF4C4 */
SceneObjectFunc g_pokteCavernsAObjectTypes[] = {
    0, 0, 0, 0, UpdateFingeriiEnergyBall, UpdateFlameSpray, 0, UpdateLobbedShot, 0, 0, 0, 0, 0, 0, 0, 0,
};

/* 0x800FF504 */
UnitFunc g_pokteCavernsAUnitTypes[] = {
    0, UpdateGroundDebris,       0, 0, UpdateFingeriiChargeArcs, 0, UpdateAttachedGlow, 0, 0, 0, 0, 0,
    0, UpdateFingeriiEnergyRing, 0, 0,
};

/* 0x801008B4 */
EventSceneStepFunc g_pokteCavernsAEventScenes[] = {
    0, 0, 0, 0, 0, 0, RunDoorScene6, 0, 0, 0, 0, 0, 0, 0, RunEventScene14,
};

void PokteCavernsA_CheckEventSceneRequest(StageEventState *state);
void PokteCavernsA_CheckEventSceneRequest2(StageEventState *state);
void PokteCavernsA_CheckEventSceneRequest3(StageEventState *state);
void PokteCavernsA_CheckEventSceneRequest4(StageEventState *state);
void UpdatePokteCavernsA_Area4(StageEventState *state);
void PokteCavernsA_CheckEventSceneRequest5(StageEventState *state);
void PokteCavernsA_CheckEventSceneRequest6(StageEventState *state);
void PokteCavernsA_CheckEventSceneRequest7(StageEventState *state);
void PokteCavernsA_CheckEventSceneRequest8(StageEventState *state);
void PokteCavernsA_CheckEventSceneRequest9(StageEventState *state);

/* 0x80100C68 */
StageAreaUpdate g_pokteCavernsAAreaUpdates[] = {
    PokteCavernsA_CheckEventSceneRequest,
    PokteCavernsA_CheckEventSceneRequest2,
    PokteCavernsA_CheckEventSceneRequest3,
    PokteCavernsA_CheckEventSceneRequest4,
    UpdatePokteCavernsA_Area4,
    PokteCavernsA_CheckEventSceneRequest5,
    PokteCavernsA_CheckEventSceneRequest6,
    PokteCavernsA_CheckEventSceneRequest7,
    PokteCavernsA_CheckEventSceneRequest8,
    PokteCavernsA_CheckEventSceneRequest9,
};

/* 0x800FF2B8 */
ActorFunc *g_pokteCavernsAActorTypes[96] = {
    /* 0x00 */ 0,
    0,
    0,
    0,
    g_pokteCavernsAGolbeshSubtypes,
    0,
    0,
    0,
    /* 0x08 */ g_pokteCavernsAFingeriiSubtypes,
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
    g_pokteCavernsATreasureChestSubtypes,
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
    g_pokteCavernsAMirumijeeSubtypes,
    0,
    0,
    0,
    0,
    0,
    /* 0x30 */ 0,
    g_pokteCavernsAFrongelSubtypes,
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
    g_pokteCavernsAMirocSubtypes,
    0,
    /* 0x58 */ 0,
    0,
    0,
    0,
    0,
    0,
    0,
    0
};

/* 0x800FF444 */
ModelFunc *g_pokteCavernsAModelTypes[32] = {
    /* 0x00 */ 0,
    0,
    0,
    0,
    g_pokteCavernsAMiitanSubtypes,
    g_pokteCavernsABouncingDebrisSubtypes,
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
    g_pokteCavernsARuinsElevatorSubtypes,
    0,
    0,
    0,
    0,
    0,
    0
};

/* 0x8010055C */
SpawnTrigger g_pokteCavernsAArea0SpawnTriggers[1] = {
    { LIST_END },
};

/* 0x80100564 */
SpawnTrigger *g_pokteCavernsASpawnTriggers[10] = {
    g_pokteCavernsAArea0SpawnTriggers, g_pokteCavernsAArea0SpawnTriggers, g_pokteCavernsAArea0SpawnTriggers,
    g_pokteCavernsAArea0SpawnTriggers, g_pokteCavernsAArea0SpawnTriggers, g_pokteCavernsAArea0SpawnTriggers,
    g_pokteCavernsAArea0SpawnTriggers, g_pokteCavernsAArea0SpawnTriggers, g_pokteCavernsAArea0SpawnTriggers,
    g_pokteCavernsAArea0SpawnTriggers
};

extern GroupSpawn g_pokteCavernsALayout1SpawnGroup0[];
extern GroupSpawn g_pokteCavernsALayout1SpawnGroup1[];
extern GroupSpawn g_pokteCavernsALayout1SpawnGroup2[];
extern GroupSpawn g_pokteCavernsALayout1SpawnGroup3[];
extern GroupSpawn g_pokteCavernsALayout1SpawnGroup4[];
extern GroupSpawn g_pokteCavernsALayout1SpawnGroup5[];
extern GroupSpawn g_pokteCavernsALayout1SpawnGroup6[];
extern GroupSpawn g_pokteCavernsALayout1SpawnGroup7[];
extern GroupSpawn g_pokteCavernsALayout1SpawnGroup8[];
extern GroupSpawn g_pokteCavernsALayout2SpawnGroup0[];
extern GroupSpawn g_pokteCavernsALayout2SpawnGroup1[];
extern GroupSpawn g_pokteCavernsALayout2SpawnGroup2[];
extern GroupSpawn g_pokteCavernsALayout2SpawnGroup3[];
extern GroupSpawn g_pokteCavernsALayout2SpawnGroup4[];
extern GroupSpawn g_pokteCavernsALayout2SpawnGroup5[];
extern GroupSpawn g_pokteCavernsALayout2SpawnGroup6[];
extern GroupSpawn g_pokteCavernsALayout2SpawnGroup7[];
extern GroupSpawn g_pokteCavernsALayout2SpawnGroup8[];
extern GroupSpawn g_pokteCavernsASpawnGroup0[];
extern GroupSpawn g_pokteCavernsASpawnGroup1[];
extern GroupSpawn g_pokteCavernsASpawnGroup2[];
extern GroupSpawn g_pokteCavernsASpawnGroup3[];
extern GroupSpawn g_pokteCavernsASpawnGroup4[];
extern GroupSpawn g_pokteCavernsASpawnGroup5[];
extern GroupSpawn g_pokteCavernsASpawnGroup6[];
extern GroupSpawn g_pokteCavernsASpawnGroup7[];
extern GroupSpawn g_pokteCavernsASpawnGroup8[];

/* 0x800FFCC8 */
GroupSpawn *g_pokteCavernsALayout1SpawnGroups[9] = {
    g_pokteCavernsALayout1SpawnGroup0, g_pokteCavernsALayout1SpawnGroup1, g_pokteCavernsALayout1SpawnGroup2,
    g_pokteCavernsALayout1SpawnGroup3, g_pokteCavernsALayout1SpawnGroup4, g_pokteCavernsALayout1SpawnGroup5,
    g_pokteCavernsALayout1SpawnGroup6, g_pokteCavernsALayout1SpawnGroup7, g_pokteCavernsALayout1SpawnGroup8,
};

/* 0x8010013C */
GroupSpawn *g_pokteCavernsALayout2SpawnGroups[9] = {
    g_pokteCavernsALayout2SpawnGroup0, g_pokteCavernsALayout2SpawnGroup1, g_pokteCavernsALayout2SpawnGroup2,
    g_pokteCavernsALayout2SpawnGroup3, g_pokteCavernsALayout2SpawnGroup4, g_pokteCavernsALayout2SpawnGroup5,
    g_pokteCavernsALayout2SpawnGroup6, g_pokteCavernsALayout2SpawnGroup7, g_pokteCavernsALayout2SpawnGroup8,
};

/* 0x80100538 */
GroupSpawn *g_pokteCavernsASpawnGroups[9] = {
    g_pokteCavernsASpawnGroup0, g_pokteCavernsASpawnGroup1, g_pokteCavernsASpawnGroup2,
    g_pokteCavernsASpawnGroup3, g_pokteCavernsASpawnGroup4, g_pokteCavernsASpawnGroup5,
    g_pokteCavernsASpawnGroup6, g_pokteCavernsASpawnGroup7, g_pokteCavernsASpawnGroup8,
};

/* 0x8010058C */
AreaDoor g_pokteCavernsAArea0Doors[3] = {
    { 0x00, 0, 0, 0, MESSAGE_DOOR_LOCKED, 0x4E, 1, { 0, 0, 3008, 2048 }, { 0, 0, -1984, 2048 } },
    { 0x00, 0, 0, 0, MESSAGE_DOOR_LOCKED, 0x24, 0, { 0, 0, -3584, 0 }, { 256, 0, -7216, 2048 } },
    { LIST_END },
};

/* 0x801005D4 */
AreaDoor g_pokteCavernsAArea1Doors[4] = {
    { 0x00, 0, 0, 0, MESSAGE_DOOR_LOCKED, 0x4E, 0, { 0, 0, -1984, 0 }, { 0, 0, 3008, 0 } },
    { 0x00, 0, 0, 0, MESSAGE_DOOR_LOCKED, 0x4E, 7, { -4096, 0, 1984, 2048 }, { 2560, 0, -3008, 2048 } },
    { 0x00, 0, 0, 0, MESSAGE_DOOR_LOCKED, 0x4E, 2, { 4096, 0, 960, 2048 }, { -1024, 0, -3008, 2048 } },
    { LIST_END },
};

/* 0x80100634 */
AreaDoor g_pokteCavernsAArea2Doors[4] = {
    { 0x00, 0, 0, 0, MESSAGE_DOOR_LOCKED, 0x4E, 1, { -1024, 0, -3008, 0 }, { 4096, 0, 960, 0 } },
    { 0x00, 0, 0, 0, MESSAGE_DOOR_LOCKED, 0x4E, 4, { -2048, 0, 3008, 2048 }, { 512, 0, -4032, 2048 } },
    { 0x00, 0, 0, 0, MESSAGE_DOOR_LOCKED, 0x4E, 3, { 2048, 0, 3008, 2048 }, { -2048, 0, -960, 2048 } },
    { LIST_END },
};

/* 0x80100694 */
AreaDoor g_pokteCavernsAArea3Doors[2] = {
    { 0x00, 0, 0, 0, MESSAGE_DOOR_LOCKED, 0x4E, 2, { -2048, 0, -960, 0 }, { 2048, 0, 3008, 0 } },
    { LIST_END },
};

/* 0x801006C4 */
AreaDoor g_pokteCavernsAArea4Doors[3] = {
    { 0x00, 0, 0, 0, MESSAGE_DOOR_LOCKED, 0x4E, 2, { 512, 0, -4032, 0 }, { -2048, 0, 3008, 0 } },
    { 0x00, 0, 0, 0, MESSAGE_DOOR_LOCKED, 0x4E, 5, { -960, 0, 4608, 1024 }, { 3520, 0, 512, 1024 } },
    { LIST_END },
};

/* 0x8010070C */
AreaDoor g_pokteCavernsAArea5Doors[3] = {
    { 0x00, 0, 0, 0, MESSAGE_DOOR_LOCKED, 0x4E, 6, { -4096, 0, -960, 0 }, { 2048, 0, 2496, 0 } },
    { 0x00, 0, 0, 0, MESSAGE_DOOR_LOCKED, 0x4E, 4, { 3520, 0, 512, 3072 }, { -960, 0, 4608, 3072 } },
    { LIST_END },
};

/* 0x80100754 */
AreaDoor g_pokteCavernsAArea6Doors[3] = {
    { 0x00, 0, 0, 0, MESSAGE_DOOR_LOCKED, 0x4E, 7, { 2048, 0, -2496, 0 }, { -512, 0, 3008, 0 } },
    { 0x00, 0, 0, 0, MESSAGE_DOOR_LOCKED, 0x4E, 5, { 2048, 0, 2496, 2048 }, { -4096, 0, -960, 2048 } },
    { LIST_END },
};

/* 0x8010079C */
AreaDoor g_pokteCavernsAArea7Doors[4] = {
    { 0x00, 0, 0, 0, MESSAGE_DOOR_LOCKED, 0x4E, 1, { 2560, 0, -3008, 0 }, { -4096, 0, 1984, 0 } },
    { 0x00, 0, 0, 0, MESSAGE_DOOR_LOCKED, 0x4E, 8, { 4032, 0, -2560, 3072 }, { -448, 0, -4608, 3072 } },
    { 0x00, 0, 0, 0, MESSAGE_DOOR_LOCKED, 0x4E, 6, { -512, 0, 3008, 2048 }, { 2048, 0, -2496, 2048 } },
    { LIST_END },
};

/* 0x801007FC */
AreaDoor g_pokteCavernsAArea8Doors[3] = {
    { 0x00, 0, 0, 0, MESSAGE_DOOR_LOCKED, 0x4E, 7, { -448, 0, -4608, 1024 }, { 4032, 0, -2560, 1024 } },
    { 0x00, 0, 0, 0, MESSAGE_DOOR_LOCKED, 0x4E, 9, { 1024, 0, 4032, 2048 }, { 0, 0, -960, 2048 } },
    { LIST_END },
};

/* 0x80100844 */
AreaDoor g_pokteCavernsAArea9Doors[3] = {
    { 0x00, 0, 0, 0, MESSAGE_DOOR_LOCKED, 0x4E, 8, { 0, 0, -960, 0 }, { 1024, 0, 4032, 0 } },
    { 0x00, 0, 0, 0, MESSAGE_DOOR_LOCKED, 0x51, 0, { 0, 0, 1536, 2048 }, { 0, 0, 2560, 0 } },
    { LIST_END },
};

/* 0x8010088C */
AreaDoor *g_pokteCavernsAAreaDoors[10] = { g_pokteCavernsAArea0Doors, g_pokteCavernsAArea1Doors,
                                           g_pokteCavernsAArea2Doors, g_pokteCavernsAArea3Doors,
                                           g_pokteCavernsAArea4Doors, g_pokteCavernsAArea5Doors,
                                           g_pokteCavernsAArea6Doors, g_pokteCavernsAArea7Doors,
                                           g_pokteCavernsAArea8Doors, g_pokteCavernsAArea9Doors };

/* clang-format off */
/* 0x800FF5E0 */
EntitySpawn g_pokteCavernsAArea0Entities[4] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_PLAYER, 0x01, 0x00, 0, 0, 0, { 0, 0, 0, 0 }, 0, 0, -3328,    0 }, /* MegaMan */
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_MODEL,  0x00, 0x19, 0, 0, 0, { 1, 0, 0, 0 }, 0, 0, -3584, 2048 }, /* ruins elevator */
    { ENTITY_ACTIVE,                  0, SPAWN_SMALL,  0x00, 0x0A, 0, 0, 0, { 0, 0, 0, 0 }, 0, 0,     0,    0 }, /* spawner */
    { LIST_END },
};
/* clang-format on */

/* clang-format off */
/* 0x800FF630 */
EntitySpawn g_pokteCavernsAArea1Entities[3] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_PLAYER, 0x01, 0x00, 0, 0, 0, { 0, 0, 0, 0 }, 0, 0, -1808, 0 }, /* MegaMan */
    { ENTITY_ACTIVE,                  0, SPAWN_SMALL,  0x00, 0x0A, 0, 1, 0, { 0, 0, 0, 0 }, 0, 0,     0, 0 }, /* spawner */
    { LIST_END },
};
/* clang-format on */

/* clang-format off */
/* 0x800FF66C */
EntitySpawn g_pokteCavernsAArea2Entities[3] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_PLAYER, 0x01, 0x00, 0, 0, 0, { 0, 0, 0, 0 }, -1024, 0, -2816, 2048 }, /* MegaMan */
    { ENTITY_ACTIVE,                  0, SPAWN_SMALL,  0x00, 0x0A, 0, 2, 0, { 0, 0, 0, 0 },     0, 0,     0,    0 }, /* spawner */
    { LIST_END },
};
/* clang-format on */

/* clang-format off */
/* 0x800FF6A8 */
EntitySpawn g_pokteCavernsAArea3Entities[4] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_PLAYER, 0x01, 0x00, 0,  0, 0, { 0, 0, 0, 0 }, -2048, 0, -784,    0 }, /* MegaMan */
    { ENTITY_ACTIVE,                  0, SPAWN_SMALL,  0x00, 0x0A, 0,  3, 0, { 0, 0, 0, 0 },     0, 0,    0,    0 }, /* spawner */
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR,  0x00, 0x15, 0, 20, 0, { 0, 0, 0, 0 },  2560, 0,  512, 1024 }, /* treasure chest */
    { LIST_END },
};
/* clang-format on */

/* clang-format off */
/* 0x800FF6F8 */
EntitySpawn g_pokteCavernsAArea4Entities[3] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_PLAYER, 0x01, 0x00, 0, 0, 0, { 0, 0, 0, 0 }, 512, 0, -3840, 0 }, /* MegaMan */
    { ENTITY_ACTIVE,                  0, SPAWN_SMALL,  0x00, 0x0A, 0, 4, 0, { 0, 0, 0, 0 },   0, 0,     0, 0 }, /* spawner */
    { LIST_END },
};
/* clang-format on */

/* clang-format off */
/* 0x800FF734 */
EntitySpawn g_pokteCavernsAArea5Entities[4] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_PLAYER, 0x01, 0x00, 0,  0, 0, { 0, 0, 0, 0 },  3328, 0, 512,    0 }, /* MegaMan */
    { ENTITY_ACTIVE,                  0, SPAWN_SMALL,  0x00, 0x0A, 0,  5, 0, { 0, 0, 0, 0 },     0, 0,   0,    0 }, /* spawner */
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR,  0x02, 0x15, 0, 23, 0, { 0, 0, 0, 0 }, -1792, 0, 896, 3072 }, /* treasure chest */
    { LIST_END },
};
/* clang-format on */

/* clang-format off */
/* 0x800FF784 */
EntitySpawn g_pokteCavernsAArea6Entities[4] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_PLAYER, 0x01, 0x00, 0,  0, 0, { 0, 0, 0, 0 },  2048, -1,    0,    0 }, /* MegaMan */
    { ENTITY_ACTIVE,                  0, SPAWN_SMALL,  0x00, 0x0A, 0,  6, 0, { 0, 0, 0, 0 },     0,  0,    0,    0 }, /* spawner */
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR,  0x02, 0x15, 0, 21, 0, { 0, 0, 0, 0 }, -1024,  0, 1024, 3072 }, /* treasure chest */
    { LIST_END },
};
/* clang-format on */

/* clang-format off */
/* 0x800FF7D4 */
EntitySpawn g_pokteCavernsAArea7Entities[5] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_PLAYER, 0x01, 0x00, 0,  0, 0, { 0, 0, 0, 0 },  -512, -1,    0,    0 }, /* MegaMan */
    { ENTITY_ACTIVE,                  0, SPAWN_SMALL,  0x00, 0x0A, 0,  7, 0, { 0, 0, 0, 0 },     0,  0,    0,    0 }, /* spawner */
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR,  0x02, 0x15, 0, 24, 0, { 0, 0, 0, 0 },  4096,  0, 1536, 1024 }, /* treasure chest */
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR,  0x02, 0x15, 0, 22, 0, { 0, 0, 0, 0 }, -4096,  0,  512, 3072 }, /* treasure chest */
    { LIST_END },
};
/* clang-format on */

/* clang-format off */
/* 0x800FF838 */
EntitySpawn g_pokteCavernsAArea8Entities[3] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_PLAYER, 0x01, 0x00, 0, 0, 0, { 0, 0, 0, 0 }, 1024, -1, 0, 0 }, /* MegaMan */
    { ENTITY_ACTIVE,                  0, SPAWN_SMALL,  0x00, 0x0A, 0, 8, 0, { 0, 0, 0, 0 },    0,  0, 0, 0 }, /* spawner */
    { LIST_END },
};
/* clang-format on */

/* clang-format off */
/* 0x800FF874 */
EntitySpawn g_pokteCavernsAArea9Entities[3] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_PLAYER, 0x01, 0x00, 0, 0, 0, { 0, 0, 0, 0 }, 0, -1,    0, 0 }, /* MegaMan */
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_MODEL,  0x00, 0x19, 0, 0, 0, { 7, 1, 0, 0 }, 0,  0, 1536, 0 }, /* ruins elevator */
    { LIST_END },
};
/* clang-format on */

/* 0x800FF8B0 */
EntitySpawn *g_pokteCavernsAAreaEntities[10] = {
    g_pokteCavernsAArea0Entities, g_pokteCavernsAArea1Entities, g_pokteCavernsAArea2Entities,
    g_pokteCavernsAArea3Entities, g_pokteCavernsAArea4Entities, g_pokteCavernsAArea5Entities,
    g_pokteCavernsAArea6Entities, g_pokteCavernsAArea7Entities, g_pokteCavernsAArea8Entities,
    g_pokteCavernsAArea9Entities,
};

void UpdateSightCheck(SmallEntity *self);
void UpdateCrumbleDust(SmallEntity *self);
void UpdatePokteCavernsASpawner(SmallEntity *self);
void UpdateMirumijeeAmbushSpawner(SmallEntity *self);

/* 0x800FF544 */
SmallEntityFunc g_pokteCavernsASmallTypes[] = {
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    UpdateSightCheck,
    0,
    UpdateCrumbleDust,
    UpdatePokteCavernsASpawner,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    UpdateMirumijeeAmbushSpawner,
};

extern TreasureChestContents g_treasureChestContents0[];

/* 0x80101008 */
extern const TreasureChestContents *g_treasureChestContents[1];

void CrumbleDust_Variant0(SmallEntity *self);
void SpawnBrokenMapPieceAndDrawGrid(SmallEntity *self);

/* 0x801014BC */
extern SmallEntityFunc g_crumbleDustVariants[];

/* 0x800FF590 */
BackgroundLayerSettings **g_pokteCavernsABackgroundLayers[] = {
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
};

/* 0x800FF5B8 */
uint32_t *g_pokteCavernsABackdrops[] = {
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
};

/* clang-format off */
/* 0x800FF8D8 */
GroupSpawn g_pokteCavernsALayout1SpawnGroup0[2] = {
    { ENTITY_ACTIVE, 0, SPAWN_ACTOR, 0x02, 0x31, 0, 0, 0, { 0, 0, 0, 0 }, 0, 0, 1024, 0, 1 },
    { LIST_END },
};
/* clang-format on */

/* clang-format off */
/* 0x800FF908 */
GroupSpawn g_pokteCavernsALayout1SpawnGroup1[5] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x08, 0, 1, 0, { 0, 0, 0, 1 }, -512, 0, 1280,    0,  9 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x08, 0, 1, 0, { 0, 0, 0, 1 },    0, 0, 1280,    0, 10 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x08, 0, 1, 0, { 0, 0, 0, 1 },  512, 0, 1280,    0, 11 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x04, 0, 0, 2, { 0, 0, 0, 0 }, 2048, 0, -512, 1024, 12 },
    { LIST_END },
};
/* clang-format on */

/* clang-format off */
/* 0x800FF980 */
GroupSpawn g_pokteCavernsALayout1SpawnGroup2[5] = {
    { ENTITY_ACTIVE, 0, SPAWN_ACTOR, 0x02, 0x31, 0, 0, 0, { 0, 0, 0, 0 }, -1024, 0, -1280, 0, 17 },
    { ENTITY_ACTIVE, 0, SPAWN_ACTOR, 0x02, 0x31, 0, 0, 0, { 0, 0, 0, 0 }, -1792, 0, -1792, 0, 18 },
    { ENTITY_ACTIVE, 0, SPAWN_ACTOR, 0x02, 0x31, 0, 0, 0, { 0, 0, 0, 0 },  1856, 0,   512, 0, 19 },
    { ENTITY_ACTIVE, 0, SPAWN_ACTOR, 0x02, 0x31, 0, 0, 0, { 0, 0, 0, 0 },  2240, 0,   512, 0, 20 },
    { LIST_END },
};
/* clang-format on */

/* clang-format off */
/* 0x800FF9F8 */
GroupSpawn g_pokteCavernsALayout1SpawnGroup3[8] = {
    { ENTITY_ACTIVE,                  0, SPAWN_ACTOR, 0x02, 0x31, 0, 0, 0, { 0, 0, 0, 0 }, -2736,    0, -336,    0, 25 },
    { ENTITY_ACTIVE,                  0, SPAWN_ACTOR, 0x02, 0x31, 0, 0, 0, { 0, 0, 0, 0 }, -2416,    0, 1024,    0, 26 },
    { ENTITY_ACTIVE,                  0, SPAWN_ACTOR, 0x02, 0x31, 0, 0, 0, { 0, 0, 0, 0 }, -1536,    0, 1232,    0, 27 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x04, 0, 0, 2, { 0, 0, 0, 0 },  -768,    0,  256, 1024, 28 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x04, 0, 0, 2, { 0, 0, 0, 0 },  -768,    0,  768, 1024, 29 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_MODEL, 0x02, 0x04, 0, 0, 0, { 0, 0, 0, 0 },    16, -256,  544, 1024, 30 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_MODEL, 0x02, 0x04, 0, 0, 0, { 0, 0, 0, 0 },   304, -256,  672, 1024, 31 },
    { LIST_END },
};
/* clang-format on */

/* clang-format off */
/* 0x800FFAB8 */
GroupSpawn g_pokteCavernsALayout1SpawnGroup4[2] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x15, 1, 3, 0, { 0, 0, 0, 0 }, 512, 0, -2560, 0, 33 },
    { LIST_END },
};
/* clang-format on */

/* clang-format off */
/* 0x800FFAE8 */
GroupSpawn g_pokteCavernsALayout1SpawnGroup5[5] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x15, 1, 3, 0, { 0, 0, 0, 0 }, -1792, 0,  128, 3072, 41 },
    { ENTITY_ACTIVE,                  0, SPAWN_ACTOR, 0x02, 0x31, 0, 0, 0, { 0, 0, 0, 0 },  -768, 0, -384,    0, 42 },
    { ENTITY_ACTIVE,                  0, SPAWN_ACTOR, 0x02, 0x31, 0, 0, 0, { 0, 0, 0, 0 }, -2816, 0, -128,    0, 43 },
    { ENTITY_ACTIVE,                  0, SPAWN_ACTOR, 0x02, 0x31, 0, 0, 0, { 0, 0, 0, 0 }, -3072, 0,  976,    0, 44 },
    { LIST_END },
};
/* clang-format on */

/* clang-format off */
/* 0x800FFB60 */
GroupSpawn g_pokteCavernsALayout1SpawnGroup6[4] = {
    { ENTITY_ACTIVE,                  0, SPAWN_ACTOR, 0x02, 0x31, 0, 0, 0, { 0, 0, 0, 0 },  2240, 0, -1024, 2048, 49 },
    { ENTITY_ACTIVE,                  0, SPAWN_ACTOR, 0x02, 0x31, 0, 0, 0, { 0, 0, 0, 0 },  1856, 0, -1024, 2048, 50 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x15, 1, 4, 0, { 0, 0, 0, 0 }, -2048, 0, -1024, 3072, 51 },
    { LIST_END },
};
/* clang-format on */

/* clang-format off */
/* 0x800FFBC0 */
GroupSpawn g_pokteCavernsALayout1SpawnGroup7[7] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x15, 1, 4, 0, { 0, 0, 0, 0 }, -1536,    0, -2560, 3072, 57 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_MODEL, 0x02, 0x04, 0, 0, 0, { 0, 0, 0, 0 },  -512, -256,   512, 2048, 58 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_MODEL, 0x02, 0x04, 0, 0, 0, { 0, 0, 0, 0 },  -512, -256,  -256, 2048, 59 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_MODEL, 0x02, 0x04, 0, 0, 0, { 0, 0, 0, 0 },  -512, -256, -1280, 2048, 60 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x04, 0, 0, 2, { 0, 0, 0, 0 },  3072,    0, -2560, 1024, 61 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x04, 0, 0, 2, { 0, 0, 0, 0 },  -512,    0,  1536, 2048, 62 },
    { LIST_END },
};
/* clang-format on */

/* clang-format off */
/* 0x800FFC68 */
GroupSpawn g_pokteCavernsALayout1SpawnGroup8[4] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x08, 0, 0, 0, { 0, 0, 0, 1 }, 1024, 0,    0, 0, 65 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x08, 0, 0, 0, { 0, 0, 0, 1 }, 1024, 0, 1024, 0, 66 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x08, 0, 0, 0, { 0, 0, 0, 1 }, 1024, 0, 2048, 0, 67 },
    { LIST_END },
};
/* clang-format on */

/* clang-format off */
/* 0x800FFCEC */
GroupSpawn g_pokteCavernsALayout2SpawnGroup0[5] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x04, 0, 0, 2, { 0, 0, 0, 0 }, 0,    0, -1024, 0, 1 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_MODEL, 0x02, 0x04, 0, 0, 0, { 0, 0, 0, 0 }, 0, -256,  -512, 0, 2 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_MODEL, 0x02, 0x04, 0, 0, 0, { 0, 0, 0, 0 }, 0, -256,     0, 0, 3 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_MODEL, 0x02, 0x04, 0, 0, 0, { 0, 0, 0, 0 }, 0, -256,  1024, 0, 4 },
    { LIST_END },
};
/* clang-format on */

/* 0x800FFD64 */
GroupSpawn g_pokteCavernsALayout2SpawnGroup1[1] = {
    { LIST_END },
};

/* clang-format off */
/* 0x800FFD7C */
GroupSpawn g_pokteCavernsALayout2SpawnGroup2[7] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x04, 0, 0, 2, { 0, 0, 0, 0 }, -1024, 0, -1792,    0, 17 },
    { ENTITY_ACTIVE,                  0, SPAWN_ACTOR, 0x02, 0x31, 0, 0, 0, { 0, 0, 0, 0 },  -256, 0, -2560, 1024, 18 },
    { ENTITY_ACTIVE,                  0, SPAWN_ACTOR, 0x02, 0x31, 0, 0, 0, { 0, 0, 0, 0 },  -256, 0, -1024, 1024, 19 },
    { ENTITY_ACTIVE,                  0, SPAWN_ACTOR, 0x02, 0x31, 0, 0, 0, { 0, 0, 0, 0 }, -1536, 0, -1024, 3072, 20 },
    { ENTITY_ACTIVE,                  0, SPAWN_ACTOR, 0x02, 0x31, 0, 0, 0, { 0, 0, 0, 0 }, -1792, 0, -2304, 3072, 21 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x15, 1, 4, 0, { 0, 0, 0, 0 },  2048, 0, -2560, 2048, 22 },
    { LIST_END },
};
/* clang-format on */

/* clang-format off */
/* 0x800FFE24 */
GroupSpawn g_pokteCavernsALayout2SpawnGroup3[6] = {
    { ENTITY_ACTIVE,                  0, SPAWN_ACTOR, 0x02, 0x31, 0, 0, 0, { 0, 0, 0, 0 }, -3072, 0, -256, 3072, 25 },
    { ENTITY_ACTIVE,                  0, SPAWN_ACTOR, 0x02, 0x31, 0, 0, 0, { 0, 0, 0, 0 }, -3072, 0, 1280, 3072, 26 },
    { ENTITY_ACTIVE,                  0, SPAWN_ACTOR, 0x02, 0x31, 0, 0, 0, { 0, 0, 0, 0 }, -1024, 0, 1280, 1024, 27 },
    { ENTITY_ACTIVE,                  0, SPAWN_ACTOR, 0x02, 0x31, 0, 0, 0, { 0, 0, 0, 0 }, -1024, 0, -256, 1024, 28 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x04, 0, 0, 2, { 0, 0, 0, 0 },  2048, 0,  512, 1024, 29 },
    { LIST_END },
};
/* clang-format on */

/* clang-format off */
/* 0x800FFEB4 */
GroupSpawn g_pokteCavernsALayout2SpawnGroup4[6] = {
    { ENTITY_ACTIVE,                  0, SPAWN_ACTOR, 0x02, 0x31, 0, 0, 0, { 0, 0, 0, 0 }, 1024, 0, -3072, 0, 33 },
    { ENTITY_ACTIVE,                  0, SPAWN_ACTOR, 0x02, 0x31, 0, 0, 0, { 0, 0, 0, 0 }, -256, 0, -2048, 0, 34 },
    { ENTITY_ACTIVE,                  0, SPAWN_ACTOR, 0x02, 0x31, 0, 0, 0, { 0, 0, 0, 0 },  768, 0, -2048, 0, 35 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x04, 0, 0, 2, { 0, 0, 0, 0 },  512, 0, -1024, 0, 36 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x04, 0, 0, 2, { 0, 0, 0, 0 },  512, 0,   512, 0, 37 },
    { LIST_END },
};
/* clang-format on */

/* clang-format off */
/* 0x800FFF44 */
GroupSpawn g_pokteCavernsALayout2SpawnGroup5[5] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x08, 0, 1, 0, { 0, 0, 0, 1 },  -512, 0, -256, 2048, 41 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x08, 0, 1, 0, { 0, 0, 0, 1 }, -1280, 0, 1280,    0, 42 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x08, 0, 1, 0, { 0, 0, 0, 1 }, -2304, 0, -256, 2048, 43 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x08, 0, 1, 0, { 0, 0, 0, 1 }, -3328, 0, 1280,    0, 44 },
    { LIST_END },
};
/* clang-format on */

/* clang-format off */
/* 0x800FFFBC */
GroupSpawn g_pokteCavernsALayout2SpawnGroup6[5] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x04, 0, 0, 2, { 0, 0, 0, 0 },     0, 0,  1024, 3072, 49 },
    { ENTITY_ACTIVE,                  0, SPAWN_ACTOR, 0x02, 0x31, 0, 0, 0, { 0, 0, 0, 0 },  -768, 0, -1216, 3072, 50 },
    { ENTITY_ACTIVE,                  0, SPAWN_ACTOR, 0x02, 0x31, 0, 0, 0, { 0, 0, 0, 0 },  -768, 0,  -832, 3072, 51 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x15, 1, 4, 0, { 0, 0, 0, 0 }, -2048, 0, -1024, 3072, 52 },
    { LIST_END },
};
/* clang-format on */

/* clang-format off */
/* 0x80100034 */
GroupSpawn g_pokteCavernsALayout2SpawnGroup7[7] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x15, 1, 3, 0, { 0, 0, 0, 0 }, -4096,    0,     0, 3072, 57 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x04, 0, 0, 2, { 0, 0, 0, 0 },  -512,    0, -1536, 2048, 58 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x04, 0, 0, 2, { 0, 0, 0, 0 },  1024,    0, -2560, 3072, 59 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_MODEL, 0x02, 0x04, 0, 0, 0, { 0, 0, 0, 0 }, -1024, -256, -2560, 2048, 60 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_MODEL, 0x02, 0x04, 0, 0, 0, { 0, 0, 0, 0 },  -512, -256, -2560, 2048, 61 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_MODEL, 0x02, 0x04, 0, 0, 0, { 0, 0, 0, 0 },     0, -256, -2560, 2048, 62 },
    { LIST_END },
};
/* clang-format on */

/* clang-format off */
/* 0x801000DC */
GroupSpawn g_pokteCavernsALayout2SpawnGroup8[4] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x08, 0, 0, 0, { 0, 0, 0, 1 }, 1024, 0,    0, 0, 65 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x08, 0, 0, 0, { 0, 0, 0, 1 }, 1024, 0, 1024, 0, 66 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x08, 0, 0, 0, { 0, 0, 0, 1 }, 1024, 0, 2048, 0, 67 },
    { LIST_END },
};
/* clang-format on */

/* clang-format off */
/* 0x80100160 */
GroupSpawn g_pokteCavernsASpawnGroup0[2] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x15, 1, 3, 0, { 0, 0, 0, 0 }, 0, 0, 1536, 0, 1 },
    { LIST_END },
};
/* clang-format on */

/* clang-format off */
/* 0x80100190 */
GroupSpawn g_pokteCavernsASpawnGroup1[8] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x04, 0, 0, 2, { 0, 0, 0, 0 }, -1280,    0,  256, 3072,  9 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x04, 0, 0, 2, { 0, 0, 0, 0 }, -1280,    0,  768, 3072, 10 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x04, 0, 0, 2, { 0, 0, 0, 0 },  1024,    0, -256, 1024, 11 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x04, 0, 0, 2, { 0, 0, 0, 0 },  1024,    0, -768, 1024, 12 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_MODEL, 0x02, 0x04, 0, 0, 0, { 0, 0, 0, 0 }, -2048, -256, 8192, 3072, 13 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_MODEL, 0x02, 0x04, 0, 0, 0, { 0, 0, 0, 0 }, -2560, -256,  512, 3072, 14 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_MODEL, 0x02, 0x04, 0, 0, 0, { 0, 0, 0, 0 }, -3072, -256,  512, 3072, 15 },
    { LIST_END },
};
/* clang-format on */

/* clang-format off */
/* 0x80100250 */
GroupSpawn g_pokteCavernsASpawnGroup2[5] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x15, 1, 3, 0, { 0, 0, 0, 0 }, -1024, 0, -1792,    0, 17 },
    { ENTITY_ACTIVE,                  0, SPAWN_ACTOR, 0x02, 0x31, 0, 0, 0, { 0, 0, 0, 0 },  -256, 0, -2048, 1024, 18 },
    { ENTITY_ACTIVE,                  0, SPAWN_ACTOR, 0x02, 0x31, 0, 0, 0, { 0, 0, 0, 0 }, -1536, 0, -2048, 3072, 19 },
    { ENTITY_ACTIVE,                  0, SPAWN_ACTOR, 0x02, 0x31, 0, 0, 0, { 0, 0, 0, 0 }, -1536, 0, -1024,    0, 20 },
    { LIST_END },
};
/* clang-format on */

/* clang-format off */
/* 0x801002C8 */
GroupSpawn g_pokteCavernsASpawnGroup3[7] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x2A, 0, 2, 0, { 0, 0, 0, 0 }, -1024, 0,  512, 1024, 25 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x2A, 0, 2, 0, { 0, 0, 0, 0 },  2048, 0,  512, 1024, 26 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x2A, 0, 2, 0, { 0, 0, 0, 0 },  2048, 0, 1024, 1024, 27 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x2A, 0, 2, 0, { 0, 0, 0, 0 },  2560, 0, 1536, 1024, 28 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x2A, 0, 2, 0, { 0, 0, 0, 0 },  3072, 0, 1024, 1024, 29 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x2A, 0, 2, 0, { 0, 0, 0, 0 },  3072, 0,    0, 1024, 30 },
    { LIST_END },
};
/* clang-format on */

/* clang-format off */
/* 0x80100370 */
GroupSpawn g_pokteCavernsASpawnGroup4[2] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x15, 1, 4, 0, { 0, 0, 0, 0 }, 512, 0, 1792, 0, 34 },
    { LIST_END },
};
/* clang-format on */

/* clang-format off */
/* 0x801003A0 */
GroupSpawn g_pokteCavernsASpawnGroup5[5] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x08, 0, 1, 0, { 0, 0, 0, 1 },  -256, 0, 1280, 0, 41 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x08, 0, 1, 0, { 0, 0, 0, 1 }, -1024, 0, 1280, 0, 42 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x08, 0, 1, 0, { 0, 0, 0, 1 }, -2560, 0, 1280, 0, 43 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x08, 0, 1, 0, { 0, 0, 0, 1 }, -3328, 0, 1280, 0, 44 },
    { LIST_END },
};
/* clang-format on */

/* clang-format off */
/* 0x80100418 */
GroupSpawn g_pokteCavernsASpawnGroup6[3] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x04, 0, 0, 2, { 0, 0, 0, 0 },  1024, 0, -1024, 3072, 49 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x15, 1, 4, 0, { 0, 0, 0, 0 }, -2048, 0, -1024, 3072, 50 },
    { LIST_END },
};
/* clang-format on */

/* clang-format off */
/* 0x80100460 */
GroupSpawn g_pokteCavernsASpawnGroup7[4] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x15, 1, 3, 0, { 0, 0, 0, 0 },  4096, 0,  2048, 1024, 57 },
    { ENTITY_ACTIVE,                  0, SPAWN_ACTOR, 0x02, 0x31, 0, 0, 0, { 0, 0, 0, 0 }, -1024, 0, -2432, 3072, 58 },
    { ENTITY_ACTIVE,                  0, SPAWN_ACTOR, 0x02, 0x31, 0, 0, 0, { 0, 0, 0, 0 }, -1024, 0, -2688, 3072, 59 },
    { LIST_END },
};
/* clang-format on */

/* clang-format off */
/* 0x801004C0 */
GroupSpawn g_pokteCavernsASpawnGroup8[5] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x08, 0, 0, 0, { 0, 0, 0, 1 }, 1024, 0,     0, 0, 65 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x08, 0, 0, 0, { 0, 0, 0, 1 }, 1024, 0,  1024, 0, 66 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x08, 0, 0, 0, { 0, 0, 0, 1 }, 1024, 0,  2048, 0, 67 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x15, 1, 4, 0, { 0, 0, 0, 0 }, 1024, 0, -2048, 0, 68 },
    { LIST_END },
};
/* clang-format on */

/* 0x801008F0 */
AreaCamera g_pokteCavernsAAreaCameras[10] = {
    { 0, 0, 160, 192, 2048, 80, 0 }, { 0, 0, 160, 192, 2048, 80, 0 }, { 0, 0, 160, 192, 2048, 80, 0 },
    { 0, 0, 160, 192, 2048, 80, 0 }, { 0, 0, 160, 192, 2048, 80, 0 }, { 0, 0, 160, 192, 2048, 80, 0 },
    { 0, 0, 160, 192, 2048, 80, 0 }, { 0, 0, 160, 192, 2048, 80, 0 }, { 0, 0, 160, 192, 2048, 80, 0 },
    { 0, 0, 160, 192, 2048, 80, 0 },
};

/* 0x80100968 */
MapTileTextures g_pokteCavernsAMapTileTextures = {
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

/* 0x80100A68 */
uint32_t g_pokteCavernsAFogLevels[32] = {
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
};

/* clang-format off */
/* 0x80100AE8 */
MapRenderSettings g_pokteCavernsAAreaDrawSettings[10] = {
    { { 0, 0, 0 }, 0, 1280, 4, 1, { 1536, 1024, 512 }, 64, { 3584, 1792, 896 }, 0, 1, 0, 0, 1024, 1024, 1280, 384 },
    { { 0, 0, 0 }, 0, 1280, 4, 1, { 1536, 1024, 512 }, 64, { 3584, 1792, 896 }, 0, 1, 0, 0, 1024, 1024, 1280, 384 },
    { { 0, 0, 0 }, 0, 1280, 4, 1, { 1536, 1024, 512 }, 64, { 3584, 1792, 896 }, 0, 1, 0, 0, 1024, 1024, 1280, 384 },
    { { 0, 0, 0 }, 0, 1280, 4, 1, { 1536, 1024, 512 }, 64, { 3584, 1792, 896 }, 0, 1, 0, 0, 1024, 1024, 1280, 384 },
    { { 0, 0, 0 }, 0, 1280, 4, 129, { 1536, 1024, 512 }, 64, { 3584, 1792, 896 }, 0, 1, 0, 0, 1024, 1024, 1280, 384 },
    { { 0, 0, 0 }, 0, 1280, 4, 1, { 1536, 1024, 512 }, 64, { 3584, 1792, 896 }, 0, 1, 0, 0, 1024, 1024, 1280, 384 },
    { { 0, 0, 0 }, 0, 1280, 4, 1, { 1536, 1024, 512 }, 64, { 3584, 1792, 896 }, 0, 1, 0, 0, 1024, 1024, 1280, 384 },
    { { 0, 0, 0 }, 0, 1280, 4, 1, { 1536, 1024, 512 }, 64, { 3584, 1792, 896 }, 0, 1, 0, 0, 1024, 1024, 1280, 384 },
    { { 0, 0, 0 }, 0, 1280, 4, 1, { 1536, 1024, 512 }, 64, { 3584, 1792, 896 }, 0, 1, 0, 0, 1024, 1024, 1280, 384 },
    { { 0, 0, 0 }, 0, 1280, 4, 1, { 1536, 1024, 512 }, 64, { 3584, 1792, 896 }, 0, 1, 0, 0, 1024, 1024, 1280, 384 },
};
/* clang-format on */

/* 0x80100C50 */
AreaSignal g_pokteCavernsAAreaSignals[3] = {
    { 0x3150020, 0, 0 },
    { 0x4150020, 0, 0 },
    { 0xFFFF, 0, 0 },
};

/* 0x80100DA8 */
extern TreasureChestContents g_treasureChestContents0[76];

/* 0x80101088 */
extern uint8_t g_mimicWakeSteps[8];

/* 0x801016EC */
extern signed char g_areaTransitionSceneDirections[8];

/* 0x8010170C */
extern SceneWord g_eventScene14CameraScript0[10];

/* 0x80101734 */
extern SceneWord g_eventScene14CameraScript1[10];

/* 0x8010175C */
extern SceneWord g_eventScene14CameraScript2[10];

/* 0x80101784 */
extern SceneWord g_eventScene14CameraScript3[10];

/* 0x801017F4 */
MapScreenRoom g_pokteCavernsMapRooms[14] = {
    { 60, 55, 3, 8, -8, 168 },    { 54, 57, 9, 6, -8, 72 },     { 58, 55, 5, 8, 72, -8 },
    { 56, 59, 7, 4, 136, -88 },   { 59, 53, 4, 10, 32, -136 },  { 54, 59, 9, 4, -56, -200 },
    { 58, 56, 5, 7, -152, -128 }, { 53, 55, 10, 8, -112, -24 }, { 60, 53, 3, 10, -24, -56 },
    { 60, 59, 3, 4, -8, -152 },   { 60, 57, 3, 6, -8, -136 },   { 58, 56, 5, 7, -8, -48 },
    { 60, 59, 3, 4, -8, 24 },     { 0, 0, 0, 0, 0, 0 },
};

/* clang-format off */
/* 0x801015C4 */
FlaggedEntitySpawn g_pokteCavernsAGroup4Spawn = {
    ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x56, 0, 1, 0, { 0, 0, 0, 0 }, 512, 0, -2560, 0, STAGE_FLAG_POKTE_CAVERNS_A_MIROC_DEFEATED
};
/* clang-format on */

/* 0x80101564 */
FlaggedEntitySpawn g_pokteCavernsABombSchematicChestAmbush[4] = {
    { ENTITY_ACTIVE, 0, SPAWN_ACTOR, 0x02, 0x31, 0, 0, 0, { 0, 0, 0, 0 }, 1024, -512, 1536, 3072, 31 },
    { ENTITY_ACTIVE, 0, SPAWN_ACTOR, 0x02, 0x31, 0, 0, 0, { 0, 0, 0, 0 }, 1024, -512, -512, 3072, 31 },
    { ENTITY_ACTIVE, 0, SPAWN_ACTOR, 0x02, 0x31, 0, 0, 0, { 0, 0, 0, 0 }, 3072, -512, -512, 2048, 31 },
    { ENTITY_ACTIVE, 0, SPAWN_ACTOR, 0x02, 0x31, 0, 0, 0, { 0, 0, 0, 0 }, 3072, -512, 1536, 0, 31 },
};

/* 0x801015DC */
FlaggedEntitySpawn g_pokteCavernsAZennyChestAmbush[5] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x2A, 0, 2, 0, { 0, 0, 0, 0 }, 3840, 0, 2304, 1024, 15 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x2A, 0, 2, 0, { 0, 0, 0, 0 }, 3584, 0, 1536, 3072, 15 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x2A, 0, 2, 0, { 0, 0, 0, 0 }, 3584, 0, 768, 2048, 15 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x2A, 0, 2, 0, { 0, 0, 0, 0 }, 4096, 0, 512, 2048, 15 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x2A, 0, 2, 0, { 0, 0, 0, 0 }, 4608, 0, 1792, 1024, 15 },
};

/* clang-format off */
/* 0x801014D4 */
FlaggedEntitySpawn g_pokteCavernsAMimic[1] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x15, 1, 3, 0, { 0, 0, 0, 0 }, 0, 0, 0, 0, STAGE_FLAG_POKTE_CAVERNS_A_MIMIC_DEFEATED },
};
/* clang-format on */

/* 0x801014EC */
FlaggedEntitySpawn g_pokteCavernsAMimicAmbush[5] = {
    { ENTITY_ACTIVE, 0, SPAWN_ACTOR, 0x02, 0x31, 0, 0, 0, { 0, 0, 0, 0 }, 0, -512, -1024, 2048, 10 },
    { ENTITY_ACTIVE, 0, SPAWN_ACTOR, 0x02, 0x31, 0, 0, 0, { 0, 0, 0, 0 }, -768, -512, -512, 3072, 11 },
    { ENTITY_ACTIVE, 0, SPAWN_ACTOR, 0x02, 0x31, 0, 0, 0, { 0, 0, 0, 0 }, 512, -512, -768, 1024, 12 },
    { ENTITY_ACTIVE, 0, SPAWN_ACTOR, 0x02, 0x31, 0, 0, 0, { 0, 0, 0, 0 }, 256, -512, 512, 0, 13 },
    { ENTITY_ACTIVE, 0, SPAWN_ACTOR, 0x02, 0x31, 0, 0, 0, { 0, 0, 0, 0 }, -768, -512, 512, 1024, 14 },
};

void PokteCavernsA_AmbushAtMimic(SmallEntity *trigger);
void PokteCavernsA_AmbushAtBombSchematicChest(SmallEntity *trigger);
void PokteCavernsA_SpawnGroup4AndMirumijeeAmbushSpawner(SmallEntity *spawner);
void PokteCavernsA_AmbushAtZennyChest(SmallEntity *trigger);
void PokteCavernsA_RunSpawnerKind(SmallEntity *self);

/* 0x8010165C */
SmallEntityFunc g_pokteCavernsASpawnerVariants[] = {
    SpawnTriggerGroup0Once,
    PokteCavernsA_AmbushAtMimic,
    PokteCavernsA_SpawnMirumijeeAmbushByPlayerZ,
    PokteCavernsA_AmbushAtBombSchematicChest,
    PokteCavernsA_SpawnGroup4AndMirumijeeAmbushSpawner,
    SpawnTriggerGroup5Once,
    SpawnTriggerGroup6Once,
    PokteCavernsA_AmbushAtZennyChest,
    PokteCavernsA_SpawnGroup8Once,
    DoNothing,
};

/* 0x80101654 */
SmallEntityFunc g_pokteCavernsASpawnerStates[] = {
    ResetSpawnerAndStart,
    PokteCavernsA_RunSpawnerKind,
};

/* The tables a load of their file puts back */
const FileTable g_fileTables_stage_pokte_caverns_a_data[] = {
    {"DAT/ST4ET.BIN", &g_pokteCavernsAAreaSignals, sizeof(g_pokteCavernsAAreaSignals)},
    {0},
};
