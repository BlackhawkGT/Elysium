#include "area_camera.h"
#include "area_signal.h"
#include "background_layer_data.h"
#include "callbacks.h"
#include "entity.h"
#include "entity_pool_updates.h"
#include "entity_spawn.h"
#include "game_functions.h"
#include "game_globals.h"
#include "handler_tables.h"
#include "map_render_settings.h"
#include "message_ids.h"
#include "mother_zone.h"
#include "player.h"
#include "scalar_types.h"
#include "scene_script.h"
#include "stage_tables.h"
#include "state_tables.h"

void UpdateRuinsElevator(Model *self);
void UpdateBreakableFloor(Model *self);
void UpdateRimblemenjiCore(Model *self);
void UpdateExplosivePod(SceneObject *self);
void UpdateRimblemenjiGelGlob(SceneObject *self);
void WatchLinkedEntityCollision(SmallEntity *watcher);
void UpdateLockedDoorPaletteFades(SmallEntity *self);
void RunDoorScene6(EventScene *scene);
void RunEventScene14(EventScene *scene);

/* 0x800EFDB4 */
ModelFunc g_motherZoneERuinsElevatorSubtypes[] = {
    UpdateRuinsElevator,
};

/* 0x800EFDB8 */
ModelFunc g_motherZoneEBreakableFloorSubtypes[] = {
    UpdateBreakableFloor,
};

/* 0x800EFDBC */
ModelFunc g_motherZoneEModelType39Subtypes[] = {
    UpdateRimblemenjiCore,
};

/* 0x800EFEA8 */
SceneObjectFunc g_motherZoneEObjectTypes[] = {
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, UpdateExplosivePod,       0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, UpdateRimblemenjiGelGlob,
};

/* 0x800EFF60 */
SmallEntityFunc g_motherZoneESmallTypes[] = {
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    WatchLinkedEntityCollision,
    UpdateLockedDoorPaletteFades,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
};

/* 0x800F0520 */
EventSceneStepFunc g_motherZoneEEventScenes[] = {
    0, 0, 0, 0, 0, 0, RunDoorScene6, 0, 0, 0, 0, 0, 0, 0, RunEventScene14,
};

void UpdateRimblemenji(Actor *self);
void MotherZoneE_CheckEventSceneRequest(StageEventState *state);
void UpdateMotherZoneE_Area1(StageEventState *state);
void MotherZoneE_CheckEventSceneRequest2(StageEventState *state);
void MotherZoneE_CheckEventSceneRequest3(StageEventState *state);
void MotherZoneE_CheckEventSceneRequest4(StageEventState *state);

/* 0x800EFC74 */
ActorFunc g_motherZoneERimblemenjiSubtypes[] = {
    UpdateRimblemenji,
};

/* 0x800F095C */
StageAreaUpdate g_motherZoneEAreaUpdates[] = {
    MotherZoneE_CheckEventSceneRequest,  UpdateMotherZoneE_Area1,
    MotherZoneE_CheckEventSceneRequest2, MotherZoneE_CheckEventSceneRequest3,
    MotherZoneE_CheckEventSceneRequest4,
};

/* 0x800EFC70 */
/* Unused actor type 0 has one null subtype. */
ActorFunc g_motherZoneEEmptyActorSubtypes[1] = { 0 };

/* 0x800EFC78 */
ActorFunc *g_motherZoneEActorTypes[78] = {
    /* 0x00 */ g_motherZoneEEmptyActorSubtypes,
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
    g_motherZoneERimblemenjiSubtypes
};

/* 0x800EFDB0 */
/* Unused model type 0 has one null subtype. */
ModelFunc g_motherZoneEEmptyModelSubtypes[1] = { 0 };

/* 0x800EFDC0 */
ModelFunc *g_motherZoneEModelTypes[58] = {
    /* 0x00 */ g_motherZoneEEmptyModelSubtypes,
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
    g_motherZoneERuinsElevatorSubtypes,
    0,
    0,
    0,
    0,
    0,
    g_motherZoneEBreakableFloorSubtypes,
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
    g_motherZoneEModelType39Subtypes
};

/* 0x800F0364 */
GroupSpawn g_motherZoneESpawnGroup0[1] = {
    { LIST_END },
};

/* 0x800F037C */
GroupSpawn *g_motherZoneESpawnGroups[1] = { g_motherZoneESpawnGroup0 };

/* 0x800F0380 */
SpawnTrigger g_motherZoneEArea0SpawnTriggers[2] = {
    { 0, 0, 0, 0x00, -1, 1, 5, 4 },
    { LIST_END },
};

/* 0x800F0390 */
SpawnTrigger *g_motherZoneESpawnTriggers[5] = { g_motherZoneEArea0SpawnTriggers, g_motherZoneEArea0SpawnTriggers,
                                                g_motherZoneEArea0SpawnTriggers, g_motherZoneEArea0SpawnTriggers,
                                                g_motherZoneEArea0SpawnTriggers };

extern PaletteFadeKey g_motherZoneEPaletteFade3Steps[];

/* 0x800F07CC */
PaletteFadeKey g_motherZoneEPaletteFade0Steps[2] = {
    { 0xF8, 0x00, 30, 0 },
    { 0xF9, 0x00, 30, PALETTE_FADE_JUMP | 0 },
};

/* 0x800F07D4 */
PaletteFadeKey g_motherZoneEPaletteFade1Steps[2] = {
    { 0xFC, 0x00, 30, 0 },
    { 0xFD, 0x00, 30, PALETTE_FADE_JUMP | 0 },
};

/* 0x800F07DC */
PaletteFadeKey g_motherZoneEPaletteFade2Steps[2] = {
    { 0xFC, 0x00, 30, 0 },
    { 0xFD, 0x00, 30, PALETTE_FADE_JUMP | 0 },
};

/* 0x800F07EC */
PaletteFadeKey g_motherZoneEPaletteFade4Steps[2] = {
    { 0x88, 0x00, 30, 0 },
    { 0x89, 0x00, 30, PALETTE_FADE_JUMP | 0 },
};

/* 0x800F07F4 */
PaletteFadeKey g_motherZoneEPaletteFade5Steps[2] = {
    { 0xBC, 0x00, 30, 0 },
    { 0xBD, 0x00, 30, PALETTE_FADE_JUMP | 0 },
};

/* 0x800F07FC */
PaletteFadeKey g_motherZoneEPaletteFade6Steps[2] = {
    { 0xF6, 0x00, 30, 0 },
    { 0xF7, 0x00, 30, PALETTE_FADE_JUMP | 0 },
};

/* 0x800F0804 */
PaletteFadeKey g_motherZoneEPaletteFade7Steps[2] = {
    { 0xFE, 0x00, 30, 0 },
    { 0xFF, 0x00, 30, PALETTE_FADE_JUMP | 0 },
};

/* 0x800F080C */
PaletteFadeKey g_motherZoneEPaletteFade8Steps[2] = {
    { 0xF0, 0x00, 30, 0 },
    { 0xF1, 0x00, 30, PALETTE_FADE_JUMP | 0 },
};

/* 0x800F0814 */
PaletteFadeKey g_motherZoneEPaletteFade9Steps[2] = {
    { 0xF2, 0x00, 30, 0 },
    { 0xF3, 0x00, 30, PALETTE_FADE_JUMP | 0 },
};

/* 0x800F081C */
PaletteFadeKey g_motherZoneEPaletteFade10Steps[2] = {
    { 0xF4, 0x00, 30, 0 },
    { 0xF5, 0x00, 30, PALETTE_FADE_JUMP | 0 },
};

/* 0x800F0824 */
PaletteFadeKey g_motherZoneEPaletteFade11Steps[8] = {
    { 0xD0, 0x00, 2, 0 }, { 0xD1, 0x00, 2, 0 }, { 0xD2, 0x00, 2, 0 }, { 0xD3, 0x00, 2, 0 },
    { 0xD4, 0x00, 2, 0 }, { 0xD5, 0x00, 2, 0 }, { 0xD6, 0x00, 2, 0 }, { 0xD7, 0x00, 2, PALETTE_FADE_JUMP | 0 },
};

/* 0x800F0844 */
PaletteFadeKey g_motherZoneEPaletteFade12Steps[8] = {
    { 0xA8, 0x00, 2, 0 }, { 0xA9, 0x00, 2, 0 }, { 0xAA, 0x00, 2, 0 }, { 0xAB, 0x00, 2, 0 },
    { 0xAC, 0x00, 2, 0 }, { 0xAD, 0x00, 2, 0 }, { 0xAE, 0x00, 2, 0 }, { 0xAF, 0x00, 2, PALETTE_FADE_JUMP | 0 },
};

/* 0x800F0864 */
PaletteFadeKey g_motherZoneEPaletteFade13Steps[8] = {
    { 0xC8, 0x00, 2, 0 }, { 0xC9, 0x00, 2, 0 }, { 0xCA, 0x00, 2, 0 }, { 0xCB, 0x00, 2, 0 },
    { 0xCC, 0x00, 2, 0 }, { 0xCD, 0x00, 2, 0 }, { 0xCE, 0x00, 2, 0 }, { 0xCF, 0x00, 2, PALETTE_FADE_JUMP | 0 },
};

/* 0x800F0884 */
PaletteFadeKey g_motherZoneEPaletteFade14Steps[9] = {
    { 0xB0, 0x00, 30, 0 }, { 0xB1, 0x00, 1, 0 }, { 0xB2, 0x00, 1, 0 },
    { 0xB3, 0x00, 1, 0 },  { 0xB4, 0x00, 1, 0 }, { 0xB5, 0x00, 1, 0 },
    { 0xB6, 0x00, 1, 0 },  { 0xB7, 0x00, 1, 0 }, { 0xB0, 0x00, 1, PALETTE_FADE_JUMP | 0 },
};

/* 0x800F08A8 */
PaletteFadeKey g_motherZoneEPaletteFade15Steps[9] = {
    { 0xC0, 0x00, 1, 0 }, { 0xC1, 0x00, 1, 0 }, { 0xC2, 0x00, 1, 0 }, { 0xC3, 0x00, 1, 0 },
    { 0xC4, 0x00, 1, 0 }, { 0xC5, 0x00, 1, 0 }, { 0xC6, 0x00, 1, 0 }, { 0xC7, 0x00, 1, PALETTE_FADE_JUMP | 0 },
    { 0xC7, 0x00, 1, 0 },
};

/* 0x800F08CC */
StagePaletteFade g_motherZoneEPaletteFades[16] = {
    { g_motherZoneEPaletteFade0Steps, 0 },  { g_motherZoneEPaletteFade1Steps, 0 },
    { g_motherZoneEPaletteFade2Steps, 0 },  { g_motherZoneEPaletteFade3Steps, 0 },
    { g_motherZoneEPaletteFade4Steps, 0 },  { g_motherZoneEPaletteFade5Steps, 0 },
    { g_motherZoneEPaletteFade6Steps, 0 },  { g_motherZoneEPaletteFade7Steps, 0 },
    { g_motherZoneEPaletteFade8Steps, 0 },  { g_motherZoneEPaletteFade9Steps, 0 },
    { g_motherZoneEPaletteFade10Steps, 0 }, { g_motherZoneEPaletteFade11Steps, 0 },
    { g_motherZoneEPaletteFade12Steps, 0 }, { g_motherZoneEPaletteFade13Steps, 0 },
    { g_motherZoneEPaletteFade14Steps, 0 }, { g_motherZoneEPaletteFade15Steps, 0 },
};

/* clang-format off */
/* 0x800F0008 */
EntitySpawn g_motherZoneEArea0Entities[3] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_PLAYER, 0x01, 0x00, 0, 0, 0, { 6, 0, 0, 0 }, 2048, -1, -1024, 1024 }, /* MegaMan */
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_MODEL,  0x00, 0x19, 0, 0, 0, { 1, 0, 0, 0 }, 2560,  0, -1024, 1024 }, /* ruins elevator */
    { LIST_END },
};
/* clang-format on */

/* clang-format off */
/* 0x800F0044 */
EntitySpawn g_motherZoneEArea1Entities[31] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_PLAYER, 0x01, 0x00, 0, 0, 0, { 0, 0, 0, 0 },     0,    -1, -3072, 0 }, /* MegaMan */
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_MODEL,  0x00, 0x1F, 0, 3, 0, { 0, 0, 0, 0 }, -1792,  -896, -1280, 0 }, /* breakable floor */
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_MODEL,  0x00, 0x1F, 0, 3, 0, { 0, 0, 0, 0 },  1792,  -896, -1280, 0 }, /* breakable floor */
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_MODEL,  0x00, 0x1F, 0, 3, 0, { 0, 0, 0, 0 }, -1792,  -896,  1280, 0 }, /* breakable floor */
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_MODEL,  0x00, 0x1F, 0, 3, 0, { 0, 0, 0, 0 },  1792,  -896,  1280, 0 }, /* breakable floor */
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_MODEL,  0x00, 0x1F, 0, 3, 0, { 0, 0, 0, 0 }, -1280, -1216, -1280, 0 }, /* breakable floor */
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_MODEL,  0x00, 0x1F, 0, 3, 0, { 0, 0, 0, 0 },  -768, -1216, -1280, 0 }, /* breakable floor */
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_MODEL,  0x00, 0x1F, 0, 3, 0, { 0, 0, 0, 0 },  -256, -1216, -1280, 0 }, /* breakable floor */
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_MODEL,  0x00, 0x1F, 0, 3, 0, { 0, 0, 0, 0 },   256, -1216, -1280, 0 }, /* breakable floor */
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_MODEL,  0x00, 0x1F, 0, 3, 0, { 0, 0, 0, 0 },   768, -1216, -1280, 0 }, /* breakable floor */
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_MODEL,  0x00, 0x1F, 0, 3, 0, { 0, 0, 0, 0 },  1280, -1216, -1280, 0 }, /* breakable floor */
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_MODEL,  0x00, 0x1F, 0, 3, 0, { 0, 0, 0, 0 }, -1280, -1216,  -768, 0 }, /* breakable floor */
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_MODEL,  0x00, 0x1F, 0, 3, 0, { 0, 0, 0, 0 },  -768, -1216,  -768, 0 }, /* breakable floor */
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_MODEL,  0x00, 0x1F, 0, 3, 0, { 0, 0, 0, 0 },   768, -1216,  -768, 0 }, /* breakable floor */
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_MODEL,  0x00, 0x1F, 0, 3, 0, { 0, 0, 0, 0 },  1280, -1216,  -768, 0 }, /* breakable floor */
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_MODEL,  0x00, 0x1F, 0, 3, 0, { 0, 0, 0, 0 }, -1280, -1216,  -256, 0 }, /* breakable floor */
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_MODEL,  0x00, 0x1F, 0, 3, 0, { 0, 0, 0, 0 },  1280, -1216,  -256, 0 }, /* breakable floor */
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_MODEL,  0x00, 0x1F, 0, 3, 0, { 0, 0, 0, 0 }, -1280, -1216,   256, 0 }, /* breakable floor */
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_MODEL,  0x00, 0x1F, 0, 3, 0, { 0, 0, 0, 0 },  1280, -1216,   256, 0 }, /* breakable floor */
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_MODEL,  0x00, 0x1F, 0, 3, 0, { 0, 0, 0, 0 }, -1280, -1216,   768, 0 }, /* breakable floor */
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_MODEL,  0x00, 0x1F, 0, 3, 0, { 0, 0, 0, 0 },  -768, -1216,   768, 0 }, /* breakable floor */
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_MODEL,  0x00, 0x1F, 0, 3, 0, { 0, 0, 0, 0 },   768, -1216,   768, 0 }, /* breakable floor */
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_MODEL,  0x00, 0x1F, 0, 3, 0, { 0, 0, 0, 0 },  1280, -1216,   768, 0 }, /* breakable floor */
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_MODEL,  0x00, 0x1F, 0, 3, 0, { 0, 0, 0, 0 }, -1280, -1216,  1280, 0 }, /* breakable floor */
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_MODEL,  0x00, 0x1F, 0, 3, 0, { 0, 0, 0, 0 },  -768, -1216,  1280, 0 }, /* breakable floor */
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_MODEL,  0x00, 0x1F, 0, 3, 0, { 0, 0, 0, 0 },  -256, -1216,  1280, 0 }, /* breakable floor */
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_MODEL,  0x00, 0x1F, 0, 3, 0, { 0, 0, 0, 0 },   256, -1216,  1280, 0 }, /* breakable floor */
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_MODEL,  0x00, 0x1F, 0, 3, 0, { 0, 0, 0, 0 },   768, -1216,  1280, 0 }, /* breakable floor */
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_MODEL,  0x00, 0x1F, 0, 3, 0, { 0, 0, 0, 0 },  1280, -1216,  1280, 0 }, /* breakable floor */
    { ENTITY_ACTIVE,                  0, SPAWN_SMALL,  0x00, 0x15, 0, 0, 0, { 0, 0, 0, 0 },     0,     0,     0, 0 }, /* palette fades for locked doors */
    { LIST_END },
};
/* clang-format on */

/* clang-format off */
/* 0x800F02B0 */
EntitySpawn g_motherZoneEArea2Entities[2] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_PLAYER, 0x01, 0x00, 0, 0, 0, { 0, 0, 0, 0 }, 4608, -1, 1536, 2048 }, /* MegaMan */
    { LIST_END },
};
/* clang-format on */

/* clang-format off */
/* 0x800F02D8 */
EntitySpawn g_motherZoneEArea3Entities[3] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_PLAYER, 0x01, 0x00, 0, 0, 0, { 0, 0, 0, 0 }, 2048, -1, 0, 1024 }, /* MegaMan */
    { ENTITY_ACTIVE, 0, SPAWN_COMMON_UNIT, 0x00, 0x02, 0, 0, 0, { 6, 0, 0, 0 }, 0, 0, 0, 0 },
    { LIST_END },
};
/* clang-format on */

/* clang-format off */
/* 0x800F0314 */
EntitySpawn g_motherZoneEArea4Entities[3] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_PLAYER, 0x01, 0x00, 0, 0, 0, { 0, 0, 0, 0 },   512, -1, 0, 1024 }, /* MegaMan */
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_MODEL,  0x00, 0x19, 0, 0, 0, { 2, 1, 0, 0 }, -1536,  0, 0, 3072 }, /* ruins elevator */
    { LIST_END },
};
/* clang-format on */

/* 0x800F0350 */
EntitySpawn *g_motherZoneEAreaEntities[5] = { g_motherZoneEArea0Entities, g_motherZoneEArea1Entities,
                                              g_motherZoneEArea2Entities, g_motherZoneEArea3Entities,
                                              g_motherZoneEArea4Entities };

/* 0x800F03A4 */
AreaDoor g_motherZoneEArea0Doors[3] = {
    { 0x00, 0, 0, 0, MESSAGE_DOOR_LOCKED, 0x58, 1, { -2560, 0, 488, 2048 }, { 0, -512, -3552, 2048 } },
    { 0x00, 0, 0, 0, MESSAGE_DOOR_LOCKED, 0x43, 4, { 2560, 0, -1024, 1024 }, { 2560, 0, 0, 1024 } },
    { LIST_END },
};

/* 0x800F03EC */
AreaDoor g_motherZoneEArea1Doors[3] = {
    { 0x00, 0, 0, 0, MESSAGE_DOOR_LOCKED, 0x58, 0, { 0, -512, -3552, 0 }, { -2560, 0, 488, 0 } },
    { 0x00, 0, 0, 0, MESSAGE_DOOR_LOCKED, 0x58, 2, { 0, -512, 3552, 2048 }, { 4608, 0, 1048, 2048 } },
    { LIST_END },
};

/* 0x800F0434 */
AreaDoor g_motherZoneEArea2Doors[3] = {
    { 0x00, 0, 0, 0, MESSAGE_DOOR_LOCKED, 0x58, 1, { 4608, 0, 1048, 0 }, { 0, -512, 3552, 0 } },
    { 0x00, 0, 0, 0, MESSAGE_DOOR_LOCKED, 0x58, 3, { -4072, 0, -2560, 1024 }, { 2536, 0, 0, 1024 } },
    { LIST_END },
};

/* 0x800F047C */
AreaDoor g_motherZoneEArea3Doors[3] = {
    { 0x00, 0, 0, 0, MESSAGE_DOOR_LOCKED, 0x58, 2, { 2536, 0, 0, 3072 }, { -4072, 0, -2560, 3072 } },
    { 0x00, 0, 0, 0, MESSAGE_DOOR_LOCKED, 0x58, 4, { -2536, 0, 0, 1024 }, { 1000, 0, 0, 1024 } },
    { LIST_END },
};

/* 0x800F04C4 */
AreaDoor g_motherZoneEArea4Doors[3] = {
    { 0x00, 0, 0, 0, MESSAGE_DOOR_LOCKED, 0x58, 3, { 1000, 0, 0, 3072 }, { -2536, 0, 0, 3072 } },
    { 0x00, 0, 0, 0, MESSAGE_DOOR_LOCKED, 0x44, 0, { -1536, 0, 0, 3072 }, { -1536, 0, 0, 3072 } },
    { LIST_END },
};

/* 0x800F050C */
AreaDoor *g_motherZoneEAreaDoors[5] = { g_motherZoneEArea0Doors, g_motherZoneEArea1Doors, g_motherZoneEArea2Doors,
                                        g_motherZoneEArea3Doors, g_motherZoneEArea4Doors };

/* 0x800EFF20 */
UnitFunc g_motherZoneEUnitTypes[16] = {
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
};

/* 0x800EFFE0 */
BackgroundLayerSettings **g_motherZoneEBackgroundLayers[] = {
    0, 0, 0, 0, 0,
};

/* 0x800EFFF4 */
uint32_t *g_motherZoneEBackdrops[] = {
    0, 0, 0, 0, 0,
};

/* 0x800F055C */
AreaCamera g_motherZoneEAreaCameras[5] = {
    { 0, 0, 160, 192, 2048, 80, 0 }, { 0, 0, 160, 192, 2048, 80, 0 }, { 0, 0, 160, 192, 2048, 80, 0 },
    { 0, 0, 160, 192, 2048, 80, 0 }, { 0, 0, 160, 192, 2048, 80, 0 },
};

/* 0x800F0598 */
MapTileTextures g_motherZoneEMapTileTextures = {
    { { 0, 224, 31, 224 },    { 32, 224, 63, 224 },   { 32, 192, 63, 192 },  { 0, 192, 31, 192 }, { 64, 224, 95, 224 },
      { 64, 192, 95, 192 },   { 96, 192, 127, 192 },  { 96, 224, 127, 224 }, { 0, 160, 31, 160 }, { 32, 160, 63, 160 },
      { 224, 128, 255, 128 }, { 224, 160, 255, 160 }, { 0, 0, 31, 0 },       { 0, 0, 31, 0 },     { 0, 0, 31, 0 },
      { 0, 0, 31, 0 },        { 0, 0, 31, 0 },        { 0, 0, 31, 0 },       { 0, 0, 31, 0 },     { 0, 0, 31, 0 },
      { 0, 0, 31, 0 },        { 0, 0, 31, 0 },        { 0, 0, 31, 0 },       { 0, 0, 31, 0 },     { 0, 0, 31, 0 },
      { 0, 0, 31, 0 },        { 0, 0, 31, 0 },        { 0, 0, 31, 0 },       { 0, 0, 31, 0 },     { 0, 0, 31, 0 },
      { 0, 0, 31, 0 },        { 0, 0, 31, 0 } },
    { { 0, 1, 8, 9 },    { 2, 3, 10, 11 },   { 16, 17, 10, 11 }, { 4, 5, 12, 13 },   { 22, 23, 30, 31 },
      { 6, 7, 14, 15 },  { 20, 21, 28, 29 }, { 18, 19, 26, 27 }, { 34, 35, 42, 43 }, { 24, 25, 32, 33 },
      { 38, 3, 46, 11 }, { 36, 37, 44, 45 }, { 0, 0, 0, 0 },     { 0, 0, 0, 0 },     { 0, 0, 0, 0 },
      { 0, 0, 0, 0 },    { 0, 0, 0, 0 },     { 0, 0, 0, 0 },     { 0, 0, 0, 0 },     { 0, 0, 0, 0 },
      { 0, 0, 0, 0 },    { 0, 0, 0, 0 },     { 0, 0, 0, 0 },     { 0, 0, 0, 0 },     { 0, 0, 0, 0 },
      { 0, 0, 0, 0 },    { 0, 0, 0, 0 },     { 0, 0, 0, 0 },     { 0, 0, 0, 0 },     { 0, 0, 0, 0 },
      { 0, 0, 0, 0 },    { 0, 0, 0, 0 } }
};

/* 0x800F0698 */
uint32_t g_motherZoneEFogLevels[32] = {
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
};

/* clang-format off */
/* 0x800F0718 */
MapRenderSettings g_motherZoneEAreaDrawSettings[5] = {
    { { 0x00, 0x00, 0x00 }, 0, 1280, 4, 1, { 1536, 1024, 512 }, 64, { 3584, 1792, 896 }, 0, 1, 0, 0, 1024, 1024, 1280, 384 },
    { { 0x00, 0x00, 0x00 }, 0, 1280, 4, 1, { 1536, 1024, 512 }, 64, { 3584, 1792, 896 }, 0, 1, 0, 0, 1024, 1024, 1280, 384 },
    { { 0x00, 0x00, 0x00 }, 0, 1280, 4, 1, { 1536, 1024, 512 }, 64, { 3584, 1792, 896 }, 0, 1, 0, 0, 1024, 1024, 1280, 384 },
    { { 0x00, 0x00, 0x00 }, 0, 1280, 4, 1, { 1536, 1024, 512 }, 64, { 3584, 1792, 896 }, 0, 1, 0, 0, 1024, 1024, 1280, 384 },
    { { 0x00, 0x00, 0x00 }, 0, 1280, 4, 1, { 1536, 1024, 512 }, 64, { 3584, 1792, 896 }, 0, 1, 0, 0, 1024, 1024, 1280, 384 },
};
/* clang-format on */

/* 0x800F07E4 */
PaletteFadeKey g_motherZoneEPaletteFade3Steps[2] = {
    { 0xEA, 0x00, 1, 0 },
    { 0xEB, 0x00, 1, PALETTE_FADE_STOP },
};

/* 0x800F094C */
AreaSignal g_motherZoneEAreaSignals[2] = {
    { 0x31F0060, 0, 0 },
    { 0xFFFF, 0, 0 },
};

/* 0x800F0970 */
EntitySpawn g_motherZoneERimblemenji[1] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x4D, 0, 1, 1, { 0, 0, 0, 0 }, 0, -512, 0, 2048 },
};

/* 0x800F0B1C */
extern signed char g_areaTransitionSceneDirections[8];

/* 0x800F0B3C */
extern SceneWord g_eventScene14CameraScript0[10];

/* 0x800F0B64 */
extern SceneWord g_eventScene14CameraScript1[10];

/* 0x800F0B8C */
extern SceneWord g_eventScene14CameraScript2[10];

/* 0x800F0BB4 */
extern SceneWord g_eventScene14CameraScript3[10];

/* The tables a load of their file puts back */
const FileTable g_fileTables_stage_mother_zone_e_data[] = {
    {"DAT/ST58T.BIN", &g_motherZoneEAreaSignals, sizeof(g_motherZoneEAreaSignals)},
    {0},
};
