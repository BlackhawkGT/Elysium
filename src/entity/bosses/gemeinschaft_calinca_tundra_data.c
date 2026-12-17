#include "entity_helpers.h"
#include "gemeinschaft_janfoden.h"
#include "state_tables.h"
#include "scalar_types.h"
#include "collision_shape.h"

void Gemeinschaft_CalincaTundra_Init(Actor *self);
void Gemeinschaft_CalincaTundra_SpawnGlydeCar(Actor *self);
void Gemeinschaft_CalincaTundra_PushGlydeCarAhead(Actor *self);
void Gemeinschaft_CalincaTundra_AdvanceAndLaunchFromHatch(Actor *self);
void Gemeinschaft_CalincaTundra_AdvanceAndSendServbots(Actor *self);
void Gemeinschaft_CalincaTundra_DriveAndSpawnServbots(Actor *self);

/* 0x800FD654 in DAT/ST0E01T.BIN */
ActorFunc g_gemeinschaftCalincaTundraStates[] = {
    Gemeinschaft_CalincaTundra_Init,
    Gemeinschaft_CalincaTundra_RunStep,
    RemoveActorState,
};

/* 0x800FD660 in DAT/ST0E01T.BIN */
ActorFunc g_gemeinschaftCalincaTundraSteps[] = {
    Gemeinschaft_CalincaTundra_SpawnGlydeCar,
    Gemeinschaft_CalincaTundra_PushGlydeCarAhead,
    Gemeinschaft_CalincaTundra_AdvanceAndLaunchFromHatch,
    Gemeinschaft_CalincaTundra_AdvanceAndSendServbots,
    Gemeinschaft_CalincaTundra_DriveAndSpawnServbots,
    Gemeinschaft_CalincaTundra_SmokeAndStartDefeatTalk,
};

void Gemeinschaft_TrainScenes_Init(Actor *self, void *data, EventScene *scene);
void Gemeinschaft_TrainScenes_RunAction(Actor *self, void *data, EventScene *scene);

/* 0x800EEC44 */
ActorDataSceneFunc g_gemeinschaftTrainScenesStates[] = {
    Gemeinschaft_TrainScenes_Init,
    Gemeinschaft_TrainScenes_RunAction,
};

void Gemeinschaft_TrainScenes_DoNothing(Actor *self, void *data, EventScene *scene);
void Gemeinschaft_TrainScenes_DoNothing2(Actor *self, void *data, EventScene *scene);
void Gemeinschaft_TrainScenes_DoNothing3(Actor *self, void *data, EventScene *scene);
void Gemeinschaft_TrainScenes_DoNothing4(Actor *self, void *data, EventScene *scene);
void Gemeinschaft_TrainScenes_DoNothing5(Actor *self, void *data, EventScene *scene);
void Gemeinschaft_TrainScenes_DoNothing6(Actor *self, void *data, EventScene *scene);

/* 0x800EEC4C */
ActorDataSceneFunc g_gemeinschaftTrainScenesActions[] = {
    Gemeinschaft_TrainScenes_DoNothing,
    Gemeinschaft_TrainScenes_DoNothing2,
    Gemeinschaft_TrainScenes_DoNothing3,
    Gemeinschaft_TrainScenes_DoNothing4,
    Gemeinschaft_TrainScenes_DoNothing5,
    Gemeinschaft_TrainScenes_DoNothing6,
    0,
    0,
    0,
};

/* 0x800EEC38 */
CollisionShape g_gemeinschaftTrainScenesCollisionShape = { -32, 32, -192, 0, -32, 32 };

/* 0x80101270 */
uint32_t g_servbotMoleVoices[8] = {
    0, 1, 2, 0, 1, 2, 0, 1,
};

/* The tables a load of their file puts back */
const FileTable g_fileTables_entity_bosses_gemeinschaft_calinca_tundra_data[] = {
    {"DAT/ST0E01T.BIN", (void *)&g_gemeinschaftCalincaTundraStates, sizeof(g_gemeinschaftCalincaTundraStates)},
    {"DAT/ST0E01T.BIN", (void *)&g_gemeinschaftCalincaTundraSteps, sizeof(g_gemeinschaftCalincaTundraSteps)},
    {"DAT/ST0E02T.BIN", (void *)&g_gemeinschaftCalincaTundraStates, sizeof(g_gemeinschaftCalincaTundraStates)},
    {"DAT/ST0E02T.BIN", (void *)&g_gemeinschaftCalincaTundraSteps, sizeof(g_gemeinschaftCalincaTundraSteps)},
    {"DAT/ST0ET.BIN", (void *)&g_gemeinschaftCalincaTundraStates, sizeof(g_gemeinschaftCalincaTundraStates)},
    {"DAT/ST0ET.BIN", (void *)&g_gemeinschaftCalincaTundraSteps, sizeof(g_gemeinschaftCalincaTundraSteps)},
    {"DAT/ST3C01T.BIN", (void *)&g_servbotMoleVoices, sizeof(g_servbotMoleVoices)},
    {"DAT/ST3CT.BIN", (void *)&g_servbotMoleVoices, sizeof(g_servbotMoleVoices)},
    {"DAT/ST5301T.BIN", (void *)&g_gemeinschaftTrainScenesActions, sizeof(g_gemeinschaftTrainScenesActions)},
    {"DAT/ST5301T.BIN", (void *)&g_gemeinschaftTrainScenesCollisionShape, sizeof(g_gemeinschaftTrainScenesCollisionShape)},
    {"DAT/ST5301T.BIN", (void *)&g_gemeinschaftTrainScenesStates, sizeof(g_gemeinschaftTrainScenesStates)},
    {"DAT/ST5302T.BIN", (void *)&g_gemeinschaftTrainScenesActions, sizeof(g_gemeinschaftTrainScenesActions)},
    {"DAT/ST5302T.BIN", (void *)&g_gemeinschaftTrainScenesCollisionShape, sizeof(g_gemeinschaftTrainScenesCollisionShape)},
    {"DAT/ST5302T.BIN", (void *)&g_gemeinschaftTrainScenesStates, sizeof(g_gemeinschaftTrainScenesStates)},
    {"DAT/ST53T.BIN", (void *)&g_gemeinschaftTrainScenesActions, sizeof(g_gemeinschaftTrainScenesActions)},
    {"DAT/ST53T.BIN", (void *)&g_gemeinschaftTrainScenesCollisionShape, sizeof(g_gemeinschaftTrainScenesCollisionShape)},
    {"DAT/ST53T.BIN", (void *)&g_gemeinschaftTrainScenesStates, sizeof(g_gemeinschaftTrainScenesStates)},
    {0},
};
