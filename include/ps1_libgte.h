#ifndef MML2_PS1_LIBGTE_H
#define MML2_PS1_LIBGTE_H

#include "geometry_types.h"

/* Bits 22-30 of the geometry chip's flag register: a result overflowed or was clamped. */
#define GTE_OVERFLOW_FLAGS 0x7fc00000

void InitGeom();
void SetGeomOffset(long x, long y);
void SetGeomScreen(long distance);
void SetRotMatrix(MATRIX *matrix);
void SetTransMatrix(MATRIX *matrix);
void SetFarColor(long red, long green, long blue);
void SetFogNear(long nearDistance, long projectionDistance);

MATRIX *RotMatrix(SVECTOR *rotation, MATRIX *matrix);
MATRIX *RotMatrixYXZ(SVECTOR *rotation, MATRIX *matrix);
MATRIX *RotMatrixZXY(SVECTOR *rotation, MATRIX *matrix);
MATRIX *RotMatrix_gte(SVECTOR *rotation, MATRIX *matrix);
MATRIX *RotMatrixYXZ_gte(SVECTOR *rotation, MATRIX *matrix);
MATRIX *RotMatrixZYX_gte(SVECTOR *rotation, MATRIX *matrix);
MATRIX *RotMatrixX(long angle, MATRIX *matrix);
MATRIX *RotMatrixY(long angle, MATRIX *matrix);
MATRIX *RotMatrixZ(long angle, MATRIX *matrix);
MATRIX *TransMatrix(MATRIX *matrix, VECTOR *translation);
MATRIX *ScaleMatrix(MATRIX *matrix, VECTOR *scale);
MATRIX *TransposeMatrix(MATRIX *matrix, MATRIX *destination);
MATRIX *MulMatrix(MATRIX *matrix, MATRIX *right);
MATRIX *MulMatrix0(MATRIX *left, MATRIX *right, MATRIX *destination);

VECTOR *ApplyMatrix(MATRIX *matrix, SVECTOR *point, VECTOR *destination);
VECTOR *ApplyMatrixLV(MATRIX *matrix, VECTOR *point, VECTOR *destination);
SVECTOR *ApplyMatrixSV(MATRIX *matrix, SVECTOR *point, SVECTOR *destination);
long VectorNormal(VECTOR *vector, VECTOR *destination);

long SquareRoot0(long value);
long ratan2(long y, long x);
int rsin(int angle);
int rcos(int angle);

#endif
