#include "collision_shape.h"
#include "machine_functions.h"
#include "scalar_types.h"
#include "state_tables.h"

void Zimmerman_MoveToReleasePoint(Actor *actor);
void Zimmerman_ReleasePilots(Actor *self);
void Zimmerman_LiftAndThrowCrate(Actor *self);
void Zimmerman_ReactToMiss(Actor *self);
void Zimmerman_TurnAwayFromWall(Actor *self);
void Zimmerman_HuntPlayer(Actor *self);
void Zimmerman_GrabPlayer(Actor *self);
void Zimmerman_ReturnHomeAndRemove(Actor *self);
void Zimmerman_StaggerFromHit(Actor *self);
void Zimmerman_Variant1_FlyForwardUntilFlag690(Actor *self);

/* 0x80105960 */
ActorFunc g_zimmermanSteps[] = {
    Zimmerman_MoveToReleasePoint, Zimmerman_ReleasePilots,       Zimmerman_LiftAndThrowCrate,
    Zimmerman_ReactToMiss,        Zimmerman_TurnAwayFromWall,    Zimmerman_HuntPlayer,
    Zimmerman_GrabPlayer,         Zimmerman_ReturnHomeAndRemove, Zimmerman_StaggerFromHit,
};

/* 0x801059D4 */
ActorFunc g_zimmermanVariant1Steps[] = {
    Zimmerman_Variant1_FlyForwardUntilFlag690,
};

/* 0x801058F8 */
PartPoint g_zimmermanHoldPoints[5] = {
    { 24, 72, 0, 2 }, { -24, 72, 0, 4 }, { 0, 450, 0, 0 }, { 0, 380, 0, 0 }, { 0, 300, 0, 0 },
};

/* 0x80105920 */
uint8_t g_unusedZimmermanBytes[16] = {
    48, 64, 48, 32, 48, 32, 48, 32, 48, 32, 48, 32, 48, 64, 48, 32,
};

/* 0x80105930 */
signed char g_zimmermanTurnSpeeds[16] = {
    4, 48, 32, 16, 4, 16, 32, 16, 16, 32, 4, 32, 48, 32, 4, 32,
};

/* 0x80105940 */
uint8_t g_zimmermanTurnTimes[16] = {
    90, 120, 30, 120, 90, 120, 90, 60, 120, 90, 120, 30, 120, 90, 60, 90,
};

/* 0x801058EC */
CollisionShape g_zimmermanDownedCollisionShape = { -80, 80, -64, 16, -80, 80 };
