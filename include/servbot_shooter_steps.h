#ifndef MML2_SERVBOT_SHOOTER_STEPS_H
#define MML2_SERVBOT_SHOOTER_STEPS_H

#include "state_tables.h"

/* Set when its life runs out and it falls; the player can lift it until it gets up. */
#define SERVBOT_SHOOTER_KNOCKED_DOWN 0x01
#define SERVBOT_SHOOTER_BOUNCES 0x2
#define SERVBOT_SHOOTER_TAKES_DAMAGE 0x04
#define SERVBOT_SHOOTER_NO_SHADOW 0x20
/* Set when Hover Gustaff signals; it charges and lobs shots for 600 frames and takes no damage meanwhile. */
#define SERVBOT_SHOOTER_ATTACKING 0x40

extern ActorFunc g_servbotShooterSteps[11];
extern ActorFunc g_servbotShooterChargePhases[4];
extern ActorFunc g_servbotShooterCarriedPhases[];

void Servbot_Shooter_RunStep(Actor *self);
void Servbot_Shooter_GuardHome(Actor *self);
void Servbot_Shooter_RunChargePhases(Actor *self);
void Servbot_Shooter_RunCarriedPhases(Actor *self);
void Servbot_Shooter_Carried(Actor *self);
void Servbot_Shooter_FallBackward(Actor *self);
void Servbot_Shooter_FallForward(Actor *self);
void Servbot_BounceAfterThrow(Actor *self);
uint32_t Servbot_Shooter_Bounce(Actor *self, uint32_t heading);
int Servbot_TakeDamageAndPickFall(Actor *self);
uint32_t Servbot_Shooter_MoveWithCollision(Actor *self);

#endif
