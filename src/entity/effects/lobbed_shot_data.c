#include "handler_tables.h"
#include "state_tables.h"
#include "collision_shape.h"
#include "lobbed_shot.h"
#include "scalar_types.h"

void LobbedShot_Init(SceneObject *self);
void LobbedShot_FlyAndHit(SceneObject *self);

/* 0x801012B4 in DAT/ST0FT.BIN */
SceneObjectFunc g_lobbedShotStates[] = {
    LobbedShot_Init,
    LobbedShot_FlyAndHit,
};

/* 0x80101284 in DAT/ST0FT.BIN */
CollisionShape g_lobbedShotCollisionShape = { -16, 16, -16, 0, -16, 16 };

/* 0x80101290 in DAT/ST0FT.BIN */
TextureCorner g_lobbedShotTextureCorners[3] = {
    { 0, 96 },
    { 0, 128 },
    { 0, 160 },
};

/* 0x8010129C in DAT/ST0FT.BIN */
uint32_t g_lobbedShotPalettes[3] = {
    0x7C91,
    0x7C90,
    0x7C92,
};

/* 0x801012A8 in DAT/ST0FT.BIN */
uint32_t g_lobbedShotTexturePages[3] = {
    0x2F,
    0x2F,
    0x2E,
};

/* The tables a load of their file puts back */
const FileTable g_fileTables_entity_effects_lobbed_shot_data[] = {
    {"DAT/ST0FT.BIN", (void *)&g_lobbedShotCollisionShape, sizeof(g_lobbedShotCollisionShape)},
    {"DAT/ST0FT.BIN", (void *)&g_lobbedShotPalettes, sizeof(g_lobbedShotPalettes)},
    {"DAT/ST0FT.BIN", (void *)&g_lobbedShotStates, sizeof(g_lobbedShotStates)},
    {"DAT/ST0FT.BIN", (void *)&g_lobbedShotTextureCorners, sizeof(g_lobbedShotTextureCorners)},
    {"DAT/ST0FT.BIN", (void *)&g_lobbedShotTexturePages, sizeof(g_lobbedShotTexturePages)},
    {"DAT/ST14T.BIN", (void *)&g_lobbedShotCollisionShape, sizeof(g_lobbedShotCollisionShape)},
    {"DAT/ST14T.BIN", (void *)&g_lobbedShotPalettes, sizeof(g_lobbedShotPalettes)},
    {"DAT/ST14T.BIN", (void *)&g_lobbedShotStates, sizeof(g_lobbedShotStates)},
    {"DAT/ST14T.BIN", (void *)&g_lobbedShotTextureCorners, sizeof(g_lobbedShotTextureCorners)},
    {"DAT/ST14T.BIN", (void *)&g_lobbedShotTexturePages, sizeof(g_lobbedShotTexturePages)},
    {"DAT/ST1F01T.BIN", (void *)&g_lobbedShotCollisionShape, sizeof(g_lobbedShotCollisionShape)},
    {"DAT/ST1F01T.BIN", (void *)&g_lobbedShotPalettes, sizeof(g_lobbedShotPalettes)},
    {"DAT/ST1F01T.BIN", (void *)&g_lobbedShotStates, sizeof(g_lobbedShotStates)},
    {"DAT/ST1F01T.BIN", (void *)&g_lobbedShotTextureCorners, sizeof(g_lobbedShotTextureCorners)},
    {"DAT/ST1F01T.BIN", (void *)&g_lobbedShotTexturePages, sizeof(g_lobbedShotTexturePages)},
    {"DAT/ST1F02T.BIN", (void *)&g_lobbedShotCollisionShape, sizeof(g_lobbedShotCollisionShape)},
    {"DAT/ST1F02T.BIN", (void *)&g_lobbedShotPalettes, sizeof(g_lobbedShotPalettes)},
    {"DAT/ST1F02T.BIN", (void *)&g_lobbedShotStates, sizeof(g_lobbedShotStates)},
    {"DAT/ST1F02T.BIN", (void *)&g_lobbedShotTextureCorners, sizeof(g_lobbedShotTextureCorners)},
    {"DAT/ST1F02T.BIN", (void *)&g_lobbedShotTexturePages, sizeof(g_lobbedShotTexturePages)},
    {"DAT/ST1FT.BIN", (void *)&g_lobbedShotCollisionShape, sizeof(g_lobbedShotCollisionShape)},
    {"DAT/ST1FT.BIN", (void *)&g_lobbedShotPalettes, sizeof(g_lobbedShotPalettes)},
    {"DAT/ST1FT.BIN", (void *)&g_lobbedShotStates, sizeof(g_lobbedShotStates)},
    {"DAT/ST1FT.BIN", (void *)&g_lobbedShotTextureCorners, sizeof(g_lobbedShotTextureCorners)},
    {"DAT/ST1FT.BIN", (void *)&g_lobbedShotTexturePages, sizeof(g_lobbedShotTexturePages)},
    {"DAT/ST2502T.BIN", (void *)&g_lobbedShotCollisionShape, sizeof(g_lobbedShotCollisionShape)},
    {"DAT/ST2502T.BIN", (void *)&g_lobbedShotPalettes, sizeof(g_lobbedShotPalettes)},
    {"DAT/ST2502T.BIN", (void *)&g_lobbedShotStates, sizeof(g_lobbedShotStates)},
    {"DAT/ST2502T.BIN", (void *)&g_lobbedShotTextureCorners, sizeof(g_lobbedShotTextureCorners)},
    {"DAT/ST2502T.BIN", (void *)&g_lobbedShotTexturePages, sizeof(g_lobbedShotTexturePages)},
    {"DAT/ST25T.BIN", (void *)&g_lobbedShotCollisionShape, sizeof(g_lobbedShotCollisionShape)},
    {"DAT/ST25T.BIN", (void *)&g_lobbedShotPalettes, sizeof(g_lobbedShotPalettes)},
    {"DAT/ST25T.BIN", (void *)&g_lobbedShotStates, sizeof(g_lobbedShotStates)},
    {"DAT/ST25T.BIN", (void *)&g_lobbedShotTextureCorners, sizeof(g_lobbedShotTextureCorners)},
    {"DAT/ST25T.BIN", (void *)&g_lobbedShotTexturePages, sizeof(g_lobbedShotTexturePages)},
    {"DAT/ST28T.BIN", (void *)&g_lobbedShotCollisionShape, sizeof(g_lobbedShotCollisionShape)},
    {"DAT/ST28T.BIN", (void *)&g_lobbedShotPalettes, sizeof(g_lobbedShotPalettes)},
    {"DAT/ST28T.BIN", (void *)&g_lobbedShotStates, sizeof(g_lobbedShotStates)},
    {"DAT/ST28T.BIN", (void *)&g_lobbedShotTextureCorners, sizeof(g_lobbedShotTextureCorners)},
    {"DAT/ST28T.BIN", (void *)&g_lobbedShotTexturePages, sizeof(g_lobbedShotTexturePages)},
    {"DAT/ST2901T.BIN", (void *)&g_lobbedShotCollisionShape, sizeof(g_lobbedShotCollisionShape)},
    {"DAT/ST2901T.BIN", (void *)&g_lobbedShotPalettes, sizeof(g_lobbedShotPalettes)},
    {"DAT/ST2901T.BIN", (void *)&g_lobbedShotStates, sizeof(g_lobbedShotStates)},
    {"DAT/ST2901T.BIN", (void *)&g_lobbedShotTextureCorners, sizeof(g_lobbedShotTextureCorners)},
    {"DAT/ST2901T.BIN", (void *)&g_lobbedShotTexturePages, sizeof(g_lobbedShotTexturePages)},
    {"DAT/ST29T.BIN", (void *)&g_lobbedShotCollisionShape, sizeof(g_lobbedShotCollisionShape)},
    {"DAT/ST29T.BIN", (void *)&g_lobbedShotPalettes, sizeof(g_lobbedShotPalettes)},
    {"DAT/ST29T.BIN", (void *)&g_lobbedShotStates, sizeof(g_lobbedShotStates)},
    {"DAT/ST29T.BIN", (void *)&g_lobbedShotTextureCorners, sizeof(g_lobbedShotTextureCorners)},
    {"DAT/ST29T.BIN", (void *)&g_lobbedShotTexturePages, sizeof(g_lobbedShotTexturePages)},
    {"DAT/ST2AT.BIN", (void *)&g_lobbedShotCollisionShape, sizeof(g_lobbedShotCollisionShape)},
    {"DAT/ST2AT.BIN", (void *)&g_lobbedShotPalettes, sizeof(g_lobbedShotPalettes)},
    {"DAT/ST2AT.BIN", (void *)&g_lobbedShotStates, sizeof(g_lobbedShotStates)},
    {"DAT/ST2AT.BIN", (void *)&g_lobbedShotTextureCorners, sizeof(g_lobbedShotTextureCorners)},
    {"DAT/ST2AT.BIN", (void *)&g_lobbedShotTexturePages, sizeof(g_lobbedShotTexturePages)},
    {"DAT/ST2DT.BIN", (void *)&g_lobbedShotCollisionShape, sizeof(g_lobbedShotCollisionShape)},
    {"DAT/ST2DT.BIN", (void *)&g_lobbedShotPalettes, sizeof(g_lobbedShotPalettes)},
    {"DAT/ST2DT.BIN", (void *)&g_lobbedShotStates, sizeof(g_lobbedShotStates)},
    {"DAT/ST2DT.BIN", (void *)&g_lobbedShotTextureCorners, sizeof(g_lobbedShotTextureCorners)},
    {"DAT/ST2DT.BIN", (void *)&g_lobbedShotTexturePages, sizeof(g_lobbedShotTexturePages)},
    {"DAT/ST2ET.BIN", (void *)&g_lobbedShotCollisionShape, sizeof(g_lobbedShotCollisionShape)},
    {"DAT/ST2ET.BIN", (void *)&g_lobbedShotPalettes, sizeof(g_lobbedShotPalettes)},
    {"DAT/ST2ET.BIN", (void *)&g_lobbedShotStates, sizeof(g_lobbedShotStates)},
    {"DAT/ST2ET.BIN", (void *)&g_lobbedShotTextureCorners, sizeof(g_lobbedShotTextureCorners)},
    {"DAT/ST2ET.BIN", (void *)&g_lobbedShotTexturePages, sizeof(g_lobbedShotTexturePages)},
    {"DAT/ST2FT.BIN", (void *)&g_lobbedShotCollisionShape, sizeof(g_lobbedShotCollisionShape)},
    {"DAT/ST2FT.BIN", (void *)&g_lobbedShotPalettes, sizeof(g_lobbedShotPalettes)},
    {"DAT/ST2FT.BIN", (void *)&g_lobbedShotStates, sizeof(g_lobbedShotStates)},
    {"DAT/ST2FT.BIN", (void *)&g_lobbedShotTextureCorners, sizeof(g_lobbedShotTextureCorners)},
    {"DAT/ST2FT.BIN", (void *)&g_lobbedShotTexturePages, sizeof(g_lobbedShotTexturePages)},
    {"DAT/ST3001T.BIN", (void *)&g_lobbedShotCollisionShape, sizeof(g_lobbedShotCollisionShape)},
    {"DAT/ST3001T.BIN", (void *)&g_lobbedShotPalettes, sizeof(g_lobbedShotPalettes)},
    {"DAT/ST3001T.BIN", (void *)&g_lobbedShotStates, sizeof(g_lobbedShotStates)},
    {"DAT/ST3001T.BIN", (void *)&g_lobbedShotTextureCorners, sizeof(g_lobbedShotTextureCorners)},
    {"DAT/ST3001T.BIN", (void *)&g_lobbedShotTexturePages, sizeof(g_lobbedShotTexturePages)},
    {"DAT/ST30T.BIN", (void *)&g_lobbedShotCollisionShape, sizeof(g_lobbedShotCollisionShape)},
    {"DAT/ST30T.BIN", (void *)&g_lobbedShotPalettes, sizeof(g_lobbedShotPalettes)},
    {"DAT/ST30T.BIN", (void *)&g_lobbedShotStates, sizeof(g_lobbedShotStates)},
    {"DAT/ST30T.BIN", (void *)&g_lobbedShotTextureCorners, sizeof(g_lobbedShotTextureCorners)},
    {"DAT/ST30T.BIN", (void *)&g_lobbedShotTexturePages, sizeof(g_lobbedShotTexturePages)},
    {"DAT/ST34T.BIN", (void *)&g_lobbedShotCollisionShape, sizeof(g_lobbedShotCollisionShape)},
    {"DAT/ST34T.BIN", (void *)&g_lobbedShotPalettes, sizeof(g_lobbedShotPalettes)},
    {"DAT/ST34T.BIN", (void *)&g_lobbedShotStates, sizeof(g_lobbedShotStates)},
    {"DAT/ST34T.BIN", (void *)&g_lobbedShotTextureCorners, sizeof(g_lobbedShotTextureCorners)},
    {"DAT/ST34T.BIN", (void *)&g_lobbedShotTexturePages, sizeof(g_lobbedShotTexturePages)},
    {"DAT/ST3BT.BIN", (void *)&g_lobbedShotCollisionShape, sizeof(g_lobbedShotCollisionShape)},
    {"DAT/ST3BT.BIN", (void *)&g_lobbedShotPalettes, sizeof(g_lobbedShotPalettes)},
    {"DAT/ST3BT.BIN", (void *)&g_lobbedShotStates, sizeof(g_lobbedShotStates)},
    {"DAT/ST3BT.BIN", (void *)&g_lobbedShotTextureCorners, sizeof(g_lobbedShotTextureCorners)},
    {"DAT/ST3BT.BIN", (void *)&g_lobbedShotTexturePages, sizeof(g_lobbedShotTexturePages)},
    {"DAT/ST41T.BIN", (void *)&g_lobbedShotCollisionShape, sizeof(g_lobbedShotCollisionShape)},
    {"DAT/ST41T.BIN", (void *)&g_lobbedShotPalettes, sizeof(g_lobbedShotPalettes)},
    {"DAT/ST41T.BIN", (void *)&g_lobbedShotStates, sizeof(g_lobbedShotStates)},
    {"DAT/ST41T.BIN", (void *)&g_lobbedShotTextureCorners, sizeof(g_lobbedShotTextureCorners)},
    {"DAT/ST41T.BIN", (void *)&g_lobbedShotTexturePages, sizeof(g_lobbedShotTexturePages)},
    {"DAT/ST42T.BIN", (void *)&g_lobbedShotCollisionShape, sizeof(g_lobbedShotCollisionShape)},
    {"DAT/ST42T.BIN", (void *)&g_lobbedShotPalettes, sizeof(g_lobbedShotPalettes)},
    {"DAT/ST42T.BIN", (void *)&g_lobbedShotStates, sizeof(g_lobbedShotStates)},
    {"DAT/ST42T.BIN", (void *)&g_lobbedShotTextureCorners, sizeof(g_lobbedShotTextureCorners)},
    {"DAT/ST42T.BIN", (void *)&g_lobbedShotTexturePages, sizeof(g_lobbedShotTexturePages)},
    {"DAT/ST4DT.BIN", (void *)&g_lobbedShotCollisionShape, sizeof(g_lobbedShotCollisionShape)},
    {"DAT/ST4DT.BIN", (void *)&g_lobbedShotPalettes, sizeof(g_lobbedShotPalettes)},
    {"DAT/ST4DT.BIN", (void *)&g_lobbedShotStates, sizeof(g_lobbedShotStates)},
    {"DAT/ST4DT.BIN", (void *)&g_lobbedShotTextureCorners, sizeof(g_lobbedShotTextureCorners)},
    {"DAT/ST4DT.BIN", (void *)&g_lobbedShotTexturePages, sizeof(g_lobbedShotTexturePages)},
    {"DAT/ST4ET.BIN", (void *)&g_lobbedShotCollisionShape, sizeof(g_lobbedShotCollisionShape)},
    {"DAT/ST4ET.BIN", (void *)&g_lobbedShotPalettes, sizeof(g_lobbedShotPalettes)},
    {"DAT/ST4ET.BIN", (void *)&g_lobbedShotStates, sizeof(g_lobbedShotStates)},
    {"DAT/ST4ET.BIN", (void *)&g_lobbedShotTextureCorners, sizeof(g_lobbedShotTextureCorners)},
    {"DAT/ST4ET.BIN", (void *)&g_lobbedShotTexturePages, sizeof(g_lobbedShotTexturePages)},
    {"DAT/ST50T.BIN", (void *)&g_lobbedShotCollisionShape, sizeof(g_lobbedShotCollisionShape)},
    {"DAT/ST50T.BIN", (void *)&g_lobbedShotPalettes, sizeof(g_lobbedShotPalettes)},
    {"DAT/ST50T.BIN", (void *)&g_lobbedShotStates, sizeof(g_lobbedShotStates)},
    {"DAT/ST50T.BIN", (void *)&g_lobbedShotTextureCorners, sizeof(g_lobbedShotTextureCorners)},
    {"DAT/ST50T.BIN", (void *)&g_lobbedShotTexturePages, sizeof(g_lobbedShotTexturePages)},
    {0},
};
