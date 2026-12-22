#include "collision_shape.h"
#include "effects_small.h"
#include "entity.h"
#include "hyper_shell_updates.h"
#include "scalar_types.h"
#include "scaled_sprite.h"
#include "state_tables.h"
#include "wrapped_weapon_updates.h"

void StartBusterShot(Effect *self);
void KickHit_TrackFootAndHit(Effect *self);
uint32_t MegaBusterShot_Init(Effect *self, PlayerWeaponData *data);
uint32_t MegaBusterShot_Fly(Effect *self, PlayerWeaponData *data);
uint32_t RemoveBusterShot(uint8_t *self);

/* 0x800DCB00 */
void (*g_kickHitStates[])() = {
    StartBusterShot,
    KickHit_TrackFootAndHit,
};

/* 0x800DCB24 */
uint32_t (*g_megaBusterShotStates[3])() = {
    MegaBusterShot_Init,
    MegaBusterShot_Fly,
    RemoveBusterShot,
};

void CrusherShot_Init(Effect *self, CrusherShotData *data);
void CrusherShot_HoldBeforeThrow(Effect *self, CrusherShotData *data);
void CrusherShot_FlyInArc(Effect *self, CrusherShotData *data);
int HyperShellShot_Init(Effect *self, PlayerWeaponData *data);
int HyperShellShot_FlyTowardTarget(Effect *self, PlayerWeaponData *data);
int HyperShellShot_Explode(Effect *self, PlayerWeaponData *data);
int HyperShellShot_SpreadExplosionRing(Effect *self, PlayerWeaponData *data);
uint32_t HomingMissileShot_Init(Effect *self, PlayerWeaponData *data);
uint32_t HomingMissileShot_FlyTowardTarget(Effect *self, PlayerWeaponData *data);
uint32_t DespawnEffect(Effect *self, PlayerWeaponData *unusedData);
uint32_t GroundCrawlerShot_Init(Effect *self, PlayerWeaponData *data);
uint32_t GroundCrawlerShot_CrawlAlongGround(Effect *self, PlayerWeaponData *data);
uint32_t ReflectorArmShot_Init(Effect *self, PlayerWeaponData *data);
int ReflectorArmShot_FlyAndBounce(Effect *self, PlayerWeaponData *data);

/* 0x8010BE10 in COMMON/PL00R02.BIN */
void (*g_crusherShotStates[])(Effect *, CrusherShotData *) = {
    CrusherShot_Init,
    CrusherShot_HoldBeforeThrow,
    CrusherShot_FlyInArc,
};

/* 0x8010ABE0 in COMMON/PL00R04.BIN */
int (*g_hyperShellShotStates[5])(Effect *, PlayerWeaponData *) = {
    HyperShellShot_Init,    HyperShellShot_FlyTowardTarget,     HyperShellShot_Explode,
    HyperShellShot_Explode, HyperShellShot_SpreadExplosionRing,
};

/* 0x8010A748 in COMMON/PL00R05.BIN */
uint32_t (*g_homingMissileShotStates[])(Effect *, PlayerWeaponData *) = {
    HomingMissileShot_Init,
    HomingMissileShot_FlyTowardTarget,
    DespawnEffect,
};

/* 0x8010A8F4 in COMMON/PL00R06.BIN */
uint32_t (*g_groundCrawlerShotStates[])(Effect *, PlayerWeaponData *) = {
    GroundCrawlerShot_Init,
    GroundCrawlerShot_CrawlAlongGround,
    DespawnEffect,
};

/* JP 0x8010AD14; US 0x8010AD18 in COMMON/PL00R08.BIN */
int (*g_reflectorArmShotStates[])(Effect *, PlayerWeaponData *) = {
    ReflectorArmShot_Init,
    ReflectorArmShot_FlyAndBounce,
};

/* 0x800DCB08 */
uint32_t g_scaledSpriteColors[4] = {
    0x2020FF,
    0x20C020,
    0x20A0A0,
    0xFF2020,
};

/* 0x8010A8E8 */
struct CollisionShape g_groundCrawlerShotCollisionShape = { -32, 32, -48, 48, -32, 32 };

/* 0x8010ABD4 */
struct CollisionShape g_hyperShellShotCollisionShape = { -8, 8, -8, 8, -8, 8 };

uint32_t BusterCannonShot_Init(Effect *self, PlayerWeaponData *data);

/* 0x8010B7E8 in COMMON/PL00R03.BIN */
uint32_t (*g_busterCannonShotStates[3])(Effect *, PlayerWeaponData *) = {
    BusterCannonShot_Init,
    BusterCannonShot_Fly,
    DespawnEffect,
};

/* 0x8010B7DC */
CollisionShape g_busterCannonBox = { -32, 32, -32, 32, -32, 32 };

/* 0x8010BDF8 */
struct CollisionShape g_crusherShotCollisionShape = { -32, 32, -32, 32, -32, 32 };

/* 0x8010BE04 */
CollisionCylinder g_crusherShotExtraCollisionShapes[1] = {
    { 0, 0, 0, 32, -64, 64 },
};

/* 0x8010AD08 */
CollisionShape g_reflectorArmShotCollisionShape = { -32, 32, -32, 32, -32, 32 };

/* The tables a load of their file puts back */
const FileTable g_fileTables_entity_effects_effects_data[] = {
    {"COMMON/PL00R03.BIN", &g_busterCannonBox, sizeof(g_busterCannonBox)},
    {0},
};
