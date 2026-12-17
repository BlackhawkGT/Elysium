#include "background_layer_data.h"
#include "area_camera.h"
#include "area_signal.h"
#include "callback_adapters.h"
#include "collision_shape.h"
#include "defense_area_stage.h"
#include "entity.h"
#include "entity_pool_updates.h"
#include "entity_spawn.h"
#include "game_functions.h"
#include "game_globals.h"
#include "handler_tables.h"
#include "main_disc.h"
#include "map_render_settings.h"
#include "map_rooms.h"
#include "message_ids.h"
#include "message_trigger_controllers.h"
#include "player.h"
#include "scalar_types.h"
#include "scene_script.h"
#include "stage_tables.h"
#include "state_tables.h"
#include "treasure_chest_contents.h"

void UpdateJumpingHorokko(Actor *self);
void UpdateFingerii(Actor *self);
void UpdateEngurbot(Actor *self);
void UpdateTreasureChest(Actor *self);
void UpdateTreasureChest_Tutorial(Actor *self);
void UpdateKuruguru(Actor *self);
void UpdateShoebafun(Actor *self);
void UpdateGanburi(Actor *self);
void UpdateHarin(Actor *self);
void UpdateRuinsElevator(Model *self);
void UpdateDefenseAreaCrumblingFloor(Model *self);
void UpdateDefenseAreaBarrier(Model *self);
void UpdateGanburiLimb(Model *self);
void UpdateExtendingBeam(Model *self);
void UpdateDefenseAreaSlidingDoor(Model *self);
void UpdateExplosionBlast_DefenseAreaA(SceneObject *self);
void UpdateFingeriiEnergyBall(SceneObject *self);
void UpdateLobbedShot(SceneObject *self);
void UpdateHarinShot(SceneObject *self);
void UpdateBlastRing(Unit *self);
void UpdateFingeriiChargeArcs(Unit *self);
void UpdateAttachedGlow(Unit *self);
void UpdateFingeriiEnergyRing(Unit *self);
void UpdateAttachedFlame(Unit *self);
void UpdateShoebafunSparkle(Unit *self);
void UpdateLockedDoorPaletteFades(SmallEntity *self);
void UpdateDefenseAreaLineTrigger(SmallEntity *self);
void RunDoorScene6(EventScene *scene);
void RunEventScene14(EventScene *scene);

/* 0x800FF258 */
ActorFunc g_defenseAreaAJumpingHorokkoSubtypes[] = {
    UpdateJumpingHorokko,
};

/* 0x800FF25C */
ActorFunc g_defenseAreaAFingeriiSubtypes[] = {
    UpdateFingerii,
};

/* 0x800FF260 */
ActorFunc g_defenseAreaAEngurbotSubtypes[] = {
    UpdateEngurbot,
};

/* 0x800FF264 */
ActorFunc g_defenseAreaATreasureChestSubtypes[] = {
    UpdateTreasureChest,
};

/* 0x800FF268 */
ActorFunc g_defenseAreaAKuruguruSubtypes[] = {
    UpdateKuruguru,
};

/* 0x800FF26C */
ActorFunc g_defenseAreaAShoebafunSubtypes[] = {
    UpdateShoebafun,
};

/* 0x800FF270 */
ActorFunc g_defenseAreaAGanburiSubtypes[] = {
    UpdateGanburi,
};

/* 0x800FF274 */
ActorFunc g_defenseAreaAHarinSubtypes[] = {
    UpdateHarin,
};

/* 0x800FF47C */
ModelFunc g_defenseAreaARuinsElevatorSubtypes[] = {
    UpdateRuinsElevator,
};

/* 0x800FF480 */
ModelFunc g_defenseAreaAModelType1FSubtypes[] = {
    0,
    UpdateDefenseAreaCrumblingFloor,
};

/* 0x800FF488 */
ModelFunc g_defenseAreaAModelType31Subtypes[] = {
    UpdateDefenseAreaBarrier,
};

/* 0x800FF48C */
ModelFunc g_defenseAreaAModelType4FSubtypes[] = {
    UpdateGanburiLimb,
};

/* 0x800FF490 */
ModelFunc g_defenseAreaAModelType56Subtypes[] = {
    UpdateExtendingBeam,
};

/* 0x800FF494 */
ModelFunc g_defenseAreaAModelType58Subtypes[] = {
    UpdateDefenseAreaSlidingDoor,
};

/* 0x800FF5FC */
SceneObjectFunc g_defenseAreaAObjectTypes[] = {
    0,
    0,
    0,
    UpdateExplosionBlast_DefenseAreaA,
    UpdateFingeriiEnergyBall,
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
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    UpdateHarinShot,
};

/* 0x800FF6C4 */
UnitFunc g_defenseAreaAUnitTypes[] = {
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
    UpdateAttachedFlame,
    0,
    0,
    0,
    UpdateShoebafunSparkle,
};

/* 0x800FF718 */
SmallEntityFunc g_defenseAreaASmallTypes[] = {
    0, 0,
    0, 0,
    0, 0,
    0, 0,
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
    0, 0,
    0, 0,
    0, 0,
    0, 0,
    0, UpdateDefenseAreaLineTrigger,
};

/* 0x80100630 */
EventSceneStepFunc g_defenseAreaAEventScenes[] = {
    0, 0, 0, 0, 0, 0, RunDoorScene6, 0, 0, 0, 0, 0, 0, 0, RunEventScene14,
};

extern ActorFunc g_defenseAreaAJumpingHorokkoSubtypes[];
extern ActorFunc g_defenseAreaAFingeriiSubtypes[];
extern ActorFunc g_defenseAreaAEngurbotSubtypes[];
extern ActorFunc g_defenseAreaATreasureChestSubtypes[];
extern ActorFunc g_defenseAreaAKuruguruSubtypes[];
extern ActorFunc g_defenseAreaAShoebafunSubtypes[];
extern ActorFunc g_defenseAreaAGanburiSubtypes[];
extern ActorFunc g_defenseAreaAHarinSubtypes[];
extern ModelFunc g_defenseAreaARuinsElevatorSubtypes[];
extern ModelFunc g_defenseAreaAModelType1FSubtypes[];
extern ModelFunc g_defenseAreaAModelType31Subtypes[];
extern ModelFunc g_defenseAreaAModelType4FSubtypes[];
extern ModelFunc g_defenseAreaAModelType56Subtypes[];
extern ModelFunc g_defenseAreaAModelType58Subtypes[];

/* 0x800FF254 */
/* Unused actor type 0 has one null subtype. */
ActorFunc g_defenseAreaAEmptyActorSubtypes[1] = { 0 };

/* 0x800FF278 */
ActorFunc *g_defenseAreaAActorTypes[128] = {
    /* 0x00 */ g_defenseAreaAEmptyActorSubtypes,
    0,
    0,
    0,
    0,
    g_defenseAreaAJumpingHorokkoSubtypes,
    0,
    0,
    /* 0x08 */ g_defenseAreaAFingeriiSubtypes,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    /* 0x10 */ g_defenseAreaAEngurbotSubtypes,
    0,
    0,
    0,
    0,
    g_defenseAreaATreasureChestSubtypes,
    0,
    0,
    /* 0x18 */ 0,
    g_defenseAreaAKuruguruSubtypes,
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
    g_defenseAreaAShoebafunSubtypes,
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
    0,
    0,
    0,
    0,
    0,
    0,
    /* 0x78 */ 0,
    0,
    0,
    0,
    g_defenseAreaAGanburiSubtypes,
    0,
    0,
    g_defenseAreaAHarinSubtypes
};

/* 0x800FF478 */
/* Unused model type 0 has one null subtype. */
ModelFunc g_defenseAreaAEmptyModelSubtypes[1] = { 0 };

/* 0x800FF498 */
ModelFunc *g_defenseAreaAModelTypes[89] = {
    /* 0x00 */ g_defenseAreaAEmptyModelSubtypes,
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
    g_defenseAreaARuinsElevatorSubtypes,
    0,
    0,
    0,
    0,
    0,
    g_defenseAreaAModelType1FSubtypes,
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
    g_defenseAreaAModelType31Subtypes,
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
    g_defenseAreaAModelType4FSubtypes,
    /* 0x50 */ 0,
    0,
    0,
    0,
    0,
    0,
    g_defenseAreaAModelType56Subtypes,
    0,
    /* 0x58 */ g_defenseAreaAModelType58Subtypes
};

/* 0x800FFEB8 */
GroupSpawn g_defenseAreaASpawnGroup0[1] = {
    { LIST_END },
};

/* clang-format off */
/* 0x800FFED0 */
GroupSpawn g_defenseAreaASpawnGroup2[4] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x10, 0, 0, 1, { 0, 0, 0, 0 },     -2048, -512, -512, 3072, 2 }, /* Engurbot */
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x05, 0, 4, 5, { 3, 0, 255, 255 }, -1792,   -1, -320, 3072, 3 }, /* jumping Horokko */
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x05, 0, 4, 5, { 3, 0, 255, 255 }, -1792,   -1, -704, 3072, 4 }, /* jumping Horokko */
    { LIST_END },
};
/* clang-format on */

/* 0x800FFF30 */
GroupSpawn g_defenseAreaASpawnGroup6[1] = {
    { LIST_END },
};

/* clang-format off */
/* 0x800FFF48 */
GroupSpawn g_defenseAreaASpawnGroup7[4] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x19, 0, 0, 1, { 0, 0, 0, 0 }, -2048, 0,  2048, 3584, 6 }, /* Kuruguru */
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x19, 0, 0, 1, { 0, 0, 0, 0 }, -2048, 0, -2048, 2560, 7 }, /* Kuruguru */
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x19, 0, 0, 1, { 0, 0, 0, 0 },  2048, 0, -2048, 1536, 8 }, /* Kuruguru */
    { LIST_END },
};
/* clang-format on */

/* clang-format off */
/* 0x800FFFA8 */
GroupSpawn g_defenseAreaASpawnGroup8[2] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x7C, 0, 0, 0, { 129, 0, 0, 0 }, -2560, 0, -832, 2048, 1 }, /* Ganburi */
    { LIST_END },
};
/* clang-format on */

/* clang-format off */
/* 0x800FFFD8 */
GroupSpawn g_defenseAreaASpawnGroup9[2] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x7C, 0, 0, 0, { 128, 0, 0, 0 }, -2560, 0, 2880, 0, 1 }, /* Ganburi */
    { LIST_END },
};
/* clang-format on */

/* clang-format off */
/* 0x80100008 */
GroupSpawn g_defenseAreaASpawnGroup10[2] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x7C, 0, 0, 0, { 131, 0, 0, 0 }, 6976, 0, -1536, 1024, 5 }, /* Ganburi */
    { LIST_END },
};
/* clang-format on */

/* clang-format off */
/* 0x80100038 */
GroupSpawn g_defenseAreaASpawnGroup11[2] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x7C, 0, 0, 0, { 131, 0, 0, 0 }, -7680, 0, 1856, 0, 5 }, /* Ganburi */
    { LIST_END },
};
/* clang-format on */

/* clang-format off */
/* 0x80100068 */
GroupSpawn g_defenseAreaASpawnGroup12[3] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x7C, 0, 0, 0, { 130, 0, 0, 0 }, 0, 0,   576, 2048,  9 }, /* Ganburi */
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x08, 0, 1, 4, { 0, 0, 0, 0 },   0, 0, -4096, 2048, 10 }, /* Fingerii */
    { LIST_END },
};
/* clang-format on */

/* clang-format off */
/* 0x801000B0 */
GroupSpawn g_defenseAreaASpawnGroup13[3] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x7C, 0, 0, 0, { 130, 0, 0, 0 }, 0, 0,  448, 0,  9 }, /* Ganburi */
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x08, 0, 1, 4, { 0, 0, 0, 0 },   0, 0, 4608, 0, 10 }, /* Fingerii */
    { LIST_END },
};
/* clang-format on */

/* 0x801000F8 */
GroupSpawn *g_defenseAreaASpawnGroups[14] = {
    g_defenseAreaASpawnGroup0,  g_defenseAreaASpawnGroup0, g_defenseAreaASpawnGroup2,  g_defenseAreaASpawnGroup0,
    g_defenseAreaASpawnGroup0,  g_defenseAreaASpawnGroup0, g_defenseAreaASpawnGroup6,  g_defenseAreaASpawnGroup7,
    g_defenseAreaASpawnGroup8,  g_defenseAreaASpawnGroup9, g_defenseAreaASpawnGroup10, g_defenseAreaASpawnGroup11,
    g_defenseAreaASpawnGroup12, g_defenseAreaASpawnGroup13
};

/* 0x80100138 */
SpawnTrigger g_defenseAreaAArea0SpawnTriggers[3] = {
    { 0, 0, 8, 0x00, 4, 3, 2, 2 },
    { 1, 0, 9, 0x00, -6, -7, 2, 1 },
    { LIST_END },
};

/* 0x80100130 */
SpawnTrigger g_defenseAreaAArea1SpawnTriggers[1] = {
    { LIST_END },
};

/* 0x80100150 */
SpawnTrigger g_defenseAreaAArea6SpawnTriggers[3] = {
    { 0, 0, 10, 0x00, -15, 3, 2, 1 },
    { 1, 0, 11, 0x00, 13, -4, 1, 2 },
    { LIST_END },
};

/* 0x80100168 */
SpawnTrigger g_defenseAreaAArea14SpawnTriggers[3] = {
    { 0, 0, 13, 0x00, -1, -10, 2, 1 },
    { 1, 0, 12, 0x00, -1, 10, 2, 2 },
    { LIST_END },
};

/* 0x80100180 */
SpawnTrigger *g_defenseAreaASpawnTriggers[15] = {
    g_defenseAreaAArea0SpawnTriggers, g_defenseAreaAArea1SpawnTriggers, g_defenseAreaAArea1SpawnTriggers,
    g_defenseAreaAArea1SpawnTriggers, g_defenseAreaAArea1SpawnTriggers, g_defenseAreaAArea1SpawnTriggers,
    g_defenseAreaAArea6SpawnTriggers, g_defenseAreaAArea1SpawnTriggers, g_defenseAreaAArea1SpawnTriggers,
    g_defenseAreaAArea1SpawnTriggers, g_defenseAreaAArea1SpawnTriggers, g_defenseAreaAArea1SpawnTriggers,
    g_defenseAreaAArea1SpawnTriggers, g_defenseAreaAArea1SpawnTriggers, g_defenseAreaAArea14SpawnTriggers
};

/* 0x80100ABC */
PaletteFadeKey g_defenseAreaAPaletteFade0Steps[2] = {
    { 0xF8, 0x00, 30, 0 },
    { 0xF9, 0x00, 30, PALETTE_FADE_JUMP | 0 },
};

/* 0x80100AC4 */
PaletteFadeKey g_defenseAreaAPaletteFade3Steps[14] = {
    { 0xFC, 0x00, 30, 0 }, { 0xFD, 0x00, 30, PALETTE_FADE_JUMP | 0 },
    { 0xFC, 0x00, 30, 0 }, { 0xFD, 0x00, 30, PALETTE_FADE_JUMP | 0 },
    { 0xEA, 0x00, 30, 0 }, { 0xEB, 0x00, 30, PALETTE_FADE_JUMP | 0 },
    { 0x88, 0x00, 30, 0 }, { 0x89, 0x00, 30, PALETTE_FADE_JUMP | 0 },
    { 0xBC, 0x00, 30, 0 }, { 0xBD, 0x00, 30, PALETTE_FADE_JUMP | 0 },
    { 0xF6, 0x00, 30, 0 }, { 0xF7, 0x00, 30, PALETTE_FADE_JUMP | 0 },
    { 0xFE, 0x00, 30, 0 }, { 0xFF, 0x00, 30, PALETTE_FADE_JUMP | 0 },
};

/* 0x80100AFC */
PaletteFadeKey g_defenseAreaAPaletteFade14Steps[2] = {
    { 0xF0, 0x00, 30, 0 },
    { 0xF1, 0x00, 30, PALETTE_FADE_JUMP | 0 },
};

/* 0x80100B04 */
PaletteFadeKey g_defenseAreaAPaletteFade15Steps[2] = {
    { 0xF2, 0x00, 30, 0 },
    { 0xF3, 0x00, 30, PALETTE_FADE_JUMP | 0 },
};

/* 0x80100B0C */
PaletteFadeKey g_defenseAreaAPaletteFade16Steps[2] = {
    { 0xF4, 0x00, 30, 0 },
    { 0xF5, 0x00, 30, PALETTE_FADE_JUMP | 0 },
};

/* 0x80100B14 */
StagePaletteFade g_defenseAreaAPaletteFades[17] = {
    { g_defenseAreaAPaletteFade0Steps, 0 },  { g_defenseAreaAPaletteFade0Steps, 0 },
    { g_defenseAreaAPaletteFade0Steps, 0 },  { g_defenseAreaAPaletteFade3Steps, 0 },
    { g_defenseAreaAPaletteFade3Steps, 0 },  { g_defenseAreaAPaletteFade0Steps, 0 },
    { g_defenseAreaAPaletteFade0Steps, 0 },  { g_defenseAreaAPaletteFade0Steps, 0 },
    { g_defenseAreaAPaletteFade0Steps, 0 },  { g_defenseAreaAPaletteFade0Steps, 0 },
    { g_defenseAreaAPaletteFade3Steps, 0 },  { g_defenseAreaAPaletteFade3Steps, 0 },
    { g_defenseAreaAPaletteFade3Steps, 0 },  { g_defenseAreaAPaletteFade3Steps, 0 },
    { g_defenseAreaAPaletteFade14Steps, 0 }, { g_defenseAreaAPaletteFade15Steps, 0 },
    { g_defenseAreaAPaletteFade16Steps, 0 },
};

/* clang-format off */
EntitySpawn g_defenseAreaAArea0StartEntities[6] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_PLAYER, 0x01, 0x00, 0, 0, 0, { 0, 0, 0, 0 },     2560, -1,  2048, 2048 }, /* MegaMan */
    { ENTITY_ACTIVE,                  0, SPAWN_MODEL,  0x00, 0x58, 0, 0, 0, { 59, 70, 10, 0 }, -2560,  0,  3072,    0 },
    { ENTITY_ACTIVE,                  0, SPAWN_MODEL,  0x00, 0x58, 0, 0, 0, { 58, 62, 11, 1 }, -2560,  0, -1024,    0 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_MODEL,  0x00, 0x19, 0, 0, 0, { 1, 1, 0, 0 },     2560,  0,  2048, 2048 }, /* ruins elevator */
    { ENTITY_ACTIVE,                  0, SPAWN_SMALL,  0x00, 0x15, 0, 0, 0, { 0, 0, 0, 0 },        0,  0,     0,    0 }, /* palette fades for locked doors */
    { LIST_END },
};
/* clang-format on */

/* clang-format off */
EntitySpawn g_defenseAreaAArea1StartEntities[9] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_PLAYER, 0x01, 0x00, 0,  0, 0, { 0, 0, 0, 0 },    0, -1008,  1024,    0 }, /* MegaMan */
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_MODEL,  0x00, 0x1F, 1,  0, 0, { 0, 0, 0, 0 },  256, -1008,   256,    0 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_MODEL,  0x00, 0x1F, 1,  0, 0, { 0, 0, 0, 0 },  256, -1008,  -256,    0 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_MODEL,  0x00, 0x1F, 1,  0, 0, { 0, 0, 0, 0 }, -256, -1008,   256,    0 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_MODEL,  0x00, 0x1F, 1,  0, 0, { 0, 0, 0, 0 }, -256, -1008,  -256,    0 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR,  0x02, 0x15, 0, 60, 0, { 0, 0, 0, 0 },    0,     0, -1024, 2048 }, /* treasure chest */
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR,  0x02, 0x15, 0, 61, 0, { 0, 0, 0, 0 },    0,     0,  1024,    0 }, /* treasure chest */
    { ENTITY_ACTIVE,                  0, SPAWN_SMALL,  0x00, 0x15, 0,  0, 0, { 0, 0, 0, 0 },    0,     0,     0,    0 }, /* palette fades for locked doors */
    { LIST_END },
};
/* clang-format on */

/* clang-format off */
EntitySpawn g_defenseAreaAArea2StartEntities[4] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_PLAYER, 0x01, 0x00, 0, 0, 0, { 0, 0, 0, 0 }, 3072, -1, 1536, 0 }, /* MegaMan */
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_SMALL,  0x00, 0x25, 0, 4, 0, { 0, 0, 0, 0 }, 1024,  0, -512, 0 }, /* line trigger */
    { ENTITY_ACTIVE,                  0, SPAWN_SMALL,  0x00, 0x15, 0, 0, 0, { 0, 0, 0, 0 },    0,  0,    0, 0 }, /* palette fades for locked doors */
    { LIST_END },
};
/* clang-format on */

/* clang-format off */
EntitySpawn g_defenseAreaAArea3StartEntities[12] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_PLAYER,   0x01, 0x00, 0, 0, 0, { 0, 0, 0, 0 },     0,   -1,  1536,    0 }, /* MegaMan */
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR,    0x02, 0x61, 0, 0, 1, { 0, 0, 0, 0 },     0, -128,   512, 2048 }, /* Shoebafun */
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR,    0x02, 0x61, 0, 0, 1, { 0, 0, 0, 0 },     0, -128, -1536, 2048 }, /* Shoebafun */
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR,    0x02, 0x61, 0, 0, 1, { 0, 0, 0, 0 }, -1024,    0,  1280, 2048 }, /* Shoebafun */
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR,    0x02, 0x61, 0, 0, 1, { 0, 0, 0, 0 }, -1024, -128,  -512, 2048 }, /* Shoebafun */
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR,    0x02, 0x61, 0, 0, 1, { 0, 0, 0, 0 }, -1024,    0, -2304, 2048 }, /* Shoebafun */
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR,    0x02, 0x61, 0, 0, 1, { 0, 0, 0, 0 },  1024,    0,  1280, 2048 }, /* Shoebafun */
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR,    0x02, 0x61, 0, 0, 1, { 0, 0, 0, 0 },  1024, -128,  -512, 2048 }, /* Shoebafun */
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR,    0x02, 0x61, 0, 0, 1, { 0, 0, 0, 0 },  1024,    0, -2304, 2048 }, /* Shoebafun */
    { ENTITY_ACTIVE,                  0, SPAWN_SMALL,    0x00, 0x15, 0, 0, 0, { 0, 0, 0, 0 },     0,    0,     0,    0 }, /* palette fades for locked doors */
    { ENTITY_ACTIVE,                  0, SPAWN_COMMON_UNIT, 0x00, 0x02, 0, 0, 0, { 16, 0, 0, 0 },    0,    0,     0,    0 },
    { LIST_END },
};
/* clang-format on */

/* clang-format off */
EntitySpawn g_defenseAreaAArea4StartEntities[3] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_PLAYER, 0x01, 0x00, 0, 0, 0, { 0, 0, 0, 0 }, 0, -1, 0, 3072 }, /* MegaMan */
    { ENTITY_ACTIVE,                  0, SPAWN_SMALL,  0x00, 0x15, 0, 0, 0, { 0, 0, 0, 0 }, 0,  0, 0,    0 }, /* palette fades for locked doors */
    { LIST_END },
};
/* clang-format on */

/* clang-format off */
EntitySpawn g_defenseAreaAArea5StartEntities[12] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_PLAYER,   0x01, 0x00, 0, 0, 0, { 0, 0, 0, 0 },  1536,   -1,  512, 1024 }, /* MegaMan */
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR,    0x02, 0x61, 0, 0, 1, { 0, 0, 0, 0 },   512, -128,  512, 2048 }, /* Shoebafun */
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR,    0x02, 0x61, 0, 0, 1, { 0, 0, 0, 0 }, -1536, -128,  512, 2048 }, /* Shoebafun */
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR,    0x02, 0x61, 0, 0, 1, { 0, 0, 0, 0 },  1280,    0, 1536, 2048 }, /* Shoebafun */
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR,    0x02, 0x61, 0, 0, 1, { 0, 0, 0, 0 },  -512, -128, 1536, 2048 }, /* Shoebafun */
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR,    0x02, 0x61, 0, 0, 1, { 0, 0, 0, 0 }, -2304,    0, 1536, 2048 }, /* Shoebafun */
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR,    0x02, 0x61, 0, 0, 1, { 0, 0, 0, 0 },  1280,    0, -512, 2048 }, /* Shoebafun */
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR,    0x02, 0x61, 0, 0, 1, { 0, 0, 0, 0 },  -512, -128, -512, 2048 }, /* Shoebafun */
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR,    0x02, 0x61, 0, 0, 1, { 0, 0, 0, 0 }, -2304,    0, -512, 2048 }, /* Shoebafun */
    { ENTITY_ACTIVE,                  0, SPAWN_SMALL,    0x00, 0x15, 0, 0, 0, { 0, 0, 0, 0 },     0,    0,    0,    0 }, /* palette fades for locked doors */
    { ENTITY_ACTIVE,                  0, SPAWN_COMMON_UNIT, 0x00, 0x02, 0, 0, 0, { 15, 0, 0, 0 },    0,    0,    0,    0 },
    { LIST_END },
};
/* clang-format on */

/* clang-format off */
EntitySpawn g_defenseAreaAArea6StartEntities[4] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_PLAYER, 0x01, 0x00, 0,  0, 0, { 0, 0, 0, 0 }, -7680, -1,  1536, 0 }, /* MegaMan */
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_SMALL,  0x00, 0x25, 0, 12, 0, { 0, 0, 0, 0 }, -5632,  0, -1536, 0 }, /* line trigger */
    { ENTITY_ACTIVE,                  0, SPAWN_SMALL,  0x00, 0x15, 0,  0, 0, { 0, 0, 0, 0 },     0,  0,     0, 0 }, /* palette fades for locked doors */
    { LIST_END },
};
/* clang-format on */

/* clang-format off */
EntitySpawn g_defenseAreaAArea7StartEntities[4] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_PLAYER, 0x01, 0x00, 0,  0, 0, { 0, 0, 0, 0 }, -2048, -1,    0, 3072 }, /* MegaMan */
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_SMALL,  0x00, 0x25, 0, 12, 0, { 0, 0, 0, 0 },     0,  0, 2048,    0 }, /* line trigger */
    { ENTITY_ACTIVE,                  0, SPAWN_SMALL,  0x00, 0x15, 0,  0, 0, { 0, 0, 0, 0 },     0,  0,    0,    0 }, /* palette fades for locked doors */
    { LIST_END },
};
/* clang-format on */

/* clang-format off */
EntitySpawn g_defenseAreaAArea8StartEntities[3] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_PLAYER, 0x01, 0x00, 0, 0, 0, { 0, 0, 0, 0 }, 2048, -1, 0, 0 }, /* MegaMan */
    { ENTITY_ACTIVE,                  0, SPAWN_SMALL,  0x00, 0x15, 0, 0, 0, { 0, 0, 0, 0 },    0,  0, 0, 0 }, /* palette fades for locked doors */
    { LIST_END },
};
/* clang-format on */

/* clang-format off */
EntitySpawn g_defenseAreaAArea9StartEntities[6] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_PLAYER, 0x01, 0x00, 0,  0, 0, { 0, 0, 0, 0 },  2048, -1, 0, 1024 }, /* MegaMan */
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_MODEL,  0x00, 0x31, 0,  0, 0, { 0, 0, 0, 0 },  1024,  0, 0,    0 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_MODEL,  0x00, 0x31, 0,  0, 0, { 0, 0, 0, 0 }, -1024,  0, 0,    0 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR,  0x02, 0x15, 0, 62, 0, { 0, 0, 0, 0 }, -1024,  0, 0, 3072 }, /* treasure chest */
    { ENTITY_ACTIVE,                  0, SPAWN_SMALL,  0x00, 0x15, 0,  0, 0, { 0, 0, 0, 0 },     0,  0, 0,    0 }, /* palette fades for locked doors */
    { LIST_END },
};
/* clang-format on */

/* clang-format off */
EntitySpawn g_defenseAreaAArea10StartEntities[3] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_PLAYER, 0x01, 0x00, 0, 0, 0, { 0, 0, 0, 0 }, 1024, -1, 0, 1024 }, /* MegaMan */
    { ENTITY_ACTIVE,                  0, SPAWN_SMALL,  0x00, 0x15, 0, 0, 0, { 0, 0, 0, 0 },    0,  0, 0,    0 }, /* palette fades for locked doors */
    { LIST_END },
};
/* clang-format on */

/* clang-format off */
EntitySpawn g_defenseAreaAArea11StartEntities[4] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_PLAYER, 0x01, 0x00, 0, 0, 0, { 0, 0, 0, 0 },    0, -1, 0, 1024 }, /* MegaMan */
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR,  0x02, 0x61, 0, 0, 1, { 0, 0, 0, 0 }, -512,  0, 0, 3072 }, /* Shoebafun */
    { ENTITY_ACTIVE,                  0, SPAWN_SMALL,  0x00, 0x15, 0, 0, 0, { 0, 0, 0, 0 },    0,  0, 0,    0 }, /* palette fades for locked doors */
    { LIST_END },
};
/* clang-format on */

/* clang-format off */
EntitySpawn g_defenseAreaAArea12StartEntities[3] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_PLAYER, 0x01, 0x00, 0, 0, 0, { 0, 0, 0, 0 }, -2048, -1, 0, 3072 }, /* MegaMan */
    { ENTITY_ACTIVE,                  0, SPAWN_SMALL,  0x00, 0x15, 0, 0, 0, { 0, 0, 0, 0 },     0,  0, 0,    0 }, /* palette fades for locked doors */
    { LIST_END },
};
/* clang-format on */

/* clang-format off */
EntitySpawn g_defenseAreaAArea13StartEntities[3] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_PLAYER, 0x01, 0x00, 0, 0, 0, { 0, 0, 0, 0 }, 0, -1, 0, 3072 }, /* MegaMan */
    { ENTITY_ACTIVE,                  0, SPAWN_SMALL,  0x00, 0x15, 0, 0, 0, { 0, 0, 0, 0 }, 0,  0, 0,    0 }, /* palette fades for locked doors */
    { LIST_END },
};
/* clang-format on */

/* clang-format off */
EntitySpawn g_defenseAreaAArea14StartEntities[5] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_PLAYER, 0x01, 0x00, 0, 0, 0, { 0, 0, 0, 0 },    0, -1, -4608, 2048 }, /* MegaMan */
    { ENTITY_ACTIVE,                  0, SPAWN_MODEL,  0x00, 0x58, 0, 0, 0, { 64, 64, 12, 2 }, 0,  0,   512,    0 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_MODEL,  0x00, 0x19, 0, 0, 0, { 2, 0, 0, 0 },    0,  0,  5632,    0 }, /* ruins elevator */
    { ENTITY_ACTIVE,                  0, SPAWN_SMALL,  0x00, 0x15, 0, 0, 0, { 0, 0, 0, 0 },    0,  0,     0,    0 }, /* palette fades for locked doors */
    { LIST_END },
};
/* clang-format on */

/* 0x800FFE7C */
EntitySpawn *g_defenseAreaAAreaEntities[15] = {
    g_defenseAreaAArea0StartEntities,  g_defenseAreaAArea1StartEntities,  g_defenseAreaAArea2StartEntities,
    g_defenseAreaAArea3StartEntities,  g_defenseAreaAArea4StartEntities,  g_defenseAreaAArea5StartEntities,
    g_defenseAreaAArea6StartEntities,  g_defenseAreaAArea7StartEntities,  g_defenseAreaAArea8StartEntities,
    g_defenseAreaAArea9StartEntities,  g_defenseAreaAArea10StartEntities, g_defenseAreaAArea11StartEntities,
    g_defenseAreaAArea12StartEntities, g_defenseAreaAArea13StartEntities, g_defenseAreaAArea14StartEntities
};

AreaDoor g_defenseAreaAArea0Doors[3] = {
    { 0x00, 0, 0, 0, MESSAGE_DOOR_LOCKED, 0x41, 1, { -2560, 0, -3560, 0 }, { 0, -1008, 1512, 0 } },
    { 0x00, 0, 0, 0, MESSAGE_DOOR_LOCKED, 0x40, 1, { 2560, 0, 2048, 0 }, { 0, 0, -3072, 2048 } },
    { LIST_END },
};

AreaDoor g_defenseAreaAArea1Doors[3] = {
    { 0x00, 0, 0, 0, MESSAGE_DOOR_LOCKED, 0x41, 0, { 0, -1008, 1512, 2048 }, { -2560, 0, -3560, 2048 } },
    { 0x00, 0, 0, 0, MESSAGE_DOOR_LOCKED, 0x41, 2, { 0, -1008, -1512, 0 }, { 3072, 0, 2024, 0 } },
    { LIST_END },
};

AreaDoor g_defenseAreaAArea2Doors[3] = {
    { 0x00, 0, 0, 0, MESSAGE_DOOR_LOCKED, 0x41, 1, { 3072, 0, 2024, 2048 }, { 0, -1008, -1512, 2048 } },
    { 0x00, 0, 0, 0, MESSAGE_DOOR_LOCKED, 0x41, 3, { -3072, 0, -2024, 0 }, { 0, 0, 2024, 0 } },
    { LIST_END },
};

AreaDoor g_defenseAreaAArea3Doors[4] = {
    { 0x01, 0, 0, 0, MESSAGE_DOOR_LOCKED, 0x41, 2, { 0, 0, 2024, 2048 }, { -3072, 0, -2024, 2048 } },
    { 0x01, 0, 0, 0, MESSAGE_DOOR_LOCKED, 0x41, 4, { 2536, 0, -512, 3072 }, { -488, 0, 0, 3072 } },
    { 0x01, 0, 0, 0, MESSAGE_DOOR_LOCKED, 0x41, 5, { -2536, 0, -512, 1024 }, { 2024, 0, 512, 1024 } },
    { LIST_END },
};

AreaDoor g_defenseAreaAArea4Doors[2] = {
    { 0x00, 0, 0, 0, MESSAGE_DOOR_LOCKED, 0x41, 3, { -488, 0, 0, 1024 }, { 2536, 0, -512, 1024 } },
    { LIST_END },
};

AreaDoor g_defenseAreaAArea5Doors[3] = {
    { 0x01, 0, 0, 0, MESSAGE_DOOR_LOCKED, 0x41, 3, { 2024, 0, 512, 3072 }, { -2536, 0, -512, 3072 } },
    { 0x01, 0, 0, 0, MESSAGE_DOOR_LOCKED, 0x41, 6, { -512, 0, -2024, 0 }, { -7680, 0, 2024, 0 } },
    { LIST_END },
};

AreaDoor g_defenseAreaAArea6Doors[3] = {
    { 0x05, 0, 0, 0, MESSAGE_DOOR_LOCKED, 0x41, 5, { -7680, 0, 2024, 2048 }, { -512, 0, -2024, 2048 } },
    { 0x05, 0, 0, 0, MESSAGE_DOOR_LOCKED, 0x41, 7, { 7144, 0, -1536, 3072 }, { -2536, 0, 0, 3072 } },
    { LIST_END },
};

AreaDoor g_defenseAreaAArea7Doors[5] = {
    { 0x00, 0, 0, 0, MESSAGE_DOOR_LOCKED, 0x41, 6, { -2536, 0, 0, 1024 }, { 7144, 0, -1536, 1024 } },
    { 0x00, 0, 0, 0, MESSAGE_DOOR_LOCKED, 0x41, 14, { 1024, 0, 2536, 2048 }, { 0, 0, -5096, 2048 } },
    { 0x00, 0, 0, 0, MESSAGE_DOOR_LOCKED, 0x41, 12, { 2536, 0, 0, 3072 }, { -2536, 0, 0, 3072 } },
    { 0x03, 0, 0, 0, MESSAGE_DEFENSE_AREA_A_LOCKED_BY_GRAVITY, 0x41, 8, { 0, 0, -2536, 0 }, { 2048, 0, 488, 0 } },
    { LIST_END },
};

AreaDoor g_defenseAreaAArea8Doors[3] = {
    { 0x00, 0, 0, 0, MESSAGE_DOOR_LOCKED, 0x41, 7, { 2048, 0, 488, 2048 }, { 0, 0, -2536, 2048 } },
    { 0x00, 0, 0, 0, MESSAGE_DOOR_LOCKED, 0x41, 9, { -1512, 0, -1024, 1024 }, { 2536, 0, 0, 1024 } },
    { LIST_END },
};

AreaDoor g_defenseAreaAArea9Doors[3] = {
    { 0x00, 0, 0, 0, MESSAGE_DOOR_LOCKED, 0x41, 8, { 2536, 0, 0, 3072 }, { -1512, 0, -1024, 3072 } },
    { 0x00, 0, 0, 0, MESSAGE_DOOR_LOCKED, 0x41, 10, { -2536, 0, 0, 1024 }, { 1512, 0, 0, 1024 } },
    { LIST_END },
};

AreaDoor g_defenseAreaAArea10Doors[3] = {
    { 0x00, 0, 0, 0, MESSAGE_DOOR_LOCKED, 0x41, 9, { 1512, 0, 0, 3072 }, { -2536, 0, 0, 3072 } },
    { 0x00, 0, 0, 0, MESSAGE_DOOR_LOCKED, 0x41, 11, { -1512, 0, 0, 1024 }, { 488, 0, 0, 1024 } },
    { LIST_END },
};

AreaDoor g_defenseAreaAArea11Doors[2] = {
    { 0x00, 0, 0, 0, MESSAGE_DOOR_LOCKED, 0x41, 10, { 488, 0, 0, 3072 }, { -1512, 0, 0, 3072 } },
    { LIST_END },
};

AreaDoor g_defenseAreaAArea12Doors[3] = {
    { 0x01, 0, 0, 0, MESSAGE_DOOR_LOCKED, 0x41, 7, { -2536, 0, 0, 1024 }, { 2536, 0, 0, 1024 } },
    { 0x01, 0, 0, 0, MESSAGE_DOOR_LOCKED, 0x41, 13, { 2536, 0, 0, 3072 }, { -488, 0, 0, 3072 } },
    { LIST_END },
};

AreaDoor g_defenseAreaAArea13Doors[2] = {
    { 0x00, 0, 0, 0, MESSAGE_DOOR_LOCKED, 0x41, 12, { -488, 0, 0, 1024 }, { 2536, 0, 0, 1024 } },
    { LIST_END },
};

AreaDoor g_defenseAreaAArea14Doors[3] = {
    { 0x00, 0, 0, 0, MESSAGE_DOOR_LOCKED, 0x41, 7, { 0, 0, -5096, 0 }, { 1024, 0, 2536, 0 } },
    { 0x00, 0, 0, 0, MESSAGE_DOOR_LOCKED, 0x42, 0, { 0, 0, 5632, 0 }, { 0, 0, 2560, 0 } },
    { LIST_END },
};

/* 0x801005F4 */
AreaDoor *g_defenseAreaAAreaDoors[15] = {
    g_defenseAreaAArea0Doors,  g_defenseAreaAArea1Doors,  g_defenseAreaAArea2Doors,  g_defenseAreaAArea3Doors,
    g_defenseAreaAArea4Doors,  g_defenseAreaAArea5Doors,  g_defenseAreaAArea6Doors,  g_defenseAreaAArea7Doors,
    g_defenseAreaAArea8Doors,  g_defenseAreaAArea9Doors,  g_defenseAreaAArea10Doors, g_defenseAreaAArea11Doors,
    g_defenseAreaAArea12Doors, g_defenseAreaAArea13Doors, g_defenseAreaAArea14Doors
};

extern const TreasureChestContents g_treasureChestContents0[];

/* 0x801011DC */
extern const TreasureChestContents *g_treasureChestContents[1];

extern MapItemMarker g_defenseAreaNoMapMarkers[];
extern MapItemMarker g_defenseAreaRoom1MapMarkers[];
extern MapItemMarker g_defenseAreaRoom9MapMarkers[];
extern MapItemMarker g_defenseAreaRoom20MapMarkers[];
extern MapItemMarker g_defenseAreaRoom23MapMarkers[];
extern MapItemMarker g_defenseAreaRoom26MapMarkers[];
extern MapItemMarker g_defenseAreaRoom30MapMarkers[];

/* 0x80101B08 */
MapItemMarker *g_defenseAreaMapMarkers[] = {
    g_defenseAreaNoMapMarkers,     g_defenseAreaRoom1MapMarkers, g_defenseAreaNoMapMarkers,
    g_defenseAreaNoMapMarkers,     g_defenseAreaNoMapMarkers,    g_defenseAreaNoMapMarkers,
    g_defenseAreaNoMapMarkers,     g_defenseAreaNoMapMarkers,    g_defenseAreaNoMapMarkers,
    g_defenseAreaRoom9MapMarkers,  g_defenseAreaNoMapMarkers,    g_defenseAreaNoMapMarkers,
    g_defenseAreaNoMapMarkers,     g_defenseAreaNoMapMarkers,    g_defenseAreaNoMapMarkers,
    g_defenseAreaNoMapMarkers,     g_defenseAreaNoMapMarkers,    g_defenseAreaNoMapMarkers,
    g_defenseAreaNoMapMarkers,     g_defenseAreaNoMapMarkers,    g_defenseAreaRoom20MapMarkers,
    g_defenseAreaNoMapMarkers,     g_defenseAreaNoMapMarkers,    g_defenseAreaRoom23MapMarkers,
    g_defenseAreaNoMapMarkers,     g_defenseAreaNoMapMarkers,    g_defenseAreaRoom26MapMarkers,
    g_defenseAreaNoMapMarkers,     g_defenseAreaNoMapMarkers,    g_defenseAreaNoMapMarkers,
    g_defenseAreaRoom30MapMarkers,
};

/* 0x800FF7B0 */
BackgroundLayerSettings **g_defenseAreaABackgroundLayers[] = {
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
};

/* 0x800FF7EC */
uint32_t *g_defenseAreaABackdrops[] = {
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
};

/* 0x8010066C */
AreaCamera g_defenseAreaAAreaCameras[15] = {
    { 0, 0, 160, 192, 2048, 80, 0 }, { 0, 0, 160, 192, 2048, 80, 0 }, { 0, 0, 160, 192, 2048, 80, 0 },
    { 0, 0, 160, 192, 2048, 80, 0 }, { 0, 0, 160, 192, 2048, 80, 0 }, { 0, 0, 160, 192, 2048, 80, 0 },
    { 0, 0, 160, 192, 2048, 80, 0 }, { 0, 0, 160, 192, 2048, 80, 0 }, { 0, 0, 160, 192, 2048, 80, 0 },
    { 0, 0, 160, 192, 2048, 80, 0 }, { 0, 0, 160, 192, 2048, 80, 0 }, { 0, 0, 160, 192, 2048, 80, 0 },
    { 0, 0, 160, 192, 2048, 80, 0 }, { 0, 0, 160, 192, 2048, 80, 0 }, { 0, 0, 160, 192, 2048, 80, 0 },
};

/* 0x80100720 */
MapTileTextures g_defenseAreaAMapTileTextures = {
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

/* 0x80100820 */
uint32_t g_defenseAreaAAreaFogLevels[32] = {
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
};

/* 0x801008A0 */
MapRenderSettings g_defenseAreaAAreaDrawSettings[15] = {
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

/* 0x80100B9C */
MainDiscSegment g_defenseAreaAVoiceClips[1] = {
    { 0, 0, 0, { { 0, 0, 0 } } },
};

#if MML2_REGION_JP
/* 0x80100BA4 */
MainDiscSegment g_defenseAreaAVoiceClipsHigh[35] = {
    { 19, 0, 0, { { 0x80, 0, 736 } } },    { 19, 0, 0, { { 0x81, 0, 1345 } } },  { 19, 0, 0, { { 0x82, 0, 1410 } } },
    { 19, 0, 0, { { 0x83, 0, 1347 } } },   { 19, 0, 0, { { 0x84, 0, 932 } } },   { 19, 0, 0, { { 0x85, 0, 933 } } },
    { 19, 0, 0, { { 0x86, 0, 934 } } },    { 19, 0, 0, { { 0x87, 0, 455 } } },   { 19, 0, 0, { { 0x88, 0, 648 } } },
    { 19, 0, 0, { { 0x89, 0, 1033 } } },   { 19, 0, 0, { { 0x8A, 0, 1066 } } },  { 19, 0, 0, { { 0x8B, 0, 523 } } },
    { 19, 0, 0, { { 0x8C, 0, 748 } } },    { 19, 0, 0, { { 0x8D, 0, 749 } } },   { 19, 0, 0, { { 0x8E, 0, 718 } } },
    { 19, 0, 0, { { 0x8F, 0, 591 } } },    { 19, 0, 0, { { 0x90, 0, 1232 } } },  { 19, 0, 0, { { 0x91, 0, 497 } } },
    { 19, 0, 0, { { 0x92, 0, 1266 } } },   { 19, 0, 0, { { 0x93, 0, 979 } } },   { 19, 0, 0, { { 0x94, 0, 1268 } } },
    { 19, 0, 0, { { 0x95, 0, 405 } } },    { 19, 0, 0, { { 0x96, 0, 1334 } } },  { 19, 0, 0, { { 0x97, 0, 567 } } },
    { 19, 0, 544, { { 0x97, 0, 951 } } },  { 19, 0, 0, { { 0x98, 0, 248 } } },   { 19, 0, 224, { { 0x98, 0, 728 } } },
    { 19, 0, 0, { { 0x99, 0, 505 } } },    { 19, 0, 480, { { 0x99, 0, 793 } } }, { 19, 0, 0, { { 0x9A, 0, 698 } } },
    { 19, 0, 672, { { 0x9A, 0, 1306 } } }, { 19, 0, 0, { { 0x9B, 0, 475 } } },   { 19, 0, 448, { { 0x9B, 0, 1051 } } },
    { 19, 0, 0, { { 0x9C, 0, 572 } } },    { 19, 0, 0, { { 0x9D, 0, 893 } } },
};
#else
/* 0x80100BA4 */
MainDiscSegment g_defenseAreaAVoiceClipsHigh[35] = {
    { 19, 0, 0, { { 0x80, 0, 704 } } },    { 19, 0, 0, { { 0x81, 0, 929 } } },   { 19, 0, 0, { { 0x82, 0, 1282 } } },
    { 19, 0, 0, { { 0x83, 0, 1571 } } },   { 19, 0, 0, { { 0x84, 0, 740 } } },   { 19, 0, 0, { { 0x85, 0, 933 } } },
    { 19, 0, 0, { { 0x86, 0, 934 } } },    { 19, 0, 0, { { 0x87, 0, 455 } } },   { 19, 0, 0, { { 0x88, 0, 456 } } },
    { 19, 0, 0, { { 0x89, 0, 617 } } },    { 19, 0, 0, { { 0x8A, 0, 1034 } } },  { 19, 0, 0, { { 0x8B, 0, 395 } } },
    { 19, 0, 0, { { 0x8C, 0, 748 } } },    { 19, 0, 0, { { 0x8D, 0, 685 } } },   { 19, 0, 0, { { 0x8E, 0, 718 } } },
    { 19, 0, 0, { { 0x8F, 0, 399 } } },    { 19, 0, 0, { { 0x90, 0, 688 } } },   { 19, 0, 0, { { 0x91, 0, 497 } } },
    { 19, 0, 0, { { 0x92, 0, 1234 } } },   { 19, 0, 0, { { 0x93, 0, 947 } } },   { 19, 0, 0, { { 0x94, 0, 1268 } } },
    { 19, 0, 0, { { 0x95, 0, 533 } } },    { 19, 0, 0, { { 0x96, 0, 1238 } } },  { 19, 0, 0, { { 0x97, 0, 567 } } },
    { 19, 0, 544, { { 0x97, 0, 951 } } },  { 19, 0, 0, { { 0x98, 0, 248 } } },   { 19, 0, 224, { { 0x98, 0, 728 } } },
    { 19, 0, 0, { { 0x99, 0, 377 } } },    { 19, 0, 352, { { 0x99, 0, 697 } } }, { 19, 0, 0, { { 0x9A, 0, 602 } } },
    { 19, 0, 576, { { 0x9A, 0, 1178 } } }, { 19, 0, 0, { { 0x9B, 0, 475 } } },   { 19, 0, 448, { { 0x9B, 0, 987 } } },
    { 19, 0, 0, { { 0x9C, 0, 572 } } },    { 19, 0, 0, { { 0x9D, 0, 701 } } },
};
#endif

/* clang-format off */
/* 0x80100CF8 */
EntitySpawn g_defenseAreaAArea5Entities[3] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x19, 0, 0, 1, { 0, 0, 0, 0 }, -2304, 0,     0, 3072 }, /* Kuruguru */
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 1, SPAWN_ACTOR, 0x02, 0x19, 0, 0, 1, { 0, 0, 0, 0 },  1024, 0, -1280, 3072 }, /* Kuruguru */
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 2, SPAWN_ACTOR, 0x02, 0x19, 0, 0, 1, { 0, 0, 0, 0 },  1024, 0,  2048, 3072 }, /* Kuruguru */
};
/* clang-format on */

/* clang-format off */
/* 0x80100D34 */
EntitySpawn g_defenseAreaAArea12Entities[2] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 1, SPAWN_ACTOR, 0x02, 0x7F, 0, 0, 0, { 0, 0, 0, 0 }, 1024, 0,     0, 1024 }, /* Harin */
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 2, SPAWN_ACTOR, 0x02, 0x7F, 0, 0, 0, { 0, 0, 0, 0 }, -512, 0, -1536, 1024 }, /* Harin */
};
/* clang-format on */

/* clang-format off */
/* 0x80100D5C */
EntitySpawn g_defenseAreaAArea3Entities[3] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x19, 0, 0, 1, { 0, 0, 0, 0 },  1536, 0,  1024, 1024 }, /* Kuruguru */
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 1, SPAWN_ACTOR, 0x02, 0x19, 0, 0, 1, { 0, 0, 0, 0 },  1536, 0, -2048, 2048 }, /* Kuruguru */
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 2, SPAWN_ACTOR, 0x02, 0x19, 0, 0, 1, { 0, 0, 0, 0 }, -1536, 0, -2048, 2048 }, /* Kuruguru */
};
/* clang-format on */

/* 0x80100F48 */
CollisionShape g_engurbotCollisionShape[2] = {
    { 0, 0, 0, 0, 0, 0 },
    { 0, 0, 0, 0, 0, 0 },
};

/* 0x80100F7C */
extern const TreasureChestContents g_treasureChestContents0[76];

/* 0x80101874 */
extern signed char g_areaTransitionSceneDirections[8];

/* 0x80101894 */
extern SceneWord g_eventScene14CameraScript0[10];

/* 0x801018BC */
extern SceneWord g_eventScene14CameraScript1[10];

/* 0x801018E4 */
extern SceneWord g_eventScene14CameraScript2[10];

/* 0x8010190C */
extern SceneWord g_eventScene14CameraScript3[10];

/* 0x80101A98 */
MapItemMarker g_defenseAreaNoMapMarkers[1] = {
    { MAP_MARKERS_END },
};

/* 0x80101AA0 */
MapItemMarker g_defenseAreaRoom1MapMarkers[3] = {
    { 0x2F0, 0, 0, -1024 },
    { 0x2F1, 0, 0, 1024 },
    { MAP_MARKERS_END },
};

/* 0x80101AB8 */
MapItemMarker g_defenseAreaRoom9MapMarkers[2] = {
    { 0x2F2, 0, -1024, 0 },
    { MAP_MARKERS_END },
};

/* 0x80101AC8 */
MapItemMarker g_defenseAreaRoom20MapMarkers[2] = {
    { 0x2F3, 0, -512, 1024 },
    { MAP_MARKERS_END },
};

/* 0x80101AD8 */
MapItemMarker g_defenseAreaRoom23MapMarkers[2] = {
    { 0x2F5, 0, -1024, -512 },
    { MAP_MARKERS_END },
};

/* 0x80101AE8 */
MapItemMarker g_defenseAreaRoom26MapMarkers[2] = {
    { 0x2F4, 0, 0, 0 },
    { MAP_MARKERS_END },
};

/* 0x80101AF8 */
MapItemMarker g_defenseAreaRoom30MapMarkers[2] = {
    { 0x2F6, 0, 1024, 0 },
    { MAP_MARKERS_END },
};

/* 0x80100D98 */
int16_t g_defenseAreaCountingGroups[16] = { 0, -1, 2, -1, -1, -1, 6, 7, -1, -1, -1, -1, -1, -1, 1, 0 };

/* The tables a load of their file puts back */
const FileTable g_fileTables_stage_defense_area_a_data[] = {
    {"DAT/ST28T.BIN", (void *)&g_engurbotCollisionShape, sizeof(g_engurbotCollisionShape)},
    {"DAT/ST41T.BIN", (void *)&g_defenseAreaCountingGroups, sizeof(g_defenseAreaCountingGroups)},
    {"DAT/ST41T.BIN", (void *)&g_defenseAreaMapMarkers, sizeof(g_defenseAreaMapMarkers)},
    {"DAT/ST41T.BIN", (void *)&g_defenseAreaNoMapMarkers, sizeof(g_defenseAreaNoMapMarkers)},
    {"DAT/ST41T.BIN", (void *)&g_defenseAreaRoom1MapMarkers, sizeof(g_defenseAreaRoom1MapMarkers)},
    {"DAT/ST41T.BIN", (void *)&g_defenseAreaRoom20MapMarkers, sizeof(g_defenseAreaRoom20MapMarkers)},
    {"DAT/ST41T.BIN", (void *)&g_defenseAreaRoom23MapMarkers, sizeof(g_defenseAreaRoom23MapMarkers)},
    {"DAT/ST41T.BIN", (void *)&g_defenseAreaRoom26MapMarkers, sizeof(g_defenseAreaRoom26MapMarkers)},
    {"DAT/ST41T.BIN", (void *)&g_defenseAreaRoom30MapMarkers, sizeof(g_defenseAreaRoom30MapMarkers)},
    {"DAT/ST41T.BIN", (void *)&g_defenseAreaRoom9MapMarkers, sizeof(g_defenseAreaRoom9MapMarkers)},
    {"DAT/ST41T.BIN", (void *)&g_engurbotCollisionShape, sizeof(g_engurbotCollisionShape)},
    {"DAT/ST42T.BIN", (void *)&g_defenseAreaMapMarkers, sizeof(g_defenseAreaMapMarkers)},
    {"DAT/ST42T.BIN", (void *)&g_defenseAreaNoMapMarkers, sizeof(g_defenseAreaNoMapMarkers)},
    {"DAT/ST42T.BIN", (void *)&g_defenseAreaRoom1MapMarkers, sizeof(g_defenseAreaRoom1MapMarkers)},
    {"DAT/ST42T.BIN", (void *)&g_defenseAreaRoom20MapMarkers, sizeof(g_defenseAreaRoom20MapMarkers)},
    {"DAT/ST42T.BIN", (void *)&g_defenseAreaRoom23MapMarkers, sizeof(g_defenseAreaRoom23MapMarkers)},
    {"DAT/ST42T.BIN", (void *)&g_defenseAreaRoom26MapMarkers, sizeof(g_defenseAreaRoom26MapMarkers)},
    {"DAT/ST42T.BIN", (void *)&g_defenseAreaRoom30MapMarkers, sizeof(g_defenseAreaRoom30MapMarkers)},
    {"DAT/ST42T.BIN", (void *)&g_defenseAreaRoom9MapMarkers, sizeof(g_defenseAreaRoom9MapMarkers)},
    {"DAT/ST42T.BIN", (void *)&g_engurbotCollisionShape, sizeof(g_engurbotCollisionShape)},
    {0},
};
