#include "callback_adapters.h"
#include "collision_shape.h"
#include "data_nino_arrival.h"
#include "entity_helpers.h"
#include "face_animation.h"
#include "scene_entity_functions.h"
#include "state_tables.h"

void UpdateData_FlutterScenes_ActOnCues1To4(Actor *self, EventScene *scene);
void UpdateData_FlutterScenes_TurnAndWalkAwayOnCue6(Actor *self, EventScene *scene);
void UpdateData_FlutterScenes_StandStill(Actor *self);
void Data_NinoArrival_InitAndWalkIn(Actor *self);
void Data_FlutterFire_Variant1_Init(Actor *self);
void Data_FlutterFire_Variant1_RunVariantStep(Actor *self);

/* 0x800EDB74 in DAT/ST39T.BIN */
Handler g_dataFlutterScenesVariants[3] = {
    UpdateData_FlutterScenes_ActOnCues1To4,
    UpdateData_FlutterScenes_TurnAndWalkAwayOnCue6,
    UpdateData_FlutterScenes_StandStill,
};

/* 0x800F263C in DAT/ST46T.BIN */
ActorFunc g_dataNinoArrivalStates[] = {
    Data_NinoArrival_InitAndWalkIn,
    Data_NinoArrival_WalkInWithTurn,
};

/* 0x800EF440 in DAT/ST1ET.BIN */
ActorFunc g_dataFlutterFireVariant1States[] = {
    Data_FlutterFire_Variant1_Init,
    Data_FlutterFire_Variant1_RunVariantStep,
    RemoveActorState,
};

/* 0x800EDB80 */
CollisionShape g_dataFlutterScenesCollisionShape = { -32, 32, -160, 0, -32, 32 };

/* 0x800EF434 */
CollisionShape g_dataFlutterFireCollisionShape = {
    -32, 32, -64, 0, -32, 32,
};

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

/* 0x800F2014 */
CollisionShape g_dataEndingCollisionShape = { 0, 0, 0, 0, 0, 0 };

void Data_Ending_RunInCircle(Actor *self);
void Data_Ending_StartAnimation2(Actor *self);
void Data_Ending_HoldAnimation2ThenPlay3(Actor *self);
void Data_Ending_StartAnimation4(Actor *self);
void Data_Ending_StartAnimation5(Actor *self);
void Data_Ending_WalkToDestination(Actor *self);
void Data_Ending_Init(Actor *self, void *scene);
void Data_Ending_RunStep(struct Actor *self, void *scene);

/* 0x800F2084 */
Handler g_dataEndingSteps[] = {
    Data_Ending_RunInCircle,     Data_Ending_StartAnimation2, Data_Ending_HoldAnimation2ThenPlay3,
    Data_Ending_StartAnimation4, Data_Ending_StartAnimation5, Data_Ending_WalkToDestination,
};

/* 0x800F2078 */
ActorDataFunc g_dataEndingStates[3] = {
    Data_Ending_Init,
    Data_Ending_RunStep,
    RemoveActorState,
};

/* 0x800EDB8C */
FaceStep g_dataFlutterScenesFace0[1] = {
    FACE_SHOW_STOP(0, 1),
};

/* 0x800EDB90 */
FaceStep g_dataFlutterScenesFace1[1] = {
    FACE_SHOW_STOP(1, 1),
};

/* 0x800EDB94 */
FaceStep g_dataFlutterScenesFace2[4] = {
    FACE_SHOW(1, 1),
    FACE_SHOW(2, 1),
    FACE_SHOW(3, 1),
    FACE_SHOW_LOOP(2, 1),
};

/* 0x800EDBA4 */
FaceAnimation g_dataFlutterScenesMotionScript[3] = {
    /* 0 */ g_dataFlutterScenesFace0,
    /* 1 */ g_dataFlutterScenesFace1,
    /* 2 */ g_dataFlutterScenesFace2,
};

/* 0x800F202C */
FaceStep g_dataEndingEyeAnimation0[] = {
    FACE_SHOW_STOP(0, 1),
};

/* 0x800F2030 */
FaceStep g_dataEndingEyeAnimation1[] = {
    FACE_SHOW(3, 3),
    FACE_SHOW(4, 3),
    FACE_SHOW_STOP(0, 3),
};

/* 0x800F203C */
FaceStep g_dataEndingEyeAnimation2[] = {
    FACE_SHOW(2, 3), FACE_SHOW(0, 3), FACE_SHOW(1, 3), FACE_SHOW(0, 3),
    FACE_SHOW(2, 3), FACE_SHOW(1, 3), FACE_SHOW(2, 3), FACE_SHOW_LOOP(0, 3),
};

/* 0x800F205C */
FaceAnimation g_dataEndingEyeAnimations[] = {
    /* 0 */ g_dataEndingEyeAnimation0,
    /* 1 */ g_dataEndingEyeAnimation1,
    /* 2 */ g_dataEndingEyeAnimation2,
};

/* The tables a load of their file puts back */
const FileTable g_fileTables_entity_characters_data_flutter_scenes_data[] = {
    {"DAT/ST1ET.BIN", &g_dataFlutterFireVariant1Data, sizeof(g_dataFlutterFireVariant1Data)},
    {0},
};
