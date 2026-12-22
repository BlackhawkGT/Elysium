#include "collision_shape.h"
#include "effect_functions.h"
#include "entity_variant_dispatch.h"
#include "game_globals.h"
#include "handler_tables.h"
#include "scalar_types.h"
#include "state_tables.h"

void Fireball_Init(SceneObject *self);
void Fireball_RunVariant(SceneObject *self);
void Fireball_Burst(SceneObject *self);

/* 0x80100250 */
SceneObjectFunc g_fireballStates[] = {
    Fireball_Init,
    Fireball_RunVariant,
    Fireball_Burst,
};

void Fireball_BounceAlongGround(SceneObject *self);
void Fireball_LobAtPlayer(SceneObject *self);
void Fireball_ScatterEmber(SceneObject *self);
void Fireball_ArcWithSmokeTrail(SceneObject *self);
void Fireball_FallWithRandomDrift(SceneObject *self);

/* 0x8010025C in DAT/ST22T.BIN */
SceneObjectFunc g_fireballVariantUpdates[] = {
    Fireball_BounceAlongGround, Fireball_LobAtPlayer,         Fireball_ScatterEmber,
    Fireball_ArcWithSmokeTrail, Fireball_FallWithRandomDrift,
};

/* 0x80100204 */
CollisionShape g_fireballCollisionShapes[5] = {
    { -16, 16, -16, 16, -16, 16 }, { -4, 4, -4, 4, -4, 4 }, { -8, 8, -8, 8, -8, 8 },
    { -8, 8, -8, 8, -8, 8 },       { -8, 8, -8, 8, -8, 8 },
};

/* Nothing reads these words; the fireball's five collision shapes end just before them. */
/* 0x80100240 */
uint32_t g_unusedFireballWords[4] = { 0x8020, 0x300000, 0x606060, 0x80C0FF };

/* 0x801012DC */
uint32_t g_pulseColors[6] = {
    0x5F, 0x5F, 0x5F, 0x5F, 0x5F, 0,
};
