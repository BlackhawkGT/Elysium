#ifndef MML2_PLAYER_FUNCTIONS_H
#define MML2_PLAYER_FUNCTIONS_H

#include "scalar_types.h"

struct Model;
struct Player;

void AdvancePlayerMotionSequence(struct Player *player);
void AdvancePrimaryAnimationSequence(struct Player *player);
void AdvanceSecondaryAnimationSequence(struct Player *player, int flags);
void SetPrimaryAnimationSequence(struct Player *player, unsigned int animation, int pose);

void ProcessPlayerHitsAndStatus(struct Player *player);
void TrackPlayerLockOnTarget(struct Player *player);
void EasePlayerPitchToZero(struct Player *player);
void ResolvePlayerTargetEntity(struct Player *player);
void FireSpecialWeapon(struct Player *player);
void FireMainWeapon(struct Player *player);
void UpdateSpecialWeaponEnergy(struct Player *player);
void RunPlayerMotion49Sequence(struct Player *player);
void RunPlayerStateAndAnimate(struct Player *player);
void ApplyDirectionalInputGate(struct Player *player, int direction, unsigned short buttonPair,
                               unsigned short negativeButton);

void AdvanceGameplayTimers(void);
void GetPlayerActionButtons(struct Player *player, int mode);
void MovePlayerWithStick(struct Player *player, int mode);
int ShouldStopFiringOnLanding(struct Player *player);

struct Effect;
struct EntityBody;
int SteerTowardTarget(struct Effect *self, struct EntityBody *target, int step, int flags);

int ChoosePlayerMotion112(struct Player *player);
int GetWeaponRapid(struct Player *player, int weapon);
int GetWeaponEnergy(struct Player *player, int weapon);

void RotatePlayerVelocity(struct Player *player, int heading, unsigned char withVelocity);
int TryStartPlayerSideHop(struct Player *player);
int TryStartPlayerTurnInPlace(struct Player *player);
int TryStartPlayerSidestep(struct Player *player);
int HasReachedWeaponFireFrame(struct Player *player);
unsigned int IsFireButtonHeldForWeapon(struct Player *player);
int ShouldStopTurningWhileFiring(struct Player *player);
int TryStartPlayerQuickTurn(struct Player *player, unsigned short mask);
unsigned int TryGrabLedge(struct Player *player);
int TryStartMoveForward(struct Player *player, int continueMotion);
int TryStartTurnLeft(struct Player *player, int continueMotion);
int TryStartTurnRight(struct Player *player, int continueMotion);

void SavePlayerTransientState(void);

int TryStartPlayerEvent(void);

void BeginQuitRaceTransition(void);
void BuildGameplayRenderList(void);
void UpdateGameplayFrame(void);
void DrawPausedScreenBackdrop(int messageBackdrop);
int EnsurePresentationMode(int mode);

void SetupReturnFromDiggerTest(void);

void DampenPlayerVelocity(struct Player *player, int amount);
void SpawnGroundImpactRing(struct Player *player, int large);
void ApplyPlayerHitDamage(struct Player *player, uint32_t knockdownHits, uint32_t hits, int damage);
void PlacePlayerRelativeToModel(struct Model *model, int keepHeading, int side, int height, int forward);

int ChoosePlayerMotion96(struct Player *player);

struct Actor;
unsigned int SnapPlayerToActorIfNear(struct Actor *actor, int range, int fromStart);

void ClimbOrLetGoWhileHanging(struct Player *player);

#define g_playerState (g_player.state)
void EnterPlayerEventState(struct Player *player);

#define INTERACT_ENTITY_MASK 0x00ffffff
#define INTERACT_EXAMINE 0x01000000

#include "state_tables.h"

extern PlayerStateFunc g_playerActions[];
#define PLAYER_THROW_QUEUED 0x3000

extern PlayerStateFunc g_playerActionInputChecks[];

void ClampTurnOffsetTo400(struct Player *player);

int AdjustPlayerRunSpeedByPad(struct Player *player);
void SpawnPlayerFootDust(struct Player *player);
void SpawnTwoUnderwaterBubbles(struct Player *player);

#define INTERACT_LIFT 0x02000000

#define PLAYER_ACTION_LIFT 0x10

void EnablePlayerDampening(struct Player *player);
uint32_t TryStartPlayerMovingJump(struct Player *player);

#endif
