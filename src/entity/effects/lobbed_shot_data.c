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
