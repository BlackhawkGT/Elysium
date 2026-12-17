#ifndef MML2_MODEL_PART_TRANSFORM_VIEWS_H
#define MML2_MODEL_PART_TRANSFORM_VIEWS_H

#include "entity_model_parts.h"
#include "libgte.h"

typedef union ModelPartMatrixCopy {
    MATRIX matrix;
    MatrixCopy copy;
} ModelPartMatrixCopy;

typedef union ModelPartGroupMatrices {
    ModelPartGroup object;
    MatrixCopy matrices[4];
} ModelPartGroupMatrices;

void GetPointAlongModelPart(void *object, int part, int distance, void *output);
void TransformPointByModelPart(void *object, int part, void *offset, void *output);
void UpdateMotionVectorState(Actor *object);

#define ENGINE_PART_SCALES 0x40
void UpdateMotionTrackValue(uint32_t *track, int value);

#endif
