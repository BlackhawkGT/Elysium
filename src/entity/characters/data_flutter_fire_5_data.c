#include "callback_adapters.h"
#include "scene_entity_functions.h"
#include "state_tables.h"
void RemoveActorState(Actor *self, void *context);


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
ActorFunc g_dataEndingSteps[] = {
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

/* The tables a load of their file puts back */
const FileTable g_fileTables_entity_characters_data_flutter_fire_5_data[] = {
    {"DAT/ST1ET.BIN", (void *)&g_dataFlutterFireSteps, sizeof(g_dataFlutterFireSteps)},
    {"DAT/ST54T.BIN", (void *)&g_dataEndingStates, sizeof(g_dataEndingStates)},
    {"DAT/ST54T.BIN", (void *)&g_dataEndingSteps, sizeof(g_dataEndingSteps)},
    {0},
};
