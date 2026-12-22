#include "area_camera.h"
#include "area_signal.h"
#include "background_layer_data.h"
#include "callback_adapters.h"
#include "entity.h"
#include "entity_spawn.h"
#include "game_functions.h"
#include "game_globals.h"
#include "handler_tables.h"
#include "map_render_settings.h"
#include "message_ids.h"
#include "miitan_callbacks.h"
#include "player.h"
#include "scalar_types.h"
#include "stage_palette_fades.h"
#include "stage_tables.h"
#include "state_tables.h"

void UpdateHomingEnergyBall(SceneObject *self);
void UpdateHomingTorpedo(SceneObject *self);
void UpdateLobbedShot(SceneObject *self);
void UpdateGolbesh(Actor *self);
void UpdateTreasureChest(Actor *self);
void UpdateTreasureChest_Tutorial(Actor *self);
void UpdateMimic(Actor *self);
void UpdateMimic_AbandonedMine(Actor *self);
void UpdateKuruguru(Actor *self);
void UpdateMiroc(Actor *self);
void UpdateFloatingTreasure(Actor *self);
void UpdateMidosu(Actor *self);
void UpdateMidosu_Variant1(Actor *self);
void UpdateNorieibi(Actor *self);
void UpdateBouncingDebris(Model *self);
void UpdateRuinsElevator(Model *self);
void UpdateJuunid(Model *self);
void UpdateUnderwaterBubbles(Model *self);
void UpdateGolbeshSprayShot(SceneObject *self);
void RunDoorScene6(EventScene *scene);
void RunEventScene14(EventScene *scene);

/* 0x800FD264 */
ActorFunc g_kimotomaCavernsGolbeshSubtypes[] = {
    UpdateGolbesh,
};

/* 0x800FD268 */
ActorFunc g_kimotomaCavernsTreasureChestSubtypes[] = {
    UpdateTreasureChest,
    UpdateMimic,
};

/* 0x800FD270 */
ActorFunc g_kimotomaCavernsKuruguruSubtypes[] = {
    UpdateKuruguru,
};

/* 0x800FD274 */
ActorFunc g_kimotomaCavernsMirocSubtypes[] = {
    UpdateMiroc,
};

/* 0x800FD278 */
ActorFunc g_kimotomaCavernsFloatingTreasureSubtypes[] = {
    UpdateFloatingTreasure,
};

/* 0x800FD27C */
ActorFunc g_kimotomaCavernsMidosuSubtypes[] = {
    UpdateMidosu,
    UpdateMidosu_Variant1,
};

/* 0x800FD284 */
ActorFunc g_kimotomaCavernsNorieibiSubtypes[] = {
    UpdateNorieibi,
};

/* 0x800FD488 */
ModelFunc g_kimotomaCavernsMiitanSubtypes[] = {
    UpdateMiitan,
};

/* 0x800FD490 */
ModelFunc g_kimotomaCavernsRuinsElevatorSubtypes[] = {
    UpdateRuinsElevator,
};

/* 0x800FD494 */
ModelFunc g_kimotomaCavernsModelType45Subtypes[] = {
    UpdateJuunid,
};

/* 0x800FD498 */
ModelFunc g_kimotomaCavernsModelType48Subtypes[] = {
    UpdateUnderwaterBubbles,
};

/* 0x800FD5DC */
SceneObjectFunc g_kimotomaCavernsObjectTypes[] = {
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    UpdateLobbedShot,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    UpdateHomingTorpedo,
    0,
    UpdateGolbeshSprayShot,
    0,
    0,
    UpdateHomingEnergyBall,
};

/* 0x800FE960 */
EventSceneStepFunc g_kimotomaCavernsEventScenes[] = {
    0, 0, 0, 0, 0, 0, RunDoorScene6, 0, 0, 0, 0, 0, 0, 0, RunEventScene14,
};

extern ModelFunc g_kimotomaCavernsBouncingDebrisSubtypes[];

/* 0x800FD288 */
ActorFunc *g_kimotomaCavernsActorTypes[128] = {
    /* 0x00 */ 0,
    0,
    0,
    0,
    g_kimotomaCavernsGolbeshSubtypes,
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
    g_kimotomaCavernsTreasureChestSubtypes,
    0,
    0,
    /* 0x18 */ 0,
    g_kimotomaCavernsKuruguruSubtypes,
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
    0,
    0,
    0,
    0,
    0,
    g_kimotomaCavernsMirocSubtypes,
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
    g_kimotomaCavernsFloatingTreasureSubtypes,
    /* 0x70 */ 0,
    0,
    0,
    0,
    0,
    0,
    g_kimotomaCavernsMidosuSubtypes,
    g_kimotomaCavernsNorieibiSubtypes,
    /* 0x78 */ 0,
    0,
    0,
    0,
    0,
    0,
    0,
    0
};

/* 0x800FD49C */
ModelFunc *g_kimotomaCavernsModelTypes[80] = {
    /* 0x00 */ 0,
    0,
    0,
    0,
    g_kimotomaCavernsMiitanSubtypes,
    g_kimotomaCavernsBouncingDebrisSubtypes,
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
    g_kimotomaCavernsRuinsElevatorSubtypes,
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
    g_kimotomaCavernsModelType45Subtypes,
    0,
    0,
    /* 0x48 */ g_kimotomaCavernsModelType48Subtypes,
    0,
    0,
    0,
    0,
    0,
    0,
    0
};

/* 0x800FE600 */
SpawnTrigger g_kimotomaCavernsArea0SpawnTriggers[1] = {
    { LIST_END },
};

/* 0x800FE608 */
SpawnTrigger *g_kimotomaCavernsSpawnTriggers[11] = {
    g_kimotomaCavernsArea0SpawnTriggers, g_kimotomaCavernsArea0SpawnTriggers, g_kimotomaCavernsArea0SpawnTriggers,
    g_kimotomaCavernsArea0SpawnTriggers, g_kimotomaCavernsArea0SpawnTriggers, g_kimotomaCavernsArea0SpawnTriggers,
    g_kimotomaCavernsArea0SpawnTriggers, g_kimotomaCavernsArea0SpawnTriggers, g_kimotomaCavernsArea0SpawnTriggers,
    g_kimotomaCavernsArea0SpawnTriggers, g_kimotomaCavernsArea0SpawnTriggers
};

/* 0x800FD48C */
ModelFunc g_kimotomaCavernsBouncingDebrisSubtypes[] = {
    UpdateBouncingDebris,
};

extern GroupSpawn g_kimotomaCavernsLayout2SpawnGroup0[];
extern GroupSpawn g_kimotomaCavernsSpawnGroup4[];
extern GroupSpawn g_kimotomaCavernsLayout2SpawnGroup2[];
extern GroupSpawn g_kimotomaCavernsLayout2SpawnGroup3[];
extern GroupSpawn g_kimotomaCavernsLayout2SpawnGroup5[];
extern GroupSpawn g_kimotomaCavernsLayout2SpawnGroup7[];
extern GroupSpawn g_kimotomaCavernsLayout2SpawnGroup8[];
extern GroupSpawn g_kimotomaCavernsSpawnGroup9[];
extern GroupSpawn g_kimotomaCavernsSpawnGroup10[];
extern GroupSpawn g_kimotomaCavernsLayout3SpawnGroup0[];
extern GroupSpawn g_kimotomaCavernsLayout3SpawnGroup2[];
extern GroupSpawn g_kimotomaCavernsLayout3SpawnGroup3[];
extern GroupSpawn g_kimotomaCavernsLayout3SpawnGroup4[];
extern GroupSpawn g_kimotomaCavernsLayout3SpawnGroup5[];
extern GroupSpawn g_kimotomaCavernsLayout3SpawnGroup7[];
extern GroupSpawn g_kimotomaCavernsLayout3SpawnGroup8[];
extern GroupSpawn g_kimotomaCavernsSpawnGroup0[];
extern GroupSpawn g_kimotomaCavernsSpawnGroup1[];
extern GroupSpawn g_kimotomaCavernsSpawnGroup2[];
extern GroupSpawn g_kimotomaCavernsSpawnGroup3[];
extern GroupSpawn g_kimotomaCavernsSpawnGroup5[];
extern GroupSpawn g_kimotomaCavernsSpawnGroup6[];
extern GroupSpawn g_kimotomaCavernsSpawnGroup7[];
extern GroupSpawn g_kimotomaCavernsSpawnGroup8[];

/* 0x800FDED4 */
GroupSpawn *g_kimotomaCavernsSpawnGroups[11] = {
    g_kimotomaCavernsSpawnGroup0, g_kimotomaCavernsSpawnGroup1,  g_kimotomaCavernsSpawnGroup2,
    g_kimotomaCavernsSpawnGroup3, g_kimotomaCavernsSpawnGroup4,  g_kimotomaCavernsSpawnGroup5,
    g_kimotomaCavernsSpawnGroup6, g_kimotomaCavernsSpawnGroup7,  g_kimotomaCavernsSpawnGroup8,
    g_kimotomaCavernsSpawnGroup9, g_kimotomaCavernsSpawnGroup10,
};

/* 0x800FE248 */
GroupSpawn *g_kimotomaCavernsLayout2SpawnGroups[11] = {
    g_kimotomaCavernsLayout2SpawnGroup0, g_kimotomaCavernsSpawnGroup4,        g_kimotomaCavernsLayout2SpawnGroup2,
    g_kimotomaCavernsLayout2SpawnGroup3, g_kimotomaCavernsSpawnGroup4,        g_kimotomaCavernsLayout2SpawnGroup5,
    g_kimotomaCavernsSpawnGroup4,        g_kimotomaCavernsLayout2SpawnGroup7, g_kimotomaCavernsLayout2SpawnGroup8,
    g_kimotomaCavernsSpawnGroup9,        g_kimotomaCavernsSpawnGroup10,
};

/* 0x800FE5D4 */
GroupSpawn *g_kimotomaCavernsLayout3SpawnGroups[11] = {
    g_kimotomaCavernsLayout3SpawnGroup0, g_kimotomaCavernsSpawnGroup4,        g_kimotomaCavernsLayout3SpawnGroup2,
    g_kimotomaCavernsLayout3SpawnGroup3, g_kimotomaCavernsLayout3SpawnGroup4, g_kimotomaCavernsLayout3SpawnGroup5,
    g_kimotomaCavernsSpawnGroup4,        g_kimotomaCavernsLayout3SpawnGroup7, g_kimotomaCavernsLayout3SpawnGroup8,
    g_kimotomaCavernsSpawnGroup9,        g_kimotomaCavernsSpawnGroup10,
};

/* 0x800FED2C */
PaletteFadeKey g_kimotomaCavernsPaletteFade0Steps[2] = {
    { 0xA0, 0x00, 30, 0 },
    { 0xA1, 0x00, 30, PALETTE_FADE_JUMP | 0 },
};

/* 0x800FED34 */
PaletteFadeKey g_kimotomaCavernsPaletteFade1Steps[2] = {
    { 0xD0, 0x00, 30, 0 },
    { 0xD1, 0x00, 30, PALETTE_FADE_JUMP | 0 },
};

/* 0x800FED3C */
StagePaletteFade g_kimotomaCavernsPaletteFades[2] = {
    { g_kimotomaCavernsPaletteFade0Steps, 0 },
    { g_kimotomaCavernsPaletteFade1Steps, 0 },
};

/* clang-format off */
EntitySpawn g_kimotomaCavernsArea0Entities[4] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_PLAYER, 0x01, 0x00, 0, 0, 0, { 0, 0, 0, 0 }, -1024, -1, -3584, 2048 }, /* MegaMan */
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_MODEL, 0x00, 0x19, 0, 0, 0, { 1, 0, 0, 0 }, -1024, 0, -3584, 2048 },                                                                      /* ruins elevator */
    { ENTITY_ACTIVE, 0, SPAWN_SMALL, 0x00, 0x0A, 0, 0, 0, { 0, 0, 0, 0 }, 0, 0, 0, 0 }, /* spawner */
    { LIST_END },
};
/* clang-format on */

EntitySpawn g_kimotomaCavernsArea1Entities[3] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_PLAYER, 0x01, 0x00, 0, 0, 0, { 0, 0, 0, 0 }, 0, -1, 0, 0 }, /* MegaMan */
    { ENTITY_ACTIVE, 0, SPAWN_SMALL, 0x00, 0x0A, 0, 1, 0, { 0, 0, 0, 0 }, 0, 0, 0, 0 },                    /* spawner */
    { LIST_END },
};

EntitySpawn g_kimotomaCavernsArea2Entities[3] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_PLAYER, 0x01, 0x00, 0, 0, 0, { 0, 0, 0, 0 }, 0, -1, 0, 0 }, /* MegaMan */
    { ENTITY_ACTIVE, 0, SPAWN_SMALL, 0x00, 0x0A, 0, 2, 0, { 0, 0, 0, 0 }, 0, 0, 0, 0 },                    /* spawner */
    { LIST_END },
};

/* clang-format off */
EntitySpawn g_kimotomaCavernsArea3Entities[3] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_PLAYER, 0x01, 0x00, 0, 0, 0, { 0, 0, 0, 0 }, -1536, -1, 0, 0 },                                                                              /* MegaMan */
    { ENTITY_ACTIVE, 0, SPAWN_SMALL, 0x00, 0x0A, 0, 3, 0, { 0, 0, 0, 0 }, 0, 0, 0, 0 }, /* spawner */
    { LIST_END },
};
/* clang-format on */

/* clang-format off */
EntitySpawn g_kimotomaCavernsArea4Entities[4] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_PLAYER, 0x01, 0x00, 0, 0, 0, { 0, 0, 0, 0 }, 0, -1, 0, 0 }, /* MegaMan */
    { ENTITY_ACTIVE, 0, SPAWN_SMALL, 0x00, 0x0A, 0, 4, 0, { 0, 0, 0, 0 }, 0, 0, 0, 0 },                   /* spawner */
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x00, 0x15, 0, 35, 0, { 0, 0, 0, 0 }, -512, 0, 0, 3072 }, /* treasure chest */
    { LIST_END },
};
/* clang-format on */

EntitySpawn g_kimotomaCavernsArea5Entities[3] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_PLAYER, 0x01, 0x00, 0, 0, 0, { 0, 0, 0, 0 }, 0, -1, 0, 0 }, /* MegaMan */
    { ENTITY_ACTIVE, 0, SPAWN_SMALL, 0x00, 0x0A, 0, 5, 0, { 0, 0, 0, 0 }, 0, 0, 0, 0 },                    /* spawner */
    { LIST_END },
};

/* clang-format off */
EntitySpawn g_kimotomaCavernsArea6Entities[4] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_PLAYER, 0x01, 0x00, 0, 0, 0, { 0, 0, 0, 0 }, 0, -1, 0, 0 }, /* MegaMan */
    { ENTITY_ACTIVE, 0, SPAWN_SMALL, 0x00, 0x0A, 0, 6, 0, { 0, 0, 0, 0 }, 0, 0, 0, 0 },                   /* spawner */
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x00, 0x15, 0, 36, 0, { 0, 0, 0, 0 }, 512, 0, 0, 1024 }, /* treasure chest */
    { LIST_END },
};
/* clang-format on */

EntitySpawn g_kimotomaCavernsArea7Entities[3] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_PLAYER, 0x01, 0x00, 0, 0, 0, { 0, 0, 0, 0 }, 0, -1, 0, 0 }, /* MegaMan */
    { ENTITY_ACTIVE, 0, SPAWN_SMALL, 0x00, 0x0A, 0, 7, 0, { 0, 0, 0, 0 }, 0, 0, 0, 0 },                    /* spawner */
    { LIST_END },
};

/* clang-format off */
EntitySpawn g_kimotomaCavernsArea8Entities[4] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_PLAYER, 0x01, 0x00, 0, 0, 0, { 0, 0, 0, 0 }, 0, -1, 0, 0 }, /* MegaMan */
    { ENTITY_ACTIVE, 0, SPAWN_SMALL, 0x00, 0x0A, 0, 8, 0, { 0, 0, 0, 0 }, 0, 0, 0, 0 },                   /* spawner */
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x00, 0x15, 0, 37, 0, { 0, 0, 0, 0 }, 512, 0, -1536, 2048 }, /* treasure chest */
    { LIST_END },
};
/* clang-format on */

EntitySpawn g_kimotomaCavernsArea9Entities[2] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_PLAYER, 0x01, 0x00, 0, 0, 0, { 0, 0, 0, 0 }, 0, -1, 0, 0 }, /* MegaMan */
    { LIST_END },
};

EntitySpawn g_kimotomaCavernsArea10Entities[3] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_PLAYER, 0x01, 0x00, 0, 0, 0, { 0, 0, 0, 0 }, 0, -1, 0, 0 }, /* MegaMan */
    { ENTITY_ACTIVE, 0, SPAWN_COMMON_UNIT, 0x00, 0x02, 0, 0, 0, { 1, 0, 0, 0 }, 0, 0, 0, 0 },
    { LIST_END },
};

/* 0x800FDA58 */
EntitySpawn *g_kimotomaCavernsAreaEntities[11] = { g_kimotomaCavernsArea0Entities, g_kimotomaCavernsArea1Entities,
                                                   g_kimotomaCavernsArea2Entities, g_kimotomaCavernsArea3Entities,
                                                   g_kimotomaCavernsArea4Entities, g_kimotomaCavernsArea5Entities,
                                                   g_kimotomaCavernsArea6Entities, g_kimotomaCavernsArea7Entities,
                                                   g_kimotomaCavernsArea8Entities, g_kimotomaCavernsArea9Entities,
                                                   g_kimotomaCavernsArea10Entities };

AreaDoor g_kimotomaCavernsArea0Doors[4] = {
    { 0x00, 0, 0, 0, MESSAGE_DOOR_LOCKED, 0x50, 1, { -2496, 0, 512, 1024 }, { 2496, 0, 0, 1024 } },
    { 0x00, 0, 0, 0, MESSAGE_DOOR_LOCKED, 0x50, 3, { -1472, 0, 3584, 1024 }, { 1984, 0, -5120, 1024 } },
    { 0x00, 0, 0, 0, MESSAGE_DOOR_LOCKED, 0x48, 1, { -1024, 0, -3584, 2048 }, { -14080, -384, -9264, 2048 } },
    { LIST_END },
};

AreaDoor g_kimotomaCavernsArea1Doors[3] = {
    { 0x00, 0, 0, 0, MESSAGE_DOOR_LOCKED, 0x50, 0, { 2496, 0, 0, 3072 }, { -2496, 0, 512, 3072 } },
    { 0x00, 0, 0, 0, MESSAGE_DOOR_LOCKED, 0x50, 2, { -2496, 0, 0, 1024 }, { 2496, 0, 0, 1024 } },
    { LIST_END },
};

AreaDoor g_kimotomaCavernsArea2Doors[2] = {
    { 0x00, 0, 0, 0, MESSAGE_DOOR_LOCKED, 0x50, 1, { 2496, 0, 0, 3072 }, { -2496, 0, 0, 3072 } },
    { LIST_END },
};

AreaDoor g_kimotomaCavernsArea3Doors[4] = {
    { 0x00, 0, 0, 0, MESSAGE_DOOR_LOCKED, 0x50, 0, { 1984, 0, -5120, 3072 }, { -1472, 0, 3584, 3072 } },
    { 0x00, 0, 0, 0, MESSAGE_DOOR_LOCKED, 0x50, 4, { -1984, 0, 3072, 1024 }, { 448, 0, 0, 1024 } },
    { 0x00, 0, 0, 0, MESSAGE_DOOR_LOCKED, 0x50, 5, { -64, 0, -1024, 3072 }, { -4032, 0, -1024, 3072 } },
    { LIST_END },
};

AreaDoor g_kimotomaCavernsArea4Doors[2] = {
    { 0x00, 0, 0, 0, MESSAGE_DOOR_LOCKED, 0x50, 3, { 448, 0, 0, 3072 }, { -1984, 0, 3072, 3072 } },
    { LIST_END },
};

AreaDoor g_kimotomaCavernsArea5Doors[4] = {
    { 0x00, 0, 0, 0, MESSAGE_DOOR_LOCKED, 0x50, 3, { -4032, 0, -1024, 1024 }, { -64, 0, -1024, 1024 } },
    { 0x00, 0, 0, 0, MESSAGE_DOOR_LOCKED, 0x50, 6, { 4032, 0, -2048, 3072 }, { -448, 0, 0, 3072 } },
    { 0x00, 0, 0, 0, MESSAGE_DOOR_LOCKED, 0x50, 7, { 2560, 0, 2496, 2048 }, { 1536, 0, -1472, 2048 } },
    { LIST_END },
};

AreaDoor g_kimotomaCavernsArea6Doors[2] = {
    { 0x00, 0, 0, 0, MESSAGE_DOOR_LOCKED, 0x50, 5, { -448, 0, 0, 1024 }, { 4032, 0, -2048, 1024 } },
    { LIST_END },
};

AreaDoor g_kimotomaCavernsArea7Doors[4] = {
    { 0x00, 0, 0, 0, MESSAGE_DOOR_LOCKED, 0x50, 5, { 1536, 0, -1472, 0 }, { 2560, 0, 2496, 0 } },
    { 0x00, 0, 0, 0, MESSAGE_DOOR_LOCKED, 0x50, 8, { 3008, 0, 0, 3072 }, { -960, 0, 512, 3072 } },
    { 0x00, 0, 0, 0, MESSAGE_DOOR_LOCKED, 0x50, 9, { -2560, 0, 1472, 2048 }, { 0, 0, -2496, 2048 } },
    { LIST_END },
};

AreaDoor g_kimotomaCavernsArea8Doors[2] = {
    { 0x00, 0, 0, 0, MESSAGE_DOOR_LOCKED, 0x50, 7, { -960, 0, 512, 1024 }, { 3008, 0, 0, 1024 } },
    { LIST_END },
};

AreaDoor g_kimotomaCavernsArea9Doors[3] = {
    { 0x00, 0, 0, 0, MESSAGE_DOOR_LOCKED, 0x50, 7, { 0, 0, -2496, 0 }, { -2560, 0, 1472, 0 } },
    { 0x00, 0, 0, 0, MESSAGE_DOOR_LOCKED, 0x50, 10, { 0, 0, 2496, 2048 }, { 0, 0, -960, 2048 } },
    { LIST_END },
};

AreaDoor g_kimotomaCavernsArea10Doors[2] = {
    { 0x00, 0, 0, 0, MESSAGE_DOOR_LOCKED, 0x50, 9, { 0, 0, -960, 0 }, { 0, 0, 2496, 0 } },
    { LIST_END },
};

/* 0x800FE934 */
AreaDoor *g_kimotomaCavernsAreaDoors[11] = {
    g_kimotomaCavernsArea0Doors, g_kimotomaCavernsArea1Doors, g_kimotomaCavernsArea2Doors, g_kimotomaCavernsArea3Doors,
    g_kimotomaCavernsArea4Doors, g_kimotomaCavernsArea5Doors, g_kimotomaCavernsArea6Doors, g_kimotomaCavernsArea7Doors,
    g_kimotomaCavernsArea8Doors, g_kimotomaCavernsArea9Doors, g_kimotomaCavernsArea10Doors
};

void UpdateSightCheck(SmallEntity *self);
void UpdateBalKaccheAreaTrigger(SmallEntity *self);
void UpdateBalKaccheAreaTrigger_KimotomaCaverns(SmallEntity *self);
void SpawnUnderwaterBubblesOnPlayer(SmallEntity *spawner);

/* 0x800FD6AC */
SmallEntityFunc g_kimotomaCavernsSmallTypes[] = {
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    UpdateSightCheck,
    0,
    0,
    UpdateBalKaccheAreaTrigger_KimotomaCaverns,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    SpawnUnderwaterBubblesOnPlayer,
};

/* 0x800FD730 */
BackgroundLayerSettings **g_kimotomaCavernsBackgroundLayers[] = {
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
};

/* 0x800FD75C */
uint32_t *g_kimotomaCavernsBackdrops[] = {
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
};

/* 0x800FE99C */
AreaCamera g_kimotomaCavernsAreaCameras[11] = {
    { 0, 0, 160, 192, 2048, 80, 0 }, { 0, 0, 160, 192, 2048, 80, 0 }, { 0, 0, 160, 192, 2048, 80, 0 },
    { 0, 0, 160, 192, 2048, 80, 0 }, { 0, 0, 160, 192, 2048, 80, 0 }, { 0, 0, 160, 192, 2048, 80, 0 },
    { 0, 0, 160, 192, 2048, 80, 0 }, { 0, 0, 160, 192, 2048, 80, 0 }, { 0, 0, 160, 192, 2048, 80, 0 },
    { 0, 0, 160, 192, 2048, 80, 0 }, { 0, 0, 160, 192, 2048, 80, 0 },
};

/* 0x800FEA20 */
MapTileTextures g_kimotomaCavernsMapTileTextures = {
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

/* 0x800FEB20 */
uint32_t g_kimotomaCavernsFogLevels[32] = {
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
};

/* 0x800FEBA0 */
MapRenderSettings g_kimotomaCavernsAreaDrawSettings[11] = {
    { { 0x00, 0x00, 0x00 },
      0,
      1280,
      4,
      1,
      { 1536, 1024, 512 },
      64,
      { 3584, 1792, 896 },
      0,
      1,
      0,
      0,
      1024,
      1024,
      1280,
      384 },
    { { 0x00, 0x00, 0x00 },
      0,
      1280,
      4,
      1,
      { 1536, 1024, 512 },
      64,
      { 3584, 1792, 896 },
      0,
      1,
      0,
      0,
      1024,
      1024,
      1280,
      384 },
    { { 0x00, 0x00, 0x00 },
      0,
      1280,
      4,
      1,
      { 1536, 1024, 512 },
      64,
      { 3584, 1792, 896 },
      0,
      1,
      0,
      0,
      1024,
      1024,
      1280,
      384 },
    { { 0x00, 0x00, 0x00 },
      0,
      1280,
      4,
      1,
      { 1536, 1024, 512 },
      64,
      { 3584, 1792, 896 },
      0,
      1,
      0,
      0,
      1024,
      1024,
      1280,
      384 },
    { { 0x00, 0x00, 0x00 },
      0,
      1280,
      4,
      1,
      { 1536, 1024, 512 },
      64,
      { 3584, 1792, 896 },
      0,
      1,
      0,
      0,
      1024,
      1024,
      1280,
      384 },
    { { 0x00, 0x00, 0x00 },
      0,
      1280,
      4,
      1,
      { 1536, 1024, 512 },
      64,
      { 3584, 1792, 896 },
      0,
      1,
      0,
      0,
      1024,
      1024,
      1280,
      384 },
    { { 0x00, 0x00, 0x00 },
      0,
      1280,
      4,
      1,
      { 1536, 1024, 512 },
      64,
      { 3584, 1792, 896 },
      0,
      1,
      0,
      0,
      1024,
      1024,
      1280,
      384 },
    { { 0x00, 0x00, 0x00 },
      0,
      1280,
      4,
      1,
      { 1536, 1024, 512 },
      64,
      { 3584, 1792, 896 },
      0,
      1,
      0,
      0,
      1024,
      1024,
      1280,
      384 },
    { { 0x00, 0x00, 0x00 },
      0,
      1280,
      4,
      1,
      { 1536, 1024, 512 },
      64,
      { 3584, 1792, 896 },
      0,
      1,
      0,
      0,
      1024,
      1024,
      1280,
      384 },
    { { 0x00, 0x00, 0x00 },
      0,
      1280,
      4,
      1,
      { 1536, 1024, 512 },
      64,
      { 3584, 1792, 896 },
      0,
      1,
      0,
      0,
      1024,
      1024,
      1280,
      384 },
    { { 0x00, 0x00, 0x00 },
      0,
      1280,
      4,
      1,
      { 1536, 1024, 512 },
      64,
      { 3584, 1792, 896 },
      0,
      1,
      0,
      0,
      1024,
      1024,
      1280,
      384 },
};

/* 0x800FED4C */
AreaSignal g_kimotomaCavernsAreaSignals[3] = {
    { 0x3150020, 0, 0 },
    { 0x4150020, 0, 0 },
    { 0xFFFF, 0, 0 },
};

/* 0x800FED90 */
EntitySpawn g_kimotomaCavernsUnderwaterEntities[2] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_UNIT, 0x08, 0x0A, 0, 1, 0, { 96, 96, 112, 0 }, 0, 0, 0, 0 },
    { ENTITY_ACTIVE, 0, SPAWN_SMALL, 0x04, 0x20, 0, 0, 0, { 0, 0, 0, 0 }, 0, 0, 0, 0 },
};

/* clang-format off */
/* 0x800FEDB8 */
EntitySpawn g_kimotomaCavernsArea10FloatingTreasure[1] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x6F, 0, 2, 0, { 1, 32, 16, MESSAGE_KIMOTOMA_CAVERNS_FOUND_REFRACTOR }, 0, -320, 512, 2048 },
};
/* clang-format on */

void Spawner_DoNothing(SmallEntity *self);
void Spawner_DoNothing2(SmallEntity *self);
void Spawner_DoNothing3(SmallEntity *self);
void Spawner_DoNothing4(SmallEntity *self);
void Spawner_DoNothing5(SmallEntity *self);
void Spawner_DoNothing6(SmallEntity *self);
void Spawner_DoNothing7(SmallEntity *self);
void Spawner_DoNothing8(SmallEntity *self);
void Spawner_DoNothing9(SmallEntity *self);

/* 0x800FF6E8 */
SmallEntityFunc g_kimotomaCavernsSpawnerVariants[] = {
    Spawner_DoNothing,  Spawner_DoNothing2, Spawner_DoNothing3, Spawner_DoNothing4, Spawner_DoNothing5,
    Spawner_DoNothing6, Spawner_DoNothing7, Spawner_DoNothing8, Spawner_DoNothing9,
};

void UpdateCavernsArea0(StageEventState *state);
void UpdateCavernsArea1(StageEventState *state);
void UpdateCavernsArea2(StageEventState *state);
void UpdateCavernsArea3(StageEventState *state);
void UpdateCavernsArea4(StageEventState *state);
void UpdateCavernsArea5(StageEventState *state);
void UpdateCavernsArea6(StageEventState *state);
void UpdateKimotomaCavernsArea7(StageEventState *state);
void UpdateCavernsArea8(StageEventState *state);
void UpdateKimotomaCavernsArea9(StageEventState *state);
void UpdateKimotomaCavernsArea10(StageEventState *state);
void UpdateGroundDebris(Unit *state);
void UpdateAttachedGlow(Unit *state);
void UpdateEnergyBallBurst(Unit *self);
void UpdateScreenWave2(Unit *self);

/* 0x800FED64 */
StageAreaUpdate g_kimotomaCavernsAreaUpdates[] = {
    UpdateCavernsArea0, UpdateCavernsArea1,         UpdateCavernsArea2,          UpdateCavernsArea3,
    UpdateCavernsArea4, UpdateCavernsArea5,         UpdateCavernsArea6,          UpdateKimotomaCavernsArea7,
    UpdateCavernsArea8, UpdateKimotomaCavernsArea9, UpdateKimotomaCavernsArea10,
};

/* 0x800FD66C */
/* clang-format off */
UnitFunc g_kimotomaCavernsUnitTypes[16] = {
    0, UpdateGroundDebris, 0, 0, 0, 0, UpdateAttachedGlow, 0,
    UpdateEnergyBallBurst, 0, UpdateScreenWave2, 0, 0, 0, 0, 0,
};
/* clang-format on */

/* The tables a load of their file puts back */
const FileTable g_fileTables_stage_kimotoma_caverns_data[] = {
    {"DAT/ST50T.BIN", &g_kimotomaCavernsAreaSignals, sizeof(g_kimotomaCavernsAreaSignals)},
    {0},
};
