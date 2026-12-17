#ifndef MML2_OBJECT_FUNCTIONS_H
#define MML2_OBJECT_FUNCTIONS_H

#include "scalar_types.h"
#include "state_tables.h"
#include "collision_shape.h"
#include "crate_records.h"

struct Actor;
struct GlydeMissileData;
struct Model;
struct SceneObject;
struct SpinningBladeTrapData;
struct TreasureChestContents;

extern uint8_t g_breakableFloorModels[12];
extern uint16_t g_breakableFloorRespawnDelays[4];
extern signed char g_particleDriftDirections[4];

void BlitzkriegThrownGoods_TumbleAndBounce(struct Model *self);
void BreakableFloor_ScatterSixteenPieces(struct Model *self);
void BreakableFloor_SpawnBreakEffects(struct Model *self);
void BreakableFloor_SpawnThreePieces(struct Model *self);
void Crate_RunGroundSteps(struct Model *self);
void Crate_BreakApart(struct Model *self);
void Crate_HoldUntilThrown(struct Model *self);
unsigned int Crate_TakeDamage(struct Model *self);
void Crate_TumbleAndLand(struct Model *self);
void DebrisChunk_SpawnSmokePuff(struct Model *self);
void GetGlydeMissileTarget(struct Model *self, struct EntityPosition *target);
void GetGlydeMissileStage18Target(struct Model *self, struct EntityPosition *target);
void GetHomingSparkBallPulseColor(uint32_t *color, uint32_t pulseStep);
void GlydeMissile_CalincaTundra_Init(struct Model *self);
void HomingSparkBall_SpawnElectricBall(struct SceneObject *self);
void Mimic_InitWithAreaSignal(struct Actor *self);
int MoveToyDuckWithBounce(struct Model *self, unsigned heading);
void SetBlitzkriegThrownGoodsHitSphere(struct Model *self);
void GlydeMissile_CalincaTundra_SpawnChild(struct Model *self, struct GlydeMissileData *data);
void SpinningBladeTrap_ToggleTargetHeading(struct Model *self, struct SpinningBladeTrapData *track);
void ToyDuck_Init(struct Model *self);
void ToyDuck_KnockedFlying(struct Model *self);
void UpdateIcefieldCapsule(struct Model *self);
void UpdateToyDuck(struct Model *self);

void BreakableFloor_DefenseArea_SpawnThreePieces(struct Model *self);

extern CollisionShape g_motherZoneKeyCollisionShape;

extern int16_t g_breakableFloorPieceSpots[3][2];
extern int16_t g_breakableFloorDefenseAreaPieceSpots[3][2];

extern void (*g_crateStates[5])(struct Model *);

extern HeightRange g_crateHeightLimits[5];

extern CollisionShape g_stalactiteCollisionShape;

extern CollisionShape g_spinningBladeTrapCollisionShape;

extern ActorFunc g_treasureChestStates[3];
extern ActorFunc g_tutorialTreasureChestStates[3];

void DebrisChunk_SpawnFallingChunks(struct Model *self);

void TreasureChest_GrantContents(const struct TreasureChestContents *contents);

#endif
