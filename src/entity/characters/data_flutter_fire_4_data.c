#include "flutter_fire.h"
#include "state_tables.h"
#include "data_flutter_fire.h"
#include "data_nino_arrival.h"
#include "entity_helpers.h"
#include "face_animation.h"
#include "collision_shape.h"
#include "scalar_types.h"

void UpdateData_FlutterScenes_ActOnCues1To4(Actor *self, EventScene *scene);
void UpdateData_FlutterScenes_TurnAndWalkAwayOnCue6(Actor *self, EventScene *scene);
void UpdateData_FlutterScenes_StandStill(Actor *self);

/* 0x800EDB74 in DAT/ST39T.BIN */
Handler g_dataFlutterScenesVariants[3] = {
    UpdateData_FlutterScenes_ActOnCues1To4,
    UpdateData_FlutterScenes_TurnAndWalkAwayOnCue6,
    UpdateData_FlutterScenes_StandStill,
};

void Data_NinoArrival_InitAndWalkIn(Actor *self);

/* 0x800F263C in DAT/ST46T.BIN */
ActorFunc g_dataNinoArrivalStates[] = {
    Data_NinoArrival_InitAndWalkIn,
    Data_NinoArrival_WalkInWithTurn,
};

void Data_FlutterFire_Variant1_Init(Actor *self);
void Data_FlutterFire_Variant1_RunVariantStep(Actor *self);

/* 0x800EF440 in DAT/ST1ET.BIN */
ActorFunc g_dataFlutterFireVariant1States[] = {
    Data_FlutterFire_Variant1_Init,
    Data_FlutterFire_Variant1_RunVariantStep,
    RemoveActorState,
};

/* 0x8010723C */
FaceStep g_glydeFlyingShipDockEyeAnimation0[1] = {
    FACE_SHOW_STOP(1, 3),
};

/* 0x80107240 */
FaceStep g_glydeFlyingShipDockMouthAnimation0[1] = {
    FACE_SHOW_STOP(0, 3),
};

/* 0x80107244 */
FaceStep g_glydeFlyingShipDockMouthAnimation1[8] = {
    FACE_SHOW(2, 3), FACE_SHOW(0, 3), FACE_SHOW(1, 3), FACE_SHOW(0, 3),
    FACE_SHOW(2, 3), FACE_SHOW(1, 3), FACE_SHOW(2, 3), FACE_SHOW_LOOP(0, 3),
};

/* 0x80107264 */
FaceStep g_glydeFlyingShipDockEyeAnimation1[2] = {
    FACE_SHOW(2, 3),
    FACE_SHOW_STOP(3, 3),
};

/* 0x8010726C */
FaceStep g_glydeFlyingShipDockMouthAnimation2[8] = {
    FACE_SHOW(5, 3), FACE_SHOW(3, 3), FACE_SHOW(4, 3), FACE_SHOW(3, 3),
    FACE_SHOW(5, 3), FACE_SHOW(4, 3), FACE_SHOW(5, 3), FACE_SHOW_LOOP(3, 3),
};

/* 0x8010728C */
FaceAnimation g_glydeFlyingShipDockEyeAnimations[2] = {
    g_glydeFlyingShipDockEyeAnimation0,
    g_glydeFlyingShipDockEyeAnimation1,
};

/* 0x80107294 */
FaceAnimation g_glydeFlyingShipDockMouthAnimations[3] = {
    g_glydeFlyingShipDockMouthAnimation0,
    g_glydeFlyingShipDockMouthAnimation1,
    g_glydeFlyingShipDockMouthAnimation2,
};

/* 0x800EDB80 */
CollisionShape g_dataFlutterScenesCollisionShape = { -32, 32, -160, 0, -32, 32 };

/* 0x800EF434 */
CollisionShape g_dataFlutterFireCollisionShape = {
    -32, 32, -64, 0, -32, 32,
};

/* 0x800F0E60 */
DataFlutterFireData *g_dataFlutterFireData = 0;

/* 0x800F0E64 */
FlutterFireState *g_dataFireStatus = 0;

/* 0x800F0E68 */
uint8_t *g_dataFlutterFireVariant1Data = 0;

/* 0x800F2068 */
FaceCue g_dataEndingMotionCues[4] = {
    { 655, 1, 0 },
    { 685, 2, 0 },
    { 850, 0, 0 },
    { FACE_CUES_END, 0, 0 },
};

/* 0x800F209C */
ShortVector g_dataEndingDestination = { 3, 0, -928 };

/* 0x800F20A2 */
int16_t g_dataEndingDestinationY = 0;

/* 0x800F2014 */
CollisionShape g_dataEndingCollisionShape = { 0, 0, 0, 0, 0, 0 };

/* 0x800F2020 */
CollisionCylinder g_dataEndingExtraCollisionShapes[1] = {
    { 0, 0, 0, 0, 0, 0 },
};

/* The tables a load of their file puts back */
const FileTable g_fileTables_entity_characters_data_flutter_fire_4_data[] = {
    {"DAT/ST1703T.BIN", (void *)&g_glydeFlyingShipDockEyeAnimation0, sizeof(g_glydeFlyingShipDockEyeAnimation0)},
    {"DAT/ST1703T.BIN", (void *)&g_glydeFlyingShipDockEyeAnimation1, sizeof(g_glydeFlyingShipDockEyeAnimation1)},
    {"DAT/ST1703T.BIN", (void *)&g_glydeFlyingShipDockEyeAnimations, sizeof(g_glydeFlyingShipDockEyeAnimations)},
    {"DAT/ST1703T.BIN", (void *)&g_glydeFlyingShipDockMouthAnimation0, sizeof(g_glydeFlyingShipDockMouthAnimation0)},
    {"DAT/ST1703T.BIN", (void *)&g_glydeFlyingShipDockMouthAnimation1, sizeof(g_glydeFlyingShipDockMouthAnimation1)},
    {"DAT/ST1703T.BIN", (void *)&g_glydeFlyingShipDockMouthAnimation2, sizeof(g_glydeFlyingShipDockMouthAnimation2)},
    {"DAT/ST1703T.BIN", (void *)&g_glydeFlyingShipDockMouthAnimations, sizeof(g_glydeFlyingShipDockMouthAnimations)},
    {"DAT/ST1704T.BIN", (void *)&g_glydeFlyingShipDockEyeAnimation0, sizeof(g_glydeFlyingShipDockEyeAnimation0)},
    {"DAT/ST1704T.BIN", (void *)&g_glydeFlyingShipDockEyeAnimation1, sizeof(g_glydeFlyingShipDockEyeAnimation1)},
    {"DAT/ST1704T.BIN", (void *)&g_glydeFlyingShipDockEyeAnimations, sizeof(g_glydeFlyingShipDockEyeAnimations)},
    {"DAT/ST1704T.BIN", (void *)&g_glydeFlyingShipDockMouthAnimation0, sizeof(g_glydeFlyingShipDockMouthAnimation0)},
    {"DAT/ST1704T.BIN", (void *)&g_glydeFlyingShipDockMouthAnimation1, sizeof(g_glydeFlyingShipDockMouthAnimation1)},
    {"DAT/ST1704T.BIN", (void *)&g_glydeFlyingShipDockMouthAnimation2, sizeof(g_glydeFlyingShipDockMouthAnimation2)},
    {"DAT/ST1704T.BIN", (void *)&g_glydeFlyingShipDockMouthAnimations, sizeof(g_glydeFlyingShipDockMouthAnimations)},
    {"DAT/ST1706T.BIN", (void *)&g_glydeFlyingShipDockEyeAnimation0, sizeof(g_glydeFlyingShipDockEyeAnimation0)},
    {"DAT/ST1706T.BIN", (void *)&g_glydeFlyingShipDockEyeAnimation1, sizeof(g_glydeFlyingShipDockEyeAnimation1)},
    {"DAT/ST1706T.BIN", (void *)&g_glydeFlyingShipDockEyeAnimations, sizeof(g_glydeFlyingShipDockEyeAnimations)},
    {"DAT/ST1706T.BIN", (void *)&g_glydeFlyingShipDockMouthAnimation0, sizeof(g_glydeFlyingShipDockMouthAnimation0)},
    {"DAT/ST1706T.BIN", (void *)&g_glydeFlyingShipDockMouthAnimation1, sizeof(g_glydeFlyingShipDockMouthAnimation1)},
    {"DAT/ST1706T.BIN", (void *)&g_glydeFlyingShipDockMouthAnimation2, sizeof(g_glydeFlyingShipDockMouthAnimation2)},
    {"DAT/ST1706T.BIN", (void *)&g_glydeFlyingShipDockMouthAnimations, sizeof(g_glydeFlyingShipDockMouthAnimations)},
    {"DAT/ST17T.BIN", (void *)&g_glydeFlyingShipDockEyeAnimation0, sizeof(g_glydeFlyingShipDockEyeAnimation0)},
    {"DAT/ST17T.BIN", (void *)&g_glydeFlyingShipDockEyeAnimation1, sizeof(g_glydeFlyingShipDockEyeAnimation1)},
    {"DAT/ST17T.BIN", (void *)&g_glydeFlyingShipDockEyeAnimations, sizeof(g_glydeFlyingShipDockEyeAnimations)},
    {"DAT/ST17T.BIN", (void *)&g_glydeFlyingShipDockMouthAnimation0, sizeof(g_glydeFlyingShipDockMouthAnimation0)},
    {"DAT/ST17T.BIN", (void *)&g_glydeFlyingShipDockMouthAnimation1, sizeof(g_glydeFlyingShipDockMouthAnimation1)},
    {"DAT/ST17T.BIN", (void *)&g_glydeFlyingShipDockMouthAnimation2, sizeof(g_glydeFlyingShipDockMouthAnimation2)},
    {"DAT/ST17T.BIN", (void *)&g_glydeFlyingShipDockMouthAnimations, sizeof(g_glydeFlyingShipDockMouthAnimations)},
    {"DAT/ST1ET.BIN", (void *)&g_dataFireStatus, sizeof(g_dataFireStatus)},
    {"DAT/ST1ET.BIN", (void *)&g_dataFlutterFireCollisionShape, sizeof(g_dataFlutterFireCollisionShape)},
    {"DAT/ST1ET.BIN", (void *)&g_dataFlutterFireData, sizeof(g_dataFlutterFireData)},
    {"DAT/ST1ET.BIN", (void *)&g_dataFlutterFireVariant1Data, sizeof(g_dataFlutterFireVariant1Data)},
    {"DAT/ST1ET.BIN", (void *)&g_dataFlutterFireVariant1States, sizeof(g_dataFlutterFireVariant1States)},
    {"DAT/ST3901T.BIN", (void *)&g_dataFlutterScenesCollisionShape, sizeof(g_dataFlutterScenesCollisionShape)},
    {"DAT/ST3901T.BIN", (void *)&g_dataFlutterScenesVariants, sizeof(g_dataFlutterScenesVariants)},
    {"DAT/ST39T.BIN", (void *)&g_dataFlutterScenesCollisionShape, sizeof(g_dataFlutterScenesCollisionShape)},
    {"DAT/ST39T.BIN", (void *)&g_dataFlutterScenesVariants, sizeof(g_dataFlutterScenesVariants)},
    {"DAT/ST46T.BIN", (void *)&g_dataNinoArrivalStates, sizeof(g_dataNinoArrivalStates)},
    {"DAT/ST54T.BIN", (void *)&g_dataEndingCollisionShape, sizeof(g_dataEndingCollisionShape)},
    {"DAT/ST54T.BIN", (void *)&g_dataEndingDestination, sizeof(g_dataEndingDestination)},
    {"DAT/ST54T.BIN", (void *)&g_dataEndingDestinationY, sizeof(g_dataEndingDestinationY)},
    {"DAT/ST54T.BIN", (void *)&g_dataEndingExtraCollisionShapes, sizeof(g_dataEndingExtraCollisionShapes)},
    {"DAT/ST54T.BIN", (void *)&g_dataEndingMotionCues, sizeof(g_dataEndingMotionCues)},
    {0},
};
