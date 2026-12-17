#include "scalar_types.h"
#include "state_tables.h"
#include "collision_shape.h"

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

/* The tables a load of their file puts back */
const FileTable g_fileTables_entity_bosses_gemeinschaft_glyde_car_calinca_tundra_2_data[] = {
    {"DAT/ST0E01T.BIN", (void *)&g_glydeCarBirdbotSpots, sizeof(g_glydeCarBirdbotSpots)},
    {"DAT/ST0E01T.BIN", (void *)&g_glydeCarCoreBlastSounds, sizeof(g_glydeCarCoreBlastSounds)},
    {"DAT/ST0E01T.BIN", (void *)&g_glydeCarHurtVoices, sizeof(g_glydeCarHurtVoices)},
    {"DAT/ST0E02T.BIN", (void *)&g_glydeCarBirdbotSpots, sizeof(g_glydeCarBirdbotSpots)},
    {"DAT/ST0E02T.BIN", (void *)&g_glydeCarCoreBlastSounds, sizeof(g_glydeCarCoreBlastSounds)},
    {"DAT/ST0E02T.BIN", (void *)&g_glydeCarHurtVoices, sizeof(g_glydeCarHurtVoices)},
    {"DAT/ST0ET.BIN", (void *)&g_glydeCarBirdbotSpots, sizeof(g_glydeCarBirdbotSpots)},
    {"DAT/ST0ET.BIN", (void *)&g_glydeCarCoreBlastSounds, sizeof(g_glydeCarCoreBlastSounds)},
    {"DAT/ST0ET.BIN", (void *)&g_glydeCarHurtVoices, sizeof(g_glydeCarHurtVoices)},
    {"DAT/ST5301T.BIN", (void *)&g_gemeinschaftGlydeCarTrainScenesActions, sizeof(g_gemeinschaftGlydeCarTrainScenesActions)},
    {"DAT/ST5301T.BIN", (void *)&g_gemeinschaftGlydeCarTrainScenesCollisionShape, sizeof(g_gemeinschaftGlydeCarTrainScenesCollisionShape)},
    {"DAT/ST5301T.BIN", (void *)&g_gemeinschaftGlydeCarTrainScenesStates, sizeof(g_gemeinschaftGlydeCarTrainScenesStates)},
    {"DAT/ST5302T.BIN", (void *)&g_gemeinschaftGlydeCarTrainScenesActions, sizeof(g_gemeinschaftGlydeCarTrainScenesActions)},
    {"DAT/ST5302T.BIN", (void *)&g_gemeinschaftGlydeCarTrainScenesCollisionShape, sizeof(g_gemeinschaftGlydeCarTrainScenesCollisionShape)},
    {"DAT/ST5302T.BIN", (void *)&g_gemeinschaftGlydeCarTrainScenesStates, sizeof(g_gemeinschaftGlydeCarTrainScenesStates)},
    {"DAT/ST53T.BIN", (void *)&g_gemeinschaftGlydeCarTrainScenesActions, sizeof(g_gemeinschaftGlydeCarTrainScenesActions)},
    {"DAT/ST53T.BIN", (void *)&g_gemeinschaftGlydeCarTrainScenesCollisionShape, sizeof(g_gemeinschaftGlydeCarTrainScenesCollisionShape)},
    {"DAT/ST53T.BIN", (void *)&g_gemeinschaftGlydeCarTrainScenesStates, sizeof(g_gemeinschaftGlydeCarTrainScenesStates)},
    {0},
};
