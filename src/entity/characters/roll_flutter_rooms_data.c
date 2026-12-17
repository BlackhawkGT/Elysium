#include "entity_helpers.h"
#include "game_functions.h"
#include "roll_flutter_scenes.h"
#include "state_tables.h"
#include "collision_shape.h"
#include "scalar_types.h"

void Roll_FlutterRooms_Init(Actor *self);

/* JP 0x800EB730; US 0x800EBF44 */
ActorFunc g_rollFlutterRoomsStates[3] = {
    Roll_FlutterRooms_Init,
    DoNothing,
    RemoveActorState,
};

void Roll_OpeningFlutterScene_RunSceneFromAnimation0(Actor *self, EventScene *scene);
void Roll_OpeningFlutterScene_RunSceneFromAnimation6(Actor *self, EventScene *scene);

/* 0x800F5B28 */
ActorSceneFunc g_rollOpeningPart2Variants[] = {
    Roll_OpeningFlutterScene_RunSceneFromAnimation0,
    Roll_OpeningFlutterScene_RunSceneFromAnimation6,
};

/* 0x800EB70C */
CollisionShape g_rollFlutterRoomsCollisionShape = { 0, 0, 0, 0, 0, 0 };

/* 0x800EB718 */
CollisionCylinder g_rollFlutterRoomsExtraCollisionShapes[1] = {
    { 0, 0, 0, 8, -8, 8 },
};

/* 0x800EB724 */
uint8_t g_unusedRollFlutterRoomBytes[12] = {
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
};

/* 0x800F5B30 */
CollisionShape g_rollOpeningFlutterSceneCollisionShape = { -32, 32, -160, 0, -32, 32 };

/* The tables a load of their file puts back */
const FileTable g_fileTables_entity_characters_roll_flutter_rooms_data[] = {
    {"DAT/ST03T.BIN", (void *)&g_rollOpeningFlutterSceneCollisionShape, sizeof(g_rollOpeningFlutterSceneCollisionShape)},
    {"DAT/ST03T.BIN", (void *)&g_rollOpeningPart2Variants, sizeof(g_rollOpeningPart2Variants)},
    {"DAT/ST05T.BIN", (void *)&g_rollFlutterRoomsCollisionShape, sizeof(g_rollFlutterRoomsCollisionShape)},
    {"DAT/ST05T.BIN", (void *)&g_rollFlutterRoomsExtraCollisionShapes, sizeof(g_rollFlutterRoomsExtraCollisionShapes)},
    {"DAT/ST05T.BIN", (void *)&g_rollFlutterRoomsStates, sizeof(g_rollFlutterRoomsStates)},
    {"DAT/ST05T.BIN", (void *)&g_unusedRollFlutterRoomBytes, sizeof(g_unusedRollFlutterRoomBytes)},
    {0},
};
