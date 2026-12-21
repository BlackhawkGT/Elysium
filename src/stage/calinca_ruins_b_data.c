#include "background_layer_data.h"
#include "area_signal.h"
#include "calinca_ruins_stage.h"
#include "callback_adapters.h"
#include "entity.h"
#include "entity_pool_updates.h"
#include "entity_spawn.h"
#include "game_functions.h"
#include "game_globals.h"
#include "handler_tables.h"
#include "message_trigger_controllers.h"
#include "spawn_group_triggers.h"
#include "stage_functions.h"
#include "stage_tables.h"
#include "state_tables.h"
#include "scalar_types.h"

#include "player.h"
#include "treasure_chest_contents.h"
#include "area_camera.h"
#include "map_render_settings.h"
#include "scene_script.h"
#include "main_disc.h"
#include "message_ids.h"
void UpdateGolbesh(Actor *self);
void UpdateJumpingHorokko(Actor *self);
void UpdateFingerii(Actor *self);
void UpdateTreasureChest(Actor *self);
void UpdateTreasureChest_Tutorial(Actor *self);
void UpdateMimic(Actor *self);
void UpdateMimic_AbandonedMine(Actor *self);
void UpdateSukaritt(Actor *self);
void UpdateAmistal(Actor *self);
void UpdateCalincaRuinsBarrier(Actor *self);
void UpdateSharukurusu(Actor *self);
void UpdateMiroc(Actor *self);
void UpdateRisingSmoke(Model *self);
void UpdateRuinsElevator(Model *self);
void UpdateBreakableFloor(Model *self);
void UpdateRuinsBoulder(Model *self);
void UpdateFingeriiEnergyBall(SceneObject *self);
void UpdateLobbedShot(SceneObject *self);
void UpdateFingeriiChargeArcs(Unit *self);
void UpdateFingeriiEnergyRing(Unit *self);
void RunDoorScene6(EventScene *scene);
void RunEventScene8(EventScene *scene);
void RunEventScene14(EventScene *scene);

/* 0x80101A5C */
ActorFunc g_calincaRuinsBGolbeshSubtypes[] = {
    UpdateGolbesh,
};

/* 0x80101A60 */
ActorFunc g_calincaRuinsBJumpingHorokkoSubtypes[] = {
    0,
    UpdateJumpingHorokko,
};

/* 0x80101A68 */
ActorFunc g_calincaRuinsBFingeriiSubtypes[] = {
    UpdateFingerii,
    UpdateFingerii,
};

/* 0x80101A70 */
ActorFunc g_calincaRuinsBTreasureChestSubtypes[] = {
    UpdateTreasureChest,
    UpdateMimic,
};

/* 0x80101A78 */
ActorFunc g_calincaRuinsBSukarittSubtypes[] = {
    UpdateSukaritt,
};

/* 0x80101A7C */
ActorFunc g_calincaRuinsBAmistalSubtypes[] = {
    UpdateAmistal,
};

/* 0x80101A80 */
ActorFunc g_calincaRuinsBBarrierSubtypes[] = {
    UpdateCalincaRuinsBarrier,
};

/* 0x80101A84 */
ActorFunc g_calincaRuinsBSharukurusuSubtypes[] = {
    UpdateSharukurusu,
};

/* 0x80101A88 */
ActorFunc g_calincaRuinsBMirocSubtypes[] = {
    UpdateMiroc,
};

/* 0x80101BEC */
ModelFunc g_calincaRuinsBRisingSmokeSubtypes[] = {
    UpdateRisingSmoke,
};

/* 0x80101BF0 */
ModelFunc g_calincaRuinsBRuinsElevatorSubtypes[] = {
    UpdateRuinsElevator,
};

/* 0x80101BF4 */
ModelFunc g_calincaRuinsBBreakableFloorSubtypes[] = {
    UpdateBreakableFloor,
};

/* 0x80101BF8 */
ModelFunc g_calincaRuinsBBoulderSubtypes[] = {
    UpdateRuinsBoulder,
};

/* 0x80101CC8 */
SceneObjectFunc g_calincaRuinsBObjectTypes[] = {
    0, 0, 0, 0, UpdateFingeriiEnergyBall, 0, 0, UpdateLobbedShot,
};

/* 0x80101CE8 */
UnitFunc g_calincaRuinsBUnitTypes[] = {
    0, 0, 0, 0, UpdateFingeriiChargeArcs, 0, 0, 0, 0, 0, 0, 0, 0, UpdateFingeriiEnergyRing,
};

/* 0x80101D20 */
Handler g_calincaRuinsBSmallTypes[] = {
    0, 0,
    0, 0,
    0, 0,
    0, 0,
    0, 0,
    0, 0,
    0, 0,
    0, 0,
    0, 0,
    0, TriggerSpawnGroupWhenPlayerCrosses,
    0, 0,
    0, 0,
    0, EnablePlayerDampeningByStage,
    0, UpdateMessageTrigger,
};

/* 0x80102C20 */
EventSceneStepFunc g_calincaRuinsBEventScenes[] = {
    0, 0, 0, 0, 0, 0, RunDoorScene6, 0, RunEventScene8, 0, 0, 0, 0, 0, RunEventScene14,
};

extern ActorFunc g_calincaRuinsBGolbeshSubtypes[];
extern ActorFunc g_calincaRuinsBJumpingHorokkoSubtypes[];
extern ActorFunc g_calincaRuinsBFingeriiSubtypes[];
extern ActorFunc g_calincaRuinsBTreasureChestSubtypes[];
extern ActorFunc g_calincaRuinsBSukarittSubtypes[];
extern ActorFunc g_calincaRuinsBAmistalSubtypes[];
extern ActorFunc g_calincaRuinsBBarrierSubtypes[];
extern ActorFunc g_calincaRuinsBSharukurusuSubtypes[];
extern ActorFunc g_calincaRuinsBMirocSubtypes[];
extern ModelFunc g_calincaRuinsBRisingSmokeSubtypes[];
extern ModelFunc g_calincaRuinsBRuinsElevatorSubtypes[];
extern ModelFunc g_calincaRuinsBBreakableFloorSubtypes[];
extern ModelFunc g_calincaRuinsBModelType2BSubtypes[];
extern ModelFunc g_calincaRuinsBModelType30Subtypes[];

/* 0x80101A8C */
ActorFunc *g_calincaRuinsBActorTypes[87] = {
    0,
    0,
    0,
    0,                                     /* 0x00..0x03 */
    g_calincaRuinsBGolbeshSubtypes,        /* 0x04 */
    g_calincaRuinsBJumpingHorokkoSubtypes, /* 0x05 */
    0,
    0,                               /* 0x06..0x07 */
    g_calincaRuinsBFingeriiSubtypes, /* 0x08 */
    0,
    0,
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
    g_calincaRuinsBTreasureChestSubtypes, /* 0x15 */
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,                               /* 0x16..0x35 */
    g_calincaRuinsBSukarittSubtypes, /* 0x36 */
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,                              /* 0x37..0x4E */
    g_calincaRuinsBAmistalSubtypes, /* 0x4F */
    0,
    0,                                  /* 0x50..0x51 */
    g_calincaRuinsBBarrierSubtypes,     /* 0x52 */
    g_calincaRuinsBSharukurusuSubtypes, /* 0x53 */
    0,
    0,                           /* 0x54..0x55 */
    g_calincaRuinsBMirocSubtypes /* 0x56 */
};

/* 0x80101BE8 */
/* Unused model type 0 has one null subtype. */
ModelFunc g_calincaRuinsBEmptyModelSubtypes[1] = { 0 };

/* 0x80101C04 */
ModelFunc *g_calincaRuinsBModelTypes[49] = {
    g_calincaRuinsBEmptyModelSubtypes, /* 0x00 */
    0,
    0,                                  /* 0x01..0x02 */
    g_calincaRuinsBRisingSmokeSubtypes, /* 0x03 */
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,                                    /* 0x04..0x18 */
    g_calincaRuinsBRuinsElevatorSubtypes, /* 0x19 */
    0,
    0,
    0,
    0,
    0,                                     /* 0x1A..0x1E */
    g_calincaRuinsBBreakableFloorSubtypes, /* 0x1F */
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,                                  /* 0x20..0x29 */
    g_calincaRuinsBBoulderSubtypes,     /* 0x2A */
    g_calincaRuinsBModelType2BSubtypes, /* 0x2B */
    0,
    0,
    0,
    0,                                 /* 0x2C..0x2F */
    g_calincaRuinsBModelType30Subtypes /* 0x30 */
};

/* clang-format off */
/* 0x80102820 */
SpawnTrigger g_calincaRuinsBAreas0To11SpawnTriggers[2] = {
    { 0, 0, 0, 0, -1, 1, 5, 4 },
    { LIST_END }
};

/* 0x80102830 */
SpawnTrigger *g_calincaRuinsBSpawnTriggers[12] = {
    g_calincaRuinsBAreas0To11SpawnTriggers, g_calincaRuinsBAreas0To11SpawnTriggers,
    g_calincaRuinsBAreas0To11SpawnTriggers, g_calincaRuinsBAreas0To11SpawnTriggers,
    g_calincaRuinsBAreas0To11SpawnTriggers, g_calincaRuinsBAreas0To11SpawnTriggers,
    g_calincaRuinsBAreas0To11SpawnTriggers, g_calincaRuinsBAreas0To11SpawnTriggers,
    g_calincaRuinsBAreas0To11SpawnTriggers, g_calincaRuinsBAreas0To11SpawnTriggers,
    g_calincaRuinsBAreas0To11SpawnTriggers, g_calincaRuinsBAreas0To11SpawnTriggers
};

extern GroupSpawn g_calincaRuinsBSpawnGroup1[];
extern GroupSpawn g_calincaRuinsBSpawnGroup2[];
extern GroupSpawn g_calincaRuinsBSpawnGroup3[];
extern GroupSpawn g_calincaRuinsBSpawnGroup4[];
extern GroupSpawn g_calincaRuinsBSpawnGroup5[];
extern GroupSpawn g_calincaRuinsBSpawnGroup6[];
extern GroupSpawn g_calincaRuinsBSpawnGroup7[];
extern GroupSpawn g_calincaRuinsBSpawnGroup8[];
extern GroupSpawn g_calincaRuinsBSpawnGroup9[];
extern GroupSpawn g_calincaRuinsBSpawnGroup10[];
extern GroupSpawn g_calincaRuinsBSpawnGroup11[];

/* 0x801027F0 */
GroupSpawn *g_calincaRuinsBSpawnGroups[12] = {
    g_calincaRuinsBSpawnGroup1,
    g_calincaRuinsBSpawnGroup1,
    g_calincaRuinsBSpawnGroup2,
    g_calincaRuinsBSpawnGroup3,
    g_calincaRuinsBSpawnGroup4,
    g_calincaRuinsBSpawnGroup5,
    g_calincaRuinsBSpawnGroup6,
    g_calincaRuinsBSpawnGroup7,
    g_calincaRuinsBSpawnGroup8,
    g_calincaRuinsBSpawnGroup9,
    g_calincaRuinsBSpawnGroup10,
    g_calincaRuinsBSpawnGroup11,
};

void UpdateSmallAmistal(Model *self);
void UpdateRotatingIceBlades(Model *self);
void CalincaRuinsB_CheckEventSceneRequest(StageEventState *state);
void CalincaRuinsB_CheckEventSceneRequest2(StageEventState *state);
void UpdateCalincaRuinsB_Area2(StageEventState *state);
void UpdateCalincaRuinsB_Area3(StageEventState *state);
void UpdateCalincaRuinsB_Area4(StageEventState *state);
void CalincaRuinsB_CheckEventSceneRequest3(StageEventState *state);
void CalincaRuinsB_CheckEventSceneRequest4(StageEventState *state);
void UpdateCalincaRuinsB_Area7(StageEventState *state);
void CalincaRuinsB_CheckEventSceneRequest5(StageEventState *state);
void CalincaRuinsB_CheckEventSceneRequest6(StageEventState *state);
void CalincaRuinsB_CheckEventSceneRequest7(StageEventState *state);
void CalincaRuinsB_CheckEventSceneRequest8(StageEventState *state);

/* 0x80101BFC */
ModelFunc g_calincaRuinsBModelType2BSubtypes[] = {
    UpdateSmallAmistal,
};

/* 0x80101C00 */
ModelFunc g_calincaRuinsBModelType30Subtypes[] = {
    UpdateRotatingIceBlades,
};

/* 0x801032A4 */
StageAreaUpdate g_calincaRuinsBAreaScripts[] = {
    CalincaRuinsB_CheckEventSceneRequest,
    CalincaRuinsB_CheckEventSceneRequest2,
    UpdateCalincaRuinsB_Area2,
    UpdateCalincaRuinsB_Area3,
    UpdateCalincaRuinsB_Area4,
    CalincaRuinsB_CheckEventSceneRequest3,
    CalincaRuinsB_CheckEventSceneRequest4,
    UpdateCalincaRuinsB_Area7,
    CalincaRuinsB_CheckEventSceneRequest5,
    CalincaRuinsB_CheckEventSceneRequest6,
    CalincaRuinsB_CheckEventSceneRequest7,
    CalincaRuinsB_CheckEventSceneRequest8,
};

extern PaletteFadeKey g_calincaRuinsBPaletteFade0And1Keys[];
extern PaletteFadeKey g_calincaRuinsBPaletteFade2Keys[];
extern PaletteFadeKey g_calincaRuinsBPaletteFade3Keys[];
extern PaletteFadeKey g_calincaRuinsBPaletteFade4Keys[];

/* 0x8010306C */
PaletteFadeKey g_calincaRuinsBPaletteFade5Keys[2] = {
    { 0x90, 0x00, 30, 0 },
    { 0x91, 0x00, 30, PALETTE_FADE_JUMP | 0 },
};

/* 0x80103074 */
PaletteFadeKey g_calincaRuinsBPaletteFade6Keys[2] = {
    { 0xC2, 0x00, 30, 0 },
    { 0xC3, 0x00, 30, PALETTE_FADE_JUMP | 0 },
};

/* 0x8010307C */
StagePaletteFade g_calincaRuinsBPaletteFades[8] = {
    { g_calincaRuinsBPaletteFade0And1Keys, 0 },
    { g_calincaRuinsBPaletteFade0And1Keys, 0 },
    { g_calincaRuinsBPaletteFade2Keys, 0 },
    { g_calincaRuinsBPaletteFade3Keys, 0 },
    { g_calincaRuinsBPaletteFade4Keys, 0 },
    { g_calincaRuinsBPaletteFade5Keys, 0 },
    { g_calincaRuinsBPaletteFade6Keys, 0 },
    { 0, 0 },
};
/* clang-format on */

/* clang-format off */
EntitySpawn g_calincaRuinsBArea0Entities[4] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_PLAYER, 0x01, 0x00, 0, 0, 0, { 0, 0, 0, 0 }, 0, -1, -1024, 2048 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_SMALL,  0x00, 0x19, 0, 0, 0, { 0, 0, 0, 0 }, 0,  0,     0,    0 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_MODEL,  0x00, 0x19, 0, 0, 0, { 6, 0, 0, 0 }, 0,  0, -1024, 2048 },
    { LIST_END }
};
/* clang-format on */

/* clang-format off */
EntitySpawn g_calincaRuinsBArea1Entities[3] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_PLAYER, 0x01, 0x00, 0, 0, 0, { 0, 0, 0, 0 }, 2048, -1, -1024, 2048 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_SMALL,  0x00, 0x19, 0, 0, 0, { 0, 0, 0, 0 },    0,  0,     0,    0 },
    { LIST_END }
};
/* clang-format on */

/* clang-format off */
EntitySpawn g_calincaRuinsBArea2Entities[13] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_PLAYER, 0x01, 0x00, 0, 0, 0, { 0, 0, 0, 0 }, -1536, -1025, -3840, 2048 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_SMALL,  0x00, 0x19, 0, 0, 0, { 0, 0, 0, 0 },     0,     0,     0,    0 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_MODEL,  0x00, 0x1F, 0, 1, 0, { 0, 0, 0, 0 }, -1536, -1088,  1536,    0 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_MODEL,  0x00, 0x1F, 0, 0, 0, { 0, 0, 0, 0 }, -1536, -1088,   768,    0 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_MODEL,  0x00, 0x1F, 0, 0, 0, { 0, 0, 0, 0 }, -1536, -1088,   256,    0 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_MODEL,  0x00, 0x1F, 0, 0, 0, { 0, 0, 0, 0 }, -1536, -1088,  -256,    0 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_MODEL,  0x00, 0x1F, 0, 0, 0, { 0, 0, 0, 0 }, -1536, -1088,  -768,    0 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_MODEL,  0x00, 0x1F, 0, 0, 0, { 0, 0, 0, 0 }, -1536, -1088, -1280,    0 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_MODEL,  0x00, 0x1F, 0, 0, 0, { 0, 0, 0, 0 }, -1536, -1088, -1792,    0 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_MODEL,  0x00, 0x1F, 0, 0, 0, { 0, 0, 0, 0 }, -1536, -1088, -2304,    0 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_MODEL,  0x00, 0x1F, 0, 0, 0, { 0, 0, 0, 0 }, -1536, -1088, -2816,    0 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_MODEL,  0x00, 0x1F, 0, 0, 0, { 0, 0, 0, 0 }, -1536, -1088, -3328,    0 },
    { LIST_END }
};
/* clang-format on */

/* clang-format off */
EntitySpawn g_calincaRuinsBArea3Entities[4] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_PLAYER, 0x01, 0x00, 0, 0, 0, { 0, 0, 0, 0 }, 0,   -1, -512, 2048 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_SMALL,  0x00, 0x19, 0, 0, 0, { 0, 0, 0, 0 }, 0,    0,    0,    0 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_MODEL,  0x00, 0x1F, 0, 1, 0, { 0, 0, 0, 0 }, 0, -512,    0,    0 },
    { LIST_END }
};
/* clang-format on */

/* clang-format off */
EntitySpawn g_calincaRuinsBArea4Entities[10] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_PLAYER, 0x01, 0x00, 0, 0, 0, { 0, 0, 0, 0 }, -1536, -1025, -1792, 2048 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_SMALL,  0x00, 0x19, 0, 0, 0, { 0, 0, 0, 0 },     0,     0,     0,    0 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_MODEL,  0x00, 0x1F, 0, 0, 0, { 0, 0, 0, 0 },  1280, -1536,  -768,    0 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_MODEL,  0x00, 0x1F, 0, 0, 0, { 0, 0, 0, 0 },  1280, -1536,  -256,    0 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_MODEL,  0x00, 0x1F, 0, 0, 0, { 0, 0, 0, 0 },  1280, -1792,   256,    0 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_MODEL,  0x00, 0x1F, 0, 0, 0, { 0, 0, 0, 0 },  -256, -2048,   768,    0 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_MODEL,  0x00, 0x1F, 0, 0, 0, { 0, 0, 0, 0 },  -768, -2048,   768,    0 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_MODEL,  0x00, 0x1F, 0, 0, 0, { 0, 0, 0, 0 }, -1280, -2048,   768,    0 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_MODEL,  0x00, 0x1F, 0, 0, 0, { 0, 0, 0, 0 }, -1792, -2048,  1280,    0 },
    { LIST_END }
};
/* clang-format on */

/* clang-format off */
EntitySpawn g_calincaRuinsBArea5Entities[3] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_PLAYER, 0x01, 0x00, 0, 0, 0, { 0, 0, 0, 0 }, 0, -1, 0, 3072 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_SMALL,  0x00, 0x19, 0, 0, 0, { 0, 0, 0, 0 }, 0,  0, 0,    0 },
    { LIST_END }
};
/* clang-format on */

/* clang-format off */
EntitySpawn g_calincaRuinsBArea6Entities[6] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_PLAYER, 0x01, 0x00, 0, 0, 0, { 0, 0, 0, 0 }, -3584, -1,    0, 2048 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_SMALL,  0x00, 0x19, 0, 0, 0, { 0, 0, 0, 0 },     0,  0,    0,    0 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_MODEL,  0x00, 0x1F, 0, 2, 0, { 0, 0, 0, 0 }, -3008,  0, 2048, 1024 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_MODEL,  0x00, 0x1F, 0, 2, 0, { 0, 0, 0, 0 },  -960,  0, 2048, 1024 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_MODEL,  0x00, 0x1F, 0, 2, 0, { 0, 0, 0, 0 },  1088,  0, 2048, 1024 },
    { LIST_END }
};
/* clang-format on */

/* clang-format off */
EntitySpawn g_calincaRuinsBArea7Entities[8] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_PLAYER, 0x01, 0x00, 0,  0, 0, { 0, 0, 0, 0 },      0,   -1,  512,    0 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_SMALL,  0x00, 0x19, 0,  0, 0, { 0, 0, 0, 0 },      0,    0,    0,    0 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR,  0x02, 0x15, 0, 56, 0, { 0, 0, 0, 0 },  -1152,    0,    0, 3072 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_MODEL,  0x00, 0x2A, 0,  0, 0, { 0, 0, 147, 2 }, 1152,    0,    0, 1024 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_MODEL,  0x00, 0x2A, 0,  0, 0, { 0, 0, 147, 2 }, 1152,    0, -512, 1024 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_MODEL,  0x00, 0x2A, 0,  0, 0, { 0, 0, 147, 2 }, 1152,    0,  512, 1024 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_MODEL,  0x00, 0x1F, 0,  1, 0, { 0, 0, 0, 0 },      0, -512,    0,    0 },
    { LIST_END }
};
/* clang-format on */

/* clang-format off */
EntitySpawn g_calincaRuinsBArea8Entities[4] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_PLAYER, 0x01, 0x00, 0, 0, 0, { 0, 0, 0, 0 },  3584, -1, 2048, 0 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_SMALL,  0x00, 0x19, 0, 0, 0, { 0, 0, 0, 0 },     0,  0,    0, 0 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_MODEL,  0x00, 0x1F, 0, 2, 0, { 0, 0, 0, 0 }, -3584,  0, -576, 0 },
    { LIST_END }
};
/* clang-format on */

/* clang-format off */
EntitySpawn g_calincaRuinsBArea9Entities[4] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_PLAYER, 0x01, 0x00, 0, 0, 0, { 0, 0, 0, 0 },    0, -1, 0, 3072 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_SMALL,  0x00, 0x19, 0, 0, 0, { 0, 0, 0, 0 },    0,  0, 0,    0 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR,  0x02, 0x15, 0, 4, 0, { 0, 0, 0, 0 }, 1024,  0, 0, 1024 },
    { LIST_END }
};
/* clang-format on */

/* clang-format off */
EntitySpawn g_calincaRuinsBArea10Entities[4] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_PLAYER, 0x01, 0x00, 0, 0, 0, { 0, 0, 0, 0 },     0, -513, 0, 1024 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_SMALL,  0x00, 0x19, 0, 0, 0, { 0, 0, 0, 0 },     0,    0, 0,    0 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_MODEL,  0x00, 0x19, 0, 0, 0, { 9, 1, 0, 0 }, -1024, -512, 0, 3072 },
    { LIST_END }
};
/* clang-format on */

/* clang-format off */
EntitySpawn g_calincaRuinsBArea11Entities[5] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_PLAYER, 0x01, 0x00, 0,  0, 0, { 0, 0, 0, 0 }, 0, -513,   0, 2048 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_MODEL,  0x00, 0x1F, 0,  1, 0, { 0, 0, 0, 0 }, 0, -512,   0,    0 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR,  0x02, 0x15, 0, 57, 0, { 0, 0, 0, 0 }, 0, -512, 768,    0 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_SMALL,  0x00, 0x19, 0,  0, 0, { 0, 0, 0, 0 }, 0,    0,   0,    0 },
    { LIST_END }
};

/* 0x80102340 */
EntitySpawn *g_calincaRuinsBAreaEntities[12] = {
    g_calincaRuinsBArea0Entities,
    g_calincaRuinsBArea1Entities,
    g_calincaRuinsBArea2Entities,
    g_calincaRuinsBArea3Entities,
    g_calincaRuinsBArea4Entities,
    g_calincaRuinsBArea5Entities,
    g_calincaRuinsBArea6Entities,
    g_calincaRuinsBArea7Entities,
    g_calincaRuinsBArea8Entities,
    g_calincaRuinsBArea9Entities,
    g_calincaRuinsBArea10Entities,
    g_calincaRuinsBArea11Entities,
};
/* clang-format on */

/* clang-format off */
AreaDoor g_calincaRuinsBArea0Doors[3] = {
    { 0x00, 0, 0x00, 0, MESSAGE_DOOR_LOCKED, 0x2E, 1, { 0, 0, 448, 2048 },   { 2048, 0, -1472, 2048 } },
    { 0x00, 0, 0x00, 0, MESSAGE_DOOR_LOCKED, 0x2D, 8, { 0, 0, -1024, 2048 }, { 0, -513, -1024, 2048 } },
    { LIST_END }
};
/* clang-format on */

/* clang-format off */
AreaDoor g_calincaRuinsBArea1Doors[3] = {
    { 0x00, 0, 0x00, 0, MESSAGE_DOOR_LOCKED, 0x2E, 0, { 2048, 0, -1472, 0 }, { 0, 0, 448, 0 } },
    { 0x00, 0, 0x00, 0, MESSAGE_DOOR_LOCKED, 0x2E, 2, { -2048, 0, 1472, 2048 }, { -1536, -1024, -4032, 2048 } },
    { LIST_END }
};
/* clang-format on */

/* clang-format off */
AreaDoor g_calincaRuinsBArea2Doors[3] = {
    { 0x00, 0, 0x00, 0, MESSAGE_DOOR_LOCKED, 0x2E, 1, { -1536, -1024, -4032, 0 }, { -2048, 0, 1472, 0 } },
    { 0x00, 0, 0x00, 0, MESSAGE_DOOR_LOCKED, 0x2E, 3, { 512, -512, 4032, 2048 },     { 0, 0, -960, 2048 } },
    { LIST_END }
};
/* clang-format on */

/* clang-format off */
AreaDoor g_calincaRuinsBArea3Doors[3] = {
    { 0x00, 0, 0x00, 0, MESSAGE_DOOR_LOCKED, 0x2E, 2, { 0, 0, -960, 0 },   { 512, -512, 4032, 0 } },
    { 0x00, 0, 0x00, 0, MESSAGE_DOOR_LOCKED, 0x2E, 4, { 0, -512, 960, 2048 }, { -1536, -1024, -1984, 2048 } },
    { LIST_END }
};
/* clang-format on */

/* clang-format off */
AreaDoor g_calincaRuinsBArea4Doors[7] = {
    { 0x00, 0, 0x00, 0, MESSAGE_DOOR_LOCKED, 0x2E,  3, { -1536, -1024, -1984, 0 }, { 0, -512, 960, 0 } },
    { 0x00, 0, 0x00, 0, MESSAGE_DOOR_LOCKED, 0x2E,  5, { 3008, -512, 512, 3072 },     { -448, 0, 0, 3072 } },
    { 0x00, 0, 0x00, 0, MESSAGE_DOOR_LOCKED, 0x2E,  6, { 1536, -1024, 1984, 2048 },   { -3584, 0, -448, 2048 } },
    { 0x00, 0, 0x00, 0, MESSAGE_DOOR_LOCKED, 0x2E,  8, { 1536, -1536, -1984, 0 },  { -3584, 0, 1472, 0 } },
    { 0x00, 0, 0x00, 0, MESSAGE_DOOR_LOCKED, 0x2E, 10, { -3008, -2048, 1536, 1024 },  { 448, -512, 0, 1024 } },
    { 0x00, 0, 0x00, 0, MESSAGE_DOOR_LOCKED, 0x2E, 11, { -512, 128, 512, 0 },      { 0, -1024, 0, 0 } },
    { LIST_END }
};
/* clang-format on */

/* clang-format off */
AreaDoor g_calincaRuinsBArea5Doors[2] = {
    { 0x00, 0, 0x00, 0, MESSAGE_DOOR_LOCKED, 0x2E, 4, { -448, 0, 0, 1024 }, { 3008, -512, 512, 1024 } },
    { LIST_END }
};
/* clang-format on */

/* clang-format off */
AreaDoor g_calincaRuinsBArea6Doors[3] = {
    { 0x00, 0, 0x00, 0, MESSAGE_DOOR_LOCKED, 0x2E, 4, { -3584, 0, -448, 0 }, { 1536, -1024, 1984, 0 } },
    { 0x00, 0, 0x00, 0, MESSAGE_DOOR_LOCKED, 0x2E, 7, { 3584, 0, -1472, 0 }, { 0, 0, 960, 0 } },
    { LIST_END }
};
/* clang-format on */

/* clang-format off */
AreaDoor g_calincaRuinsBArea7Doors[3] = {
    { 0x00, 0, 0x00, 0, MESSAGE_DOOR_LOCKED, 0x2E, 6, { 0, 0, 960, 2048 },     { 3584, 0, -1472, 2048 } },
    { 0x00, 0, 0x00, 0, MESSAGE_DOOR_LOCKED, 0x2E, 8, { 0, -512, -960, 0 }, { 3584, 0, 2496, 0 } },
    { LIST_END }
};
/* clang-format on */

/* clang-format off */
AreaDoor g_calincaRuinsBArea8Doors[4] = {
    { 0x00, 0, 0x00, 0, MESSAGE_DOOR_LOCKED, 0x2E, 4, { -3584, 0, 1472, 2048 }, { 1536, -1536, -1984, 2048 } },
    { 0x00, 0, 0x00, 0, MESSAGE_DOOR_LOCKED, 0x2E, 7, { 3584, 0, 2496, 2048 },  { 0, -512, -960, 2048 } },
    { 0x00, 0, 0x00, 0, MESSAGE_DOOR_LOCKED, 0x2E, 9, { -1088, 0, 1024, 3072 }, { -448, 0, 0, 3072 } },
    { LIST_END }
};
/* clang-format on */

/* clang-format off */
AreaDoor g_calincaRuinsBArea9Doors[2] = {
    { 0x00, 0, 0x00, 0, MESSAGE_DOOR_LOCKED, 0x2E, 8, { -448, 0, 0, 1024 }, { -1088, 0, 1024, 1024 } },
    { LIST_END }
};
/* clang-format on */

/* clang-format off */
AreaDoor g_calincaRuinsBArea10Doors[3] = {
    { 0x00, 0, 0x00, 0, MESSAGE_DOOR_LOCKED, 0x2F, 0, { -1024, -512, 0, 3072 }, { -1024, -1, 0, 3072 } },
    { 0x00, 0, 0x00, 0, MESSAGE_DOOR_LOCKED, 0x2E, 4, { 448, -512, 0, 3072 },   { -3008, -2048, 1536, 3072 } },
    { LIST_END }
};
/* clang-format on */

/* clang-format off */
AreaDoor g_calincaRuinsBArea11Doors[2] = {
    { 0x00, 0, 0x00, 0, MESSAGE_DOOR_LOCKED, 0x2F, 1, { 0, 128, 0, 0 }, { -1024, -1536, -1024, 0 } },
    { LIST_END }
};

/* 0x80102BF0 */
AreaDoor *g_calincaRuinsBAreaDoors[12] = {
    g_calincaRuinsBArea0Doors, g_calincaRuinsBArea1Doors, g_calincaRuinsBArea2Doors,  g_calincaRuinsBArea3Doors,
    g_calincaRuinsBArea4Doors, g_calincaRuinsBArea5Doors, g_calincaRuinsBArea6Doors,  g_calincaRuinsBArea7Doors,
    g_calincaRuinsBArea8Doors, g_calincaRuinsBArea9Doors, g_calincaRuinsBArea10Doors, g_calincaRuinsBArea11Doors
};

/* clang-format on */

extern const TreasureChestContents g_treasureChestContents0[];

/* 0x80103780 */
extern const TreasureChestContents *g_treasureChestContents[1];

void Sukaritt_Init(Actor *self);
void Sukaritt_Roam(Actor *self);
void Sukaritt_RunCarriedSteps(Actor *self);
void Sukaritt_ExplodeAndDropPickups(Actor *self);
void Sukaritt_RemoveActorState(Actor *self);

/* 0x80103820 */
extern ActorFunc g_sukarittStates[];

/* 0x80101D90 */
BackgroundLayerSettings **g_calincaRuinsBBackgroundLayers[] = {
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
};

/* 0x80101DC0 */
uint32_t *g_calincaRuinsBBackdrops[] = {
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
};

/* 0x80102370 */
GroupSpawn g_calincaRuinsBSpawnGroup1[4] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x52, 0, 0, 0, { 1, 0, 0, 0 }, -512, -512, 512, 0, 0 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x53, 0, 1, 1, { 0, 0, 0, 0 }, 1792, -512, -1280, 1024, 0 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x53, 0, 1, 1, { 0, 0, 0, 0 }, -1280, -512, 512, 0, 0 },
    { LIST_END },
};

/* 0x801023D0 */
GroupSpawn g_calincaRuinsBSpawnGroup2[3] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x08, 0, 1, 3, { 0, 0, 0, 1 }, -1280, 0, 0, 3072, 0 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x56, 0, 0, 0, { 1, 1, 8, 0 }, 2048, 0, -512, 0, 1 },
    { LIST_END },
};

/* clang-format off */
/* 0x80102418 */
GroupSpawn g_calincaRuinsBSpawnGroup3[9] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x4F, 0, 0, 0, { 62, 67, 64, 71 }, -768, -768, 3584, 3072, 8 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x15, 1, 4, 0, { 0, 0, 0, 0 }, 1920, -512, -512, 1024, 9 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_MODEL, 0x02, 0x30, 0, 0, 0, { 0, 0, 0, 0 }, -1536, -1072, -2304, 0, 0 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_MODEL, 0x02, 0x30, 0, 0, 0, { 0, 0, 0, 0 }, -1536, -1072, -256, 0, 0 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x05, 1, 128, 4, { 2, 0, 0, 0 }, -1664, 0, 640, 4032, 10 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x05, 1, 128, 4, { 2, 0, 0, 0 }, -1408, 0, 256, 128, 11 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x05, 1, 128, 4, { 2, 0, 0, 0 }, -1728, 0, -512, 3488, 12 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x05, 1, 128, 4, { 2, 0, 0, 0 }, 1664, -512, 3456, 128, 13 },
    { LIST_END },
};
/* clang-format on */

/* clang-format off */
/* 0x801024F0 */
GroupSpawn g_calincaRuinsBSpawnGroup4[7] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x05, 1, 0, 4, { 2, 0, 0, 0 }, 704, 0, 2048, 1024, 16 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x05, 1, 0, 4, { 2, 0, 0, 0 }, 832, 0, 2304, 1024, 17 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x4F, 0, 0, 0, { 58, 71, 67, 68 }, 3712, -256, 2048, 1024, 18 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x05, 1, 0, 4, { 2, 0, 0, 0 }, -192, 0, 1984, 944, 19 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x05, 1, 0, 4, { 2, 0, 0, 0 }, -512, 0, 1920, 1184, 20 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x05, 1, 0, 4, { 2, 0, 0, 0 }, -192, 0, 2240, 944, 21 },
    { LIST_END },
};
/* clang-format on */

/* clang-format off */
/* 0x80102598 */
GroupSpawn g_calincaRuinsBSpawnGroup5[7] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x08, 0, 1, 3, { 0, 0, 0, 1 }, 3328, 0, 1024, 2048, 32 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x08, 0, 1, 3, { 0, 0, 0, 1 }, 3840, 0, 0, 2048, 33 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x08, 0, 1, 3, { 0, 0, 0, 1 }, 512, 0, -2048, 3072, 34 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x36, 0, 1, 0, { 0, 0, 0, 0 }, -2304, 0, 256, 2048, 35 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x4F, 0, 0, 0, { 56, 61, 63, 66 }, -1344, -192, 1024, 1024, 36 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x4F, 0, 0, 0, { 59, 69, 57, 60 }, -2048, -256, -3072, 3072, 37 },
    { LIST_END },
};
/* clang-format on */

/* 0x80102640 */
GroupSpawn g_calincaRuinsBSpawnGroup6[4] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x08, 0, 1, 3, { 0, 0, 0, 0 }, 3328, 0, 1536, 0, 32 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x08, 0, 1, 3, { 0, 0, 0, 0 }, 3840, 0, 512, 0, 33 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x08, 0, 1, 3, { 0, 0, 0, 0 }, 3328, 0, -1536, 0, 34 },
    { LIST_END },
};

/* 0x801026A0 */
GroupSpawn g_calincaRuinsBSpawnGroup7[2] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x4F, 0, 0, 0, { 59, 68, 63, 66 }, 2048, -256, 0, 1024, 0 },
    { LIST_END },
};

/* 0x801026D0 */
GroupSpawn g_calincaRuinsBSpawnGroup8[3] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_MODEL, 0x02, 0x30, 0, 0, 0, { 0, 0, 0, 0 }, -1536, -1072, 512, 0, 0 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_MODEL, 0x02, 0x30, 0, 0, 0, { 0, 0, 0, 0 }, -1536, -1072, 0, 0, 0 },
    { LIST_END },
};

/* 0x80102718 */
GroupSpawn g_calincaRuinsBSpawnGroup9[3] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x56, 0, 0, 0, { 0, 0, 0, 0 }, 1024, -512, 512, 1024, 8 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x56, 0, 0, 0, { 0, 0, 0, 0 }, -1024, -512, -512, 3072, 9 },
    { LIST_END },
};

/* 0x80102760 */
GroupSpawn g_calincaRuinsBSpawnGroup10[4] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x56, 0, 0, 0, { 0, 0, 0, 0 }, 1792, -512, 1536, 0, 16 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x56, 0, 0, 0, { 0, 0, 0, 0 }, 1792, -512, 1024, 0, 17 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x56, 0, 0, 0, { 0, 0, 0, 0 }, 1280, -512, 1536, 0, 18 },
    { LIST_END },
};

/* 0x801027C0 */
GroupSpawn g_calincaRuinsBSpawnGroup11[2] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x36, 0, 0, 0, { 0, 0, 0, 0 }, 0, -512, 0, 2048, 30 },
    { LIST_END },
};

/* 0x80102C5C */
AreaCamera g_calincaRuinsBAreaCameras[12] = {
    { 0, 0, 160, 192, 2048, 80, 0 }, { 0, 0, 160, 192, 2048, 80, 0 }, { 0, 0, 160, 192, 2048, 80, 0 },
    { 0, 0, 160, 192, 2048, 80, 0 }, { 0, 0, 160, 192, 2048, 80, 0 }, { 0, 0, 160, 192, 2048, 80, 0 },
    { 0, 0, 160, 192, 2048, 80, 0 }, { 0, 0, 160, 192, 2048, 80, 0 }, { 0, 0, 160, 192, 2048, 80, 0 },
    { 0, 0, 160, 192, 2048, 80, 0 }, { 0, 0, 160, 192, 2048, 80, 0 }, { 0, 0, 160, 192, 2048, 80, 0 },
};

/* 0x80102CEC */
MapTileTextures g_calincaRuinsBMapTileTextures = {
    { { 0x00, 0x00, 0x1F, 0x00 }, { 0x00, 0x00, 0x1F, 0x00 }, { 0x00, 0x00, 0x1F, 0x00 }, { 0x00, 0x00, 0x1F, 0x00 },
      { 0x00, 0x00, 0x1F, 0x00 }, { 0x00, 0x00, 0x1F, 0x00 }, { 0x00, 0x00, 0x1F, 0x00 }, { 0x00, 0x00, 0x1F, 0x00 },
      { 0x00, 0x00, 0x1F, 0x00 }, { 0x00, 0x00, 0x1F, 0x00 }, { 0x00, 0x00, 0x1F, 0x00 }, { 0x00, 0x00, 0x1F, 0x00 },
      { 0x00, 0x00, 0x1F, 0x00 }, { 0x00, 0x00, 0x1F, 0x00 }, { 0x00, 0x00, 0x1F, 0x00 }, { 0x00, 0x00, 0x1F, 0x00 },
      { 0x00, 0x00, 0x1F, 0x00 }, { 0x00, 0x00, 0x1F, 0x00 }, { 0x00, 0x00, 0x1F, 0x00 }, { 0x00, 0x00, 0x1F, 0x00 },
      { 0x00, 0x00, 0x1F, 0x00 }, { 0x00, 0x00, 0x1F, 0x00 }, { 0x00, 0x00, 0x1F, 0x00 }, { 0x00, 0x00, 0x1F, 0x00 },
      { 0x00, 0x00, 0x1F, 0x00 }, { 0x00, 0x00, 0x1F, 0x00 }, { 0x00, 0x00, 0x1F, 0x00 }, { 0x00, 0x00, 0x1F, 0x00 },
      { 0x00, 0x00, 0x1F, 0x00 }, { 0x00, 0x00, 0x1F, 0x00 }, { 0x00, 0x00, 0x1F, 0x00 }, { 0x00, 0x00, 0x1F, 0x00 } },
    { { 0x00, 0x00, 0x00, 0x00 }, { 0x00, 0x00, 0x00, 0x00 }, { 0x00, 0x00, 0x00, 0x00 }, { 0x00, 0x00, 0x00, 0x00 },
      { 0x00, 0x00, 0x00, 0x00 }, { 0x00, 0x00, 0x00, 0x00 }, { 0x00, 0x00, 0x00, 0x00 }, { 0x00, 0x00, 0x00, 0x00 },
      { 0x00, 0x00, 0x00, 0x00 }, { 0x00, 0x00, 0x00, 0x00 }, { 0x00, 0x00, 0x00, 0x00 }, { 0x00, 0x00, 0x00, 0x00 },
      { 0x00, 0x00, 0x00, 0x00 }, { 0x00, 0x00, 0x00, 0x00 }, { 0x00, 0x00, 0x00, 0x00 }, { 0x00, 0x00, 0x00, 0x00 },
      { 0x00, 0x00, 0x00, 0x00 }, { 0x00, 0x00, 0x00, 0x00 }, { 0x00, 0x00, 0x00, 0x00 }, { 0x00, 0x00, 0x00, 0x00 },
      { 0x00, 0x00, 0x00, 0x00 }, { 0x00, 0x00, 0x00, 0x00 }, { 0x00, 0x00, 0x00, 0x00 }, { 0x00, 0x00, 0x00, 0x00 },
      { 0x00, 0x00, 0x00, 0x00 }, { 0x00, 0x00, 0x00, 0x00 }, { 0x00, 0x00, 0x00, 0x00 }, { 0x00, 0x00, 0x00, 0x00 },
      { 0x00, 0x00, 0x00, 0x00 }, { 0x00, 0x00, 0x00, 0x00 }, { 0x00, 0x00, 0x00, 0x00 }, { 0x00, 0x00, 0x00, 0x00 } }
};

/* 0x80102DEC */
uint32_t g_calincaRuinsBAreaFogLevels[32] = {
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
};

/* 0x80102E6C */
MapRenderSettings g_calincaRuinsBAreaDrawSettings[12] = {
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

/* 0x8010301C */
AreaSignal g_calincaRuinsBAreaSignals[4] = {
    { 0x3150020, 0, 0 },
    { 0x4150020, 0, 0 },
    { 0x50020, 0, 0 },
    { 0xFFFF, 0, 0 },
};

/* 0x8010303C */
PaletteFadeKey g_calincaRuinsBPaletteFade0And1Keys[3] = {
    { 203, 0x00, 1, 0 },
    { 204, 0x00, 30, 0 },
    { 205, 0x00, 30, PALETTE_FADE_JUMP | 1 },
};

/* 0x80103048 */
PaletteFadeKey g_calincaRuinsBPaletteFade2Keys[3] = {
    { 184, 0x00, 1, 0 },
    { 185, 0x00, 30, 0 },
    { 186, 0x00, 30, PALETTE_FADE_JUMP | 1 },
};

/* 0x80103054 */
PaletteFadeKey g_calincaRuinsBPaletteFade3Keys[3] = {
    { 187, 0x00, 1, 0 },
    { 188, 0x00, 30, 0 },
    { 189, 0x00, 30, PALETTE_FADE_JUMP | 1 },
};

/* 0x80103060 */
PaletteFadeKey g_calincaRuinsBPaletteFade4Keys[3] = {
    { 200, 0x00, 1, 0 },
    { 201, 0x00, 30, 0 },
    { 202, 0x00, 30, PALETTE_FADE_JUMP | 1 },
};

#if MML2_REGION_JP
/* 0x801030BC */
MainDiscSegment g_calincaRuinsBVoiceClipsHigh[61] = {
    { 17, 0, 0, { { 0x80, 0, 960 } } },  { 17, 0, 960, { { 0x80, 0, 1600 } } },
    { 17, 0, 0, { { 0x81, 0, 1665 } } }, { 17, 0, 1664, { { 0x81, 0, 2561 } } },
    { 17, 0, 0, { { 0x82, 0, 1762 } } }, { 17, 0, 1760, { { 0x82, 0, 3746 } } },
    { 17, 0, 0, { { 0x83, 0, 867 } } },  { 17, 0, 864, { { 0x83, 0, 1763 } } },
    { 17, 0, 0, { { 0x84, 0, 1028 } } }, { 17, 0, 1024, { { 0x84, 0, 3876 } } },
    { 17, 0, 0, { { 0x85, 0, 325 } } },  { 17, 0, 320, { { 0x85, 0, 741 } } },
    { 17, 0, 0, { { 0x86, 0, 390 } } },  { 17, 0, 384, { { 0x86, 0, 1798 } } },
    { 17, 0, 0, { { 0x87, 0, 263 } } },  { 17, 0, 256, { { 0x87, 0, 2311 } } },
    { 17, 0, 0, { { 0x88, 0, 1544 } } }, { 17, 0, 1536, { { 0x88, 0, 2568 } } },
    { 17, 0, 0, { { 0x89, 0, 841 } } },  { 17, 0, 832, { { 0x89, 0, 1577 } } },
    { 17, 0, 0, { { 0x8A, 0, 1674 } } }, { 17, 0, 1664, { { 0x8A, 0, 4298 } } },
    { 17, 0, 0, { { 0x8B, 0, 587 } } },  { 17, 0, 576, { { 0x8B, 0, 2763 } } },
    { 17, 0, 0, { { 0x8C, 0, 684 } } },  { 17, 0, 672, { { 0x8C, 0, 1228 } } },
    { 17, 0, 0, { { 0x8D, 0, 525 } } },  { 17, 0, 512, { { 0x8D, 0, 941 } } },
    { 17, 0, 0, { { 0x8E, 0, 526 } } },  { 17, 0, 512, { { 0x8E, 0, 1422 } } },
    { 17, 0, 0, { { 0x8F, 0, 399 } } },  { 17, 0, 384, { { 0x8F, 0, 1039 } } },
    { 17, 0, 0, { { 0x90, 0, 560 } } },  { 17, 0, 544, { { 0x90, 0, 1584 } } },
    { 17, 0, 0, { { 0x91, 0, 369 } } },  { 17, 0, 352, { { 0x91, 0, 625 } } },
    { 17, 0, 0, { { 0x92, 0, 530 } } },  { 17, 0, 512, { { 0x92, 0, 1106 } } },
    { 17, 0, 0, { { 0x93, 0, 403 } } },  { 17, 0, 384, { { 0x93, 0, 947 } } },
    { 17, 0, 0, { { 0x94, 0, 404 } } },  { 17, 0, 384, { { 0x94, 0, 660 } } },
    { 17, 0, 0, { { 0x95, 0, 693 } } },  { 17, 0, 672, { { 0x95, 0, 949 } } },
    { 17, 0, 0, { { 0x96, 0, 150 } } },  { 17, 0, 128, { { 0x96, 0, 758 } } },
    { 17, 0, 0, { { 0x97, 0, 247 } } },  { 17, 0, 224, { { 0x97, 0, 695 } } },
    { 17, 0, 0, { { 0x98, 0, 216 } } },  { 17, 0, 192, { { 0x98, 0, 1368 } } },
    { 17, 0, 0, { { 0x99, 0, 409 } } },  { 17, 0, 384, { { 0x99, 0, 1337 } } },
    { 17, 0, 0, { { 0x9A, 0, 218 } } },  { 17, 0, 192, { { 0x9A, 0, 730 } } },
    { 17, 0, 0, { { 0x9B, 0, 571 } } },  { 17, 0, 544, { { 0x9B, 0, 3067 } } },
    { 17, 0, 0, { { 0x9C, 0, 316 } } },  { 17, 0, 288, { { 0x9C, 0, 924 } } },
    { 17, 0, 0, { { 0x9D, 0, 253 } } },  { 17, 0, 224, { { 0x9D, 0, 541 } } },
    { 17, 0, 0, { { 0x9E, 0, 286 } } },
};
#else
/* 0x801030BC */
MainDiscSegment g_calincaRuinsBVoiceClipsHigh[61] = {
    { 17, 0, 0, { { 0x80, 0, 704 } } },  { 17, 0, 704, { { 0x80, 0, 1312 } } },
    { 17, 0, 0, { { 0x81, 0, 1217 } } }, { 17, 0, 1216, { { 0x81, 0, 1825 } } },
    { 17, 0, 0, { { 0x82, 0, 1730 } } }, { 17, 0, 1728, { { 0x82, 0, 3362 } } },
    { 17, 0, 0, { { 0x83, 0, 771 } } },  { 17, 0, 768, { { 0x83, 0, 1635 } } },
    { 17, 0, 0, { { 0x84, 0, 996 } } },  { 17, 0, 992, { { 0x84, 0, 3588 } } },
    { 17, 0, 0, { { 0x85, 0, 325 } } },  { 17, 0, 320, { { 0x85, 0, 645 } } },
    { 17, 0, 0, { { 0x86, 0, 358 } } },  { 17, 0, 352, { { 0x86, 0, 1766 } } },
    { 17, 0, 0, { { 0x87, 0, 263 } } },  { 17, 0, 256, { { 0x87, 0, 1799 } } },
    { 17, 0, 0, { { 0x88, 0, 1096 } } }, { 17, 0, 1088, { { 0x88, 0, 1896 } } },
    { 17, 0, 0, { { 0x89, 0, 649 } } },  { 17, 0, 640, { { 0x89, 0, 1321 } } },
    { 17, 0, 0, { { 0x8A, 0, 1450 } } }, { 17, 0, 1440, { { 0x8A, 0, 3658 } } },
    { 17, 0, 0, { { 0x8B, 0, 619 } } },  { 17, 0, 608, { { 0x8B, 0, 2283 } } },
    { 17, 0, 0, { { 0x8C, 0, 556 } } },  { 17, 0, 544, { { 0x8C, 0, 1068 } } },
    { 17, 0, 0, { { 0x8D, 0, 461 } } },  { 17, 0, 448, { { 0x8D, 0, 845 } } },
    { 17, 0, 0, { { 0x8E, 0, 526 } } },  { 17, 0, 512, { { 0x8E, 0, 1390 } } },
    { 17, 0, 0, { { 0x8F, 0, 399 } } },  { 17, 0, 384, { { 0x8F, 0, 911 } } },
    { 17, 0, 0, { { 0x90, 0, 464 } } },  { 17, 0, 448, { { 0x90, 0, 1360 } } },
    { 17, 0, 0, { { 0x91, 0, 369 } } },  { 17, 0, 352, { { 0x91, 0, 625 } } },
    { 17, 0, 0, { { 0x92, 0, 434 } } },  { 17, 0, 416, { { 0x92, 0, 914 } } },
    { 17, 0, 0, { { 0x93, 0, 275 } } },  { 17, 0, 256, { { 0x93, 0, 819 } } },
    { 17, 0, 0, { { 0x94, 0, 404 } } },  { 17, 0, 384, { { 0x94, 0, 660 } } },
    { 17, 0, 0, { { 0x95, 0, 693 } } },  { 17, 0, 672, { { 0x95, 0, 949 } } },
    { 17, 0, 0, { { 0x96, 0, 150 } } },  { 17, 0, 128, { { 0x96, 0, 758 } } },
    { 17, 0, 0, { { 0x97, 0, 247 } } },  { 17, 0, 224, { { 0x97, 0, 695 } } },
    { 17, 0, 0, { { 0x98, 0, 216 } } },  { 17, 0, 192, { { 0x98, 0, 1368 } } },
    { 17, 0, 0, { { 0x99, 0, 409 } } },  { 17, 0, 384, { { 0x99, 0, 1337 } } },
    { 17, 0, 0, { { 0x9A, 0, 218 } } },  { 17, 0, 192, { { 0x9A, 0, 730 } } },
    { 17, 0, 0, { { 0x9B, 0, 571 } } },  { 17, 0, 544, { { 0x9B, 0, 3067 } } },
    { 17, 0, 0, { { 0x9C, 0, 316 } } },  { 17, 0, 288, { { 0x9C, 0, 924 } } },
    { 17, 0, 0, { { 0x9D, 0, 253 } } },  { 17, 0, 224, { { 0x9D, 0, 541 } } },
    { 17, 0, 0, { { 0x9E, 0, 286 } } },
};
#endif

/* 0x80103520 */
extern const TreasureChestContents g_treasureChestContents0[76];

/* 0x80103800 */
extern uint8_t g_mimicWakeSteps[8];

/* 0x80103ED8 */
extern signed char g_areaTransitionSceneDirections[8];

/* 0x80103F1C */
extern SceneWord g_eventScene14CameraScript0[10];

/* 0x80103F44 */
extern SceneWord g_eventScene14CameraScript1[10];

/* 0x80103F6C */
extern SceneWord g_eventScene14CameraScript2[10];

/* 0x80103F94 */
extern SceneWord g_eventScene14CameraScript3[10];

/* The tables a load of their file puts back */
const FileTable g_fileTables_stage_calinca_ruins_b_data[] = {
    {"DAT/ST2ET.BIN", &g_calincaRuinsBAreaSignals, sizeof(g_calincaRuinsBAreaSignals)},
    {0},
};
