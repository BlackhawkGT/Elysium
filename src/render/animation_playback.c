#include "animation_playback.h"
#include "player_functions.h"
#include "player_views.h"
#include "actor_animation_views.h"
#include "entity.h"
#include "game_functions.h"
#include "player_struct.h"
#include "model_animation.h"
#include "animation_pose.h"

/* 0x8003F83C */
void ProcessPrimaryAnimationFrame(Actor *object)
{
    AnimationFrame *keyframe = object->currentFrame;
    uint8_t flags = keyframe->status;
    int blend = 0;
    uint8_t nextPose = 0;
    signed char weight = 0;
    if (((signed char)keyframe->status & 0x90) == 0x10) {
        signed char pose = keyframe->pose;
        blend = 1;
        weight = flags & 0xF;
        do {
            keyframe++;
            nextPose = keyframe->pose;
        } while (pose == (signed char)nextPose);
    }
    if (!blend)
        DecodeModelPose(object);
    else
        BlendModelPose(object, (signed char)nextPose, weight);
}

/* 0x8003F2A4 */
void SetPrimaryAnimationSequence(Player *object, unsigned sequence, int frame)
{
    AnimationFrame *keyframe;
    uint8_t *animations = g_playerAnimations;
    uint32_t *sequenceStarts;
    uint8_t nextPose;
    uint8_t current;
    object->animation = (uint8_t)sequence;
    if (sequence < 96)
        sequenceStarts = g_playerSequenceStarts;
    else if (sequence < 112) {
        sequence -= 96;
        sequenceStarts = g_playerSequenceStarts60;
    } else if (sequence < 128) {
        sequence -= 112;
        sequenceStarts = g_playerSequenceStarts70;
    } else {
        animations = object->stageAnimations;
        sequence -= 128;
        sequenceStarts = (uint32_t *)(animations + *(uint32_t *)(animations + 4));
    }
    animations += (sequenceStarts[sequence] >> 2) * 4 + 4;
    keyframe = (AnimationFrame *)(animations + frame * 4);
    object->animationFrames = (AnimationFrame *)animations;
    object->currentFrame = keyframe;
    object->poseSet = animations[-4];
    *(uint32_t *)&object->animationPose = *(uint32_t *)keyframe;
    object->animationFrame = (uint8_t)frame;
    *(uint16_t *)&object->nextPose = 0;
    if (((signed char)keyframe->status & 0x90) == 0x10) {
        current = keyframe->status;
        object->blend = (current & 0xF) | 0x80;
        current = keyframe->pose;
        do {
            keyframe++;
            nextPose = keyframe->pose;
        } while ((signed char)current == (signed char)nextPose);
        object->nextPose = nextPose;
    }
    EvaluatePrimaryAnimationPose(object);
    BuildAnimatedModelPose(object);
}

/* 0x8003F3C0 */
void SetSecondaryAnimationSequence(Player *object, int mode, unsigned sequence, int frame)
{
    uint8_t *animations = g_playerAnimations;
    uint32_t *sequenceStarts;
    AnimationFrame *keyframe;
    uint32_t state;
    uint8_t nextPose;
    int current;
    object->secondaryAnimation = (uint8_t)sequence;
    object->secondaryAnimationParts = (uint8_t)mode;
    if (sequence < 96)
        sequenceStarts = g_playerSequenceStarts;
    else if (sequence < 112) {
        sequence -= 96;
        sequenceStarts = g_playerSequenceStarts60;
    } else if (sequence < 128) {
        sequence -= 112;
        sequenceStarts = g_playerSequenceStarts70;
    } else {
        animations = object->stageAnimations;
        sequence -= 128;
        sequenceStarts = (uint32_t *)(animations + *(uint32_t *)(animations + 4));
    }
    animations += (sequenceStarts[sequence] >> 2) * 4 + 4;
    keyframe = (AnimationFrame *)(animations + (int32_t)((uint32_t)frame << 2));
    object->secondaryFrames = (AnimationFrame *)animations;
    object->secondaryCurrentFrame = keyframe;
    object->secondaryPoseSet = animations[-4];
    state = *(uint32_t *)keyframe;
    object->secondaryAnimationFrame = (uint8_t)frame;
    *(uint16_t *)&object->secondaryNextPose = 0;
    *(uint32_t *)&object->secondaryPose = state;
    current = keyframe->status;
    if (((signed char)keyframe->status & 0x90) == 0x10) {
        object->secondaryBlend = (current & 0xF) | 0x80;
        current = (signed char)keyframe->pose;
        do {
            keyframe++;
            nextPose = keyframe->pose;
        } while (current == (signed char)keyframe->pose);
        object->secondaryNextPose = nextPose;
    }
}

/* 0x8003F564 */
void AdvancePrimaryAnimationSequence(Player *entity)
{
    AnimationFrame *frame;
    uint8_t control;
    uint8_t flags;
    signed char first;
    uint8_t next;
    AnimationFrame **currentFrame = &entity->currentFrame;
    frame = *currentFrame;
    PLAYER_DATA(entity)->nextPose.state.halfword = 0;
    if (entity->holdAnimation == 0) {
        entity->frameTimer--;
    }
    if ((signed char)entity->frameTimer == 0) {
        STEP_ANIMATION_KEYFRAME(frame, *currentFrame, entity->animationFrames,
                                PLAYER_DATA(entity)->primaryAnimation.state.word, entity->frameTimer,
                                entity->animationFrame, control,
                                FIND_BLEND_TARGET(frame, flags, first, next, entity->blend, entity->nextPose));
    }
    EvaluatePrimaryAnimationPose(entity);
    BuildAnimatedModelPose(entity);
}

/* 0x8003F678 */
void AdvanceSecondaryAnimationSequence(Player *entity, int animatedParts)
{
    AnimationFrame *frame;
    uint8_t control;
    uint8_t flags;
    signed char first;
    uint8_t next;
    AnimationFrame **currentFrame = &entity->secondaryCurrentFrame;
    frame = *currentFrame;
    entity->secondaryAnimationParts = animatedParts;
    *(uint16_t *)&entity->secondaryNextPose = 0;
    if (entity->holdAnimation == 0) {
        entity->secondaryFrameTimer--;
    }
    if ((signed char)entity->secondaryFrameTimer == 0) {
        STEP_ANIMATION_KEYFRAME(
            frame, *currentFrame, entity->secondaryFrames, *(uint32_t *)&entity->secondaryPose,
            entity->secondaryFrameTimer, entity->secondaryAnimationFrame, control,
            FIND_BLEND_TARGET(frame, flags, first, next, entity->secondaryBlend, entity->secondaryNextPose));
    }
}

/* 0x8003F790 */
void AdvancePrimaryAnimationFrame(Actor *object)
{
    uint8_t flags;
    AnimationFrame *keyframe = object->currentFrame;
    object->frameTimer--;
    if ((signed char)object->frameTimer == 0) {
        STEP_ANIMATION_KEYFRAME(keyframe, object->currentFrame, object->animationFrames,
                                ACTOR_ANIMATION_DATA(object)->primaryAnimation.state.word, object->frameTimer,
                                object->animationFrame, flags, );
    }
    ProcessPrimaryAnimationFrame(object);
}
