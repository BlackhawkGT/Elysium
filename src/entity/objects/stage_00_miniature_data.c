#include "state_tables.h"

void Stage00Miniature_Init(Actor *self);
void Stage00Miniature_AimAtPlayer(Actor *self);
void Stage00Miniature_PlayAnimation(Actor *self);
void Stage00Miniature_PlayRandomAnimations(Actor *self);
void Stage00Miniature_ReactToHits(Actor *self);
void Stage00Miniature_CycleFaceTexture(Actor *self);
void Stage00Miniature_PickAnimationWithPad(Actor *self);

/* 0x800EF6E0 */
ActorFunc g_stage00MiniatureStates[] = {
    Stage00Miniature_Init,
    Stage00Miniature_AimAtPlayer,
    Stage00Miniature_PlayAnimation,
    Stage00Miniature_PlayRandomAnimations,
    Stage00Miniature_ReactToHits,
    Stage00Miniature_CycleFaceTexture,
    Stage00Miniature_PickAnimationWithPad,
};
