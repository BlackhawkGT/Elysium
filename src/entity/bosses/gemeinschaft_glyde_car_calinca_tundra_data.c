#include "collision_shape.h"
#include "entity_helpers.h"
#include "glyde_car_steps.h"
#include "scalar_types.h"
#include "state_tables.h"

void GemeinschaftGlydeCar_CalincaTundra_Init(Actor *self);
void GemeinschaftGlydeCar_CalincaTundra_RunStep(Actor *self);

/* 0x800FD6C8 in DAT/ST0E01T.BIN */
ActorFunc g_gemeinschaftGlydeCarCalincaTundraStates[] = {
    GemeinschaftGlydeCar_CalincaTundra_Init,
    GemeinschaftGlydeCar_CalincaTundra_RunStep,
    RemoveActorState,
};

void GemeinschaftGlydeCar_TrainScenes_Init(Actor *self, void *data, EventScene *scene);
void GemeinschaftGlydeCar_TrainScenes_RunAction(Actor *self, void *data, EventScene *scene);

/* 0x800EEC7C */
ActorDataSceneFunc g_gemeinschaftGlydeCarTrainScenesStates[] = {
    GemeinschaftGlydeCar_TrainScenes_Init,
    GemeinschaftGlydeCar_TrainScenes_RunAction,
};

void GemeinschaftGlydeCar_TrainScenes_DoNothing(Actor *self, void *data, EventScene *scene);
void GemeinschaftGlydeCar_TrainScenes_DoNothing2(Actor *self, void *data, EventScene *scene);
void GemeinschaftGlydeCar_TrainScenes_DoNothing3(Actor *self, void *data, EventScene *scene);
void GemeinschaftGlydeCar_TrainScenes_DoNothing4(Actor *self, void *data, EventScene *scene);
void GemeinschaftGlydeCar_TrainScenes_DoNothing5(Actor *self, void *data, EventScene *scene);
void GemeinschaftGlydeCar_TrainScenes_DoNothing6(Actor *self, void *data, EventScene *scene);

/* 0x800EEC84 */
ActorDataSceneFunc g_gemeinschaftGlydeCarTrainScenesActions[] = {
    GemeinschaftGlydeCar_TrainScenes_DoNothing,
    GemeinschaftGlydeCar_TrainScenes_DoNothing2,
    GemeinschaftGlydeCar_TrainScenes_DoNothing3,
    GemeinschaftGlydeCar_TrainScenes_DoNothing4,
    GemeinschaftGlydeCar_TrainScenes_DoNothing5,
    GemeinschaftGlydeCar_TrainScenes_DoNothing6,
    0,
    0,
    0,
};

/* 0x800EEC70 */
CollisionShape g_gemeinschaftGlydeCarTrainScenesCollisionShape = { -32, 32, -192, 0, -32, 32 };

/* 0x800FD70C */
int g_glydeCarHurtVoices[8] = {
    0x26b, 0x26c, 0x26d, 0x26e, 0x26f, 0x270, 0x26e, 0x26f,
};

/* 0x800FD73C */
int16_t g_glydeCarBirdbotSpots[8] = {
    192, 176, -192, 176, 0, 176, 192, 176,
};

/* 0x800FD754 */
int g_glydeCarCoreBlastSounds[4] = {
    0x275,
    0x276,
    0x277,
    0x277,
};

/* 0x800FDC84 */
uint32_t g_glydeCarVoiceRoll = 0;

void GemeinschaftGlydeCar_CalincaTundra_WaitForBattleStart(Actor *self);
void GemeinschaftGlydeCar_CalincaTundra_LobShellVolleys(Actor *self);
void GemeinschaftGlydeCar_CalincaTundra_FireCannonAndLobShells(Actor *self);
void GemeinschaftGlydeCar_CalincaTundra_StartTalkAfterDelay(Actor *self);

/* 0x800FD6D4 in DAT/ST0E01T.BIN */
ActorFunc g_gemeinschaftGlydeCarCalincaTundraSteps[] = {
    GemeinschaftGlydeCar_CalincaTundra_WaitForBattleStart,
    GemeinschaftGlydeCar_CalincaTundra_LobShellVolleys,
    GemeinschaftGlydeCar_CalincaTundra_FireCannonAndLobShells,
    GemeinschaftGlydeCar_CalincaTundra_StartTalkAfterDelay,
};

/* 0x800FD6E4 in DAT/ST0E01T.BIN */
int16_t g_unusedGlydeCarDebrisTables[20] = {
    192, 176, -192, 176, 0, 176, 192, 176, 0, 1536, 1024, 512, 768, 352, 832, 256, 896, 224, 928, 400,
};

/* 0x800FDC7C */
uint16_t g_glydeCarUnusedValueA = 0;

/* 0x800FDC7E */
uint16_t g_glydeCarUnusedValueB = 0;

/* 0x800FDC80 */
uint16_t g_glydeCarDebugCounter = 0;

/* 0x800FDC82 - unused bytes */
uint16_t g_glydeCarDebugCounterPadding = 0;

/* The tables a load of their file puts back */
const FileTable g_fileTables_entity_bosses_gemeinschaft_glyde_car_calinca_tundra_data[] = {
    {"DAT/ST0E01T.BIN", &g_glydeCarDebugCounter, sizeof(g_glydeCarDebugCounter)},
    {"DAT/ST0E01T.BIN", &g_glydeCarUnusedValueA, sizeof(g_glydeCarUnusedValueA)},
    {"DAT/ST0E01T.BIN", &g_glydeCarUnusedValueB, sizeof(g_glydeCarUnusedValueB)},
    {"DAT/ST0E01T.BIN", &g_glydeCarVoiceRoll, sizeof(g_glydeCarVoiceRoll)},
    {"DAT/ST0E02T.BIN", &g_glydeCarDebugCounter, sizeof(g_glydeCarDebugCounter)},
    {"DAT/ST0E02T.BIN", &g_glydeCarUnusedValueA, sizeof(g_glydeCarUnusedValueA)},
    {"DAT/ST0E02T.BIN", &g_glydeCarUnusedValueB, sizeof(g_glydeCarUnusedValueB)},
    {"DAT/ST0E02T.BIN", &g_glydeCarVoiceRoll, sizeof(g_glydeCarVoiceRoll)},
    {"DAT/ST0ET.BIN", &g_glydeCarDebugCounter, sizeof(g_glydeCarDebugCounter)},
    {"DAT/ST0ET.BIN", &g_glydeCarUnusedValueA, sizeof(g_glydeCarUnusedValueA)},
    {"DAT/ST0ET.BIN", &g_glydeCarUnusedValueB, sizeof(g_glydeCarUnusedValueB)},
    {"DAT/ST0ET.BIN", &g_glydeCarVoiceRoll, sizeof(g_glydeCarVoiceRoll)},
    {0},
};
