#include "state_tables.h"
#include "flutter_scene_effects.h"
#include "scalar_types.h"

void Flutter_OpeningPart2_Variant0(Actor *self);
void Flutter_OpeningPart2_Variant1(Actor *self, EventScene *scene);

/* 0x800F5F00 */
Handler g_flutterOpeningPart2Variants[] = {
    Flutter_OpeningPart2_Variant0,
    Flutter_OpeningPart2_Variant1,
};

void Flutter_NinoArrival_Init(Actor *self);
void Flutter_NinoArrival_RunVariant(Actor *self);
void Flutter_NinoArrival_SwayDownTrailingSmoke(Actor *self);

/* 0x800EC994 */
ActorDataFunc g_flutterForbiddenIslandFlightStates[] = {
    Flutter_ForbiddenIslandFlight_Init,
    Flutter_ForbiddenIslandFlight_FlyForward,
};

/* 0x800F2650 */
ActorFunc g_flutterNinoArrivalStates[] = {
    Flutter_NinoArrival_Init,
    Flutter_NinoArrival_RunVariant,
};

/* 0x800F2658 */
ActorFunc g_flutterNinoArrivalVariants[] = {
    Flutter_NinoArrival_FlyForward,
    Flutter_NinoArrival_FlyForwardTurning,
    Flutter_NinoArrival_SwayDownTrailingSmoke,
};

/* 0x800ED8A8 */
CollisionShape g_flutterTalkScenesCollisionShape = {
    -768, 768, -952, 960, -800, 792,
};

/* 0x800ED8B4 */
FlutterSceneEffectSpot g_flutterTalkScenesEffectSpots[8] = {
    { 1024, -2224, -12288, 0 }, { 1480, -124, -12288, 0 }, { -1480, -2024, -12288, 0 }, { -1020, 356, -12288, 0 },
    { 32, -3324, -12288, 0 },   { -64, 1024, -12288, 0 },  { 2200, -976, -12288, 0 },   { -2400, -1120, -12288, 0 },
};

/* 0x800ED8F4 */
int16_t g_unusedFlutterTalkScenesEffectSpots[32] = {
    1600, -2840, -12288, 0, 1500, 844, -12288, 0, -1300, -3056, -12288, 0, -1140, 840,  -12288, 0,
    2400, -2840, -12288, 0, 2040, 844, -12288, 0, -1842, -3056, -12288, 0, -2040, 1040, -12288, 0,
};

/* The tables a load of their file puts back */
const FileTable g_fileTables_entity_machines_flutter_nino_arrival_data[] = {
    {"DAT/ST03T.BIN", (void *)&g_flutterOpeningPart2Variants, sizeof(g_flutterOpeningPart2Variants)},
    {"DAT/ST3901T.BIN", (void *)&g_flutterTalkScenesCollisionShape, sizeof(g_flutterTalkScenesCollisionShape)},
    {"DAT/ST3901T.BIN", (void *)&g_flutterTalkScenesEffectSpots, sizeof(g_flutterTalkScenesEffectSpots)},
    {"DAT/ST3901T.BIN", (void *)&g_unusedFlutterTalkScenesEffectSpots, sizeof(g_unusedFlutterTalkScenesEffectSpots)},
    {"DAT/ST39T.BIN", (void *)&g_flutterTalkScenesCollisionShape, sizeof(g_flutterTalkScenesCollisionShape)},
    {"DAT/ST39T.BIN", (void *)&g_flutterTalkScenesEffectSpots, sizeof(g_flutterTalkScenesEffectSpots)},
    {"DAT/ST39T.BIN", (void *)&g_unusedFlutterTalkScenesEffectSpots, sizeof(g_unusedFlutterTalkScenesEffectSpots)},
    {"DAT/ST46T.BIN", (void *)&g_flutterNinoArrivalStates, sizeof(g_flutterNinoArrivalStates)},
    {"DAT/ST46T.BIN", (void *)&g_flutterNinoArrivalVariants, sizeof(g_flutterNinoArrivalVariants)},
    {"DAT/ST49T.BIN", (void *)&g_flutterForbiddenIslandFlightStates, sizeof(g_flutterForbiddenIslandFlightStates)},
    {0},
};
