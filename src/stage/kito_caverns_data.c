#include "background_layer_data.h"
#include "area_signal.h"
#include "cavern_stages.h"
#include "entity.h"
#include "entity_pool_updates.h"
#include "entity_spawn.h"
#include "flag_names.h"
#include "game_functions.h"
#include "game_globals.h"
#include "handler_tables.h"
#include "miitan_callbacks.h"
#include "stage_event_state.h"
#include "stage_tables.h"
#include "state_tables.h"
#include "scalar_types.h"

#include "player.h"
#include "treasure_chest_contents.h"
#include "area_camera.h"
#include "map_render_settings.h"
#include "scene_script.h"
#include "area_door.h"
#include "callbacks.h"
#include "message_ids.h"
void UpdateFingerii(Actor *self);
void UpdateTreasureChest(Actor *self);
void UpdateTreasureChest_Tutorial(Actor *self);
void UpdateMammoo(Actor *self);
void UpdateSukaritt(Actor *self);
void UpdateAmistal(Actor *self);
void UpdateSharukurusu(Actor *self);
void UpdateMiroc(Actor *self);
void UpdateFloatingTreasure(Actor *self);
void UpdateRisingSmoke(Model *self);
void UpdateRuinsElevator(Model *self);
void UpdateSmallAmistal(Model *self);
void UpdateFingeriiEnergyBall(SceneObject *self);
void UpdateFingeriiChargeArcs(Unit *self);
void UpdateAttachedGlow(Unit *self);
void UpdateFingeriiEnergyRing(Unit *self);
void RunDoorScene6(EventScene *scene);
void RunEventScene14(EventScene *scene);

/* 0x800FCBC4 */
ActorFunc g_kitoCavernsFingeriiSubtypes[] = {
    UpdateFingerii,
};

/* 0x800FCBC8 */
ActorFunc g_kitoCavernsTreasureChestSubtypes[] = {
    UpdateTreasureChest,
};

/* 0x800FCBCC */
ActorFunc g_kitoCavernsMammooSubtypes[] = {
    0, 0, 0, 0, UpdateMammoo,
};

/* 0x800FCBE0 */
ActorFunc g_kitoCavernsSukarittSubtypes[] = {
    UpdateSukaritt,
};

/* 0x800FCBE4 */
ActorFunc g_kitoCavernsAmistalSubtypes[] = {
    UpdateAmistal,
};

/* 0x800FCBE8 */
ActorFunc g_kitoCavernsSharukurusuSubtypes[] = {
    UpdateSharukurusu,
};

/* 0x800FCBEC */
ActorFunc g_kitoCavernsMirocSubtypes[] = {
    UpdateMiroc,
};

/* 0x800FCBF0 */
ActorFunc g_kitoCavernsFloatingTreasureSubtypes[] = {
    UpdateFloatingTreasure,
};

/* 0x800FCDB4 */
ModelFunc g_kitoCavernsRisingSmokeSubtypes[] = {
    UpdateRisingSmoke,
};

/* 0x800FCDB8 */
ModelFunc g_kitoCavernsMiitanSubtypes[] = {
    UpdateMiitan,
};

/* 0x800FCDBC */
ModelFunc g_kitoCavernsRuinsElevatorSubtypes[] = {
    UpdateRuinsElevator,
};

/* 0x800FCDC0 */
ModelFunc g_kitoCavernsSmallAmistalSubtypes[] = {
    UpdateSmallAmistal,
};

/* 0x800FCE84 */
SceneObjectFunc g_kitoCavernsObjectTypes[] = {
    0, 0, 0, 0, UpdateFingeriiEnergyBall, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
};

/* 0x800FCEC4 */
UnitFunc g_kitoCavernsUnitTypes[] = {
    0, 0, 0, 0, UpdateFingeriiChargeArcs, 0, UpdateAttachedGlow, 0, 0, 0, 0, 0, 0, UpdateFingeriiEnergyRing, 0, 0,
};

/* 0x800FE1B0 */
EventSceneStepFunc g_kitoCavernsEventScenes[] = {
    0, 0, 0, 0, 0, 0, RunDoorScene6, 0, 0, 0, 0, 0, 0, 0, RunEventScene14,
};

void UpdateCavernsArea0(StageEventState *state);
void UpdateCavernsArea1(StageEventState *state);
void UpdateCavernsArea2(StageEventState *state);
void UpdateCavernsArea3(StageEventState *state);
void UpdateCavernsArea4(StageEventState *state);
void UpdateCavernsArea5(StageEventState *state);
void UpdateCavernsArea6(StageEventState *state);
void UpdateKitoCavernsArea7(StageEventState *state);
void UpdateCavernsArea8(StageEventState *state);
void UpdateKitoCavernsArea9(StageEventState *state);
void UpdateKitoCavernsArea10(StageEventState *state);
void UpdateKitoCavernsArea11(StageEventState *state);
void UpdateKitoCavernsArea12(StageEventState *state);
void CheckEventSceneRequest(StageEventState *state);

/* 0x800FE62C */
StageAreaUpdate g_kitoCavernsAreaUpdates[] = {
    UpdateCavernsArea0,      UpdateCavernsArea1,     UpdateCavernsArea2,      UpdateCavernsArea3,
    UpdateCavernsArea4,      UpdateCavernsArea5,     UpdateCavernsArea6,      UpdateKitoCavernsArea7,
    UpdateCavernsArea8,      UpdateKitoCavernsArea9, UpdateKitoCavernsArea10, UpdateKitoCavernsArea11,
    UpdateKitoCavernsArea12, CheckEventSceneRequest,
};

extern ActorFunc g_kitoCavernsFingeriiSubtypes[];
extern ActorFunc g_kitoCavernsTreasureChestSubtypes[];
extern ActorFunc g_kitoCavernsMammooSubtypes[];
extern ActorFunc g_kitoCavernsSukarittSubtypes[];
extern ActorFunc g_kitoCavernsAmistalSubtypes[];
extern ActorFunc g_kitoCavernsSharukurusuSubtypes[];
extern ActorFunc g_kitoCavernsMirocSubtypes[];
extern ActorFunc g_kitoCavernsFloatingTreasureSubtypes[];
extern ModelFunc g_kitoCavernsRisingSmokeSubtypes[];
extern ModelFunc g_kitoCavernsMiitanSubtypes[];
extern ModelFunc g_kitoCavernsRuinsElevatorSubtypes[];

/* 0x800FCBF4 */
ActorFunc *g_kitoCavernsActorTypes[112] = {
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,                             /* 0x00..0x07 */
    g_kitoCavernsFingeriiSubtypes, /* 0x08 */
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,                                  /* 0x09..0x14 */
    g_kitoCavernsTreasureChestSubtypes, /* 0x15 */
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,                             /* 0x16..0x33 */
    g_kitoCavernsMammooSubtypes,   /* 0x34 */
    0,                             /* 0x35 */
    g_kitoCavernsSukarittSubtypes, /* 0x36 */
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,                            /* 0x37..0x4E */
    g_kitoCavernsAmistalSubtypes, /* 0x4F */
    0,
    0,
    0,                                /* 0x50..0x52 */
    g_kitoCavernsSharukurusuSubtypes, /* 0x53 */
    0,
    0,                          /* 0x54..0x55 */
    g_kitoCavernsMirocSubtypes, /* 0x56 */
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,                                    /* 0x57..0x6E */
    g_kitoCavernsFloatingTreasureSubtypes /* 0x6F */
};

/* 0x800FCDC4 */
ModelFunc *g_kitoCavernsModelTypes[48] = {
    /* 0x00 */ 0,
    0,
    0,
    g_kitoCavernsRisingSmokeSubtypes,
    g_kitoCavernsMiitanSubtypes,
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
    g_kitoCavernsRuinsElevatorSubtypes,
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
    g_kitoCavernsSmallAmistalSubtypes,
    0,
    0,
    0,
    0
};

/* 0x800FDD60 */
SpawnTrigger g_kitoCavernsArea0SpawnTriggers[1] = {
    { LIST_END },
};

/* 0x800FDD68 */
SpawnTrigger *g_kitoCavernsSpawnTriggers[14] = { g_kitoCavernsArea0SpawnTriggers, g_kitoCavernsArea0SpawnTriggers,
                                                 g_kitoCavernsArea0SpawnTriggers, g_kitoCavernsArea0SpawnTriggers,
                                                 g_kitoCavernsArea0SpawnTriggers, g_kitoCavernsArea0SpawnTriggers,
                                                 g_kitoCavernsArea0SpawnTriggers, g_kitoCavernsArea0SpawnTriggers,
                                                 g_kitoCavernsArea0SpawnTriggers, g_kitoCavernsArea0SpawnTriggers,
                                                 g_kitoCavernsArea0SpawnTriggers, g_kitoCavernsArea0SpawnTriggers,
                                                 g_kitoCavernsArea0SpawnTriggers, g_kitoCavernsArea0SpawnTriggers };

extern GroupSpawn g_kitoCavernsLayout2SpawnGroup0[];
extern GroupSpawn g_kitoCavernsLayout2SpawnGroup1[];
extern GroupSpawn g_kitoCavernsLayout2SpawnGroup2[];
extern GroupSpawn g_kitoCavernsLayout2SpawnGroup3[];
extern GroupSpawn g_kitoCavernsLayout2SpawnGroup4[];
extern GroupSpawn g_kitoCavernsLayout2SpawnGroup5[];
extern GroupSpawn g_kitoCavernsLayout2SpawnGroup6[];
extern GroupSpawn g_kitoCavernsLayout2SpawnGroup7[];
extern GroupSpawn g_kitoCavernsLayout2SpawnGroup8[];
extern GroupSpawn g_kitoCavernsLayout2SpawnGroup9[];
extern GroupSpawn g_kitoCavernsLayout2SpawnGroup10[];
extern GroupSpawn g_kitoCavernsLayout3SpawnGroup0[];
extern GroupSpawn g_kitoCavernsLayout3SpawnGroup1[];
extern GroupSpawn g_kitoCavernsLayout3SpawnGroup2[];
extern GroupSpawn g_kitoCavernsLayout3SpawnGroup3[];
extern GroupSpawn g_kitoCavernsLayout3SpawnGroup4[];
extern GroupSpawn g_kitoCavernsLayout3SpawnGroup5[];
extern GroupSpawn g_kitoCavernsLayout3SpawnGroup6[];
extern GroupSpawn g_kitoCavernsLayout3SpawnGroup7[];
extern GroupSpawn g_kitoCavernsLayout3SpawnGroup8[];
extern GroupSpawn g_kitoCavernsLayout3SpawnGroup9[];
extern GroupSpawn g_kitoCavernsLayout3SpawnGroup10[];
extern GroupSpawn g_kitoCavernsSpawnGroup0[];
extern GroupSpawn g_kitoCavernsSpawnGroup1[];
extern GroupSpawn g_kitoCavernsSpawnGroup2[];
extern GroupSpawn g_kitoCavernsSpawnGroup3[];
extern GroupSpawn g_kitoCavernsSpawnGroup4[];
extern GroupSpawn g_kitoCavernsSpawnGroup5[];
extern GroupSpawn g_kitoCavernsSpawnGroup6[];
extern GroupSpawn g_kitoCavernsSpawnGroup7[];
extern GroupSpawn g_kitoCavernsSpawnGroup8[];
extern GroupSpawn g_kitoCavernsSpawnGroup9[];
extern GroupSpawn g_kitoCavernsSpawnGroup10[];

/* 0x800FD5BC */
GroupSpawn *g_kitoCavernsSpawnGroups[11] = {
    g_kitoCavernsSpawnGroup0, g_kitoCavernsSpawnGroup1, g_kitoCavernsSpawnGroup2,  g_kitoCavernsSpawnGroup3,
    g_kitoCavernsSpawnGroup4, g_kitoCavernsSpawnGroup5, g_kitoCavernsSpawnGroup6,  g_kitoCavernsSpawnGroup7,
    g_kitoCavernsSpawnGroup8, g_kitoCavernsSpawnGroup9, g_kitoCavernsSpawnGroup10,
};

/* 0x800FD990 */
GroupSpawn *g_kitoCavernsLayout2SpawnGroups[11] = {
    g_kitoCavernsLayout2SpawnGroup0, g_kitoCavernsLayout2SpawnGroup1,  g_kitoCavernsLayout2SpawnGroup2,
    g_kitoCavernsLayout2SpawnGroup3, g_kitoCavernsLayout2SpawnGroup4,  g_kitoCavernsLayout2SpawnGroup5,
    g_kitoCavernsLayout2SpawnGroup6, g_kitoCavernsLayout2SpawnGroup7,  g_kitoCavernsLayout2SpawnGroup8,
    g_kitoCavernsLayout2SpawnGroup9, g_kitoCavernsLayout2SpawnGroup10,
};

/* 0x800FDD34 */
GroupSpawn *g_kitoCavernsLayout3SpawnGroups[11] = {
    g_kitoCavernsLayout3SpawnGroup0, g_kitoCavernsLayout3SpawnGroup1,  g_kitoCavernsLayout3SpawnGroup2,
    g_kitoCavernsLayout3SpawnGroup3, g_kitoCavernsLayout3SpawnGroup4,  g_kitoCavernsLayout3SpawnGroup5,
    g_kitoCavernsLayout3SpawnGroup6, g_kitoCavernsLayout3SpawnGroup7,  g_kitoCavernsLayout3SpawnGroup8,
    g_kitoCavernsLayout3SpawnGroup9, g_kitoCavernsLayout3SpawnGroup10,
};

/* 0x800FE60C */
PaletteFadeKey g_kitoCavernsPaletteFade0Steps[2] = {
    { 0xA0, 0x00, 30, 0 },
    { 0xA1, 0x00, 30, PALETTE_FADE_JUMP | 0 },
};

/* 0x800FE614 */
PaletteFadeKey g_kitoCavernsPaletteFade1Steps[2] = {
    { 0xD0, 0x00, 30, 0 },
    { 0xD1, 0x00, 30, PALETTE_FADE_JUMP | 0 },
};

/* 0x800FE61C */
StagePaletteFade g_kitoCavernsPaletteFades[2] = {
    { g_kitoCavernsPaletteFade0Steps, 0 },
    { g_kitoCavernsPaletteFade1Steps, 0 },
};

/* clang-format off */
EntitySpawn g_kitoCavernsArea0Entities[3] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_PLAYER, 0x01, 0x00, 0, 0, 0, { 0, 0, 0, 0 }, 0, -1, 3072, 0 }, /* MegaMan */
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_MODEL, 0x00, 0x19, 0, 0, 0, { 1, 0, 0, 0 }, 0, 0, 3072, 0 }, /* ruins elevator */
    { LIST_END },
};
/* clang-format on */

/* clang-format off */
EntitySpawn g_kitoCavernsArea1Entities[2] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_PLAYER, 0x01, 0x00, 0, 0, 0, { 0, 0, 0, 0 }, -1024, -1, 0, 3072 }, /* MegaMan */
    { LIST_END },
};
/* clang-format on */

/* clang-format off */
EntitySpawn g_kitoCavernsArea2Entities[2] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_PLAYER, 0x01, 0x00, 0, 0, 0, { 0, 0, 0, 0 }, 2560, -1, 1536, 0 }, /* MegaMan */
    { LIST_END },
};
/* clang-format on */

/* clang-format off */
EntitySpawn g_kitoCavernsArea3Entities[2] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_PLAYER, 0x01, 0x00, 0, 0, 0, { 0, 0, 0, 0 }, -2560, -1, -1536, 2048 }, /* MegaMan */
    { LIST_END },
};
/* clang-format on */

/* clang-format off */
EntitySpawn g_kitoCavernsArea4Entities[2] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_PLAYER, 0x01, 0x00, 0, 0, 0, { 0, 0, 0, 0 }, -1536, -1, 3584, 3072 }, /* MegaMan */
    { LIST_END },
};
/* clang-format on */

/* clang-format off */
EntitySpawn g_kitoCavernsArea5Entities[3] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_PLAYER, 0x01, 0x00, 0, 0, 0, { 0, 0, 0, 0 }, -1024, -1, 1536, 0 }, /* MegaMan */
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_MODEL, 0x00, 0x19, 0, 0, 0, { 7, 1, 0, 0 }, 0, 0, -2560, 2048 }, /* ruins elevator */
    { LIST_END },
};
/* clang-format on */

/* clang-format off */
EntitySpawn g_kitoCavernsArea6Entities[2] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_PLAYER, 0x01, 0x00, 0, 0, 0, { 0, 0, 0, 0 }, -2048, -1, -2560, 2048 }, /* MegaMan */
    { LIST_END },
};
/* clang-format on */

/* clang-format off */
EntitySpawn g_kitoCavernsArea7Entities[2] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_PLAYER, 0x01, 0x00, 0, 0, 0, { 0, 0, 0, 0 }, -2048, -1, 0, 3072 }, /* MegaMan */
    { LIST_END },
};
/* clang-format on */

/* clang-format off */
EntitySpawn g_kitoCavernsArea8Entities[3] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_PLAYER, 0x01, 0x00, 0, 0, 0, { 0, 0, 0, 0 }, 1536, -1, -1024, 2048 }, /* MegaMan */
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x00, 0x15, 0, 49, 0, { 0, 0, 0, 0 }, -4736, 0, 2048, 3072 }, /* treasure chest */
    { LIST_END },
};
/* clang-format on */

/* clang-format off */
EntitySpawn g_kitoCavernsArea9Entities[2] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_PLAYER, 0x01, 0x00, 0, 0, 0, { 0, 0, 0, 0 }, -1536, -1537, -3584, 3072 }, /* MegaMan */
    { LIST_END },
};
/* clang-format on */

/* clang-format off */
EntitySpawn g_kitoCavernsArea10Entities[2] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_PLAYER, 0x01, 0x00, 0, 0, 0, { 0, 0, 0, 0 }, -3584, -1, 1024, 0 }, /* MegaMan */
    { LIST_END },
};
/* clang-format on */

/* clang-format off */
EntitySpawn g_kitoCavernsArea11Entities[2] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_PLAYER, 0x01, 0x00, 0, 0, 0, { 0, 0, 0, 0 }, -2048, -1, 0, 3072 }, /* MegaMan */
    { LIST_END },
};
/* clang-format on */

/* clang-format off */
EntitySpawn g_kitoCavernsArea12Entities[3] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_PLAYER, 0x01, 0x00, 0, 0, 0, { 0, 0, 0, 0 }, -512, -1, 0, 3072 }, /* MegaMan */
    { ENTITY_ACTIVE, 0, SPAWN_COMMON_UNIT, 0x00, 0x02, 0, 0, 0, { 1, 0, 0, 0 }, 0, 0, 0, 0 },
    { LIST_END },
};
/* clang-format on */

/* clang-format off */
EntitySpawn g_kitoCavernsArea13Entities[6] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_PLAYER, 0x01, 0x00, 0, 0, 0, { 0, 0, 0, 0 }, 0, -1, -3072, 2048 }, /* MegaMan */
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_MODEL, 0x00, 0x19, 0, 0, 0, { 6, 0, 0, 0 }, 0, 0, -3072, 2048 }, /* ruins elevator */
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x00, 0x15, 0, 50, 0, { 0, 0, 0, 0 }, 0, 0, 3072, 0 }, /* treasure chest */
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x00, 0x15, 0, 51, 0, { 0, 0, 0, 0 }, 5120, 0, -2048, 1024 }, /* treasure chest */
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x00, 0x15, 0, 52, 0, { 0, 0, 0, 0 }, -5120, 0, -2048, 3072 }, /* treasure chest */
    { LIST_END },
};
/* clang-format on */

/* 0x800FD284 */
EntitySpawn *g_kitoCavernsAreaEntities[14] = {
    g_kitoCavernsArea0Entities,  g_kitoCavernsArea1Entities, g_kitoCavernsArea2Entities,  g_kitoCavernsArea3Entities,
    g_kitoCavernsArea4Entities,  g_kitoCavernsArea5Entities, g_kitoCavernsArea6Entities,  g_kitoCavernsArea7Entities,
    g_kitoCavernsArea8Entities,  g_kitoCavernsArea9Entities, g_kitoCavernsArea10Entities, g_kitoCavernsArea11Entities,
    g_kitoCavernsArea12Entities, g_kitoCavernsArea13Entities
};

/* 0x800FD2BC */
AreaDoor g_kitoCavernsNoDoors[1] = {
    { LIST_END },
};

AreaDoor g_kitoCavernsArea0Doors[3] = {
    { 0x00, 0, 0, 0, MESSAGE_DOOR_LOCKED, 0x22, 0, { 0, 0, 3072, 2048 }, { -10496, -1, 9536, 0 } },
    { 0x00, 0, 0, 0, MESSAGE_DOOR_LOCKED, 0x4F, 1, { 2496, 0, -3072, 3072 }, { -1472, 0, 0, 3072 } },
    { LIST_END },
};

AreaDoor g_kitoCavernsArea1Doors[5] = {
    { 0x00, 0, 0, 0, MESSAGE_DOOR_LOCKED, 0x4F, 0, { -1472, 0, 0, 1024 }, { 2496, 0, -3072, 1024 } },
    { 0x00, 0, 0, 0, MESSAGE_DOOR_LOCKED, 0x4F, 2, { 0, 0, -1472, 0 }, { 2560, 0, 1984, 0 } },
    { 0x00, 0, 0, 0, MESSAGE_DOOR_LOCKED, 0x4F, 3, { 0, 0, 1472, 2048 }, { -2560, 0, -1984, 2048 } },
    { 0x00, 0, 0, 0, MESSAGE_DOOR_LOCKED, 0x4F, 4, { 1472, 0, 0, 3072 }, { -1984, 0, 3584, 3072 } },
    { LIST_END },
};

AreaDoor g_kitoCavernsArea2Doors[2] = {
    { 0x00, 0, 0, 0, MESSAGE_DOOR_LOCKED, 0x4F, 1, { 2560, 0, 1984, 2048 }, { 0, 0, -1472, 2048 } },
    { LIST_END },
};

AreaDoor g_kitoCavernsArea3Doors[2] = {
    { 0x00, 0, 0, 0, MESSAGE_DOOR_LOCKED, 0x4F, 1, { -2560, 0, -1984, 0 }, { 0, 0, 1472, 0 } },
    { LIST_END },
};

AreaDoor g_kitoCavernsArea4Doors[3] = {
    { 0x00, 0, 0, 0, MESSAGE_DOOR_LOCKED, 0x4F, 1, { -1984, 0, 3584, 1024 }, { 1472, 0, 0, 1024 } },
    { 0x00, 0, 0, 0, MESSAGE_DOOR_LOCKED, 0x4F, 5, { 2560, 0, -3008, 0 }, { -1024, 0, 1984, 0 } },
    { LIST_END },
};

AreaDoor g_kitoCavernsArea5Doors[4] = {
    { 0x00, 0, 0, 0, MESSAGE_DOOR_LOCKED, 0x4F, 13, { 0, 0, -2560, 0 }, { 0, -1, -3072, 2048 } },
    { 0x00, 0, 0, 0, MESSAGE_DOOR_LOCKED, 0x4F, 4, { -1024, 0, 1984, 2048 }, { 2560, 0, -3008, 2048 } },
    { 0x00, 0, 0, 0, MESSAGE_DOOR_LOCKED, 0x4F, 6, { 1024, 0, 1984, 2048 }, { -2048, 0, -3008, 2048 } },
    { LIST_END },
};

AreaDoor g_kitoCavernsArea6Doors[3] = {
    { 0x00, 0, 0, 0, MESSAGE_DOOR_LOCKED, 0x4F, 5, { -2048, 0, -3008, 0 }, { 1024, 0, 1984, 0 } },
    { 0x00, 0, 0, 0, MESSAGE_DOOR_LOCKED, 0x4F, 7, { 1472, 0, 3584, 3072 }, { -2496, 0, 0, 3072 } },
    { LIST_END },
};

AreaDoor g_kitoCavernsArea7Doors[5] = {
    { 0x00, 0, 0, 0, MESSAGE_DOOR_LOCKED, 0x4F, 6, { -2496, 0, 0, 1024 }, { 1472, 0, 3584, 1024 } },
    { 0x00, 0, 0, 0, MESSAGE_DOOR_LOCKED, 0x4F, 8, { -1024, 0, 2496, 2048 }, { 1536, 0, -1472, 2048 } },
    { 0x00, 0, 0, 0, MESSAGE_DOOR_LOCKED, 0x4F, 9, { 2496, 0, -1024, 3072 }, { -1984, -1536, -3584, 3072 } },
    { 0x00, 0, 0, 0, MESSAGE_DOOR_LOCKED, 0x4F, 10, { 1024, 0, -2496, 0 }, { -3584, 0, 1472, 0 } },
    { LIST_END },
};

AreaDoor g_kitoCavernsArea8Doors[2] = {
    { 0x00, 0, 0, 0, MESSAGE_DOOR_LOCKED, 0x4F, 7, { 1536, 0, -1472, 0 }, { -1024, 0, 2496, 0 } },
    { LIST_END },
};

AreaDoor g_kitoCavernsArea9Doors[2] = {
    { 0x00, 0, 0, 0, MESSAGE_DOOR_LOCKED, 0x4F, 7, { -1984, -1536, -3584, 1024 }, { 2496, 0, -1024, 1024 } },
    { LIST_END },
};

AreaDoor g_kitoCavernsArea10Doors[3] = {
    { 0x00, 0, 0, 0, MESSAGE_DOOR_LOCKED, 0x4F, 7, { -3584, 0, 1472, 2048 }, { 1024, 0, -2496, 2048 } },
    { 0x00, 0, 0, 0, MESSAGE_DOOR_LOCKED, 0x4F, 11, { 3008, -1536, -2048, 3072 }, { -2496, 0, 0, 3072 } },
    { LIST_END },
};

AreaDoor g_kitoCavernsArea11Doors[3] = {
    { 0x00, 0, 0, 0, MESSAGE_DOOR_LOCKED, 0x4F, 10, { -2496, 0, 0, 1024 }, { 3008, -1536, -2048, 1024 } },
    { 0x00, 0, 0, 0, MESSAGE_DOOR_LOCKED, 0x4F, 12, { 2496, 0, 0, 3072 }, { -960, 0, 0, 3072 } },
    { LIST_END },
};

AreaDoor g_kitoCavernsArea12Doors[2] = {
    { 0x00, 0, 0, 0, MESSAGE_DOOR_LOCKED, 0x4F, 11, { -960, 0, 0, 1024 }, { 2496, 0, 0, 1024 } },
    { LIST_END },
};

AreaDoor g_kitoCavernsArea13Doors[2] = {
    { 0x00, 0, 0, 0, MESSAGE_DOOR_LOCKED, 0x4F, 5, { 0, 0, -3072, 0 }, { 0, -1, -2560, 2048 } },
    { LIST_END },
};

/* 0x800FE178 */
AreaDoor *g_kitoCavernsAreaDoors[14] = { g_kitoCavernsArea0Doors,  g_kitoCavernsArea1Doors,  g_kitoCavernsArea2Doors,
                                         g_kitoCavernsArea3Doors,  g_kitoCavernsArea4Doors,  g_kitoCavernsArea5Doors,
                                         g_kitoCavernsArea6Doors,  g_kitoCavernsArea7Doors,  g_kitoCavernsArea8Doors,
                                         g_kitoCavernsArea9Doors,  g_kitoCavernsArea10Doors, g_kitoCavernsArea11Doors,
                                         g_kitoCavernsArea12Doors, g_kitoCavernsArea13Doors };

extern const TreasureChestContents g_treasureChestContents0[];

/* 0x800FE98C */
extern const TreasureChestContents *g_treasureChestContents[1];

void Mammoo_Variant1_Init(Actor *self);
void Mammoo_Variant1_RunStep(Actor *self);
void RemoveActorState(struct Actor *self);

/* 0x800FE9C0 */
extern ActorFunc g_mammooVariant1States[];

extern ActorFunc g_mammooVariant0States[];
extern ActorFunc g_mammooVariant4States[];

/* 0x800FE9D8 */
extern ActorFunc *g_mammooVariantStates[5];

void Sukaritt_Init(Actor *self);
void Sukaritt_Roam(Actor *self);
void Sukaritt_RunCarriedSteps(Actor *self);
void Sukaritt_ExplodeAndDropPickups(Actor *self);
void Sukaritt_RemoveActorState(Actor *self);

/* 0x800FEA70 */
extern ActorFunc g_sukarittStates[];

/* 0x800FCF04 */
SmallEntityFunc g_kitoCavernsSmallTypes[16] = {
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
};

/* 0x800FCF44 */
BackgroundLayerSettings **g_kitoCavernsBackgroundLayers[] = {
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
};

/* 0x800FCF7C */
uint32_t *g_kitoCavernsBackdrops[] = {
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
};

/* clang-format off */
/* 0x800FD2D4 */
GroupSpawn g_kitoCavernsSpawnGroup0[6] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_MODEL, 0x02, 0x04, 0, 0, 0, { 0, 0, 0, 0 }, -128, -256, -1280, 2048, 1 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_MODEL, 0x02, 0x04, 0, 0, 0, { 0, 0, 0, 0 }, 128, -192, -2048, 2048, 2 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_MODEL, 0x02, 0x04, 0, 0, 0, { 0, 0, 0, 0 }, -128, -192, -2304, 2048, 3 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_MODEL, 0x02, 0x04, 0, 0, 0, { 0, 0, 0, 0 }, -1280, -256, -3072, 3072, 4 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_MODEL, 0x02, 0x04, 0, 0, 0, { 0, 0, 0, 0 }, 1024, -192, -3072, 1024, 5 },
    { LIST_END },
};
/* clang-format on */

/* 0x800FD364 */
GroupSpawn g_kitoCavernsSpawnGroup1[1] = {
    { LIST_END },
};

/* clang-format off */
/* 0x800FD37C */
GroupSpawn g_kitoCavernsSpawnGroup2[2] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x4F, 0, 0, 0, { 58, 66, 58, 59 }, -2048, -256, -2560, 3072, 17 },
    { LIST_END },
};
/* clang-format on */

/* 0x800FD3AC */
GroupSpawn g_kitoCavernsSpawnGroup3[2] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x08, 0, 1, 5, { 0, 0, 0, 0 }, 2304, 0, 2560, 1024, 25 },
    { LIST_END },
};

/* 0x800FD3DC */
GroupSpawn g_kitoCavernsSpawnGroup4[2] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x34, 4, 0, 6, { 0, 10, 0, 0 }, 2560, 0, -2048, 2048, 33 },
    { LIST_END },
};

/* 0x800FD40C */
GroupSpawn g_kitoCavernsSpawnGroup5[3] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x36, 0, 0, 0, { 0, 0, 0, 0 }, 1024, 0, -1536, 2048, 41 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x36, 0, 0, 0, { 0, 0, 0, 0 }, -1024, 0, -1536, 2048, 42 },
    { LIST_END },
};

/* 0x800FD454 */
GroupSpawn g_kitoCavernsSpawnGroup6[3] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x08, 0, 1, 5, { 0, 0, 0, 0 }, -2048, 0, -512, 0, 49 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x08, 0, 1, 5, { 0, 0, 0, 0 }, -2048, 0, 3584, 0, 50 },
    { LIST_END },
};

/* 0x800FD49C */
GroupSpawn g_kitoCavernsSpawnGroup7[2] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x53, 0, 1, 0, { 0, 0, 0, 0 }, -512, 0, 0, 1024, 57 },
    { LIST_END },
};

/* 0x800FD4CC */
GroupSpawn g_kitoCavernsSpawnGroup8[2] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x34, 4, 0, 6, { 0, 22, 0, 0 }, -4096, 0, 2048, 3072, 65 },
    { LIST_END },
};

/* clang-format off */
/* 0x800FD4FC */
GroupSpawn g_kitoCavernsSpawnGroup9[5] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_MODEL, 0x02, 0x04, 0, 0, 0, { 0, 0, 0, 0 }, 1536, -1792, -2816, 0, 73 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_MODEL, 0x02, 0x04, 0, 0, 0, { 0, 0, 0, 0 }, 1344, -1920, -2560, 0, 74 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_MODEL, 0x02, 0x04, 0, 0, 0, { 0, 0, 0, 0 }, 1728, -1792, -2304, 0, 75 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x4F, 0, 0, 0, { 64, 69, 66, 71 }, 1536, -256, 3328, 0, 76 },
    { LIST_END },
};
/* clang-format on */

/* clang-format off */
/* 0x800FD574 */
GroupSpawn g_kitoCavernsSpawnGroup10[3] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x4F, 0, 0, 0, { 56, 59, 59, 63 }, -3584, -256, -2048, 2048, 81 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x4F, 0, 0, 0, { 64, 69, 59, 60 }, 1536, -1792, -2048, 1024, 82 },
    { LIST_END },
};
/* clang-format on */

/* clang-format off */
/* 0x800FD5E8 */
GroupSpawn g_kitoCavernsLayout2SpawnGroup0[7] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_MODEL, 0x02, 0x04, 0, 0, 0, { 0, 0, 0, 0 }, 0, -192, -3072, 2048, 1 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_MODEL, 0x02, 0x04, 0, 0, 0, { 0, 0, 0, 0 }, -512, -224, -2944, 2560, 2 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_MODEL, 0x02, 0x04, 0, 0, 0, { 0, 0, 0, 0 }, -1024, -160, -3072, 2048, 3 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_MODEL, 0x02, 0x04, 0, 0, 0, { 0, 0, 0, 0 }, 1024, -128, -3200, 1536, 4 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_MODEL, 0x02, 0x04, 0, 0, 0, { 0, 0, 0, 0 }, 1024, -192, -3072, 1536, 5 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_MODEL, 0x02, 0x04, 0, 0, 0, { 0, 0, 0, 0 }, 1536, -144, -3328, 1024, 6 },
    { LIST_END },
};
/* clang-format on */

/* 0x800FD690 */
GroupSpawn g_kitoCavernsLayout2SpawnGroup1[1] = {
    { LIST_END },
};

/* clang-format off */
/* 0x800FD6A8 */
GroupSpawn g_kitoCavernsLayout2SpawnGroup2[2] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x4F, 0, 0, 0, { 58, 66, 58, 59 }, -2048, -256, -2560, 3072, 17 },
    { LIST_END },
};
/* clang-format on */

/* clang-format off */
/* 0x800FD6D8 */
GroupSpawn g_kitoCavernsLayout2SpawnGroup3[5] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_MODEL, 0x02, 0x04, 0, 0, 0, { 0, 0, 0, 0 }, -1536, -224, -640, 1024, 25 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_MODEL, 0x02, 0x04, 0, 0, 0, { 0, 0, 0, 0 }, -1280, -256, -384, 1024, 26 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_MODEL, 0x02, 0x04, 0, 0, 0, { 0, 0, 0, 0 }, -1024, -160, -512, 1024, 27 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x4F, 0, 0, 0, { 65, 69, 68, 69 }, 2048, -256, 2560, 1024, 28 },
    { LIST_END },
};
/* clang-format on */

/* 0x800FD750 */
GroupSpawn g_kitoCavernsLayout2SpawnGroup4[2] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x34, 4, 0, 6, { 0, 10, 0, 0 }, 2560, 0, -2048, 2048, 33 },
    { LIST_END },
};

/* clang-format off */
/* 0x800FD780 */
GroupSpawn g_kitoCavernsLayout2SpawnGroup5[6] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x4F, 0, 0, 0, { 63, 67, 58, 61 }, 512, -256, -2048, 2048, 41 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x4F, 0, 0, 0, { 61, 64, 58, 61 }, -512, -256, -2048, 2048, 42 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_MODEL, 0x02, 0x04, 0, 0, 0, { 0, 0, 0, 0 }, -256, -224, -1024, 2048, 43 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_MODEL, 0x02, 0x04, 0, 0, 0, { 0, 0, 0, 0 }, -1024, -256, -1472, 2048, 44 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_MODEL, 0x02, 0x04, 0, 0, 0, { 0, 0, 0, 0 }, 768, -160, -1280, 2048, 45 },
    { LIST_END },
};
/* clang-format on */

/* 0x800FD810 */
GroupSpawn g_kitoCavernsLayout2SpawnGroup6[2] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x08, 0, 1, 5, { 0, 0, 0, 0 }, -2048, 0, 1536, 0, 49 },
    { LIST_END },
};

/* 0x800FD840 */
GroupSpawn g_kitoCavernsLayout2SpawnGroup7[3] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x36, 0, 0, 0, { 0, 0, 0, 0 }, -1024, 0, 1024, 512, 57 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x36, 0, 0, 0, { 0, 0, 0, 0 }, 1024, 0, -512, 1536, 58 },
    { LIST_END },
};

/* 0x800FD888 */
GroupSpawn g_kitoCavernsLayout2SpawnGroup8[2] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x34, 4, 0, 6, { 0, 16, 0, 0 }, 4608, 0, 2048, 1024, 65 },
    { LIST_END },
};

/* 0x800FD8B8 */
GroupSpawn g_kitoCavernsLayout2SpawnGroup9[6] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_MODEL, 0x02, 0x04, 0, 0, 0, { 0, 0, 0, 0 }, 1024, -128, 3072, 0, 73 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_MODEL, 0x02, 0x04, 0, 0, 0, { 0, 0, 0, 0 }, 1536, -240, 3584, 0, 74 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_MODEL, 0x02, 0x04, 0, 0, 0, { 0, 0, 0, 0 }, 1024, -160, 2816, 3328, 75 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_MODEL, 0x02, 0x04, 0, 0, 0, { 0, 0, 0, 0 }, 1792, -192, 2560, 0, 76 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_MODEL, 0x02, 0x04, 0, 0, 0, { 0, 0, 0, 0 }, 2560, -224, 3584, 512, 77 },
    { LIST_END },
};

/* clang-format off */
/* 0x800FD948 */
GroupSpawn g_kitoCavernsLayout2SpawnGroup10[3] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x34, 4, 0, 6, { 0, 10, 0, 0 }, -3584, 0, -2048, 2048, 81 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x4F, 0, 0, 0, { 64, 69, 59, 60 }, 1536, -1792, -2048, 1024, 82 },
    { LIST_END },
};
/* clang-format on */

/* 0x800FD9BC */
GroupSpawn g_kitoCavernsLayout3SpawnGroup0[3] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x34, 4, 0, 6, { 0, 16, 0, 0 }, 0, 0, -2048, 2048, 1 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x08, 0, 1, 5, { 0, 0, 0, 0 }, -1536, 0, -3072, 3072, 2 },
    { LIST_END },
};

/* 0x800FDA04 */
GroupSpawn g_kitoCavernsLayout3SpawnGroup1[2] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x4F, 0, 0, 0, { 63, 66, 61, 65 }, 1024, -256, 0, 1024, 9 },
    { LIST_END },
};

/* clang-format off */
/* 0x800FDA34 */
GroupSpawn g_kitoCavernsLayout3SpawnGroup2[5] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_MODEL, 0x02, 0x04, 0, 0, 0, { 0, 0, 0, 0 }, 2432, -256, -1920, 2048, 17 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_MODEL, 0x02, 0x04, 0, 0, 0, { 0, 0, 0, 0 }, 1536, -192, -2432, 3072, 18 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_MODEL, 0x02, 0x04, 0, 0, 0, { 0, 0, 0, 0 }, 1280, -224, -2752, 3072, 19 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_MODEL, 0x02, 0x04, 0, 0, 0, { 0, 0, 0, 0 }, 512, -384, -2560, 3072, 20 },
    { LIST_END },
};
/* clang-format on */

/* 0x800FDAAC */
GroupSpawn g_kitoCavernsLayout3SpawnGroup3[2] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x08, 0, 1, 5, { 0, 0, 0, 0 }, 2304, 0, 2560, 1024, 25 },
    { LIST_END },
};

/* clang-format off */
/* 0x800FDADC */
GroupSpawn g_kitoCavernsLayout3SpawnGroup4[2] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x4F, 0, 0, 0, { 68, 69, 58, 61 }, 2560, -256, -2048, 2048, 33 },
    { LIST_END },
};
/* clang-format on */

/* clang-format off */
/* 0x800FDB0C */
GroupSpawn g_kitoCavernsLayout3SpawnGroup5[9] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_MODEL, 0x02, 0x04, 0, 0, 0, { 0, 0, 0, 0 }, -1024, -256, -2560, 2048, 41 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_MODEL, 0x02, 0x04, 0, 0, 0, { 0, 0, 0, 0 }, -1280, -192, -1536, 2560, 42 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_MODEL, 0x02, 0x04, 0, 0, 0, { 0, 0, 0, 0 }, -1792, -224, -1792, 2304, 43 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_MODEL, 0x02, 0x04, 0, 0, 0, { 0, 0, 0, 0 }, -512, -128, -1792, 2048, 44 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_MODEL, 0x02, 0x04, 0, 0, 0, { 0, 0, 0, 0 }, 256, -256, -1024, 2048, 45 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_MODEL, 0x02, 0x04, 0, 0, 0, { 0, 0, 0, 0 }, 768, -192, -2560, 1792, 46 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_MODEL, 0x02, 0x04, 0, 0, 0, { 0, 0, 0, 0 }, 1280, -224, -1792, 2048, 47 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_MODEL, 0x02, 0x04, 0, 0, 0, { 0, 0, 0, 0 }, 1024, -128, -1024, 2304, 48 },
    { LIST_END },
};
/* clang-format on */

/* 0x800FDBE4 */
GroupSpawn g_kitoCavernsLayout3SpawnGroup6[3] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x08, 0, 1, 5, { 0, 0, 0, 0 }, -2048, 0, -1024, 0, 49 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x08, 0, 1, 5, { 0, 0, 0, 0 }, -2048, 0, 3072, 0, 50 },
    { LIST_END },
};

/* 0x800FDC2C */
GroupSpawn g_kitoCavernsLayout3SpawnGroup7[2] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x36, 0, 0, 0, { 0, 0, 0, 0 }, -1024, 0, 1024, 512, 57 },
    { LIST_END },
};

/* 0x800FDC5C */
GroupSpawn g_kitoCavernsLayout3SpawnGroup8[2] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x34, 4, 0, 6, { 0, 22, 0, 0 }, -4096, 0, 2048, 3072, 65 },
    { LIST_END },
};

/* clang-format off */
/* 0x800FDC8C */
GroupSpawn g_kitoCavernsLayout3SpawnGroup9[2] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x34, 4, 0, 6, { 0, 8, 0, 0 }, 1536, -1536, -3584, 1024, 73 },
    { LIST_END },
};
/* clang-format on */

/* clang-format off */
/* 0x800FDCBC */
GroupSpawn g_kitoCavernsLayout3SpawnGroup10[5] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x08, 0, 1, 5, { 0, 0, 0, 0 }, -3584, 0, -2048, 2048, 81 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_MODEL, 0x02, 0x04, 0, 0, 0, { 0, 0, 0, 0 }, -2816, -192, -1856, 1024, 82 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_MODEL, 0x02, 0x04, 0, 0, 0, { 0, 0, 0, 0 }, -2304, -224, -1792, 1024, 83 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_MODEL, 0x02, 0x04, 0, 0, 0, { 0, 0, 0, 0 }, -2560, -128, -2176, 1024, 84 },
    { LIST_END },
};
/* clang-format on */

/* 0x800FE1EC */
AreaCamera g_kitoCavernsAreaCameras[14] = {
    { 0, 0, 160, 192, 2048, 80, 0 }, { 0, 0, 160, 192, 2048, 80, 0 }, { 0, 0, 160, 192, 2048, 80, 0 },
    { 0, 0, 160, 192, 2048, 80, 0 }, { 0, 0, 160, 192, 2048, 80, 0 }, { 0, 0, 160, 192, 2048, 80, 0 },
    { 0, 0, 160, 192, 2048, 80, 0 }, { 0, 0, 160, 192, 2048, 80, 0 }, { 0, 0, 160, 192, 2048, 80, 0 },
    { 0, 0, 160, 192, 2048, 80, 0 }, { 0, 0, 160, 192, 2048, 80, 0 }, { 0, 0, 160, 192, 2048, 80, 0 },
    { 0, 0, 160, 192, 2048, 80, 0 }, { 0, 0, 160, 192, 2048, 80, 0 },
};

/* 0x800FE294 */
MapTileTextures g_kitoCavernsMapTileTextures = {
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

/* 0x800FE394 */
uint32_t g_kitoCavernsFogLevels[32] = {
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
};

/* 0x800FE414 */
MapRenderSettings g_kitoCavernsAreaDrawSettings[14] = {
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

/* 0x800FE664 */
EntitySpawn g_kitoCavernsArea11Sharukurusus[2] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x53, 0, 1, 0, { 0, 0, 0, 0 }, -768, 0, -256, 1024 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 1, SPAWN_ACTOR, 0x02, 0x53, 0, 17, 0, { 0, 0, 0, 0 }, -768, 0, 256, 1024 },
};

/* clang-format off */
/* 0x800FE68C */
EntitySpawn g_kitoCavernsArea12FloatingTreasure[1] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x6F, 0, 1, 0, { 1, 32, 16, MESSAGE_KITO_CAVERNS_FOUND_REFRACTOR }, 512, -320, 0, 2048 },
};
/* clang-format on */

/* clang-format off */
/* 0x800FE6A0 */
FlaggedEntitySpawn g_kitoCavernsArea7Miroc = {
    ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x56, 0, 1, 0, { 0, 0, 0, 0 }, 0, 0, 0, 1024, STAGE_FLAG_KITO_CAVERNS_AREA7_MIROC_DEFEATED
};
/* clang-format on */

/* 0x800FE72C */
extern const TreasureChestContents g_treasureChestContents0[76];

/* 0x800FEECC */
extern signed char g_areaTransitionSceneDirections[8];

/* 0x800FEEEC */
extern SceneWord g_eventScene14CameraScript0[10];

/* 0x800FEF14 */
extern SceneWord g_eventScene14CameraScript1[10];

/* 0x800FEF3C */
extern SceneWord g_eventScene14CameraScript2[10];

/* 0x800FEF64 */
extern SceneWord g_eventScene14CameraScript3[10];
