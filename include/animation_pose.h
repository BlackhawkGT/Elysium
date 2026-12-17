#ifndef MML2_ANIMATION_POSE_H
#define MML2_ANIMATION_POSE_H

#include "player_struct.h"
#include "animation_workspace.h"

void DecodePlayerPose(struct Player *player, int slot);
void BlendPlayerPose(struct Player *player, int slot);
void EvaluateAnimationPosePair(struct Player *object);
void EvaluatePrimaryAnimationPose(void *object);
void ResetAnimationWorkspaceStack(void);

#endif
