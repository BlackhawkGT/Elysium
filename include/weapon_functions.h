#ifndef MML2_WEAPON_FUNCTIONS_H
#define MML2_WEAPON_FUNCTIONS_H

#include "scalar_types.h"

struct Effect;
struct SceneObject;
struct EntityBody;
struct EntityMatrix;
struct Player;
struct BladeArmBeamData;
struct PlayerWeaponData;
struct CollisionShape;

struct AquaBlasterSprayData;
struct AquaBlasterTrailData;

typedef void (*ShiningLaserEffectFunc)(struct Effect *, struct BladeArmBeamData *);
typedef void (*AquaBlasterSprayStateFunc)(struct Effect *, struct AquaBlasterSprayData *,
                                          struct AquaBlasterTrailData *);

extern ShiningLaserEffectFunc g_shiningLaserEffectStates[];
extern AquaBlasterSprayStateFunc g_aquaBlasterSprayStates[];

typedef uint32_t (*HunterSeekerMissileFunc)(struct Effect *, struct PlayerWeaponData *);
extern HunterSeekerMissileFunc g_hunterSeekerMissileStates[];
void AddUnitHitSphereScaled(struct Effect *self, struct PlayerWeaponData *data);
void SpawnExplosionAtEntity(struct Effect *source, struct PlayerWeaponData *data);
void GroundCrawlerShot_SpawnExplosion(struct Effect *source, struct PlayerWeaponData *data);

typedef int (*SpreadBusterShotFunc)(struct Effect *, struct PlayerWeaponData *);
extern SpreadBusterShotFunc g_spreadBusterShotStates[];
void AddEffectHitSphere(struct Effect *effect, struct PlayerWeaponData *data);
void SpawnAnimatedSpriteAtEntity(struct EntityBody *source, struct PlayerWeaponData *data, uint8_t variant);
void DestroyUnitEffect(struct Effect *self, struct PlayerWeaponData *unusedState);
void SpawnSpreadBusterSparkAtEntity(struct Effect *source, struct PlayerWeaponData *data, uint8_t variant);

int CheckShieldArmBlockAndSpawnFlash(struct EntityBody *object, unsigned limit);
int GetWeaponAttack(struct Player *player, int weapon);
int GetWeaponRange(struct Player *player, int weapon);
unsigned int DrillBonLaunchedArm_MoveWithCollision(struct SceneObject *self);
uint32_t FirePlayerBeamRay(struct Effect *self, struct PlayerWeaponData *data);
void UpdatePlayerWeaponHitCapsule(struct Effect *self, struct BladeArmBeamData *data);

extern struct CollisionShape g_machineGunArmShotCollisionShape;

#endif
