#include "callback_adapters.h"
#include "collision_shape.h"
#include "data_flutter_fire.h"
#include "data_nino_arrival.h"
#include "entity_helpers.h"
#include "face_animation.h"
#include "flutter_fire.h"
#include "scalar_types.h"
#include "scene_entity_functions.h"
#include "state_tables.h"

void Data_FlutterFire_RunToPathPoint(Actor *self);
void Data_FlutterFire_JumpToPathPoint(Actor *self);
void Data_FlutterFire_ClimbToPathPoint(Actor *self);

/* 0x800EF428 */
ActorFunc g_dataPathMoves[] = {
    Data_FlutterFire_RunToPathPoint,
    Data_FlutterFire_JumpToPathPoint,
    Data_FlutterFire_ClimbToPathPoint,
};

/* 0x800F0E60 */
DataFlutterFireData *g_dataFlutterFireData = 0;

/* 0x800F0E64 */
FlutterFireState *g_dataFireStatus = 0;

/* 0x800F20A2 */
int16_t g_dataEndingDestinationY = 0;

/* 0x800F2020 */
CollisionCylinder g_dataEndingExtraCollisionShapes[1] = {
    { 0, 0, 0, 0, 0, 0 },
};

void Data_FlutterFire_WanderAndChatter(Actor *self);
void Data_FlutterFire_CatchFire(Actor *self);
void Data_FlutterFire_RunToCircle(Actor *self);
void Data_FlutterFire_RunInCircle(Actor *self);
void Data_FlutterFire_ReturnHomeAfterFireOut(Actor *self);
void Data_FlutterFire_RunAlongRandomPath(Actor *self);
void Data_FlutterFire_ReturnHomeAndSpin(Actor *self);
void Data_FlutterFire_JumpAtPlayer(Actor *self);
void Data_FlutterFire_WalkHomeAndStand(Actor *self);

/* 0x800EF404 */
ActorFunc g_dataFlutterFireSteps[] = {
    Data_FlutterFire_WanderAndChatter,
    Data_FlutterFire_CatchFire,
    Data_FlutterFire_RunToCircle,
    Data_FlutterFire_RunInCircle,
    Data_FlutterFire_ReturnHomeAfterFireOut,
    Data_FlutterFire_RunAlongRandomPath,
    Data_FlutterFire_ReturnHomeAndSpin,
    Data_FlutterFire_JumpAtPlayer,
    Data_FlutterFire_WalkHomeAndStand,
};

void Data_Ending_RunInCircle(Actor *self);
void Data_Ending_StartAnimation2(Actor *self);
void Data_Ending_HoldAnimation2ThenPlay3(Actor *self);
void Data_Ending_StartAnimation4(Actor *self);
void Data_Ending_StartAnimation5(Actor *self);
void Data_Ending_WalkToDestination(Actor *self);

/* 0x800F2084 */
Handler g_dataEndingSteps[] = {
    Data_Ending_RunInCircle,     Data_Ending_StartAnimation2, Data_Ending_HoldAnimation2ThenPlay3,
    Data_Ending_StartAnimation4, Data_Ending_StartAnimation5, Data_Ending_WalkToDestination,
};

void Data_Ending_Init(Actor *self, void *scene);
void Data_Ending_RunStep(struct Actor *self, void *scene);

/* 0x800F2078 */
ActorDataFunc g_dataEndingStates[3] = {
    Data_Ending_Init,
    Data_Ending_RunStep,
    RemoveActorState,
};

void Data_FlutterFire_HopAroundPlayer(Actor *self);
void Data_FlutterFire_Variant1_Smolder(Actor *self);

/* 0x800EF44C */
ActorFunc g_dataFlutterFireVariant0Steps[] = {
    Data_FlutterFire_HopAroundPlayer,
};

/* 0x800EF450 */
ActorFunc g_dataFlutterFireVariant1Steps[] = {
    Data_FlutterFire_Variant1_Smolder,
};

/* 0x800EF454 */
ActorFunc *g_dataFlutterFireVariantSteps[2] = {
    g_dataFlutterFireVariant0Steps,
    g_dataFlutterFireVariant1Steps,
};

/* The tables a load of their file puts back */
const FileTable g_fileTables_entity_characters_data_flutter_fire_data[] = {
    {"DAT/ST1ET.BIN", &g_dataFireStatus, sizeof(g_dataFireStatus)},
    {"DAT/ST1ET.BIN", &g_dataFlutterFireData, sizeof(g_dataFlutterFireData)},
    {0},
};
