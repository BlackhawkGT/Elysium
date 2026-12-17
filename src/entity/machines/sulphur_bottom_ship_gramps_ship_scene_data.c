#include "entity.h"
#include "entity_helpers.h"
#include "event_scene.h"
#include "game_functions.h"
#include "game_globals.h"
#include "state_tables.h"
#include "sulphur_bottom_ship_variants.h"
#include "collision_shape.h"
#include "scalar_types.h"

void SulphurBottomShip_MoveAndSpawnSmokePuff(Actor *self);
void SulphurBottomShip_TurnMoveAndSpawnSmokePuff(Actor *self);
void SulphurBottomShip_SceneRiseAndSlow(Actor *self);
void SulphurBottomShip_SceneSaveHeight(Actor *self);
void Gatz_AfterForbiddenIsland_Variant0_FlyAwayOnCue3(Actor *self);
void SulphurBottomShip_GrampsShipScene_CruiseThenStop(Actor *self, EventScene *scene);
void SulphurBottomShip_GrampsShipScene_SpeedOffThenReappear(Actor *self, EventScene *scene);
void SulphurBottomShip_GrampsShipScene_StayStillLarge(Actor *self);
void SulphurBottomShip_GrampsShipScene_StayStill(Actor *self);
void SulphurBottomShip_GrampsShipScene_StayStillHuge(Actor *self);
void SulphurBottomShip_GrampsShipScene_Variant5_StayStillHuge(Actor *self);
void SulphurBottomShip_GrampsShipScene_FallTrailingSmoke(Actor *self);

/* 0x800F3D48 */
ActorFunc g_sulphurBottomShipAfterForbiddenIslandVariant0SceneSteps[] = {
    0,
    0,
    SulphurBottomShip_MoveAndSpawnSmokePuff,
    SulphurBottomShip_TurnMoveAndSpawnSmokePuff,
};

/* 0x800F3D58 */
ActorFunc g_sulphurBottomShipAfterForbiddenIslandVariant1SceneSteps[] = {
    0,
    SulphurBottomShip_SceneRiseAndSlow,
    0,
    SulphurBottomShip_SceneSaveHeight,
};

/* 0x800F4264 */
ActorFunc g_gatzAfterForbiddenIslandVariant0SceneSteps[] = {
    0,
    0,
    0,
    Gatz_AfterForbiddenIsland_Variant0_FlyAwayOnCue3,
};

/* 0x800F5468 */
Handler g_sulphurBottomShipGrampsShipSceneVariants[] = {
    SulphurBottomShip_GrampsShipScene_CruiseThenStop,    SulphurBottomShip_GrampsShipScene_SpeedOffThenReappear,
    SulphurBottomShip_GrampsShipScene_StayStillLarge,    SulphurBottomShip_GrampsShipScene_StayStill,
    SulphurBottomShip_GrampsShipScene_StayStillHuge,     SulphurBottomShip_GrampsShipScene_Variant5_StayStillHuge,
    SulphurBottomShip_GrampsShipScene_FallTrailingSmoke,
};

void SulphurBottomShip_OpeningPart1_CruiseOnCues(Actor *self, void *motion, EventScene *scene);
void SulphurBottomShip_DeckScene_Init(Actor *self);

/* 0x800F12A8 */
ActorDataSceneFunc g_sulphurBottomShipOpeningPart1Scenes[] = {
    SulphurBottomShip_OpeningPart1_CruiseOnCues,
};

/* 0x800F90BC */
Handler g_sulphurBottomShipDeckSceneStates[] = {
    SulphurBottomShip_DeckScene_Init,
    DoNothing,
    RemoveActorState,
};

void SulphurBottomShip_AfterForbiddenIsland_Init(Actor *self);

/* 0x800F3D3C */
ActorFunc g_sulphurBottomShipAfterForbiddenIslandStates[] = {
    SulphurBottomShip_AfterForbiddenIsland_Init,
    SulphurBottomShip_RunSceneStepAndAnimate,
    RemoveActorState,
};

extern ActorFunc g_sulphurBottomShipAfterForbiddenIslandVariant0SceneSteps[];
extern ActorFunc g_sulphurBottomShipAfterForbiddenIslandVariant1SceneSteps[];

/* 0x800F3D68 */
ActorFunc *g_sulphurBottomShipAfterForbiddenIslandSceneSteps[] = {
    g_sulphurBottomShipAfterForbiddenIslandVariant0SceneSteps,
    g_sulphurBottomShipAfterForbiddenIslandVariant1SceneSteps,
};

/* 0x800F129C */
CollisionShape g_sulphurBottomShipOpeningPart1CollisionShape = { -32, 32, -160, 0, -32, 32 };

/* 0x800F62B0 */
uint8_t *g_sulphurBottomShipData = 0;

/* The tables a load of their file puts back */
const FileTable g_fileTables_entity_machines_sulphur_bottom_ship_gramps_ship_scene_data[] = {
    {"DAT/ST02T.BIN", (void *)&g_sulphurBottomShipOpeningPart1CollisionShape, sizeof(g_sulphurBottomShipOpeningPart1CollisionShape)},
    {"DAT/ST02T.BIN", (void *)&g_sulphurBottomShipOpeningPart1Scenes, sizeof(g_sulphurBottomShipOpeningPart1Scenes)},
    {"DAT/ST1CT.BIN", (void *)&g_gatzAfterForbiddenIslandVariant0SceneSteps, sizeof(g_gatzAfterForbiddenIslandVariant0SceneSteps)},
    {"DAT/ST1CT.BIN", (void *)&g_sulphurBottomShipAfterForbiddenIslandSceneSteps, sizeof(g_sulphurBottomShipAfterForbiddenIslandSceneSteps)},
    {"DAT/ST1CT.BIN", (void *)&g_sulphurBottomShipAfterForbiddenIslandStates, sizeof(g_sulphurBottomShipAfterForbiddenIslandStates)},
    {"DAT/ST1CT.BIN", (void *)&g_sulphurBottomShipAfterForbiddenIslandVariant0SceneSteps, sizeof(g_sulphurBottomShipAfterForbiddenIslandVariant0SceneSteps)},
    {"DAT/ST1CT.BIN", (void *)&g_sulphurBottomShipAfterForbiddenIslandVariant1SceneSteps, sizeof(g_sulphurBottomShipAfterForbiddenIslandVariant1SceneSteps)},
    {"DAT/ST1CT.BIN", (void *)&g_sulphurBottomShipData, sizeof(g_sulphurBottomShipData)},
    {"DAT/ST3AT.BIN", (void *)&g_sulphurBottomShipGrampsShipSceneVariants, sizeof(g_sulphurBottomShipGrampsShipSceneVariants)},
    {"DAT/ST4BT.BIN", (void *)&g_sulphurBottomShipDeckSceneStates, sizeof(g_sulphurBottomShipDeckSceneStates)},
    {0},
};
