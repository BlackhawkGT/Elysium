#include "collision_shape.h"
#include "game_functions.h"
#include "scalar_types.h"
#include "scene_objects.h"
#include "state_tables.h"

/* 0x800FB8B4 in DAT/ST36T.BIN */
CollisionShape g_golbeshSprayShotCollisionShape = { -16, 16, -16, 0, -16, 16 };

/* 0x80101810 */
BlitzkriegMissileData *g_blitzkriegMissileData = 0;

/* 0x80101814 */
BlitzkriegMissileData *g_blitzkriegMissileLinkedData = 0;

void BlitzkriegMissile_Init(SceneObject *self);
void BlitzkriegMissile_ExplodeAndRemove(SceneObject *self);
void BlitzkriegMissile_InitWithLinkedModel(SceneObject *self);
void BlitzkriegMissile_RemoveWithModel(SceneObject *self);

/* 0x80101470 in DAT/ST3C01T.BIN */
SceneObjectFunc g_blitzkriegMissileStates[] = {
    BlitzkriegMissile_Init,
    BlitzkriegMissile_UpdateAndCheckWalls,
    BlitzkriegMissile_ExplodeAndRemove,
};

/* 0x8010147C in DAT/ST3C01T.BIN */
SceneObjectFunc g_blitzkriegMissileLinkedModelStates[] = {
    BlitzkriegMissile_InitWithLinkedModel,
    BlitzkriegMissile_UpdateLinkedAndCheckWalls,
    BlitzkriegMissile_RemoveWithModel,
};

/* The tables a load of their file puts back */
const FileTable g_fileTables_entity_effects_blitzkrieg_missile_data[] = {
    {"DAT/ST3C01T.BIN", &g_blitzkriegMissileData, sizeof(g_blitzkriegMissileData)},
    {"DAT/ST3C01T.BIN", &g_blitzkriegMissileLinkedData, sizeof(g_blitzkriegMissileLinkedData)},
    {"DAT/ST3CT.BIN", &g_blitzkriegMissileData, sizeof(g_blitzkriegMissileData)},
    {"DAT/ST3CT.BIN", &g_blitzkriegMissileLinkedData, sizeof(g_blitzkriegMissileLinkedData)},
    {0},
};
