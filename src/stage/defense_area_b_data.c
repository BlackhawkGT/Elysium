#include "background_layer_data.h"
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
#include "message_trigger_controllers.h"
#include "stage_event_state.h"
#include "stage_tables.h"
#include "state_tables.h"
#include "stage_palette_fades.h"

#include "player.h"
#include "scalar_types.h"
#include "treasure_chest_contents.h"
#include "area_camera.h"
#include "map_render_settings.h"
#include "scene_script.h"
#include "main_disc.h"
#include "map_rooms.h"
#include "message_ids.h"
void UpdateJumpingHorokko(Actor *self);
void UpdateFingerii(Actor *self);
void UpdateEngurbot(Actor *self);
void UpdateTreasureChest(Actor *self);
void UpdateTreasureChest_Tutorial(Actor *self);
void UpdateMimic(Actor *self);
void UpdateMimic_AbandonedMine(Actor *self);
void UpdateKuruguru(Actor *self);
void UpdateShoebafun(Actor *self);
void UpdateGanburi(Actor *self);
void UpdateHarin(Actor *self);
void UpdateRuinsElevator(Model *self);
void UpdateDefenseAreaCrumblingFloor(Model *self);
void UpdateDefenseAreaBarrier(Model *self);
void UpdateMothSporeCloud(Model *self);
void UpdateGanburiLimb(Model *self);
void UpdateDefenseAreaSlidingDoor(Model *self);
void UpdateExplosionBlast_DefenseAreaB(SceneObject *self);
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

/* 0x801024D4 */
ActorFunc g_defenseAreaBJumpingHorokkoSubtypes[] = {
    UpdateJumpingHorokko,
};

/* 0x801024D8 */
ActorFunc g_defenseAreaBFingeriiSubtypes[] = {
    UpdateFingerii,
};

/* 0x801024DC */
ActorFunc g_defenseAreaBEngurbotSubtypes[] = {
    UpdateEngurbot,
};

/* 0x801024E0 */
ActorFunc g_defenseAreaBTreasureChestSubtypes[] = {
    UpdateTreasureChest,
    UpdateMimic,
};

/* 0x801024E8 */
ActorFunc g_defenseAreaBKuruguruSubtypes[] = {
    UpdateKuruguru,
};

/* 0x801024EC */
ActorFunc g_defenseAreaBShoebafunSubtypes[] = {
    UpdateShoebafun,
};

/* 0x801024F4 */
ActorFunc g_defenseAreaBGanburiSubtypes[] = {
    UpdateGanburi,
};

/* 0x801024F8 */
ActorFunc g_defenseAreaBHarinSubtypes[] = {
    UpdateHarin,
};

/* 0x80102700 */
ModelFunc g_defenseAreaBRuinsElevatorSubtypes[] = {
    UpdateRuinsElevator,
};

/* 0x80102704 */
ModelFunc g_defenseAreaBModelType1FSubtypes[] = {
    0,
    UpdateDefenseAreaCrumblingFloor,
};

/* 0x8010270C */
ModelFunc g_defenseAreaBModelType31Subtypes[] = {
    UpdateDefenseAreaBarrier,
};

/* 0x80102710 */
ModelFunc g_defenseAreaBModelType4CSubtypes[] = {
    UpdateMothSporeCloud,
};

/* 0x80102714 */
ModelFunc g_defenseAreaBModelType4FSubtypes[] = {
    UpdateGanburiLimb,
};

/* 0x8010271C */
ModelFunc g_defenseAreaBModelType58Subtypes[] = {
    UpdateDefenseAreaSlidingDoor,
};

/* 0x80102884 */
SceneObjectFunc g_defenseAreaBObjectTypes[] = {
    0,
    0,
    0,
    UpdateExplosionBlast_DefenseAreaB,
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

/* 0x8010294C */
UnitFunc g_defenseAreaBUnitTypes[] = {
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

/* 0x801029A0 */
SmallEntityFunc g_defenseAreaBSmallTypes[] = {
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

/* 0x80103840 */
EventSceneStepFunc g_defenseAreaBEventScenes[] = {
    0, 0, 0, 0, 0, 0, RunDoorScene6, 0, 0, 0, 0, 0, 0, 0, RunEventScene14,
};

void UpdateBalKacche_Patroller(Actor *self);
void UpdateExtendingBeam(Model *self);
void UpdateDefenseAreaB_Area0(StageEventState *state);
void UpdateDefenseAreaB_Area1(StageEventState *state);
void UpdateDefenseAreaB_Area2(StageEventState *state);
void UpdateDefenseAreaB_Area3(StageEventState *state);
void UpdateDefenseAreaB_Area4(StageEventState *state);
void UpdateDefenseAreaB_Area5(StageEventState *state);
void UpdateDefenseAreaB_Area6(StageEventState *state);
void UpdateDefenseAreaB_Area7(StageEventState *state);
void UpdateDefenseAreaB_Area8(StageEventState *state);
void UpdateDefenseAreaB_Area9(StageEventState *state);
void UpdateDefenseAreaB_Area10(StageEventState *state);
void UpdateDefenseAreaB_Area11(StageEventState *state);
void UpdateDefenseAreaB_Area12(StageEventState *state);
void UpdateDefenseAreaB_Area13(StageEventState *state);
void UpdateDefenseAreaB_Area14(StageEventState *state);
void UpdateDefenseAreaB_Area15(StageEventState *state);

/* 0x801024F0 */
ActorFunc g_defenseAreaBBalKaccheSubtypes[] = {
    UpdateBalKacche_Patroller,
};

/* 0x80102718 */
ModelFunc g_defenseAreaBModelType56Subtypes[] = {
    UpdateExtendingBeam,
};

/* 0x80103F0C */
StageAreaUpdate g_defenseAreaBAreaScripts[] = {
    UpdateDefenseAreaB_Area0,  UpdateDefenseAreaB_Area1,  UpdateDefenseAreaB_Area2,  UpdateDefenseAreaB_Area3,
    UpdateDefenseAreaB_Area4,  UpdateDefenseAreaB_Area5,  UpdateDefenseAreaB_Area6,  UpdateDefenseAreaB_Area7,
    UpdateDefenseAreaB_Area8,  UpdateDefenseAreaB_Area9,  UpdateDefenseAreaB_Area10, UpdateDefenseAreaB_Area11,
    UpdateDefenseAreaB_Area12, UpdateDefenseAreaB_Area13, UpdateDefenseAreaB_Area14, UpdateDefenseAreaB_Area15,
};

extern ActorFunc g_defenseAreaBJumpingHorokkoSubtypes[];
extern ActorFunc g_defenseAreaBFingeriiSubtypes[];
extern ActorFunc g_defenseAreaBEngurbotSubtypes[];
extern ActorFunc g_defenseAreaBTreasureChestSubtypes[];
extern ActorFunc g_defenseAreaBKuruguruSubtypes[];
extern ActorFunc g_defenseAreaBShoebafunSubtypes[];
extern ActorFunc g_defenseAreaBBalKaccheSubtypes[];
extern ActorFunc g_defenseAreaBGanburiSubtypes[];
extern ActorFunc g_defenseAreaBHarinSubtypes[];
extern ModelFunc g_defenseAreaBRuinsElevatorSubtypes[];
extern ModelFunc g_defenseAreaBModelType1FSubtypes[];
extern ModelFunc g_defenseAreaBModelType31Subtypes[];
extern ModelFunc g_defenseAreaBModelType4CSubtypes[];
extern ModelFunc g_defenseAreaBModelType4FSubtypes[];
extern ModelFunc g_defenseAreaBModelType56Subtypes[];
extern ModelFunc g_defenseAreaBModelType58Subtypes[];

/* 0x801024D0 */
/* Unused actor type 0 has one null subtype. */
ActorFunc g_defenseAreaBEmptyActorSubtypes[1] = { 0 };

/* 0x801024FC */
ActorFunc *g_defenseAreaBActorTypes[128] = {
    /* 0x00 */ g_defenseAreaBEmptyActorSubtypes,
    0,
    0,
    0,
    0,
    g_defenseAreaBJumpingHorokkoSubtypes,
    0,
    0,
    /* 0x08 */ g_defenseAreaBFingeriiSubtypes,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    /* 0x10 */ g_defenseAreaBEngurbotSubtypes,
    0,
    0,
    0,
    0,
    g_defenseAreaBTreasureChestSubtypes,
    0,
    0,
    /* 0x18 */ 0,
    g_defenseAreaBKuruguruSubtypes,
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
    g_defenseAreaBShoebafunSubtypes,
    0,
    0,
    0,
    0,
    0,
    g_defenseAreaBBalKaccheSubtypes,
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
    g_defenseAreaBGanburiSubtypes,
    0,
    0,
    g_defenseAreaBHarinSubtypes
};

/* 0x801026FC */
/* Unused model type 0 has one null subtype. */
ModelFunc g_defenseAreaBEmptyModelSubtypes[1] = { 0 };

/* 0x80102720 */
ModelFunc *g_defenseAreaBModelTypes[89] = {
    /* 0x00 */ g_defenseAreaBEmptyModelSubtypes,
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
    g_defenseAreaBRuinsElevatorSubtypes,
    0,
    0,
    0,
    0,
    0,
    g_defenseAreaBModelType1FSubtypes,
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
    g_defenseAreaBModelType31Subtypes,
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
    g_defenseAreaBModelType4CSubtypes,
    0,
    0,
    g_defenseAreaBModelType4FSubtypes,
    /* 0x50 */ 0,
    0,
    0,
    0,
    0,
    0,
    g_defenseAreaBModelType56Subtypes,
    0,
    /* 0x58 */ g_defenseAreaBModelType58Subtypes
};

/* 0x80103318 */
SpawnTrigger g_defenseAreaBArea0SpawnTriggers[1] = {
    { LIST_END },
};

/* 0x80103320 */
SpawnTrigger g_defenseAreaBArea13SpawnTriggers[4] = {
    { 0, 0, 0, 0x00, 6, 14, 1, 2 },
    { 1, 0, 4, 0x00, -8, -17, 2, 2 },
    { 2, 0, 0, 0x00, -8, 6, 1, 2 },
    { LIST_END },
};

/* 0x80103340 */
SpawnTrigger *g_defenseAreaBSpawnTriggers[16] = { g_defenseAreaBArea0SpawnTriggers, g_defenseAreaBArea0SpawnTriggers,
                                                  g_defenseAreaBArea0SpawnTriggers, g_defenseAreaBArea0SpawnTriggers,
                                                  g_defenseAreaBArea0SpawnTriggers, g_defenseAreaBArea0SpawnTriggers,
                                                  g_defenseAreaBArea0SpawnTriggers, g_defenseAreaBArea0SpawnTriggers,
                                                  g_defenseAreaBArea0SpawnTriggers, g_defenseAreaBArea0SpawnTriggers,
                                                  g_defenseAreaBArea0SpawnTriggers, g_defenseAreaBArea0SpawnTriggers,
                                                  g_defenseAreaBArea0SpawnTriggers, g_defenseAreaBArea13SpawnTriggers,
                                                  g_defenseAreaBArea0SpawnTriggers, g_defenseAreaBArea0SpawnTriggers };

extern GroupSpawn g_defenseAreaBSpawnGroup0[];
extern GroupSpawn g_defenseAreaBSpawnGroup1[];
extern GroupSpawn g_defenseAreaBSpawnGroup2[];
extern GroupSpawn g_defenseAreaBSpawnGroup3[];
extern GroupSpawn g_defenseAreaBSpawnGroup4[];

/* 0x80103304 */
GroupSpawn *g_defenseAreaBSpawnGroups[5] = {
    g_defenseAreaBSpawnGroup0, g_defenseAreaBSpawnGroup1, g_defenseAreaBSpawnGroup2,
    g_defenseAreaBSpawnGroup3, g_defenseAreaBSpawnGroup4,
};

/* clang-format off */
/* 0x80103CFC */
PaletteFadeKey g_defenseAreaBPaletteFade0Steps[2] = {
    { 0xF8, 0x00, 30, 0 },
    { 0xF9, 0x00, 30, PALETTE_FADE_JUMP | 0 },
};
/* clang-format on */

/* clang-format off */
/* 0x80103D04 */
PaletteFadeKey g_defenseAreaBPaletteFade3Steps[14] = {
    { 0xFC, 0x00, 30, 0 },
    { 0xFD, 0x00, 30, PALETTE_FADE_JUMP | 0 },
    { 0xFC, 0x00, 30, 0 },
    { 0xFD, 0x00, 30, PALETTE_FADE_JUMP | 0 },
    { 0xEA, 0x00, 30, 0 },
    { 0xEB, 0x00, 30, PALETTE_FADE_JUMP | 0 },
    { 0x88, 0x00, 30, 0 },
    { 0x89, 0x00, 30, PALETTE_FADE_JUMP | 0 },
    { 0xBC, 0x00, 30, 0 },
    { 0xBD, 0x00, 30, PALETTE_FADE_JUMP | 0 },
    { 0xF6, 0x00, 30, 0 },
    { 0xF7, 0x00, 30, PALETTE_FADE_JUMP | 0 },
    { 0xFE, 0x00, 30, 0 },
    { 0xFF, 0x00, 30, PALETTE_FADE_JUMP | 0 },
};
/* clang-format on */

/* clang-format off */
/* 0x80103D3C */
PaletteFadeKey g_defenseAreaBPaletteFade14Steps[2] = {
    { 0xF0, 0x00, 30, 0 },
    { 0xF1, 0x00, 30, PALETTE_FADE_JUMP | 0 },
};
/* clang-format on */

/* clang-format off */
/* 0x80103D44 */
PaletteFadeKey g_defenseAreaBPaletteFade15Steps[2] = {
    { 0xF2, 0x00, 30, 0 },
    { 0xF3, 0x00, 30, PALETTE_FADE_JUMP | 0 },
};
/* clang-format on */

/* clang-format off */
/* 0x80103D4C */
PaletteFadeKey g_defenseAreaBPaletteFade16Steps[2] = {
    { 0xF4, 0x00, 30, 0 },
    { 0xF5, 0x00, 30, PALETTE_FADE_JUMP | 0 },
};
/* clang-format on */

/* 0x80103D54 */
StagePaletteFade g_defenseAreaBPaletteFades[17] = {
    { g_defenseAreaBPaletteFade0Steps, 0 },  { g_defenseAreaBPaletteFade0Steps, 0 },
    { g_defenseAreaBPaletteFade0Steps, 0 },  { g_defenseAreaBPaletteFade3Steps, 0 },
    { g_defenseAreaBPaletteFade3Steps, 0 },  { g_defenseAreaBPaletteFade0Steps, 0 },
    { g_defenseAreaBPaletteFade0Steps, 0 },  { g_defenseAreaBPaletteFade0Steps, 0 },
    { g_defenseAreaBPaletteFade0Steps, 0 },  { g_defenseAreaBPaletteFade0Steps, 0 },
    { g_defenseAreaBPaletteFade3Steps, 0 },  { g_defenseAreaBPaletteFade3Steps, 0 },
    { g_defenseAreaBPaletteFade3Steps, 0 },  { g_defenseAreaBPaletteFade3Steps, 0 },
    { g_defenseAreaBPaletteFade14Steps, 0 }, { g_defenseAreaBPaletteFade15Steps, 0 },
    { g_defenseAreaBPaletteFade16Steps, 0 },
};

/* clang-format off */
EntitySpawn g_defenseAreaBArea0StartEntities[4] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_PLAYER, 0x01, 0x00, 0, 0, 0, { 0, 0, 0, 0 }, 0, -1, 1536, 0 }, /* MegaMan */
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_MODEL,  0x00, 0x19, 0, 0, 0, { 2, 1, 0, 0 }, 0,  0, 2560, 0 }, /* ruins elevator */
    { ENTITY_ACTIVE,                  0, SPAWN_SMALL,  0x00, 0x15, 0, 0, 0, { 0, 0, 0, 0 }, 0,  0,    0, 0 }, /* palette fades for locked doors */
    { LIST_END },
};
/* clang-format on */

/* clang-format off */
EntitySpawn g_defenseAreaBArea1StartEntities[10] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_PLAYER,   0x01, 0x00, 0, 0, 0, { 0, 0, 0, 0 },     0,   -1,  2048,    0 }, /* MegaMan */
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR,    0x02, 0x61, 0, 0, 1, { 0, 0, 0, 0 },     0, -128, -1024, 2048 }, /* Shoebafun */
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR,    0x02, 0x61, 0, 0, 1, { 0, 0, 0, 0 },     0, -128,  1024, 2048 }, /* Shoebafun */
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR,    0x02, 0x61, 0, 0, 1, { 0, 0, 0, 0 }, -1024, -128,     0, 2048 }, /* Shoebafun */
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR,    0x02, 0x61, 0, 0, 1, { 0, 0, 0, 0 },  1024, -128,     0, 2048 }, /* Shoebafun */
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR,    0x02, 0x61, 0, 0, 1, { 0, 0, 0, 0 },  1024,    0,  1792, 2048 }, /* Shoebafun */
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR,    0x02, 0x61, 0, 0, 1, { 0, 0, 0, 0 }, -1024,    0,  1792, 2048 }, /* Shoebafun */
    { ENTITY_ACTIVE,                  0, SPAWN_SMALL,    0x00, 0x15, 0, 0, 0, { 0, 0, 0, 0 },     0,    0,     0,    0 }, /* palette fades for locked doors */
    { ENTITY_ACTIVE,                  0, SPAWN_COMMON_UNIT, 0x00, 0x02, 0, 0, 0, { 14, 0, 0, 0 },    0,    0,     0,    0 },
    { LIST_END },
};
/* clang-format on */

/* clang-format off */
EntitySpawn g_defenseAreaBArea2StartEntities[5] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_PLAYER, 0x01, 0x00, 0, 0, 0, { 0, 0, 0, 0 },    1536, -1,  1536,    0 }, /* MegaMan */
    { ENTITY_ACTIVE,                  0, SPAWN_MODEL,  0x00, 0x58, 0, 0, 0, { 61, 65, 0, 0 }, -1536,  0,   512, 2048 },
    { ENTITY_ACTIVE,                  0, SPAWN_MODEL,  0x00, 0x58, 0, 0, 0, { 61, 61, 0, 0 }, -1536,  0, -1536, 2048 },
    { ENTITY_ACTIVE,                  0, SPAWN_SMALL,  0x00, 0x15, 0, 0, 0, { 0, 0, 0, 0 },       0,  0,     0,    0 }, /* palette fades for locked doors */
    { LIST_END },
};
/* clang-format on */

/* clang-format off */
EntitySpawn g_defenseAreaBArea3StartEntities[3] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_PLAYER, 0x01, 0x00, 0, 0, 0, { 0, 0, 0, 0 }, 1024, -1, -512, 1024 }, /* MegaMan */
    { ENTITY_ACTIVE,                  0, SPAWN_SMALL,  0x00, 0x15, 0, 0, 0, { 0, 0, 0, 0 },    0,  0,    0,    0 }, /* palette fades for locked doors */
    { LIST_END },
};
/* clang-format on */

/* clang-format off */
EntitySpawn g_defenseAreaBArea4StartEntities[3] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_PLAYER, 0x01, 0x00, 0, 0, 0, { 0, 0, 0, 0 }, 2560, -1, 0, 1024 }, /* MegaMan */
    { ENTITY_ACTIVE,                  0, SPAWN_SMALL,  0x00, 0x15, 0, 0, 0, { 0, 0, 0, 0 },    0,  0, 0,    0 }, /* palette fades for locked doors */
    { LIST_END },
};
/* clang-format on */

/* clang-format off */
EntitySpawn g_defenseAreaBArea5StartEntities[5] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_PLAYER, 0x01, 0x00, 0,  0, 0, { 0, 0, 0, 0 },    0, -1,     0,    0 }, /* MegaMan */
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR,  0x02, 0x15, 0, 63, 0, { 0, 0, 0, 0 }, -512,  0,  1024,    0 }, /* treasure chest */
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR,  0x02, 0x15, 1,  3, 0, { 0, 0, 0, 0 }, -512,  0, -1024, 2048 }, /* Mimic */
    { ENTITY_ACTIVE,                  0, SPAWN_SMALL,  0x00, 0x15, 0,  0, 0, { 0, 0, 0, 0 },    0,  0,     0,    0 }, /* palette fades for locked doors */
    { LIST_END },
};
/* clang-format on */

/* clang-format off */
EntitySpawn g_defenseAreaBArea6StartEntities[6] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_PLAYER, 0x01, 0x00, 0, 0, 0, { 0, 0, 0, 0 },    4096, -1, -3072, 2048 }, /* MegaMan */
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_SMALL,  0x00, 0x25, 0, 4, 0, { 0, 0, 0, 0 },    2048,  0,  3584,    0 }, /* line trigger */
    { ENTITY_ACTIVE,                  0, SPAWN_MODEL,  0x00, 0x58, 0, 0, 0, { 72, 60, 0, 0 },  4096,  0, -1536,    0 },
    { ENTITY_ACTIVE,                  0, SPAWN_MODEL,  0x00, 0x58, 0, 0, 0, { 72, 64, 10, 3 }, 4096,  0,   512,    0 },
    { ENTITY_ACTIVE,                  0, SPAWN_SMALL,  0x00, 0x15, 0, 0, 0, { 0, 0, 0, 0 },       0,  0,     0,    0 }, /* palette fades for locked doors */
    { LIST_END },
};
/* clang-format on */

/* clang-format off */
EntitySpawn g_defenseAreaBArea7StartEntities[3] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_PLAYER, 0x01, 0x00, 0, 0, 0, { 0, 0, 0, 0 }, 1024, -1, 1024, 1024 }, /* MegaMan */
    { ENTITY_ACTIVE,                  0, SPAWN_SMALL,  0x00, 0x15, 0, 0, 0, { 0, 0, 0, 0 },    0,  0,    0,    0 }, /* palette fades for locked doors */
    { LIST_END },
};
/* clang-format on */

/* clang-format off */
EntitySpawn g_defenseAreaBArea8StartEntities[8] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_PLAYER, 0x01, 0x00, 0,  0, 0, { 0, 0, 0, 0 },  1024, -1009, -512, 1024 }, /* MegaMan */
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_MODEL,  0x00, 0x1F, 1,  0, 0, { 0, 0, 0, 0 },   256, -1008, -768,    0 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_MODEL,  0x00, 0x1F, 1,  0, 0, { 0, 0, 0, 0 },   256, -1008, -256,    0 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_MODEL,  0x00, 0x1F, 1,  0, 0, { 0, 0, 0, 0 },  -256, -1008, -768,    0 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_MODEL,  0x00, 0x1F, 1,  0, 0, { 0, 0, 0, 0 },  -256, -1008, -256,    0 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR,  0x02, 0x15, 0, 65, 0, { 0, 0, 0, 0 }, -1024,     0, -512, 3072 }, /* treasure chest */
    { ENTITY_ACTIVE,                  0, SPAWN_SMALL,  0x00, 0x15, 0,  0, 0, { 0, 0, 0, 0 },     0,     0,    0,    0 }, /* palette fades for locked doors */
    { LIST_END },
};
/* clang-format on */

/* clang-format off */
EntitySpawn g_defenseAreaBArea9StartEntities[3] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_PLAYER, 0x01, 0x00, 0, 0, 0, { 0, 0, 0, 0 }, 0, -1, -512, 2048 }, /* MegaMan */
    { ENTITY_ACTIVE,                  0, SPAWN_SMALL,  0x00, 0x15, 0, 0, 0, { 0, 0, 0, 0 }, 0,  0,    0,    0 }, /* palette fades for locked doors */
    { LIST_END },
};
/* clang-format on */

/* clang-format off */
EntitySpawn g_defenseAreaBArea10StartEntities[6] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_PLAYER, 0x01, 0x00, 0, 0, 0, { 0, 0, 0, 0 },  -512, -1, -1536, 2048 }, /* MegaMan */
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR,  0x02, 0x61, 0, 0, 1, { 0, 0, 0, 0 },  -512,  0,  -512,    0 }, /* Shoebafun */
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR,  0x02, 0x61, 0, 0, 1, { 0, 0, 0, 0 },   512,  0,   512,    0 }, /* Shoebafun */
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR,  0x02, 0x61, 0, 0, 1, { 0, 0, 0, 0 }, -1024,  0,  1536,    0 }, /* Shoebafun */
    { ENTITY_ACTIVE,                  0, SPAWN_SMALL,  0x00, 0x15, 0, 0, 0, { 0, 0, 0, 0 },     0,  0,     0,    0 }, /* palette fades for locked doors */
    { LIST_END },
};
/* clang-format on */

/* clang-format off */
EntitySpawn g_defenseAreaBArea11StartEntities[5] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_PLAYER, 0x01, 0x00, 0,  0, 0, { 0, 0, 0, 0 }, -1024, -1, 0, 3072 }, /* MegaMan */
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_MODEL,  0x00, 0x31, 0,  0, 0, { 0, 0, 0, 0 },     0,  0, 0,    0 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR,  0x02, 0x15, 0, 64, 0, { 0, 0, 0, 0 },     0,  0, 0, 1024 }, /* treasure chest */
    { ENTITY_ACTIVE,                  0, SPAWN_SMALL,  0x00, 0x15, 0,  0, 0, { 0, 0, 0, 0 },     0,  0, 0,    0 }, /* palette fades for locked doors */
    { LIST_END },
};
/* clang-format on */

/* clang-format off */
EntitySpawn g_defenseAreaBArea12StartEntities[3] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_PLAYER, 0x01, 0x00, 0, 0, 0, { 0, 0, 0, 0 }, 0, -1, 0, 3072 }, /* MegaMan */
    { ENTITY_ACTIVE,                  0, SPAWN_SMALL,  0x00, 0x15, 0, 0, 0, { 0, 0, 0, 0 }, 0,  0, 0,    0 }, /* palette fades for locked doors */
    { LIST_END },
};
/* clang-format on */

/* clang-format off */
EntitySpawn g_defenseAreaBArea13StartEntities[8] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_PLAYER, 0x01, 0x00, 0,  0, 0, { 0, 0, 0, 0 },     3072, -1,  7680, 1024 }, /* MegaMan */
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_SMALL,  0x00, 0x25, 0, 12, 0, { 0, 0, 0, 0 },    -3072,  0,  7680,    0 }, /* line trigger */
    { ENTITY_ACTIVE,                  0, SPAWN_MODEL,  0x00, 0x58, 0,  0, 0, { 56, 69, 13, 6 }, -4096,  0,  2560,    0 },
    { ENTITY_ACTIVE,                  0, SPAWN_MODEL,  0x00, 0x58, 0,  0, 0, { 56, 61, 11, 4 }, -4096,  0, -1536,    0 },
    { ENTITY_ACTIVE,                  0, SPAWN_MODEL,  0x00, 0x58, 0,  0, 0, { 56, 53, 12, 5 }, -4096,  0, -5632,    0 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_MODEL,  0x00, 0x19, 0,  0, 0, { 1, 0, 0, 0 },    -4096,  0, -8704, 2048 }, /* ruins elevator */
    { ENTITY_ACTIVE,                  0, SPAWN_SMALL,  0x00, 0x15, 0,  0, 0, { 0, 0, 0, 0 },        0,  0,     0,    0 }, /* palette fades for locked doors */
    { LIST_END },
};
/* clang-format on */

/* clang-format off */
EntitySpawn g_defenseAreaBArea14StartEntities[3] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_PLAYER, 0x01, 0x00, 0, 0, 0, { 0, 0, 0, 0 }, -2560, -1, 0, 3072 }, /* MegaMan */
    { ENTITY_ACTIVE,                  0, SPAWN_SMALL,  0x00, 0x15, 0, 0, 0, { 0, 0, 0, 0 },     0,  0, 0,    0 }, /* palette fades for locked doors */
    { LIST_END },
};
/* clang-format on */

/* clang-format off */
EntitySpawn g_defenseAreaBArea15StartEntities[4] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_PLAYER, 0x01, 0x00, 0,  0, 0, { 0, 0, 0, 0 },    0, -1, 0, 3072 }, /* MegaMan */
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR,  0x02, 0x15, 0, 66, 0, { 0, 0, 0, 0 }, 1024,  0, 0, 1024 }, /* treasure chest */
    { ENTITY_ACTIVE,                  0, SPAWN_SMALL,  0x00, 0x15, 0,  0, 0, { 0, 0, 0, 0 },    0,  0, 0,    0 }, /* palette fades for locked doors */
    { LIST_END },
};
/* clang-format on */

/* 0x801030E4 */
EntitySpawn *g_defenseAreaBAreaEntities[16] = { g_defenseAreaBArea0StartEntities,  g_defenseAreaBArea1StartEntities,
                                                g_defenseAreaBArea2StartEntities,  g_defenseAreaBArea3StartEntities,
                                                g_defenseAreaBArea4StartEntities,  g_defenseAreaBArea5StartEntities,
                                                g_defenseAreaBArea6StartEntities,  g_defenseAreaBArea7StartEntities,
                                                g_defenseAreaBArea8StartEntities,  g_defenseAreaBArea9StartEntities,
                                                g_defenseAreaBArea10StartEntities, g_defenseAreaBArea11StartEntities,
                                                g_defenseAreaBArea12StartEntities, g_defenseAreaBArea13StartEntities,
                                                g_defenseAreaBArea14StartEntities, g_defenseAreaBArea15StartEntities };

AreaDoor g_defenseAreaBArea0Doors[3] = {
    { 0x00, 0, 0, 0, MESSAGE_DOOR_LOCKED, 0x42, 1, { 0, 0, -2024, 0 }, { 0, 0, 2536, 0 } },
    { 0x00, 0, 0, 0, MESSAGE_DOOR_LOCKED, 0x41, 14, { 0, 0, 2560, 0 }, { 0, 0, 5632, 0 } },
    { LIST_END },
};

AreaDoor g_defenseAreaBArea1Doors[3] = {
    { 0x01, 0, 0, 0, MESSAGE_DOOR_LOCKED, 0x42, 0, { 0, 0, 2536, 2048 }, { 0, 0, -2024, 2048 } },
    { 0x01, 0, 0, 0, MESSAGE_DOOR_LOCKED, 0x42, 2, { 0, 0, -2536, 0 }, { 1536, 0, 2024, 0 } },
    { LIST_END },
};

AreaDoor g_defenseAreaBArea2Doors[3] = {
    { 0x00, 0, 0, 0, MESSAGE_DOOR_LOCKED, 0x42, 1, { 1536, 0, 2024, 2048 }, { 0, 0, -2536, 2048 } },
    { 0x00, 0, 0, 0, MESSAGE_DOOR_LOCKED, 0x42, 3, { -2024, 0, -512, 1024 }, { 1512, 0, -512, 1024 } },
    { LIST_END },
};

AreaDoor g_defenseAreaBArea3Doors[4] = {
    { 0x00, 0, 0, 0, MESSAGE_DOOR_LOCKED, 0x42, 2, { 1512, 0, -512, 3072 }, { -2024, 0, -512, 3072 } },
    { 0x00, 0, 0, 0, MESSAGE_DOOR_LOCKED, 0x42, 4, { -1512, 0, -512, 1024 }, { 3048, 0, 0, 1024 } },
    { 0x00, 0, 0, 0, MESSAGE_DOOR_LOCKED, 0x42, 6, { 0, 0, 1000, 2048 }, { 4096, 0, -4072, 2048 } },
    { LIST_END },
};

AreaDoor g_defenseAreaBArea4Doors[3] = {
    { 0x01, 0, 0, 0, MESSAGE_DOOR_LOCKED, 0x42, 3, { 3048, 0, 0, 3072 }, { -1512, 0, -512, 3072 } },
    { 0x01, 0, 0, 0, MESSAGE_DOOR_LOCKED, 0x42, 5, { -3048, 0, 0, 1024 }, { 488, 0, 0, 1024 } },
    { LIST_END },
};

AreaDoor g_defenseAreaBArea5Doors[2] = {
    { 0x00, 0, 0, 0, MESSAGE_DOOR_LOCKED, 0x42, 4, { 488, 0, 0, 3072 }, { -3048, 0, 0, 3072 } },
    { LIST_END },
};

AreaDoor g_defenseAreaBArea6Doors[4] = {
    { 0x00, 0, 0, 0, MESSAGE_DOOR_LOCKED, 0x42, 3, { 4096, 0, -4072, 0 }, { 0, 0, 1000, 0 } },
    { 0x00, 0, 0, 0, MESSAGE_DOOR_LOCKED, 0x42, 7, { 3608, 0, -512, 1024 }, { 1512, 0, 1024, 1024 } },
    { 0x00, 0, 0, 0, MESSAGE_DOOR_LOCKED, 0x42, 8, { -3560, 0, 3584, 1024 }, { 1504, -1008, -512, 1024 } },
    { LIST_END },
};

AreaDoor g_defenseAreaBArea7Doors[2] = {
    { 0x01, 0, 0, 0, MESSAGE_DOOR_LOCKED, 0x42, 6, { 1512, 0, 1024, 3072 }, { 3608, 0, -512, 3072 } },
    { LIST_END },
};

/* clang-format off */
AreaDoor g_defenseAreaBArea8Doors[4] = {
    { 0x00, 0, 0, 0, MESSAGE_DOOR_LOCKED, 0x42, 6, { 1504, -1008, -512, 3072 }, { -3560, 0, 3584, 3072 } },
    { 0x04, 0, 0, 0, MESSAGE_DEFENSE_AREA_B_LOCKED_BY_GRAVITY, 0x42, 9, { 0, -1008, 1000, 2048 }, { 0, 0, -1000, 2048 } },
    { 0x00, 0, 0, 0, MESSAGE_DOOR_LOCKED, 0x42, 13, { -1512, -1008, -512, 1024 }, { 3560, 0, 7680, 1024 } },
    { LIST_END },
};
/* clang-format on */

AreaDoor g_defenseAreaBArea9Doors[3] = {
    { 0x00, 0, 0, 0, MESSAGE_DOOR_LOCKED, 0x42, 8, { 0, 0, -1000, 0 }, { 0, -1008, 1000, 0 } },
    { 0x00, 0, 0, 0, MESSAGE_DOOR_LOCKED, 0x42, 10, { 0, 0, 1000, 2048 }, { -512, 0, -2024, 2048 } },
    { LIST_END },
};

AreaDoor g_defenseAreaBArea10Doors[3] = {
    { 0x01, 0, 0, 0, MESSAGE_DOOR_LOCKED, 0x42, 9, { -512, 0, -2024, 0 }, { 0, 0, 1000, 0 } },
    { 0x01, 0, 0, 0, MESSAGE_DOOR_LOCKED, 0x42, 11, { 2024, 0, 512, 3072 }, { -1512, 0, 0, 3072 } },
    { LIST_END },
};

AreaDoor g_defenseAreaBArea11Doors[3] = {
    { 0x00, 0, 0, 0, MESSAGE_DOOR_LOCKED, 0x42, 10, { -1512, 0, 0, 1024 }, { 2024, 0, 512, 1024 } },
    { 0x00, 0, 0, 0, MESSAGE_DOOR_LOCKED, 0x42, 12, { 1512, 0, 0, 3072 }, { -488, 0, 0, 3072 } },
    { LIST_END },
};

AreaDoor g_defenseAreaBArea12Doors[2] = {
    { 0x00, 0, 0, 0, MESSAGE_DOOR_LOCKED, 0x42, 11, { -488, 0, 0, 1024 }, { 1512, 0, 0, 1024 } },
    { LIST_END },
};

AreaDoor g_defenseAreaBArea13Doors[4] = {
    { 0x00, 0, 0, 0, MESSAGE_DOOR_LOCKED, 0x42, 8, { 3560, 0, 7680, 3072 }, { -1512, -1008, -512, 3072 } },
    { 0x00, 0, 0, 0, MESSAGE_DOOR_LOCKED, 0x42, 14, { -3608, 0, 3584, 3072 }, { -3048, 0, 0, 3072 } },
    { 0x00, 0, 0, 0, MESSAGE_DOOR_LOCKED, 0x40, 2, { -4096, 0, -8704, 0 }, { 0, -768, -3072, 2048 } },
    { LIST_END },
};

AreaDoor g_defenseAreaBArea14Doors[3] = {
    { 0x01, 0, 0, 0, MESSAGE_DOOR_LOCKED, 0x42, 13, { -3048, 0, 0, 1024 }, { -3608, 0, 3584, 1024 } },
    { 0x01, 0, 0, 0, MESSAGE_DOOR_LOCKED, 0x42, 15, { 3048, 0, 0, 3072 }, { -488, 0, 0, 3072 } },
    { LIST_END },
};

AreaDoor g_defenseAreaBArea15Doors[2] = {
    { 0x00, 0, 0, 0, MESSAGE_DOOR_LOCKED, 0x42, 14, { -488, 0, 0, 1024 }, { 3048, 0, 0, 1024 } },
    { LIST_END },
};

/* 0x80103800 */
AreaDoor *g_defenseAreaBAreaDoors[16] = {
    g_defenseAreaBArea0Doors,  g_defenseAreaBArea1Doors,  g_defenseAreaBArea2Doors,  g_defenseAreaBArea3Doors,
    g_defenseAreaBArea4Doors,  g_defenseAreaBArea5Doors,  g_defenseAreaBArea6Doors,  g_defenseAreaBArea7Doors,
    g_defenseAreaBArea8Doors,  g_defenseAreaBArea9Doors,  g_defenseAreaBArea10Doors, g_defenseAreaBArea11Doors,
    g_defenseAreaBArea12Doors, g_defenseAreaBArea13Doors, g_defenseAreaBArea14Doors, g_defenseAreaBArea15Doors
};

extern const TreasureChestContents g_treasureChestContents0[];

/* 0x801044BC */
extern const TreasureChestContents *g_treasureChestContents[1];

extern MapItemMarker g_defenseAreaNoMapMarkers[];
extern MapItemMarker g_defenseAreaRoom1MapMarkers[];
extern MapItemMarker g_defenseAreaRoom9MapMarkers[];
extern MapItemMarker g_defenseAreaRoom20MapMarkers[];
extern MapItemMarker g_defenseAreaRoom23MapMarkers[];
extern MapItemMarker g_defenseAreaRoom26MapMarkers[];
extern MapItemMarker g_defenseAreaRoom30MapMarkers[];

/* 0x80104E9C */
extern MapItemMarker *g_defenseAreaMapMarkers[];

/* 0x80102A38 */
BackgroundLayerSettings **g_defenseAreaBBackgroundLayers[] = {
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
};

/* 0x80102A78 */
uint32_t *g_defenseAreaBBackdrops[] = {
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
};

/* clang-format off */
/* 0x80103124 */
GroupSpawn g_defenseAreaBSpawnGroup0[3] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x7C, 0, 0, 0, { 134, 0, 0, 0 }, -4096, 0, -1344, 2048, 10 }, /* Ganburi */
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x7C, 0, 0, 0, { 135, 0, 0, 0 }, -4096, 0, -5440, 2048, 11 }, /* Ganburi */
    { LIST_END },
};
/* clang-format on */

/* clang-format off */
/* 0x8010316C */
GroupSpawn g_defenseAreaBSpawnGroup1[2] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x10, 0, 0, 1, { 0, 0, 0, 0 }, -1536, -512, 0, 3072, 0 }, /* Engurbot */
    { LIST_END },
};
/* clang-format on */

/* clang-format off */
/* 0x8010319C */
GroupSpawn g_defenseAreaBSpawnGroup2[7] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x10, 0, 0, 1, { 0, 0, 0, 0 },     -1536, -512,  1536, 3072, 1 }, /* Engurbot */
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x05, 0, 4, 5, { 3, 0, 255, 255 }, -1024,   -1,  1536, 3072, 2 }, /* jumping Horokko */
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x05, 0, 4, 5, { 3, 0, 255, 255 },  -768,   -1,  1280, 3072, 3 }, /* jumping Horokko */
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x10, 0, 0, 1, { 0, 0, 0, 0 },      2560, -512, -2560, 2048, 4 }, /* Engurbot */
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x05, 0, 4, 5, { 3, 0, 255, 255 },  2560,   -1, -2048, 2048, 5 }, /* jumping Horokko */
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x05, 0, 4, 5, { 3, 0, 255, 255 },  2048,   -1, -2560, 1024, 6 }, /* jumping Horokko */
    { LIST_END },
};
/* clang-format on */

/* clang-format off */
/* 0x80103244 */
GroupSpawn g_defenseAreaBSpawnGroup3[5] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x10, 0, 0, 1, { 0, 0, 0, 0 },     -1792, -512, 4352, 3072, 7 }, /* Engurbot */
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x10, 0, 0, 1, { 0, 0, 0, 0 },     -1792, -512, 2816, 3072, 7 }, /* Engurbot */
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x05, 0, 4, 5, { 3, 0, 255, 255 }, -1408,   -1, 3072, 3072, 8 }, /* jumping Horokko */
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x05, 0, 4, 5, { 3, 0, 255, 255 }, -1408,   -1, 4096, 3072, 9 }, /* jumping Horokko */
    { LIST_END },
};
/* clang-format on */

/* clang-format off */
/* 0x801032BC */
GroupSpawn g_defenseAreaBSpawnGroup4[3] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x7C, 0, 0, 0, { 134, 0, 0, 0 }, -4096, 0, -1728, 0, 10 }, /* Ganburi */
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x7C, 0, 0, 0, { 136, 0, 0, 0 }, -4096, 0,  2368, 0, 11 }, /* Ganburi */
    { LIST_END },
};
/* clang-format on */

/* 0x8010387C */
AreaCamera g_defenseAreaBAreaCameras[16] = {
    { 0, 0, 160, 192, 2048, 80, 0 }, { 0, 0, 160, 192, 2048, 80, 0 }, { 0, 0, 160, 192, 2048, 80, 0 },
    { 0, 0, 160, 192, 2048, 80, 0 }, { 0, 0, 160, 192, 2048, 80, 0 }, { 0, 0, 160, 192, 2048, 80, 0 },
    { 0, 0, 160, 192, 2048, 80, 0 }, { 0, 0, 160, 192, 2048, 80, 0 }, { 0, 0, 160, 192, 2048, 80, 0 },
    { 0, 0, 160, 192, 2048, 80, 0 }, { 0, 0, 160, 192, 2048, 80, 0 }, { 0, 0, 160, 192, 2048, 80, 0 },
    { 0, 0, 160, 192, 2048, 80, 0 }, { 0, 0, 160, 192, 2048, 80, 0 }, { 0, 0, 160, 192, 2048, 80, 0 },
    { 0, 0, 160, 192, 2048, 80, 0 },
};

/* 0x8010393C */
MapTileTextures g_defenseAreaBMapTileTextures = {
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

/* 0x80103A3C */
uint32_t g_defenseAreaBAreaFogLevels[32] = {
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
};

/* 0x80103ABC */
MapRenderSettings g_defenseAreaBAreaDrawSettings[16] = {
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

/* 0x80103DDC */
AreaSignal g_defenseAreaBAreaSignals[2] = {
    { 0x3150020, 0, 0 },
    { 0xFFFF, 0, 0 },
};

/* 0x80103DEC */
MainDiscSegment g_defenseAreaBVoiceClips[1] = {
    { 0, 0, 0, { { 0, 0, 0 } } },
};

#if MML2_REGION_JP
/* 0x80103DF4 */
MainDiscSegment g_defenseAreaBVoiceClipsHigh[35] = {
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
/* 0x80103DF4 */
MainDiscSegment g_defenseAreaBVoiceClipsHigh[35] = {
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
/* 0x80103F4C */
EntitySpawn g_defenseAreaBArea1Entities[3] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x67, 0, 2, 0, { 0, 0, 0, 0 },  1024, -512, -1024, 2048 }, /* Bal Kacche */
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 1, SPAWN_ACTOR, 0x02, 0x67, 0, 2, 0, { 0, 0, 0, 0 }, -1024, -512, -1024, 2048 }, /* Bal Kacche */
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x7C, 0, 0, 0, { 0, 0, 0, 0 },  2560,    0,     0, 2048 }, /* Ganburi */
};
/* clang-format on */

/* clang-format off */
/* 0x80103F88 */
EntitySpawn g_defenseAreaBArea7Entities[2] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x7F, 0, 0, 0, { 0, 0, 0, 0 },  -512, 0, 1024, 3072 }, /* Harin */
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 1, SPAWN_ACTOR, 0x02, 0x7F, 0, 0, 0, { 0, 0, 0, 0 }, -1024, 0,    0, 3072 }, /* Harin */
};
/* clang-format on */

/* clang-format off */
/* 0x80103FB0 */
EntitySpawn g_defenseAreaBArea4Entities[4] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x10, 0, 0, 1, { 0, 0, 0, 0 },  1280, -512,  768,  512 }, /* Engurbot */
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 1, SPAWN_ACTOR, 0x02, 0x10, 0, 0, 1, { 0, 0, 0, 0 },  1280, -512, -768, 1536 }, /* Engurbot */
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 2, SPAWN_ACTOR, 0x02, 0x10, 0, 0, 1, { 0, 0, 0, 0 }, -1280, -512, -768, 2560 }, /* Engurbot */
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 3, SPAWN_ACTOR, 0x02, 0x10, 0, 0, 1, { 0, 0, 0, 0 }, -1280, -512,  768, 3584 }, /* Engurbot */
};
/* clang-format on */

/* clang-format off */
/* 0x80104000 */
EntitySpawn g_defenseAreaBArea14Entities[4] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x67, 0, 2, 0, { 0, 0, 0, 0 },  1280, -512,  768,  512 }, /* Bal Kacche */
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 1, SPAWN_ACTOR, 0x02, 0x67, 0, 2, 0, { 0, 0, 0, 0 },  1280, -512, -768, 1536 }, /* Bal Kacche */
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 2, SPAWN_ACTOR, 0x02, 0x67, 0, 2, 0, { 0, 0, 0, 0 }, -1280, -512, -768, 2560 }, /* Bal Kacche */
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 3, SPAWN_ACTOR, 0x02, 0x67, 0, 2, 0, { 0, 0, 0, 0 },  1280, -512, -768, 3584 }, /* Bal Kacche */
};
/* clang-format on */

/* 0x80104228 */
extern CollisionShape g_engurbotCollisionShape[2];

/* 0x8010425C */
extern const TreasureChestContents g_treasureChestContents0[76];

/* 0x8010453C */
extern uint8_t g_mimicWakeSteps[8];

/* 0x80104C08 */
extern signed char g_areaTransitionSceneDirections[8];

/* 0x80104C28 */
extern SceneWord g_eventScene14CameraScript0[10];

/* 0x80104C50 */
extern SceneWord g_eventScene14CameraScript1[10];

/* 0x80104C78 */
extern SceneWord g_eventScene14CameraScript2[10];

/* 0x80104CA0 */
extern SceneWord g_eventScene14CameraScript3[10];

/* 0x80104E2C */
extern MapItemMarker g_defenseAreaNoMapMarkers[1];

/* 0x80104E34 */
extern MapItemMarker g_defenseAreaRoom1MapMarkers[3];

/* 0x80104E4C */
extern MapItemMarker g_defenseAreaRoom9MapMarkers[2];

/* 0x80104E5C */
extern MapItemMarker g_defenseAreaRoom20MapMarkers[2];

/* 0x80104E6C */
extern MapItemMarker g_defenseAreaRoom23MapMarkers[2];

/* 0x80104E7C */
extern MapItemMarker g_defenseAreaRoom26MapMarkers[2];

/* 0x80104E8C */
extern MapItemMarker g_defenseAreaRoom30MapMarkers[2];

/* 0x80104078 */
int16_t g_defenseAreaBDefenseAreaCountingGroups[16] = { -1, -1, 2, -1, -1, -1, 3, -1, -1, -1, -1, -1, -1, -1, -1, -1 };

/* The tables a load of their file puts back */
const FileTable g_fileTables_stage_defense_area_b_data[] = {
    {"DAT/ST42T.BIN", (void *)&g_defenseAreaBDefenseAreaCountingGroups, sizeof(g_defenseAreaBDefenseAreaCountingGroups)},
    {0},
};
