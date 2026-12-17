#include <stdint.h>

#include <INLINE_C.H>

#include "animation_playback.h"
#include "game_functions.h"
#include "game_globals.h"
#include "libgte.h"

/* 0x8005F468. Turns vector (an SVECTOR) by the rotation part of matrix and writes the 32-bit results to output (a
   VECTOR). The rotation stays loaded in the geometry chip. */
VECTOR *ApplyMatrix(MATRIX *matrix, SVECTOR *vector, VECTOR *output)
{
    gte_SetRotMatrix(matrix);
    gte_ldv0(vector);
    gte_rtv0();
    gte_stlvnl(output);
    return output;
}

/* 0x8005F4B8. The same with 16-bit results, which stop at -32768 and 32767. */
SVECTOR *ApplyMatrixSV(MATRIX *matrix, SVECTOR *vector, SVECTOR *output)
{
    gte_SetRotMatrix(matrix);
    gte_ldv0(vector);
    gte_rtv0();
    gte_stsv(output);
    return output;
}

/* The chip takes 16-bit values only, so a 32-bit value goes in as its multiples of 32768 and the rest, both with
   the value's sign. */
static void SplitValue(int32_t value, int32_t *high, int32_t *low)
{
    if (value < 0) {
        int32_t magnitude = (int32_t)(0u - (uint32_t)value); /* -2^31 stays -2^31, as on the PS1 */
        *high = -(magnitude >> 15);
        *low = -(magnitude & 0x7FFF);
    } else {
        *high = value >> 15;
        *low = value & 0x7FFF;
    }
}

/* 0x8005F1F8. ApplyMatrix for a VECTOR. The parts above 16 bits of each multiple of 32768 are lost, so values from
   2^30 up, or below -2^30, come out wrong; the sums wrap at 32 bits. */
VECTOR *ApplyMatrixLV(MATRIX *matrix, VECTOR *vector, VECTOR *output)
{
    VECTOR high, low, highPart, lowPart;

    gte_SetRotMatrix(matrix);
    SplitValue(vector->x, &high.x, &low.x);
    SplitValue(vector->y, &high.y, &low.y);
    SplitValue(vector->z, &high.z, &low.z);
    gte_ldlvl(&high);
    gte_rtir_sf0();
    gte_stlvnl(&highPart);
    gte_ldlvl(&low);
    gte_rtir();
    gte_stlvnl(&lowPart);
    output->x = (int32_t)(((uint32_t)highPart.x << 3) + (uint32_t)lowPart.x);
    output->y = (int32_t)(((uint32_t)highPart.y << 3) + (uint32_t)lowPart.y);
    output->z = (int32_t)(((uint32_t)highPart.z << 3) + (uint32_t)lowPart.z);
    return output;
}

/* left times right, one column of right at a time. Each value stops at -32768 and 32767. Nothing is written until
   all of it is worked out, so output may be either of the two. */
static void MultiplyRotations(const MATRIX *left, const MATRIX *right, MATRIX *output)
{
    SVECTOR column, turned[3];
    int i;

    gte_SetRotMatrix(left);
    for (i = 0; i < 3; i++) {
        column.x = right->rotation[0][i];
        column.y = right->rotation[1][i];
        column.z = right->rotation[2][i];
        gte_ldv0(&column);
        gte_rtv0();
        gte_stsv(&turned[i]);
    }
    for (i = 0; i < 3; i++) {
        output->rotation[0][i] = turned[i].x;
        output->rotation[1][i] = turned[i].y;
        output->rotation[2][i] = turned[i].z;
    }
    /* The last value is stored as a word, so the halfword after the rotation gets its sign. */
    output->spare = turned[2].z < 0 ? -1 : 0;
}

/* 0x8005F0E8. The rotation parts only; the translation isn't touched. left stays loaded in the geometry chip. */
MATRIX *MulMatrix0(MATRIX *left, MATRIX *right, MATRIX *output)
{
    MultiplyRotations(left, right, output);
    return output;
}

/* 0x8005F358. matrix becomes matrix times right. */
MATRIX *MulMatrix(MATRIX *matrix, MATRIX *right)
{
    MultiplyRotations(matrix, right, matrix);
    return matrix;
}

/* The sine and cosine of an angle in 4096ths of a turn. A negative angle looks up its opposite and negates the sine. */
static void SineAndCosine(int angle, int *sine, int *cosine)
{
    int index;

    if (angle < 0) {
        index = (0 - (unsigned int)angle) & 0xFFF;
        *sine = -rcossin_tbl[index * 2];
    } else {
        index = angle & 0xFFF;
        *sine = rcossin_tbl[index * 2];
    }
    *cosine = rcossin_tbl[index * 2 + 1];
}

/* These three work without the geometry chip and shift after each multiply. They set only the rotation part. */

/* 0x8005F768. The rotation about Z, then Y, then X. The game uses RotMatrix_gte instead, which rounds a little
   differently. */
MATRIX *RotMatrix(SVECTOR *angles, MATRIX *matrix)
{
    int sx, cx, sy, cy, sz, cz;
    int czNegSy, szNegSy;

    SineAndCosine(angles->x, &sx, &cx);
    SineAndCosine(angles->y, &sy, &cy);
    SineAndCosine(angles->z, &sz, &cz);
    czNegSy = cz * -sy >> 12;
    szNegSy = sz * -sy >> 12;
    matrix->rotation[0][0] = cz * cy >> 12;
    matrix->rotation[0][1] = -(sz * cy) >> 12;
    matrix->rotation[0][2] = sy;
    matrix->rotation[1][0] = (sz * cx >> 12) - (czNegSy * sx >> 12);
    matrix->rotation[1][1] = (cz * cx >> 12) + (szNegSy * sx >> 12);
    matrix->rotation[1][2] = -(cy * sx) >> 12;
    matrix->rotation[2][0] = (sz * sx >> 12) + (czNegSy * cx >> 12);
    matrix->rotation[2][1] = (cz * sx >> 12) - (szNegSy * cx >> 12);
    matrix->rotation[2][2] = cy * cx >> 12;
    return matrix;
}

/* 0x8005F9F8. The rotation about Z, then X, then Y. */
MATRIX *RotMatrixYXZ(SVECTOR *angle, MATRIX *matrix)
{
    int sx, cx, sy, cy, sz, cz;
    int sySx, cySx;

    SineAndCosine(angle->x, &sx, &cx);
    SineAndCosine(angle->y, &sy, &cy);
    SineAndCosine(angle->z, &sz, &cz);
    sySx = sy * sx >> 12;
    cySx = cy * sx >> 12;
    matrix->rotation[0][0] = (cy * cz >> 12) + (sySx * sz >> 12);
    matrix->rotation[0][1] = (sySx * cz >> 12) - (cy * sz >> 12);
    matrix->rotation[0][2] = sy * cx >> 12;
    matrix->rotation[1][0] = sz * cx >> 12;
    matrix->rotation[1][1] = cz * cx >> 12;
    matrix->rotation[1][2] = -sx;
    matrix->rotation[2][0] = (cySx * sz >> 12) - (sy * cz >> 12);
    matrix->rotation[2][1] = (sy * sz >> 12) + (cySx * cz >> 12);
    matrix->rotation[2][2] = cy * cx >> 12;
    return matrix;
}

/* 0x80060168. The rotation about Y, then X, then Z. */
MATRIX *RotMatrixZXY(SVECTOR *angle, MATRIX *matrix)
{
    int sx, cx, sy, cy, sz, cz;
    int sxSy, sxCy;

    SineAndCosine(angle->x, &sx, &cx);
    SineAndCosine(angle->y, &sy, &cy);
    SineAndCosine(angle->z, &sz, &cz);
    sxSy = sx * sy >> 12;
    sxCy = sx * cy >> 12;
    matrix->rotation[0][0] = (cz * cy >> 12) - (sxSy * sz >> 12);
    matrix->rotation[0][1] = -(sz * cx) >> 12;
    matrix->rotation[0][2] = (cz * sy >> 12) + (sxCy * sz >> 12);
    matrix->rotation[1][0] = (sz * cy >> 12) + (sxSy * cz >> 12);
    matrix->rotation[1][1] = cz * cx >> 12;
    matrix->rotation[1][2] = (sz * sy >> 12) - (sxCy * cz >> 12);
    matrix->rotation[2][0] = -(cx * sy) >> 12;
    matrix->rotation[2][1] = sx;
    matrix->rotation[2][2] = cx * cy >> 12;
    return matrix;
}

MATRIX *RotMatrixZ(long angle, MATRIX *matrix);

/* These three turn the rotation part of matrix further, each by the rotation about one axis, without the geometry
   chip, and leave the row along that axis and the translation as they were. */

/* 0x8005FC88 */
MATRIX *RotMatrixX(long angle, MATRIX *matrix)
{
    int sine, cosine, j;

    SineAndCosine(angle, &sine, &cosine);
    for (j = 0; j < 3; j++) {
        int y = matrix->rotation[1][j];
        int z = matrix->rotation[2][j];
        matrix->rotation[1][j] = (cosine * y - sine * z) >> 12;
        matrix->rotation[2][j] = (sine * y + cosine * z) >> 12;
    }
    return matrix;
}

/* 0x8005FE28 */
MATRIX *RotMatrixY(long heading, MATRIX *matrix)
{
    int sine, cosine, j;

    SineAndCosine(heading, &sine, &cosine);
    for (j = 0; j < 3; j++) {
        int x = matrix->rotation[0][j];
        int z = matrix->rotation[2][j];
        matrix->rotation[0][j] = (cosine * x + sine * z) >> 12;
        matrix->rotation[2][j] = (cosine * z - sine * x) >> 12;
    }
    return matrix;
}

/* 0x8005FFC8 */
MATRIX *RotMatrixZ(long angle, MATRIX *matrix)
{
    int sine, cosine, j;

    SineAndCosine(angle, &sine, &cosine);
    for (j = 0; j < 3; j++) {
        int x = matrix->rotation[0][j];
        int y = matrix->rotation[1][j];
        matrix->rotation[0][j] = (cosine * x - sine * y) >> 12;
        matrix->rotation[1][j] = (sine * x + cosine * y) >> 12;
    }
    return matrix;
}

/* The geometry chip multiplies the three values of vector by factor and shifts each result by 12. */
static void ScaleByGte(int16_t factor, SVECTOR *vector, SVECTOR *scaled)
{
    gte_lddp(factor);
    gte_ldsv(vector);
    gte_gpf12();
    gte_stsv(scaled);
}

typedef struct {
    SVECTOR byCosineB, bySineB, byCosineZ, bySineZ;
} GteRotation;

/* The angles' sines and cosines multiplied together, which the GTE's rotations share. */
static void MultiplyAngles(int sineA, int cosineA, int sineB, int cosineB, int sineZ, int cosineZ,
                             GteRotation *gte)
{
    SVECTOR values;

    values.x = sineA;
    values.y = sineZ;
    values.z = cosineZ;
    ScaleByGte(cosineB, &values, &gte->byCosineB);
    ScaleByGte(sineB, &values, &gte->bySineB);
    values.x = cosineA;
    values.y = gte->bySineB.x;
    values.z = gte->byCosineB.x;
    ScaleByGte(cosineZ, &values, &gte->byCosineZ);
    ScaleByGte(sineZ, &values, &gte->bySineZ);
}

/* These three set only the rotation part of the matrix. Each leaves the last of its results in the geometry chip,
   which also adds them to its color list. */

/* 0x800605F8. The rotation about Z, then Y, then X; the one the game calls for RotMatrix. */
MATRIX *RotMatrix_gte(SVECTOR *angle, MATRIX *matrix)
{
    int sx, cx, sy, cy, sz, cz;
    GteRotation gte;

    SineAndCosine(angle->z, &sz, &cz);
    SineAndCosine(angle->y, &sy, &cy);
    SineAndCosine(angle->x, &sx, &cx);
    MultiplyAngles(sy, cy, sx, cx, sz, cz, &gte);
    matrix->rotation[0][0] = gte.byCosineZ.x;
    matrix->rotation[0][1] = -gte.bySineZ.x;
    matrix->rotation[0][2] = sy;
    matrix->rotation[1][0] = gte.byCosineZ.y + gte.byCosineB.y;
    matrix->rotation[1][1] = gte.byCosineB.z - gte.bySineZ.y;
    matrix->rotation[1][2] = -(cy * sx >> 12);
    matrix->rotation[2][0] = gte.bySineB.y - gte.byCosineZ.z;
    matrix->rotation[2][1] = gte.bySineB.z + gte.bySineZ.z;
    matrix->rotation[2][2] = cy * cx >> 12;
    return matrix;
}

/* 0x80060808. The rotation about Z, then X, then Y. Gives the same values as RotMatrixYXZ. */
MATRIX *RotMatrixYXZ_gte(SVECTOR *angle, MATRIX *matrix)
{
    int sx, cx, sy, cy, sz, cz;
    GteRotation gte;

    SineAndCosine(angle->z, &sz, &cz);
    SineAndCosine(angle->y, &sy, &cy);
    SineAndCosine(angle->x, &sx, &cx);
    MultiplyAngles(sx, cx, sy, cy, sz, cz, &gte);
    matrix->rotation[0][0] = gte.byCosineB.z + gte.bySineZ.y;
    matrix->rotation[0][1] = gte.byCosineZ.y - gte.byCosineB.y;
    matrix->rotation[0][2] = cx * sy >> 12;
    matrix->rotation[1][0] = gte.bySineZ.x;
    matrix->rotation[1][1] = gte.byCosineZ.x;
    matrix->rotation[1][2] = -sx;
    matrix->rotation[2][0] = gte.bySineZ.z - gte.bySineB.z;
    matrix->rotation[2][1] = gte.byCosineZ.z + gte.bySineB.y;
    matrix->rotation[2][2] = cx * cy >> 12;
    return matrix;
}

/* 0x800603F8. The rotation about X, then Y, then Z. */
MATRIX *RotMatrixZYX_gte(SVECTOR *angles, MATRIX *matrix)
{
    int sx, cx, sy, cy, sz, cz;
    GteRotation gte;

    SineAndCosine(angles->z, &sz, &cz);
    SineAndCosine(angles->y, &sy, &cy);
    SineAndCosine(angles->x, &sx, &cx);
    MultiplyAngles(sy, cy, sx, cx, sz, cz, &gte);
    matrix->rotation[0][0] = gte.byCosineZ.x;
    matrix->rotation[0][1] = gte.byCosineZ.y - gte.byCosineB.y;
    matrix->rotation[0][2] = gte.byCosineZ.z + gte.bySineB.y;
    matrix->rotation[1][0] = gte.bySineZ.x;
    matrix->rotation[1][1] = gte.bySineZ.y + gte.byCosineB.z;
    matrix->rotation[1][2] = gte.bySineZ.z - gte.bySineB.z;
    matrix->rotation[2][0] = -sy;
    matrix->rotation[2][1] = cy * sx >> 12;
    matrix->rotation[2][2] = cy * cx >> 12;
    return matrix;
}

/* 0x8005F548. Scales each column of the rotation by the matching value of scale (4096 is 1.0). The results wrap at
   32 bits before the shift. The translation isn't touched. */
MATRIX *ScaleMatrix(MATRIX *matrix, VECTOR *scale)
{
    int32_t factor[3];
    int32_t value = 0;
    int i, j;

    factor[0] = scale->x;
    factor[1] = scale->y;
    factor[2] = scale->z;
    for (i = 0; i < 3; i++) {
        for (j = 0; j < 3; j++) {
            value = (int32_t)((uint32_t)matrix->rotation[i][j] * (uint32_t)factor[j]) >> 12;
            matrix->rotation[i][j] = (int16_t)value;
        }
    }
    /* The last value is stored as a word, so the halfword after the rotation gets its upper half. */
    matrix->spare = (int16_t)(value >> 16);
    return matrix;
}

/* 0x8005F518. Copies translation into the matrix. */
MATRIX *TransMatrix(MATRIX *matrix, VECTOR *translation)
{
    matrix->translation[0] = translation->x;
    matrix->translation[1] = translation->y;
    matrix->translation[2] = translation->z;
    return matrix;
}

/* 0x8005F728. Writes the transpose of the rotation part of source to output, which may be source itself. Neither
   translation nor the halfword after the rotation is touched. */
MATRIX *TransposeMatrix(MATRIX *source, MATRIX *output)
{
    int16_t rotation[3][3];
    int i, j;

    for (i = 0; i < 3; i++) {
        for (j = 0; j < 3; j++) {
            rotation[i][j] = source->rotation[j][i];
        }
    }
    for (i = 0; i < 3; i++) {
        for (j = 0; j < 3; j++) {
            output->rotation[i][j] = rotation[i][j];
        }
    }
    return output;
}
