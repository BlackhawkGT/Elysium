#include "animation_workspace.h"
#include "animation_pose.h"
#include "game_globals.h"
#include "hit_spheres.h"

/* 0x8003F8B8 */
void EvaluateAnimationPosePair(Player *object)
{
    if (!(object->blend & 0x80))
        DecodePlayerPose(object, 0);
    else
        BlendPlayerPose(object, 0);
    if (!(object->secondaryBlend & 0x80))
        DecodePlayerPose(object, 1);
    else
        BlendPlayerPose(object, 1);
}

/* 0x8003F934 */
void EvaluatePrimaryAnimationPose(void *object)
{
    DecodePlayerPose(object, 0);
    DecodePlayerPose(object, 1);
}

/* 0x80040A4C */
void PushAnimationWorkspace(const MATRIX *source)
{
    MATRIX *destination = (MATRIX *)(MATRIX_STACK_TOP_AT_ADDRESS - 0x20);
    MATRIX_STACK_TOP_AT_ADDRESS = (uint8_t *)destination;
    *destination = *source;
}

/* 0x80040AA4 */
void PopAnimationWorkspace(MATRIX *destination)
{
    *destination = *(MATRIX *)g_matrixStackTop;
    g_matrixStackTop += 0x20;
}

/* 0x800792C0 */
uint8_t *g_matrixStackTop;

/* On the PS1 the workspaces go into the 0x280 free bytes below g_hitSpheres (US 0x8009EB98-0x8009EE17) */
static MATRIX g_animationWorkspaces[0x280 / sizeof(MATRIX)];

/* 0x80040A38 */
void ResetAnimationWorkspaceStack(void)
{
    MATRIX_STACK_TOP_AT_ADDRESS = (uint8_t *)(g_animationWorkspaces + 0x280 / sizeof(MATRIX));
}
