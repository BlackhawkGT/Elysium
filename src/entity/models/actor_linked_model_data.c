#include "collision_shape.h"
#include "state_tables.h"

/* 0x801013FC */
CollisionShape g_actorLinkedModelCollisionShape = { -32, 32, -32, 32, -32, 32 };

/* The tables a load of their file puts back */
const FileTable g_fileTables_entity_models_actor_linked_model_data[] = {
    {"DAT/ST3C01T.BIN", (void *)&g_actorLinkedModelCollisionShape, sizeof(g_actorLinkedModelCollisionShape)},
    {"DAT/ST3CT.BIN", (void *)&g_actorLinkedModelCollisionShape, sizeof(g_actorLinkedModelCollisionShape)},
    {0},
};
