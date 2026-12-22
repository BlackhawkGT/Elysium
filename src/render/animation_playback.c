#include "actor_animation_views.h"
#include "angles.h"
#include "animation_playback.h"
#include "animation_pose.h"
#include "area_signal.h"
#include "controller.h"
#include "effect_sprite.h"
#include "entity.h"
#include "entity_spawn.h"
#include "event_scene.h"
#include "fixed_point.h"
#include "flag_names.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "item_ids.h"
#include "items.h"
#include "menu_data.h"
#include "menu_functions.h"
#include "menus.h"
#include "message_data.h"
#include "message_functions.h"
#include "model_animation.h"
#include "model_part_group.h"
#include "packet_tags.h"
#include "player.h"
#include "player_functions.h"
#include "player_struct.h"
#include "player_views.h"
#include "pose.h"
#include "render_functions.h"
#include "scalar_types.h"
#include "scene_data.h"
#include "scene_functions.h"
#include "ps1_libgte.h"
#include "stage_data.h"
#include "stage_event_state.h"
#include "stage_functions.h"
#include "state_tables.h"
#include "sub_screen_state.h"
#include "units.h"
#include "weapon.h"
#include "world_units.h"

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

/* 0x8003F4E4 */
void SetPrimaryAnimationFrame(Actor *entity, int animation, int frame)
{
    uint32_t *currentFrame;
    uint8_t *frames;
    uint8_t *modelData;
    uint32_t animationStart;
    modelData = g_modelData;
    animationStart = entity->animations[animation];
    if ((animationStart & 3) != 0) {
        g_animationAlignmentTrap = animationStart;
    }
    frames = modelData + ((int)animationStart >> 2) * 4 + 4;
    currentFrame = (uint32_t *)(frames + frame * 4);
    entity->animationFrames = (AnimationFrame *)frames;
    entity->currentFrame = entity->animationFrames + frame;
    entity->animation = (char)animation;
    entity->poseSet = frames[-4];
    ACTOR_ANIMATION_DATA(entity)->primaryAnimation.state.word = *currentFrame;
    entity->animationFrame = (char)frame;
    DecodeModelPose(entity);
}

/* 0x8003FE54 */
void BlendModelPose(Actor *object, signed char nextFrame, signed char weight)
{
    uint8_t *base = g_modelData;
    uint8_t group = object->poseSet;
    int count = object->jointCount + 1;
    int frame = (signed char)object->currentFrame->pose;
    uint32_t *packed = g_packedModelPose;
    int16_t *out = g_modelWork.poseValues;
    uint32_t *next;
    int i;
    /* The byte size of one packed pose, then each joint's shift in the current frame. */
    int amount;
    int toShift;
    int16_t fromValue;
    int toValue;
    amount = count * 4;
    next = (uint32_t *)((uint8_t *)packed + amount);
    CopyWords(base + (object->poses[group] >> 2) * 4 + frame * count * 4, packed, count);
    CopyWords(base + (object->poses[group] >> 2) * 4 + (int)nextFrame * count * 4, next, count);
    for (i = 0; i < count; i++) {
        amount = 6 - (*packed >> 30);
        toShift = 6 - (*next >> 30);
        fromValue = (int16_t)((int16_t)(*packed << 6) >> amount);
        *out = fromValue;
        toValue = (int16_t)(*next << 6) >> toShift;
        *out++ = (int16_t)(fromValue + (((toValue - fromValue) * weight) >> 4));
        fromValue = (int16_t)((int16_t)(*packed >> 4) >> amount);
        *out = fromValue;
        toValue = (int16_t)(*next >> 4) >> toShift;
        *out++ = (int16_t)(fromValue + (((toValue - fromValue) * weight) >> 4));
        fromValue = (int16_t)((int16_t)(*packed >> 14) >> amount);
        *out = fromValue;
        toValue = (int16_t)(*next >> 14) >> toShift;
        *out++ = (int16_t)(fromValue + (((toValue - fromValue) * weight) >> 4));
        *out++ = 0;
        packed++;
        next++;
    }
}

/* Where each part's joint sits relative to its parent part, as x, y and z for each of MegaMan's parts. */
#define bodyRootJoint ((short *)FILE_MEMORY(0x80110800))

/* 0x80040070 */
void BuildAnimatedModelPose(Player *object)
{
    PartAngles angles;
    PosePosition *root;
    int16_t *joints;
    Pose *center;
    Pose *specialWeaponArmPose;
    Pose *mainWeaponArmPose;
    short mode;
    short x, y, z;
    ResetAnimationWorkspaceStack();
    g_modelViewMatrix.translation[0] = (uint32_t)object->position.components.x.parts.units << g_mapScaleShift;
    g_modelViewMatrix.translation[1] = (uint32_t)object->position.components.y.parts.units << g_mapScaleShift;
    g_modelViewMatrix.translation[2] = (uint32_t)object->position.components.z.parts.units << g_mapScaleShift;
    angles.pitch = 0;
    angles.heading = (int16_t)(object->rotation.heading - object->rotationOffset.heading);
    angles.roll = 0;
    RotMatrix_gte((SVECTOR *)&angles, &g_modelViewMatrix);
    object->matrix = g_modelViewMatrix;
    root = &g_pose.root;
    joints = bodyRootJoint;
    x = joints[0];
    y = joints[1];
    z = joints[2];
    root->x += x;
    root->y += y;
    root->z += z;
    PushAnimationWorkspace(&g_modelViewMatrix);
    TransformPlayerPart(object, 0, &g_pose.parts[0], &root->x);
    TransformPlayerPart(object, 8, &g_pose.parts[8], joints + 24);
    PushAnimationWorkspace(&g_modelViewMatrix);
    TransformPlayerPart(object, 9, &g_pose.parts[9], joints + 27);
    TransformPlayerPart(object, 10, &g_pose.parts[10], joints + 30);
    TransformPlayerPart(object, 11, &g_pose.parts[11], joints + 33);
    PopAnimationWorkspace(&g_modelViewMatrix);
    TransformPlayerPart(object, 12, &g_pose.parts[12], joints + 36);
    TransformPlayerPart(object, 13, &g_pose.parts[13], joints + 39);
    TransformPlayerPart(object, 14, &g_pose.parts[14], joints + 42);
    PopAnimationWorkspace(&g_modelViewMatrix);
    mode = object->secondaryAnimationParts;
    switch (mode) {
        case 0:
        default:
            center = &g_pose;
            specialWeaponArmPose = &g_pose;
            mainWeaponArmPose = &g_pose;
            break;
        case 1:
            center = &g_secondaryPose;
            specialWeaponArmPose = &g_secondaryPose;
            mainWeaponArmPose = &g_pose;
            break;
        case 2:
            center = &g_secondaryPose;
            specialWeaponArmPose = &g_pose;
            mainWeaponArmPose = &g_secondaryPose;
            break;
        case 3:
            center = &g_pose;
            specialWeaponArmPose = &g_secondaryPose;
            mainWeaponArmPose = &g_secondaryPose;
            break;
    }
    angles = center->parts[0];
    if (object->carryFlags & 3)
        angles.heading = object->bodyTurn;
    else
        angles.heading = (int16_t)(angles.heading + object->bodyTurn);
    if (mode && object->animation != object->secondaryAnimation)
        TransformPlayerPartYXZ(object, 0, &angles, &root->x);
    else
        TransformPlayerPart(object, 0, &angles, &root->x);
    PushAnimationWorkspace(&g_modelViewMatrix);
    angles = center->parts[1];
    if (object->carryFlags & 3)
        angles.heading = object->upperBodyTurn;
    else
        angles.heading = (int16_t)(angles.heading + object->upperBodyTurn);
    TransformPlayerPart(object, 1, &angles, joints + 3);
    PopAnimationWorkspace(&g_modelViewMatrix);
    PushAnimationWorkspace(&g_modelViewMatrix);
    angles = specialWeaponArmPose->parts[2];
    if ((object->weaponFireFlags & PLAYER_FIRING_SPECIAL) && object->currentSpecialWeapon != WEAPON_BLADE_ARM) {
        angles.roll = (int16_t)(angles.roll + object->upperBodyTurn);
        angles.pitch = (int16_t)(angles.pitch + object->rotation.pitch);
        TransformPlayerPartYXZ(object, 2, &angles, joints + 6);
        TransformPlayerPartYXZ(object, 3, &specialWeaponArmPose->parts[3], joints + 9);
        TransformPlayerPartYXZ(object, 4, &specialWeaponArmPose->parts[4], joints + 12);
    } else {
        TransformPlayerPart(object, 2, &angles, joints + 6);
        TransformPlayerPart(object, 3, &specialWeaponArmPose->parts[3], joints + 9);
        TransformPlayerPart(object, 4, &specialWeaponArmPose->parts[4], joints + 12);
    }
    PopAnimationWorkspace(&g_modelViewMatrix);
    PushAnimationWorkspace(&g_modelViewMatrix);
    angles = mainWeaponArmPose->parts[5];
    if (object->weaponFireFlags & PLAYER_FIRING_MAIN) {
        angles.roll = (int16_t)(angles.roll + object->upperBodyTurn);
        angles.pitch = (int16_t)(angles.pitch + object->rotation.pitch);
        TransformPlayerPartYXZ(object, 5, &angles, joints + 15);
        TransformPlayerPartYXZ(object, 6, &mainWeaponArmPose->parts[6], joints + 18);
        TransformPlayerPartYXZ(object, 7, &mainWeaponArmPose->parts[7], joints + 21);
    } else {
        TransformPlayerPart(object, 5, &angles, joints + 15);
        TransformPlayerPart(object, 6, &mainWeaponArmPose->parts[6], joints + 18);
        TransformPlayerPart(object, 7, &mainWeaponArmPose->parts[7], joints + 21);
    }
}
