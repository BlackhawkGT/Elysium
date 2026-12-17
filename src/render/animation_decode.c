#include "ps1_libgte.h"
#include "actor_animation_views.h"
#include "animation_playback.h"
#include "game_macros.h"
#include "entity.h"
#include "game_functions.h"
#include "model_animation.h"
#include "player_struct.h"
#include "model_part_group.h"
#include "model_part_transform_views.h"
#include "pose.h"

/* 0x8003F968 */
void DecodePlayerPose(Player *object, int secondary)
{
    int16_t *pose;
    uint32_t *packed;
    uint32_t *poseStarts;
    uint8_t *animations;
    uint8_t sequence, group;
    signed char frame;
    int count;
    int i;
    if (!secondary) {
        pose = g_modelWork.poseValues;
        packed = g_packedPose;
        count = 16;
        sequence = object->animation;
        group = object->poseSet;
        frame = (*(AnimationFrame *volatile *)&object->currentFrame)->pose;
    } else {
        pose = g_secondaryModelWork.poseValues;
        packed = g_packedSecondaryPose;
        count = 9;
        sequence = object->secondaryAnimation;
        group = object->secondaryPoseSet;
        frame = (*(AnimationFrame *volatile *)&object->secondaryCurrentFrame)->pose;
    }
    animations = g_playerAnimations;
    if (sequence < 96)
        poseStarts = g_playerPoseStarts;
    else if (sequence < 112)
        poseStarts = g_playerPoseStarts60;
    else if (sequence < 128)
        poseStarts = g_playerPoseStarts70;
    else {
        animations = object->stageAnimations;
        poseStarts = (uint32_t *)(animations + 8);
    }
    CopyWords((uint32_t *)animations + ((poseStarts[group] >> 2) + (int)frame * 16), packed, count);
    for (i = 0; i < count; i++) {
        unsigned shift = 6 - (*packed >> 30);
        *pose++ = (int16_t)((int16_t)(*packed << 6) >> shift);
        *pose++ = (int16_t)((int16_t)(*packed >> 4) >> shift);
        *pose++ = (int16_t)((int16_t)(*packed >> 14) >> shift);
        *pose++ = 0;
        packed++;
    }
}

/* 0x8003FD48 */
void DecodeModelPose(Actor *object)
{
    int i;
    unsigned group = object->poseSet;
    int count = object->jointCount + 1;
    uint32_t poseStart = object->poses[group];
    int frame = (signed char)object->currentFrame->pose;
    uint8_t *animations = g_modelData;
    int16_t *pose = g_modelWork.poseValues;
    uint32_t *packed = g_packedModelPose;
    CopyWords((uint32_t *)animations + (poseStart >> 2) + frame * count, packed, count);
    i = 0;
    if (count > 0) {
        do {
            unsigned shift = 6 - (*packed >> 30);
            *pose++ = (int16_t)((int16_t)(*packed << 6) >> shift);
            *pose++ = (int16_t)((int16_t)(*packed >> 4) >> shift);
            *pose++ = (int16_t)((int16_t)(*packed >> 14) >> shift);
            *pose++ = 0;
            packed++;
            i++;
        } while (i < count);
    }
}

/* 0x80040620 */
void TransformPlayerPart(Player *object, int part, const PartAngles *angles, const short *offset)
{
    VECTOR translated;
    SVECTOR shifted;
    short x = offset[0], y = offset[1], z = offset[2];
    MATRIX rotation;
    MATRIX *matrix;
    shifted.x = x << g_mapScaleShift;
    shifted.y = y << g_mapScaleShift;
    shifted.z = z << g_mapScaleShift;
    ApplyMatrix(&g_modelViewMatrix, &shifted, &translated);
    RotMatrix_gte((SVECTOR *)angles, &rotation);
    MulMatrix(&g_modelViewMatrix, &rotation);
    g_modelViewMatrix.translation[0] += translated.x;
    g_modelViewMatrix.translation[1] += translated.y;
    g_modelViewMatrix.translation[2] += translated.z;
    shifted.x = object->position.components.x.parts.units << g_mapScaleShift;
    shifted.y = object->position.components.y.parts.units << g_mapScaleShift;
    shifted.z = object->position.components.z.parts.units << g_mapScaleShift;
    object->partPositions[part].x = (g_modelViewMatrix.translation[0] + shifted.x * 7 + 4) >> 3;
    object->partPositions[part].y = (g_modelViewMatrix.translation[1] + shifted.y * 7 + 4) >> 3;
    object->partPositions[part].z = (g_modelViewMatrix.translation[2] + shifted.z * 7 + 4) >> 3;
    object->partMatrices[part] = g_modelViewMatrix;
    matrix = &object->partMatrices[part];
    translated.x = 0x200 << g_mapScaleShift;
    translated.y = 0x200 << g_mapScaleShift;
    translated.z = 0x200 << g_mapScaleShift;
    ScaleMatrix(matrix, &translated);
}

/* 0x8004082C */
void TransformPlayerPartYXZ(Player *object, int part, const PartAngles *angles, const short *offset)
{
    VECTOR translated;
    SVECTOR shifted;
    short x = offset[0], y = offset[1], z = offset[2];
    MATRIX rotation;
    MATRIX *matrix;
    shifted.x = x << g_mapScaleShift;
    shifted.y = y << g_mapScaleShift;
    shifted.z = z << g_mapScaleShift;
    ApplyMatrix(&g_modelViewMatrix, &shifted, &translated);
    RotMatrixYXZ_gte((SVECTOR *)angles, &rotation);
    MulMatrix(&g_modelViewMatrix, &rotation);
    g_modelViewMatrix.translation[0] += translated.x;
    g_modelViewMatrix.translation[1] += translated.y;
    g_modelViewMatrix.translation[2] += translated.z;
    shifted.x = object->position.components.x.parts.units << g_mapScaleShift;
    shifted.y = object->position.components.y.parts.units << g_mapScaleShift;
    shifted.z = object->position.components.z.parts.units << g_mapScaleShift;
    object->partPositions[part].x = (g_modelViewMatrix.translation[0] + shifted.x * 7 + 4) >> 3;
    object->partPositions[part].y = (g_modelViewMatrix.translation[1] + shifted.y * 7 + 4) >> 3;
    object->partPositions[part].z = (g_modelViewMatrix.translation[2] + shifted.z * 7 + 4) >> 3;
    object->partMatrices[part] = g_modelViewMatrix;
    matrix = &object->partMatrices[part];
    translated.x = 0x200 << g_mapScaleShift;
    translated.y = 0x200 << g_mapScaleShift;
    translated.z = 0x200 << g_mapScaleShift;
    ScaleMatrix(matrix, &translated);
}

/* 0x8003FAD4 */
void BlendPlayerPose(Player *object, int secondary)
{
    int16_t *pose;
    uint32_t *packed;
    uint32_t *nextPacked;
    uint32_t *poseStarts;
    uint8_t *animations;
    uint8_t sequence, group;
    signed char frame, nextFrame;
    int count;
    int i;
    uint8_t weight;
    if (!secondary) {
        pose = g_modelWork.poseValues;
        packed = g_packedPose;
        count = 16;
        sequence = object->animation;
        group = object->poseSet;
        frame = (*(AnimationFrame *volatile *)&object->currentFrame)->pose;
        nextFrame = (signed char)object->nextPose;
        weight = object->blend & 0xF;
    } else {
        pose = g_secondaryModelWork.poseValues;
        packed = g_packedSecondaryPose;
        count = 9;
        sequence = object->secondaryAnimation;
        group = object->secondaryPoseSet;
        frame = (*(AnimationFrame *volatile *)&object->secondaryCurrentFrame)->pose;
        nextFrame = (signed char)object->secondaryNextPose;
        weight = object->secondaryBlend & 0xF;
    }
    nextPacked = packed + count;
    animations = g_playerAnimations;
    if (sequence < 96)
        poseStarts = g_playerPoseStarts;
    else if (sequence < 112)
        poseStarts = g_playerPoseStarts60;
    else if (sequence < 128)
        poseStarts = g_playerPoseStarts70;
    else {
        animations = object->stageAnimations;
        poseStarts = (uint32_t *)(animations + 8);
    }
    CopyWords(animations + (poseStarts[group] >> 2) * 4 + (int)frame * 64, packed, count);
    CopyWords(animations + (poseStarts[group] >> 2) * 4 + (int)nextFrame * 64, nextPacked, count);
    for (i = 0; i < count; i++) {
        int fromShift = 6 - (*packed >> 30);
        int toShift = 6 - (*nextPacked >> 30);
        int16_t fromValue;
        int toValue;
        fromValue = (int16_t)((int16_t)(*packed << 6) >> fromShift);
        *pose = fromValue;
        toValue = (int16_t)(*nextPacked << 6) >> toShift;
        *pose++ = (int16_t)(fromValue + (((toValue - fromValue) * weight) >> 4));
        fromValue = (int16_t)((int16_t)(*packed >> 4) >> fromShift);
        *pose = fromValue;
        toValue = (int16_t)(*nextPacked >> 4) >> toShift;
        *pose++ = (int16_t)(fromValue + (((toValue - fromValue) * weight) >> 4));
        fromValue = (int16_t)((int16_t)(*packed >> 14) >> fromShift);
        *pose = fromValue;
        toValue = (int16_t)(*nextPacked >> 14) >> toShift;
        *pose++ = (int16_t)(fromValue + (((toValue - fromValue) * weight) >> 4));
        *pose++ = 0;
        packed++;
        nextPacked++;
    }
}

/* 0x80040B00 */
void UpdateAnimationRootTransform(void *object)
{
    /* Dead code - this stack space is never used. */
    uint8_t unused[8];
    MATRIX matrix;
    RotMatrixYXZ_gte((SVECTOR *)&((EntityBody *)object)->rotation, &matrix);
    if ((signed char)((EntityBody *)object)->flags & ENTITY_COMBINE_MATRIX)
        MulMatrix(&matrix, &((Actor *)object)->matrix);
    ApplyAnimatedModelTransform(object, &matrix);
    WriteOriginalStackAfterRootTransform(&matrix); /* original stack */
}

/* 0x80040B60 */
void ApplyAnimatedModelTransform(Actor *object, EntityMatrix *input)
{
    ModelPartGroup *slots[6];
    VECTOR vector;
    SVECTOR offset;
    Pose *pose;
    int16_t *offsets;
    ActorPart *link;
    MATRIX *partMatrix;
    MATRIX *matrix;
    ModelPartGroup *group;
    ModelPartGroup *scaleGroup;
    ModelPartGroup *parentGroup;
    PartPosition *partPosition;
    PartPosition *parentPosition;
    uint8_t *scale;
    int groupCount;
    int i;
    int j;
    int count;
    int parent;
    int index;

    pose = &g_pose;
    object->matrix = *input;
    offsets = object->jointPositions;
    groupCount = ((object->partCount - 1) >> 2) + 1;
    for (i = 0; i < groupCount; i++) {
        slots[i] = GetModelPartGroup(object, i);
    }
    count = object->jointCount;
    matrix = &slots[0]->matrices[0];
    RotMatrix_gte((SVECTOR *)&pose->parts[0], &g_modelViewMatrix);
    MulMatrix0(input, &g_modelViewMatrix, matrix);
    for (i = 1; i < count; i++) {
        link = &object->parts[i];
        parent = link->parent;
        index = link->joint;
        if (index != 0) {
            matrix = &slots[parent >> 2]->matrices[parent & 3];
            partMatrix = &slots[index >> 2]->matrices[index & 3];
            RotMatrix_gte((SVECTOR *)&pose->parts[index], &g_modelViewMatrix);
            MulMatrix0(matrix, &g_modelViewMatrix, partMatrix);
        } else {
            matrix = &slots[index >> 2]->matrices[index & 3];
            *matrix = slots[0]->matrices[0];
        }
    }
    if (object->engineFlags & ENGINE_PART_SCALES) {
        /* A scale of 64 is 1.0. */
        scale = object->axisScale;
        vector.x = (object->scale.x * scale[0] << g_mapScaleShift) >> 6;
        vector.y = (object->scale.y * scale[1] << g_mapScaleShift) >> 6;
        vector.z = (object->scale.z * scale[2] << g_mapScaleShift) >> 6;
        ScaleMatrix(&object->matrix, &vector);
        for (i = 0; i < count; i++) {
            scaleGroup = slots[i >> 2];
            j = i & 3;
            scale = (uint8_t *)&scaleGroup->scales[j];
            vector.x = (object->scale.x * scale[0] << g_mapScaleShift) >> 6;
            vector.y = (object->scale.y * scale[1] << g_mapScaleShift) >> 6;
            vector.z = (object->scale.z * scale[2] << g_mapScaleShift) >> 6;
            ScaleMatrix(&scaleGroup->matrices[j], &vector);
        }
    } else {
        vector.x = object->scale.x << g_mapScaleShift;
        vector.y = object->scale.y << g_mapScaleShift;
        vector.z = object->scale.z << g_mapScaleShift;
        ScaleMatrix(&object->matrix, &vector);
        for (i = 0; i < count; i++) {
            ScaleMatrix(&slots[i >> 2]->matrices[i & 3], &vector);
        }
    }
    group = slots[0];
    partPosition = &group->positions[0];
    pose->root.x += offsets[0];
    pose->root.y += offsets[1];
    pose->root.z += offsets[2];
    ApplyMatrix(&object->matrix, (SVECTOR *)&pose->root, &vector);
    partPosition->x = vector.x + (object->position.components.x.parts.units << g_mapScaleShift);
    partPosition->y = vector.y + (object->position.components.y.parts.units << g_mapScaleShift);
    partPosition->z = vector.z + (object->position.components.z.parts.units << g_mapScaleShift);
    for (i = 1; i < count; i++) {
        link = &object->parts[i];
        groupCount = link->positionJoint;
        parent = link->parent;
        index = link->joint;
        if (index != 0) {
            parentGroup = slots[parent >> 2];
            partPosition = &slots[groupCount >> 2]->positions[groupCount & 3];
            offset.x = offsets[index * 3];
            offset.y = offsets[index * 3 + 1];
            offset.z = offsets[index * 3 + 2];
            parentPosition = &parentGroup->positions[parent & 3];
            ApplyMatrix(&parentGroup->matrices[parent & 3], &offset, &vector);
            partPosition->x = vector.x + parentPosition->x;
            partPosition->y = vector.y + parentPosition->y;
            partPosition->z = vector.z + parentPosition->z;
        } else {
            partPosition = &slots[groupCount >> 2]->positions[groupCount & 3];
            *partPosition = slots[0]->positions[0];
        }
    }
}
