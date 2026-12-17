#include "background_layer_data.h"
#include "area_camera.h"
#include "area_door.h"
#include "area_signal.h"
#include "calinca_ruins_stage.h"
#include "callback_adapters.h"
#include "entity.h"
#include "entity_pool_updates.h"
#include "entity_spawn.h"
#include "game_functions.h"
#include "game_globals.h"
#include "handler_tables.h"
#include "main_disc.h"
#include "map_render_settings.h"
#include "message_trigger_controllers.h"
#include "player.h"
#include "scalar_types.h"
#include "scene_script.h"
#include "stage_event_state.h"
#include "stage_functions.h"
#include "stage_tables.h"
#include "state_tables.h"
#include "treasure_chest_contents.h"
#include "callbacks.h"
#include "message_ids.h"

void CheckEventSceneRequest(StageEventState *state);
void UpdatePokteCavernsB_Area1(StageEventState *state);
void UpdatePokteCavernsB_Area2(StageEventState *state);
void UpdateGolbesh(Actor *self);
void UpdateJumpingHorokko(Actor *self);
void UpdateTreasureChest(Actor *self);
void UpdateTreasureChest_Tutorial(Actor *self);
void UpdateMimic(Actor *self);
void UpdateMimic_AbandonedMine(Actor *self);
void UpdateMammoo(Actor *self);
void UpdateSukaritt(Actor *self);
void UpdateAmistal(Actor *self);
void UpdateCalincaRuinsBarrier(Actor *self);
void UpdateMiroc(Actor *self);
void UpdateRisingSmoke(Model *self);
void UpdateBouncingDebris(Model *self);
void UpdateRuinsElevator(Model *self);
void UpdateBreakableFloor(Model *self);
void UpdateFlameSpray(SceneObject *self);
void UpdateLobbedShot(SceneObject *self);
void UpdateSightCheck(SmallEntity *self);
void RunDoorScene6(EventScene *scene);
void RunEventScene8(EventScene *scene);
void RunEventScene14(EventScene *scene);

/* 0x800EED48 */
StageAreaUpdate g_pokteCavernsBAreaUpdates[] = {
    CheckEventSceneRequest,
    UpdatePokteCavernsB_Area1,
    UpdatePokteCavernsB_Area2,
};

/* 0x800FCBC8 */
ActorFunc g_calincaRuinsAGolbeshSubtypes[] = {
    UpdateGolbesh,
};

/* 0x800FCBCC */
ActorFunc g_calincaRuinsAJumpingHorokkoSubtypes[] = {
    0,
    UpdateJumpingHorokko,
};

/* 0x800FCBD4 */
ActorFunc g_calincaRuinsATreasureChestSubtypes[] = {
    UpdateTreasureChest,
    UpdateMimic,
};

/* 0x800FCBDC */
ActorFunc g_calincaRuinsAMammooSubtypes[] = {
    UpdateMammoo, UpdateMammoo, 0, 0, UpdateMammoo,
};

/* 0x800FCBF0 */
ActorFunc g_calincaRuinsASukarittSubtypes[] = {
    UpdateSukaritt,
};

/* 0x800FCBF4 */
ActorFunc g_calincaRuinsAAmistalSubtypes[] = {
    UpdateAmistal,
};

/* 0x800FCBF8 */
ActorFunc g_calincaRuinsABarrierSubtypes[] = {
    UpdateCalincaRuinsBarrier,
};

/* 0x800FCBFC */
ActorFunc g_calincaRuinsAMirocSubtypes[] = {
    UpdateMiroc,
};

/* 0x800FCD60 */
ModelFunc g_calincaRuinsARisingSmokeSubtypes[] = {
    UpdateRisingSmoke,
};

/* 0x800FCD64 */
ModelFunc g_calincaRuinsABouncingDebrisSubtypes[] = {
    UpdateBouncingDebris,
};

/* 0x800FCD68 */
ModelFunc g_calincaRuinsARuinsElevatorSubtypes[] = {
    UpdateRuinsElevator,
};

/* 0x800FCD6C */
ModelFunc g_calincaRuinsABreakableFloorSubtypes[] = {
    UpdateBreakableFloor,
};

/* 0x800FCE44 */
SceneObjectFunc g_calincaRuinsAObjectTypes[] = {
    0, 0, 0, 0, 0, UpdateFlameSpray, 0, UpdateLobbedShot,
};

/* 0x800FCE68 */
Handler g_calincaRuinsASmallTypes[] = {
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
    0, 0,
    0, 0,
    0, EnablePlayerDampeningByStage,
    0, UpdateMessageTrigger,
};

/* 0x800FDB44 */
EventSceneStepFunc g_calincaRuinsAEventScenes[] = {
    0, 0, 0, 0, 0, 0, RunDoorScene6, 0, RunEventScene8, 0, 0, 0, 0, 0, RunEventScene14,
};

void UpdateMotherZoneE_Area1(StageEventState *state);

extern ActorFunc g_calincaRuinsAGolbeshSubtypes[];
extern ActorFunc g_calincaRuinsAJumpingHorokkoSubtypes[];
extern ActorFunc g_calincaRuinsATreasureChestSubtypes[];
extern ActorFunc g_calincaRuinsAMammooSubtypes[];
extern ActorFunc g_calincaRuinsASukarittSubtypes[];
extern ActorFunc g_calincaRuinsAAmistalSubtypes[];
extern ActorFunc g_calincaRuinsABarrierSubtypes[];
extern ActorFunc g_calincaRuinsAMirocSubtypes[];

/* 0x800FCBC4 */
/* Unused actor type 0 has one null subtype. */
ActorFunc g_calincaRuinsAEmptyActorSubtypes[1] = { 0 };

/* 0x800FCC00 */
ActorFunc *g_calincaRuinsAActorTypes[87] = {
    g_calincaRuinsAEmptyActorSubtypes, /* 0x00 */
    0,
    0,
    0,                                     /* 0x01..0x03 */
    g_calincaRuinsAGolbeshSubtypes,        /* 0x04 */
    g_calincaRuinsAJumpingHorokkoSubtypes, /* 0x05 */
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,                                    /* 0x06..0x14 */
    g_calincaRuinsATreasureChestSubtypes, /* 0x15 */
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,                               /* 0x16..0x33 */
    g_calincaRuinsAMammooSubtypes,   /* 0x34 */
    0,                               /* 0x35 */
    g_calincaRuinsASukarittSubtypes, /* 0x36 */
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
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
    g_calincaRuinsAAmistalSubtypes, /* 0x4F */
    0,
    0,                              /* 0x50..0x51 */
    g_calincaRuinsABarrierSubtypes, /* 0x52 */
    0,
    0,
    0,                           /* 0x53..0x55 */
    g_calincaRuinsAMirocSubtypes /* 0x56 */
};

/* clang-format off */
/* 0x800FD540 */
GroupSpawn g_calincaRuinsASpawnGroup0[4] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x04, 0, 2, 4, { 0, 0, 0, 0 },  2944, 0,  -256, 2048, 1 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x04, 0, 2, 4, { 0, 0, 0, 0 },  3200, 0,  -256, 2048, 2 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x56, 0, 0, 0, { 1, 0, 8, 0 }, -1024, 0, -1024, 1024, 3 },
    { LIST_END }
};
/* clang-format on */

/* clang-format off */
/* 0x800FD5A0 */
GroupSpawn g_calincaRuinsASpawnGroup1[2] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x34, 4, 0, 0, { 128, 7, 0, 0 }, 1984, -512, 3456, 0, 33 },
    { LIST_END }
};
/* clang-format on */

/* clang-format off */
/* 0x800FD5D0 */
GroupSpawn g_calincaRuinsASpawnGroup2[6] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x4F, 0,   0, 0, { 64, 68, 66, 71 },  2048,  -768,  1408, 2048, 48 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x4F, 0,   0, 0, { 59, 60, 57, 65 }, -2048, -1344, -3328, 2048, 49 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x05, 1, 128, 4, { 2, 0, 0, 0 },     -2048,     0,   768,    0, 50 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x05, 1, 128, 4, { 2, 0, 0, 0 },     -2048,     0,   512,    0, 51 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x05, 1, 128, 4, { 2, 0, 0, 0 },     -2048,     0,   256,    0, 52 },
    { LIST_END }
};
/* clang-format on */

/* clang-format off */
/* 0x800FD660 */
GroupSpawn g_calincaRuinsASpawnGroup3[3] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x04, 0, 2, 4, { 0, 0, 0, 0 },  256, 0, -512, 0, 0 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x04, 0, 2, 4, { 0, 0, 0, 0 }, -256, 0, -512, 0, 0 },
    { LIST_END }
};
/* clang-format on */

/* clang-format off */
/* 0x800FD6A8 */
GroupSpawn g_calincaRuinsASpawnGroup4[8] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x04, 0,   2, 4, { 0, 0, 0, 0 }, -1920,  -512,  1664, 3072, 16 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x04, 0,   2, 4, { 0, 0, 0, 0 }, -1920,  -512,  1408, 3072, 17 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x05, 1, 128, 4, { 2, 0, 0, 0 },  -256,  -512,  1536, 3072, 20 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x05, 1, 128, 4, { 2, 0, 0, 0 },  -768,  -512,  1408, 3072, 21 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x05, 1, 128, 4, { 2, 0, 0, 0 },  -896,  -512,  1664, 3072, 22 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_MODEL, 0x02, 0x30, 0,   0, 0, { 0, 0, 0, 0 }, -2048, -1072,   256,    0,  0 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_MODEL, 0x02, 0x30, 0,   0, 0, { 0, 0, 0, 0 }, -2048, -1072, -1792, 2048,  0 },
    { LIST_END }
};
/* clang-format on */

/* clang-format off */
/* 0x800FD768 */
GroupSpawn g_calincaRuinsASpawnGroup5[5] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x36, 0, 0, 0, { 0, 0, 0, 0 },   768, 0,  -768, 2048, 0 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x36, 0, 0, 0, { 0, 0, 0, 0 },  -256, 0,  -256, 2048, 0 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x34, 0, 0, 7, { 2, 0, 0, 0 },   768, 0,   768, 1024, 0 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x34, 0, 0, 7, { 2, 0, 0, 0 }, -1280, 0, -1280, 2560, 0 },
    { LIST_END }
};
/* clang-format on */

/* clang-format off */
/* 0x800FD7E0 */
GroupSpawn g_calincaRuinsASpawnGroup6[2] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x52, 0, 0, 0, { 1, 0, 0, 0 }, 0, 0, 512, 0, 0 },
    { LIST_END }
};
/* clang-format on */

/* 0x800FD810 */
GroupSpawn *g_calincaRuinsASpawnGroups[7] = { g_calincaRuinsASpawnGroup0, g_calincaRuinsASpawnGroup1,
                                              g_calincaRuinsASpawnGroup2, g_calincaRuinsASpawnGroup3,
                                              g_calincaRuinsASpawnGroup4, g_calincaRuinsASpawnGroup5,
                                              g_calincaRuinsASpawnGroup6 };

/* clang-format off */
/* 0x800FD82C */
SpawnTrigger g_calincaRuinsAAreas0To9SpawnTriggers[2] = {
    { 0, 0, 0, 0, -1, 1, 5, 4 },
    { LIST_END }
};

/* 0x800FD83C */
SpawnTrigger *g_calincaRuinsASpawnTriggers[10] = {
    g_calincaRuinsAAreas0To9SpawnTriggers, g_calincaRuinsAAreas0To9SpawnTriggers, g_calincaRuinsAAreas0To9SpawnTriggers,
    g_calincaRuinsAAreas0To9SpawnTriggers, g_calincaRuinsAAreas0To9SpawnTriggers, g_calincaRuinsAAreas0To9SpawnTriggers,
    g_calincaRuinsAAreas0To9SpawnTriggers, g_calincaRuinsAAreas0To9SpawnTriggers, g_calincaRuinsAAreas0To9SpawnTriggers,
    g_calincaRuinsAAreas0To9SpawnTriggers
};

void UpdateRuinsBoulder(Model *self);
void UpdateSmallAmistal(Model *self);
void UpdateRotatingIceBlades(Model *self);

/* 0x800FCD74 */
ModelFunc g_calincaRuinsAModelType2ASubtypes[] = {
    UpdateRuinsBoulder,
};

/* 0x800FCD78 */
ModelFunc g_calincaRuinsAModelType2BSubtypes[] = {
    UpdateSmallAmistal,
};

/* 0x800FCD7C */
ModelFunc g_calincaRuinsAModelType30Subtypes[] = {
    UpdateRotatingIceBlades,
};

extern PaletteFadeKey g_calincaRuinsAPaletteFade0And1Keys[];
extern PaletteFadeKey g_calincaRuinsAPaletteFade2Keys[];
extern PaletteFadeKey g_calincaRuinsAPaletteFade3Keys[];
extern PaletteFadeKey g_calincaRuinsAPaletteFade4Keys[];

/* 0x800FDF30 */
PaletteFadeKey g_calincaRuinsAPaletteFade5Keys[2] = {
    { 0x90, 0x00, 30, 0 },
    { 0x91, 0x00, 30, PALETTE_FADE_JUMP | 0 },
};

/* 0x800FDF38 */
PaletteFadeKey g_calincaRuinsAPaletteFade6Keys[2] = {
    { 0xC2, 0x00, 30, 0 },
    { 0xC3, 0x00, 30, PALETTE_FADE_JUMP | 0 },
};

/* 0x800FDF40 */
StagePaletteFade g_calincaRuinsAPaletteFades[8] = {
    { g_calincaRuinsAPaletteFade0And1Keys, 0 },
    { g_calincaRuinsAPaletteFade0And1Keys, 0 },
    { g_calincaRuinsAPaletteFade2Keys, 0 },
    { g_calincaRuinsAPaletteFade3Keys, 0 },
    { g_calincaRuinsAPaletteFade4Keys, 0 },
    { g_calincaRuinsAPaletteFade5Keys, 0 },
    { g_calincaRuinsAPaletteFade6Keys, 0 },
    { 0, 0 },
};

/* clang-format on */

void UpdateDebrisChunk(Model *self);

/* 0x800FCD70 */
ModelFunc g_calincaRuinsAModelType20Subtypes[] = {
    UpdateDebrisChunk,
};

extern ModelFunc g_calincaRuinsAEmptyModelSubtypes[];

/* 0x800FCD80 */
ModelFunc *g_calincaRuinsAModelTypes[] = {
    g_calincaRuinsAEmptyModelSubtypes,
    0,
    0,
    g_calincaRuinsARisingSmokeSubtypes,
    0,
    g_calincaRuinsABouncingDebrisSubtypes,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    g_calincaRuinsARuinsElevatorSubtypes,
    0,
    0,
    0,
    0,
    0,
    g_calincaRuinsABreakableFloorSubtypes,
    g_calincaRuinsAModelType20Subtypes,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    g_calincaRuinsAModelType2ASubtypes,
    g_calincaRuinsAModelType2BSubtypes,
    0,
    0,
    0,
    0,
    g_calincaRuinsAModelType30Subtypes,
};

extern EntitySpawn g_calincaRuinsAArea0Entities[];
extern EntitySpawn g_calincaRuinsAArea1Entities[];
extern EntitySpawn g_calincaRuinsAArea2Entities[];
extern EntitySpawn g_calincaRuinsAArea3Entities[];
extern EntitySpawn g_calincaRuinsAArea4Entities[];
extern EntitySpawn g_calincaRuinsAArea5Entities[];
extern EntitySpawn g_calincaRuinsAArea6Entities[];
extern EntitySpawn g_calincaRuinsAArea7Entities[];
extern EntitySpawn g_calincaRuinsAArea8Entities[];
extern EntitySpawn g_calincaRuinsAArea9Entities[];

/* 0x800FD518 */
EntitySpawn *g_calincaRuinsAAreaEntities[] = {
    g_calincaRuinsAArea0Entities, g_calincaRuinsAArea1Entities, g_calincaRuinsAArea2Entities,
    g_calincaRuinsAArea3Entities, g_calincaRuinsAArea4Entities, g_calincaRuinsAArea5Entities,
    g_calincaRuinsAArea6Entities, g_calincaRuinsAArea7Entities, g_calincaRuinsAArea8Entities,
    g_calincaRuinsAArea9Entities,
};

extern AreaDoor g_calincaRuinsAArea0Doors[];
extern AreaDoor g_calincaRuinsAArea1Doors[];
extern AreaDoor g_calincaRuinsAArea2Doors[];
extern AreaDoor g_calincaRuinsAArea3Doors[];
extern AreaDoor g_calincaRuinsAArea4Doors[];
extern AreaDoor g_calincaRuinsAArea5Doors[];
extern AreaDoor g_calincaRuinsAArea6Doors[];
extern AreaDoor g_calincaRuinsAArea7Doors[];
extern AreaDoor g_calincaRuinsAArea8Doors[];
extern AreaDoor g_calincaRuinsANoDoors[];

/* 0x800FDB1C */
AreaDoor *g_calincaRuinsAAreaDoors[] = {
    g_calincaRuinsAArea0Doors, g_calincaRuinsAArea1Doors, g_calincaRuinsAArea2Doors, g_calincaRuinsAArea3Doors,
    g_calincaRuinsAArea4Doors, g_calincaRuinsAArea5Doors, g_calincaRuinsAArea6Doors, g_calincaRuinsAArea7Doors,
    g_calincaRuinsAArea8Doors, g_calincaRuinsANoDoors,
};

extern const TreasureChestContents g_treasureChestContents0[];

/* 0x800FE5D8 */
extern const TreasureChestContents *g_treasureChestContents[1];

void Mammoo_Variant1_Init(Actor *self);
void Mammoo_Variant1_RunStep(Actor *self);
void RemoveActorState(struct Actor *self);

/* 0x800FE66C */
ActorFunc g_mammooVariant1States[] = {
    Mammoo_Variant1_Init,
    Mammoo_Variant1_RunStep,
    RemoveActorState,
};

extern ActorFunc g_mammooVariant0States[];
extern ActorFunc g_mammooVariant4States[];

/* 0x800FE684 */
ActorFunc *g_mammooVariantStates[5] = {
    g_mammooVariant0States, g_mammooVariant1States, 0, 0, g_mammooVariant4States,
};

void UpdateCalincaRuinsA_Area0(StageEventState *state);
void CalincaRuinsA_CheckEventSceneRequest(StageEventState *state);
void CalincaRuinsA_CheckEventSceneRequest2(StageEventState *state);
void CalincaRuinsA_CheckEventSceneRequest3(StageEventState *state);
void CalincaRuinsA_CheckEventSceneRequest4(StageEventState *state);
void UpdateCalincaRuinsA_Area2(StageEventState *state);
void UpdateCalincaRuinsA_Area5(StageEventState *state);
void UpdateCalincaRuinsA_Area6(StageEventState *state);
void UpdateCalincaRuinsA_Area7(StageEventState *state);

/* 0x800FE168 */
StageAreaUpdate g_calincaRuinsAAreaScripts[] = {
    UpdateCalincaRuinsA_Area0,
    CalincaRuinsA_CheckEventSceneRequest,
    UpdateCalincaRuinsA_Area2,
    CalincaRuinsA_CheckEventSceneRequest2,
    CalincaRuinsA_CheckEventSceneRequest3,
    UpdateCalincaRuinsA_Area5,
    UpdateCalincaRuinsA_Area6,
    UpdateCalincaRuinsA_Area7,
    CalincaRuinsA_CheckEventSceneRequest4,
    DoNothing,
};

/* 0x800FCD5C */
ModelFunc g_calincaRuinsAEmptyModelSubtypes[1] = { 0 };

/* 0x800FCE64 */
UnitFunc g_calincaRuinsAUnitTypes[] = {
    0,
};

/* 0x800FCED8 */
BackgroundLayerSettings **g_calincaRuinsABackgroundLayers[] = {
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
};

/* 0x800FCF00 */
uint32_t *g_calincaRuinsABackdrops[] = {
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
};

/* 0x800FCF28 */
EntitySpawn g_calincaRuinsAArea0Entities[14] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_PLAYER, 0x01, 0x00, 0, 0, 0, { 0, 0, 0, 0 }, 0, -513, 4352, 0 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x15, 0, 53, 0, { 0, 0, 0, 0 }, 0, -512, -4352, 2048 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_SMALL, 0x00, 0x19, 0, 0, 0, { 0, 0, 0, 0 }, 0, 0, 0, 0 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_MODEL, 0x00, 0x1F, 0, 1, 0, { 0, 0, 0, 0 }, -768, -512, -3840, 0 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_MODEL, 0x00, 0x1F, 0, 1, 0, { 0, 0, 0, 0 }, -256, -512, -3840, 0 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_MODEL, 0x00, 0x1F, 0, 1, 0, { 0, 0, 0, 0 }, 256, -512, -3840, 0 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_MODEL, 0x00, 0x1F, 0, 1, 0, { 0, 0, 0, 0 }, 768, -512, -3840, 0 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_MODEL, 0x00, 0x1F, 0, 1, 0, { 0, 0, 0, 0 }, -768, -512, -3328, 0 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_MODEL, 0x00, 0x1F, 0, 1, 0, { 0, 0, 0, 0 }, -256, -512, -3328, 0 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_MODEL, 0x00, 0x1F, 0, 1, 0, { 0, 0, 0, 0 }, 256, -512, -3328, 0 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_MODEL, 0x00, 0x1F, 0, 1, 0, { 0, 0, 0, 0 }, 768, -512, -3328, 0 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_MODEL, 0x00, 0x19, 0, 0, 0, { 1, 0, 0, 0 }, 0, -512, 4608, 0 },
    { ENTITY_ACTIVE, 0, SPAWN_COMMON_UNIT, 0x00, 0x02, 0, 0, 0, { 6, 0, 0, 0 }, 0, 0, 0, 0 },
    { LIST_END },
};

/* 0x800FD040 */
EntitySpawn g_calincaRuinsAArea1Entities[4] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_PLAYER, 0x01, 0x00, 0, 0, 0, { 0, 0, 0, 0 }, -2048, -1, -1024, 3072 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_SMALL, 0x00, 0x19, 0, 0, 0, { 0, 0, 0, 0 }, 0, 0, 0, 0 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_MODEL, 0x02, 0x30, 0, 0, 0, { 0, 0, 0, 0 }, 1536, 0, 1024, 1024 },
    { LIST_END },
};

/* 0x800FD090 */
EntitySpawn g_calincaRuinsAArea2Entities[18] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_PLAYER, 0x01, 0x00, 0, 0, 0, { 0, 0, 0, 0 }, -1536, -513, 1792, 0 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_SMALL, 0x00, 0x19, 0, 0, 0, { 0, 0, 0, 0 }, 0, 0, 0, 0 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_MODEL, 0x00, 0x1F, 0, 0, 0, { 0, 0, 0, 0 }, -1792, -768, 1280, 0 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_MODEL, 0x00, 0x1F, 0, 0, 0, { 0, 0, 0, 0 }, -1792, -768, 768, 0 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_MODEL, 0x00, 0x1F, 0, 0, 0, { 0, 0, 0, 0 }, -1792, -1280, -1792, 0 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_MODEL, 0x00, 0x1F, 0, 0, 0, { 0, 0, 0, 0 }, -1280, -1280, -1792, 0 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_MODEL, 0x00, 0x1F, 0, 0, 0, { 0, 0, 0, 0 }, -768, -1280, -1792, 0 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_MODEL, 0x00, 0x1F, 0, 0, 0, { 0, 0, 0, 0 }, -256, -1280, -1792, 0 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_MODEL, 0x00, 0x1F, 0, 0, 0, { 0, 0, 0, 0 }, 256, -1280, -1792, 0 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_MODEL, 0x00, 0x1F, 0, 0, 0, { 0, 0, 0, 0 }, 768, -1280, -1792, 0 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_MODEL, 0x00, 0x1F, 0, 0, 0, { 0, 0, 0, 0 }, 1792, -1536, -1792, 0 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_MODEL, 0x00, 0x1F, 0, 0, 0, { 0, 0, 0, 0 }, 1792, -1536, -1280, 0 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_MODEL, 0x00, 0x1F, 0, 0, 0, { 0, 0, 0, 0 }, 1792, -1536, -768, 0 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_MODEL, 0x00, 0x1F, 0, 0, 0, { 0, 0, 0, 0 }, 1792, -1536, -256, 0 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_MODEL, 0x00, 0x1F, 0, 0, 0, { 0, 0, 0, 0 }, 1792, -1536, 256, 0 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_MODEL, 0x00, 0x1F, 0, 0, 0, { 0, 0, 0, 0 }, 1792, -1536, 768, 0 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_MODEL, 0x00, 0x1F, 0, 0, 0, { 0, 0, 0, 0 }, 1792, -1536, 1280, 0 },
    { LIST_END },
};

/* 0x800FD1F8 */
EntitySpawn g_calincaRuinsAArea3Entities[3] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_PLAYER, 0x01, 0x00, 0, 0, 0, { 0, 0, 0, 0 }, 0, -1, 0, 3072 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_SMALL, 0x00, 0x19, 0, 0, 0, { 0, 0, 0, 0 }, 0, 0, 0, 0 },
    { LIST_END },
};

/* 0x800FD234 */
EntitySpawn g_calincaRuinsAArea4Entities[8] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_PLAYER, 0x01, 0x00, 0, 0, 0, { 0, 0, 0, 0 }, 512, -1, 0, 1024 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_SMALL, 0x00, 0x19, 0, 0, 0, { 0, 0, 0, 0 }, 0, 0, 0, 0 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x15, 0, 54, 0, { 0, 0, 0, 0 }, -1536, 0, 0, 3072 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_MODEL, 0x00, 0x2A, 0, 0, 0, { 0, 0, 145, 2 }, 0, 0, 1024, 0 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_MODEL, 0x00, 0x2A, 0, 0, 0, { 0, 0, 145, 2 }, 512, 0, 512, 0 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_MODEL, 0x00, 0x2A, 0, 0, 0, { 0, 0, 145, 2 }, 512, 0, -512, 2048 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_MODEL, 0x00, 0x2A, 0, 0, 0, { 0, 0, 145, 2 }, 0, 0, -1024, 2048 },
    { LIST_END },
};

/* 0x800FD2D4 */
EntitySpawn g_calincaRuinsAArea5Entities[3] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_PLAYER, 0x01, 0x00, 0, 0, 0, { 0, 0, 0, 0 }, 0, -1, -256, 2048 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_SMALL, 0x00, 0x19, 0, 0, 0, { 0, 0, 0, 0 }, 0, 0, 0, 0 },
    { LIST_END },
};

/* 0x800FD310 */
EntitySpawn g_calincaRuinsAArea6Entities[14] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_PLAYER, 0x01, 0x00, 0, 0, 0, { 0, 0, 0, 0 }, 0, -513, 3584, 0 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_SMALL, 0x00, 0x19, 0, 0, 0, { 0, 0, 0, 0 }, 0, 0, 0, 0 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x15, 0, 55, 0, { 0, 0, 0, 0 }, 2304, -512, -512, 1024 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_MODEL, 0x00, 0x1F, 0, 0, 0, { 0, 0, 0, 0 }, -2048, -1088, 768, 0 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_MODEL, 0x00, 0x1F, 0, 0, 0, { 0, 0, 0, 0 }, -2048, -1088, 256, 0 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_MODEL, 0x00, 0x1F, 0, 0, 0, { 0, 0, 0, 0 }, -2048, -1088, -256, 0 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_MODEL, 0x00, 0x1F, 0, 0, 0, { 0, 0, 0, 0 }, -2048, -1088, -768, 0 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_MODEL, 0x00, 0x1F, 0, 0, 0, { 0, 0, 0, 0 }, -2048, -1088, -1280, 0 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_MODEL, 0x00, 0x1F, 0, 0, 0, { 0, 0, 0, 0 }, -2048, -1088, -1792, 0 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_MODEL, 0x00, 0x1F, 0, 0, 0, { 0, 0, 0, 0 }, -2048, -1088, -2304, 0 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_MODEL, 0x00, 0x1F, 0, 0, 0, { 0, 0, 0, 0 }, -2048, -1088, -2816, 0 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_MODEL, 0x00, 0x1F, 0, 0, 0, { 0, 0, 0, 0 }, -2048, -1088, -3328, 0 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_MODEL, 0x00, 0x1F, 0, 1, 0, { 0, 0, 0, 0 }, -2048, -1088, 1536, 0 },
    { LIST_END },
};

/* 0x800FD428 */
EntitySpawn g_calincaRuinsAArea7Entities[5] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_PLAYER, 0x01, 0x00, 0, 0, 0, { 0, 0, 0, 0 }, 0, -513, 512, 0 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_SMALL, 0x00, 0x19, 0, 0, 0, { 0, 0, 0, 0 }, 0, 0, 0, 0 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x15, 0, 3, 0, { 0, 0, 0, 0 }, -768, -512, -672, 2048 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x52, 0, 0, 0, { 0, 0, 0, 0 }, 0, -512, 0, 0 },
    { LIST_END },
};

/* 0x800FD4DC */
EntitySpawn g_calincaRuinsAArea9Entities[3] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_PLAYER, 0x01, 0x00, 0, 0, 0, { 0, 0, 0, 0 }, 0, -1, -512, 0 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x52, 0, 0, 0, { 1, 0, 0, 0 }, 0, 0, 0, 0 },
    { LIST_END },
};

/* 0x800FD864 */
AreaDoor g_calincaRuinsAArea0Doors[3] = {
    { 0, 0, 0, 0, MESSAGE_DOOR_LOCKED, 45, 1, { 1488, 0, -3584, 3072 }, { -2496, 0, -1024, 3072 } },
    { 0, 0, 0, 0, MESSAGE_DOOR_LOCKED, 11, 1, { 0, -512, 4608, 0 }, { 0, -32, 448, 0 } },
    { LIST_END },
};

/* 0x800FD8AC */
AreaDoor g_calincaRuinsAArea1Doors[3] = {
    { 0, 0, 0, 0, MESSAGE_DOOR_LOCKED, 45, 0, { -2496, 0, -1024, 1024 }, { 1488, 0, -3584, 1024 } },
    { 0, 0, 0, 0, MESSAGE_DOOR_LOCKED, 45, 2, { 3072, 0, -448, 0 }, { -1536, -512, 1984, 0 } },
    { LIST_END },
};

/* 0x800FD8F4 */
AreaDoor g_calincaRuinsAArea2Doors[6] = {
    { 0, 0, 0, 0, MESSAGE_DOOR_LOCKED, 45, 1, { -1536, -512, 1984, 2048 }, { 3072, 0, -448, 2048 } },
    { 0, 0, 0, 0, MESSAGE_DOOR_LOCKED, 45, 3, { 1984, -512, -512, 3072 }, { -448, 0, 0, 3072 } },
    { 0, 0, 0, 0, MESSAGE_DOOR_LOCKED, 45, 4, { -1984, -1024, -512, 1024 }, { 960, 0, 0, 1024 } },
    { 0, 0, 0, 0, MESSAGE_DOOR_LOCKED, 45, 5, { 1536, -1536, 1984, 2048 }, { 0, 0, -960, 2048 } },
    { 0, 0, 0, 0, MESSAGE_DOOR_LOCKED, 45, 6, { 512, 0, -1984, 0 }, { 0, -512, 4032, 0 } },
    { LIST_END },
};

/* 0x800FD984 */
AreaDoor g_calincaRuinsAArea3Doors[2] = {
    { 0, 0, 0, 0, MESSAGE_DOOR_LOCKED, 45, 2, { -448, 0, 0, 1024 }, { 1984, -512, -512, 1024 } },
    { LIST_END },
};

/* 0x800FD9B4 */
AreaDoor g_calincaRuinsAArea4Doors[2] = {
    { 0, 0, 0, 0, MESSAGE_DOOR_LOCKED, 45, 2, { 960, 0, 0, 3072 }, { -1984, -1024, -512, 3072 } },
    { LIST_END },
};

/* 0x800FD9E4 */
AreaDoor g_calincaRuinsAArea5Doors[3] = {
    { 0, 0, 0, 0, MESSAGE_DOOR_LOCKED, 45, 2, { 0, 0, -960, 0 }, { 1536, -1536, 1984, 0 } },
    { 0, 0, 0, 0, MESSAGE_DOOR_LOCKED, 46, 4, { 0, 640, 512, 0 }, { 2560, -2048, 1536, 0 } },
    { LIST_END },
};

/* 0x800FDA2C */
AreaDoor g_calincaRuinsAArea6Doors[3] = {
    { 0, 0, 0, 0, MESSAGE_DOOR_LOCKED, 45, 2, { 0, -512, 4032, 2048 }, { 512, 0, -1984, 2048 } },
    { 0, 0, 0, 0, MESSAGE_DOOR_LOCKED, 45, 7, { -2048, -1024, -4032, 0 }, { 0, -512, 960, 0 } },
    { LIST_END },
};

/* 0x800FDA74 */
AreaDoor g_calincaRuinsAArea7Doors[3] = {
    { 0, 0, 0, 0, MESSAGE_DOOR_LOCKED, 45, 6, { 0, -512, 960, 2048 }, { -2048, -1024, -4032, 2048 } },
    { 0, 0, 0, 0, MESSAGE_DOOR_LOCKED, 45, 8, { 0, 0, -960, 0 }, { 0, -512, 448, 0 } },
    { LIST_END },
};

/* 0x800FDABC */
AreaDoor g_calincaRuinsAArea8Doors[3] = {
    { 0, 0, 0, 0, MESSAGE_DOOR_LOCKED, 45, 7, { 0, -512, 448, 2048 }, { 0, 0, -960, 2048 } },
    { 0, 0, 0, 0, MESSAGE_DOOR_LOCKED, 46, 0, { 0, -512, -1024, 2048 }, { 0, -1, -1024, 2048 } },
    { LIST_END },
};

/* 0x800FDB04 */
AreaDoor g_calincaRuinsANoDoors[1] = {
    { LIST_END },
};

/* 0x800FDB80 */
AreaCamera g_calincaRuinsAAreaCameras[10] = {
    { 0, 0, 160, 192, 2048, 80, 0 }, { 0, 0, 160, 192, 2048, 80, 0 }, { 0, 0, 160, 192, 2048, 80, 0 },
    { 0, 0, 160, 192, 2048, 80, 0 }, { 0, 0, 160, 192, 2048, 80, 0 }, { 0, 0, 160, 192, 2048, 80, 0 },
    { 0, 0, 160, 192, 2048, 80, 0 }, { 0, 0, 160, 192, 2048, 80, 0 }, { 0, 0, 160, 192, 2048, 80, 0 },
    { 0, 0, 160, 192, 2048, 80, 0 },
};

/* 0x800FDBF8 */
MapTileTextures g_calincaRuinsAMapTileTextures = {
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

/* 0x800FDCF8 */
uint32_t g_calincaRuinsAAreaFogLevels[32] = {
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
};

/* 0x800FDD78 */
MapRenderSettings g_calincaRuinsAAreaDrawSettings[10] = {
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

/* 0x800FDEE0 */
AreaSignal g_calincaRuinsAAreaSignals[4] = {
    { 0x3150020, 0, 0 },
    { 0x4150020, 0, 0 },
    { 0x50020, 0, 0 },
    { 0xFFFF, 0, 0 },
};

/* 0x800FDF00 */
PaletteFadeKey g_calincaRuinsAPaletteFade0And1Keys[3] = {
    { 203, 0x00, 1, 0 },
    { 204, 0x00, 30, 0 },
    { 205, 0x00, 30, PALETTE_FADE_JUMP | 1 },
};

/* 0x800FDF0C */
PaletteFadeKey g_calincaRuinsAPaletteFade2Keys[3] = {
    { 184, 0x00, 1, 0 },
    { 185, 0x00, 30, 0 },
    { 186, 0x00, 30, PALETTE_FADE_JUMP | 1 },
};

/* 0x800FDF18 */
PaletteFadeKey g_calincaRuinsAPaletteFade3Keys[3] = {
    { 187, 0x00, 1, 0 },
    { 188, 0x00, 30, 0 },
    { 189, 0x00, 30, PALETTE_FADE_JUMP | 1 },
};

/* 0x800FDF24 */
PaletteFadeKey g_calincaRuinsAPaletteFade4Keys[3] = {
    { 200, 0x00, 1, 0 },
    { 201, 0x00, 30, 0 },
    { 202, 0x00, 30, PALETTE_FADE_JUMP | 1 },
};

#if MML2_REGION_JP
/* 0x800FDF80 */
MainDiscSegment g_calincaRuinsAVoiceClipsHigh[61] = {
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
/* 0x800FDF80 */
MainDiscSegment g_calincaRuinsAVoiceClipsHigh[61] = {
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

/* 0x800FE378 */
extern const TreasureChestContents g_treasureChestContents0[76];

/* 0x800FE658 */
uint8_t g_mimicWakeSteps[8] = {
    0, 1, 2, 5, 6, 0, 0, 0,
};

/* 0x800FED78 */
extern signed char g_areaTransitionSceneDirections[8];

/* 0x800FEDBC */
extern SceneWord g_eventScene14CameraScript0[10];

/* 0x800FEDE4 */
extern SceneWord g_eventScene14CameraScript1[10];

/* 0x800FEE0C */
extern SceneWord g_eventScene14CameraScript2[10];

/* 0x800FEE34 */
extern SceneWord g_eventScene14CameraScript3[10];

/* 0x800FF0E4 */
EntitySpawn g_calincaRuinsEvent48Area7Entity[1] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x52, 0, 1, 0, { 0, 0, 0, 0 }, 0, -512, 0, 0 },
};

/* 0x800FF0F8 */
EntitySpawn g_calincaRuinsEvent48Area9Entity[1] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x52, 0, 1, 0, { 1, 0, 0, 0 }, 0, 0, 0, 0 },
};

/* 0x800FD48C */
EntitySpawn g_calincaRuinsAArea8Entities[4] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_PLAYER, 0x01, 0x00, 0, 0, 0, { 0, 0, 0, 0 }, 0, -513, 0, 0 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_SMALL, 0x00, 0x19, 0, 0, 0, { 0, 0, 0, 0 }, 0, 0, 0, 0 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_MODEL, 0x00, 0x19, 0, 0, 0, { 7, 1, 0, 0 }, 0, -512, -1024, 2048 },
    { LIST_END },
};

/* The tables a load of their file puts back */
const FileTable g_fileTables_stage_calinca_ruins_a_data[] = {
    {"DAT/ST14T.BIN", (void *)&g_mimicWakeSteps, sizeof(g_mimicWakeSteps)},
    {"DAT/ST1D01T.BIN", (void *)&g_mammooVariant1States, sizeof(g_mammooVariant1States)},
    {"DAT/ST1D01T.BIN", (void *)&g_mammooVariantStates, sizeof(g_mammooVariantStates)},
    {"DAT/ST1DT.BIN", (void *)&g_mammooVariant1States, sizeof(g_mammooVariant1States)},
    {"DAT/ST1DT.BIN", (void *)&g_mammooVariantStates, sizeof(g_mammooVariantStates)},
    {"DAT/ST2DT.BIN", (void *)&g_calincaRuinsAActorTypes, sizeof(g_calincaRuinsAActorTypes)},
    {"DAT/ST2DT.BIN", (void *)&g_calincaRuinsAAmistalSubtypes, sizeof(g_calincaRuinsAAmistalSubtypes)},
    {"DAT/ST2DT.BIN", (void *)&g_calincaRuinsAArea0Doors, sizeof(g_calincaRuinsAArea0Doors)},
    {"DAT/ST2DT.BIN", (void *)&g_calincaRuinsAArea0Entities, sizeof(g_calincaRuinsAArea0Entities)},
    {"DAT/ST2DT.BIN", (void *)&g_calincaRuinsAArea1Doors, sizeof(g_calincaRuinsAArea1Doors)},
    {"DAT/ST2DT.BIN", (void *)&g_calincaRuinsAArea1Entities, sizeof(g_calincaRuinsAArea1Entities)},
    {"DAT/ST2DT.BIN", (void *)&g_calincaRuinsAArea2Doors, sizeof(g_calincaRuinsAArea2Doors)},
    {"DAT/ST2DT.BIN", (void *)&g_calincaRuinsAArea2Entities, sizeof(g_calincaRuinsAArea2Entities)},
    {"DAT/ST2DT.BIN", (void *)&g_calincaRuinsAArea3Doors, sizeof(g_calincaRuinsAArea3Doors)},
    {"DAT/ST2DT.BIN", (void *)&g_calincaRuinsAArea3Entities, sizeof(g_calincaRuinsAArea3Entities)},
    {"DAT/ST2DT.BIN", (void *)&g_calincaRuinsAArea4Doors, sizeof(g_calincaRuinsAArea4Doors)},
    {"DAT/ST2DT.BIN", (void *)&g_calincaRuinsAArea4Entities, sizeof(g_calincaRuinsAArea4Entities)},
    {"DAT/ST2DT.BIN", (void *)&g_calincaRuinsAArea5Doors, sizeof(g_calincaRuinsAArea5Doors)},
    {"DAT/ST2DT.BIN", (void *)&g_calincaRuinsAArea5Entities, sizeof(g_calincaRuinsAArea5Entities)},
    {"DAT/ST2DT.BIN", (void *)&g_calincaRuinsAArea6Doors, sizeof(g_calincaRuinsAArea6Doors)},
    {"DAT/ST2DT.BIN", (void *)&g_calincaRuinsAArea6Entities, sizeof(g_calincaRuinsAArea6Entities)},
    {"DAT/ST2DT.BIN", (void *)&g_calincaRuinsAArea7Doors, sizeof(g_calincaRuinsAArea7Doors)},
    {"DAT/ST2DT.BIN", (void *)&g_calincaRuinsAArea7Entities, sizeof(g_calincaRuinsAArea7Entities)},
    {"DAT/ST2DT.BIN", (void *)&g_calincaRuinsAArea8Doors, sizeof(g_calincaRuinsAArea8Doors)},
    {"DAT/ST2DT.BIN", (void *)&g_calincaRuinsAArea8Entities, sizeof(g_calincaRuinsAArea8Entities)},
    {"DAT/ST2DT.BIN", (void *)&g_calincaRuinsAArea9Entities, sizeof(g_calincaRuinsAArea9Entities)},
    {"DAT/ST2DT.BIN", (void *)&g_calincaRuinsAAreaCameras, sizeof(g_calincaRuinsAAreaCameras)},
    {"DAT/ST2DT.BIN", (void *)&g_calincaRuinsAAreaDoors, sizeof(g_calincaRuinsAAreaDoors)},
    {"DAT/ST2DT.BIN", (void *)&g_calincaRuinsAAreaDrawSettings, sizeof(g_calincaRuinsAAreaDrawSettings)},
    {"DAT/ST2DT.BIN", (void *)&g_calincaRuinsAAreaEntities, sizeof(g_calincaRuinsAAreaEntities)},
    {"DAT/ST2DT.BIN", (void *)&g_calincaRuinsAAreaFogLevels, sizeof(g_calincaRuinsAAreaFogLevels)},
    {"DAT/ST2DT.BIN", (void *)&g_calincaRuinsAAreaScripts, sizeof(g_calincaRuinsAAreaScripts)},
    {"DAT/ST2DT.BIN", (void *)&g_calincaRuinsAAreaSignals, sizeof(g_calincaRuinsAAreaSignals)},
    {"DAT/ST2DT.BIN", (void *)&g_calincaRuinsAAreas0To9SpawnTriggers, sizeof(g_calincaRuinsAAreas0To9SpawnTriggers)},
    {"DAT/ST2DT.BIN", (void *)&g_calincaRuinsABackdrops, sizeof(g_calincaRuinsABackdrops)},
    {"DAT/ST2DT.BIN", (void *)&g_calincaRuinsABackgroundLayers, sizeof(g_calincaRuinsABackgroundLayers)},
    {"DAT/ST2DT.BIN", (void *)&g_calincaRuinsABarrierSubtypes, sizeof(g_calincaRuinsABarrierSubtypes)},
    {"DAT/ST2DT.BIN", (void *)&g_calincaRuinsABouncingDebrisSubtypes, sizeof(g_calincaRuinsABouncingDebrisSubtypes)},
    {"DAT/ST2DT.BIN", (void *)&g_calincaRuinsABreakableFloorSubtypes, sizeof(g_calincaRuinsABreakableFloorSubtypes)},
    {"DAT/ST2DT.BIN", (void *)&g_calincaRuinsAEmptyActorSubtypes, sizeof(g_calincaRuinsAEmptyActorSubtypes)},
    {"DAT/ST2DT.BIN", (void *)&g_calincaRuinsAEmptyModelSubtypes, sizeof(g_calincaRuinsAEmptyModelSubtypes)},
    {"DAT/ST2DT.BIN", (void *)&g_calincaRuinsAEventScenes, sizeof(g_calincaRuinsAEventScenes)},
    {"DAT/ST2DT.BIN", (void *)&g_calincaRuinsAGolbeshSubtypes, sizeof(g_calincaRuinsAGolbeshSubtypes)},
    {"DAT/ST2DT.BIN", (void *)&g_calincaRuinsAJumpingHorokkoSubtypes, sizeof(g_calincaRuinsAJumpingHorokkoSubtypes)},
    {"DAT/ST2DT.BIN", (void *)&g_calincaRuinsAMammooSubtypes, sizeof(g_calincaRuinsAMammooSubtypes)},
    {"DAT/ST2DT.BIN", (void *)&g_calincaRuinsAMapTileTextures, sizeof(g_calincaRuinsAMapTileTextures)},
    {"DAT/ST2DT.BIN", (void *)&g_calincaRuinsAMirocSubtypes, sizeof(g_calincaRuinsAMirocSubtypes)},
    {"DAT/ST2DT.BIN", (void *)&g_calincaRuinsAModelType20Subtypes, sizeof(g_calincaRuinsAModelType20Subtypes)},
    {"DAT/ST2DT.BIN", (void *)&g_calincaRuinsAModelType2ASubtypes, sizeof(g_calincaRuinsAModelType2ASubtypes)},
    {"DAT/ST2DT.BIN", (void *)&g_calincaRuinsAModelType2BSubtypes, sizeof(g_calincaRuinsAModelType2BSubtypes)},
    {"DAT/ST2DT.BIN", (void *)&g_calincaRuinsAModelType30Subtypes, sizeof(g_calincaRuinsAModelType30Subtypes)},
    {"DAT/ST2DT.BIN", (void *)&g_calincaRuinsAModelTypes, sizeof(g_calincaRuinsAModelTypes)},
    {"DAT/ST2DT.BIN", (void *)&g_calincaRuinsANoDoors, sizeof(g_calincaRuinsANoDoors)},
    {"DAT/ST2DT.BIN", (void *)&g_calincaRuinsAObjectTypes, sizeof(g_calincaRuinsAObjectTypes)},
    {"DAT/ST2DT.BIN", (void *)&g_calincaRuinsAPaletteFade0And1Keys, sizeof(g_calincaRuinsAPaletteFade0And1Keys)},
    {"DAT/ST2DT.BIN", (void *)&g_calincaRuinsAPaletteFade2Keys, sizeof(g_calincaRuinsAPaletteFade2Keys)},
    {"DAT/ST2DT.BIN", (void *)&g_calincaRuinsAPaletteFade3Keys, sizeof(g_calincaRuinsAPaletteFade3Keys)},
    {"DAT/ST2DT.BIN", (void *)&g_calincaRuinsAPaletteFade4Keys, sizeof(g_calincaRuinsAPaletteFade4Keys)},
    {"DAT/ST2DT.BIN", (void *)&g_calincaRuinsAPaletteFade5Keys, sizeof(g_calincaRuinsAPaletteFade5Keys)},
    {"DAT/ST2DT.BIN", (void *)&g_calincaRuinsAPaletteFade6Keys, sizeof(g_calincaRuinsAPaletteFade6Keys)},
    {"DAT/ST2DT.BIN", (void *)&g_calincaRuinsAPaletteFades, sizeof(g_calincaRuinsAPaletteFades)},
    {"DAT/ST2DT.BIN", (void *)&g_calincaRuinsARisingSmokeSubtypes, sizeof(g_calincaRuinsARisingSmokeSubtypes)},
    {"DAT/ST2DT.BIN", (void *)&g_calincaRuinsARuinsElevatorSubtypes, sizeof(g_calincaRuinsARuinsElevatorSubtypes)},
    {"DAT/ST2DT.BIN", (void *)&g_calincaRuinsASmallTypes, sizeof(g_calincaRuinsASmallTypes)},
    {"DAT/ST2DT.BIN", (void *)&g_calincaRuinsASpawnGroup0, sizeof(g_calincaRuinsASpawnGroup0)},
    {"DAT/ST2DT.BIN", (void *)&g_calincaRuinsASpawnGroup1, sizeof(g_calincaRuinsASpawnGroup1)},
    {"DAT/ST2DT.BIN", (void *)&g_calincaRuinsASpawnGroup2, sizeof(g_calincaRuinsASpawnGroup2)},
    {"DAT/ST2DT.BIN", (void *)&g_calincaRuinsASpawnGroup3, sizeof(g_calincaRuinsASpawnGroup3)},
    {"DAT/ST2DT.BIN", (void *)&g_calincaRuinsASpawnGroup4, sizeof(g_calincaRuinsASpawnGroup4)},
    {"DAT/ST2DT.BIN", (void *)&g_calincaRuinsASpawnGroup5, sizeof(g_calincaRuinsASpawnGroup5)},
    {"DAT/ST2DT.BIN", (void *)&g_calincaRuinsASpawnGroup6, sizeof(g_calincaRuinsASpawnGroup6)},
    {"DAT/ST2DT.BIN", (void *)&g_calincaRuinsASpawnGroups, sizeof(g_calincaRuinsASpawnGroups)},
    {"DAT/ST2DT.BIN", (void *)&g_calincaRuinsASpawnTriggers, sizeof(g_calincaRuinsASpawnTriggers)},
    {"DAT/ST2DT.BIN", (void *)&g_calincaRuinsASukarittSubtypes, sizeof(g_calincaRuinsASukarittSubtypes)},
    {"DAT/ST2DT.BIN", (void *)&g_calincaRuinsATreasureChestSubtypes, sizeof(g_calincaRuinsATreasureChestSubtypes)},
    {"DAT/ST2DT.BIN", (void *)&g_calincaRuinsAUnitTypes, sizeof(g_calincaRuinsAUnitTypes)},
    {"DAT/ST2DT.BIN", (void *)&g_calincaRuinsAVoiceClipsHigh, sizeof(g_calincaRuinsAVoiceClipsHigh)},
    {"DAT/ST2DT.BIN", (void *)&g_calincaRuinsEvent48Area7Entity, sizeof(g_calincaRuinsEvent48Area7Entity)},
    {"DAT/ST2DT.BIN", (void *)&g_calincaRuinsEvent48Area9Entity, sizeof(g_calincaRuinsEvent48Area9Entity)},
    {"DAT/ST2DT.BIN", (void *)&g_mammooVariant1States, sizeof(g_mammooVariant1States)},
    {"DAT/ST2DT.BIN", (void *)&g_mammooVariantStates, sizeof(g_mammooVariantStates)},
    {"DAT/ST2DT.BIN", (void *)&g_mimicWakeSteps, sizeof(g_mimicWakeSteps)},
    {"DAT/ST2ET.BIN", (void *)&g_mimicWakeSteps, sizeof(g_mimicWakeSteps)},
    {"DAT/ST34T.BIN", (void *)&g_mimicWakeSteps, sizeof(g_mimicWakeSteps)},
    {"DAT/ST42T.BIN", (void *)&g_mimicWakeSteps, sizeof(g_mimicWakeSteps)},
    {"DAT/ST4DT.BIN", (void *)&g_mimicWakeSteps, sizeof(g_mimicWakeSteps)},
    {"DAT/ST4ET.BIN", (void *)&g_mimicWakeSteps, sizeof(g_mimicWakeSteps)},
    {"DAT/ST4FT.BIN", (void *)&g_mammooVariant1States, sizeof(g_mammooVariant1States)},
    {"DAT/ST4FT.BIN", (void *)&g_mammooVariantStates, sizeof(g_mammooVariantStates)},
    {"DAT/ST50T.BIN", (void *)&g_mimicWakeSteps, sizeof(g_mimicWakeSteps)},
    {"DAT/ST51T.BIN", (void *)&g_pokteCavernsBAreaUpdates, sizeof(g_pokteCavernsBAreaUpdates)},
    {0},
};
