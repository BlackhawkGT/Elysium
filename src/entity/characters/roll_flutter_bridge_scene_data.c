#include "roll_bridge_scenes.h"
#include "state_tables.h"
#include "collision_shape.h"

void Roll_GrampsShipScene_Variant0(Actor *self, EventScene *scene);

/* 0x800F55E8 */
ActorSceneFunc g_rollGrampsShipSceneVariants[] = {
    Roll_GrampsShipScene_Variant0,
};

/* 0x800ED93C */
CollisionShape g_rollFlutterBridgeSceneCollisionShape = { -32, 32, -160, 0, -32, 32 };

/* 0x800F55EC */
CollisionShape g_rollGrampsShipSceneCollisionShape = { -32, 32, -160, 0, -32, 32 };

/* The tables a load of their file puts back */
const FileTable g_fileTables_entity_characters_roll_flutter_bridge_scene_data[] = {
    {"DAT/ST3901T.BIN", (void *)&g_rollFlutterBridgeSceneCollisionShape, sizeof(g_rollFlutterBridgeSceneCollisionShape)},
    {"DAT/ST39T.BIN", (void *)&g_rollFlutterBridgeSceneCollisionShape, sizeof(g_rollFlutterBridgeSceneCollisionShape)},
    {"DAT/ST3AT.BIN", (void *)&g_rollGrampsShipSceneCollisionShape, sizeof(g_rollGrampsShipSceneCollisionShape)},
    {"DAT/ST3AT.BIN", (void *)&g_rollGrampsShipSceneVariants, sizeof(g_rollGrampsShipSceneVariants)},
    {0},
};
