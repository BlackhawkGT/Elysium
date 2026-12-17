#include "ps1_libgte.h"
#include "struct_copies.h"
#include "scalar_types.h"

typedef union RotationMatrix {
    EntityMatrix matrix;
    int words[8];
} RotationMatrix;

/* 0x80041A50 */
void *RotateVectorY(void *result, int angle, int localX, int localY, int localZ)
{
    LongVector localVector;
    LongVector out;
    RotationMatrix matrix;
    matrix.words[0] = 4096;
    matrix.words[1] = 0;
    matrix.words[2] = 4096;
    matrix.words[3] = 0;
    matrix.words[4] = 4096;
    matrix.matrix.translation[0] = 0;
    matrix.matrix.translation[1] = 0;
    matrix.matrix.translation[2] = 0;
    RotMatrixY(angle, &matrix.matrix);
    localVector.x = localX << 12;
    localVector.y = localY << 12;
    localVector.z = localZ << 12;
    ApplyMatrixLV(&matrix.matrix, &localVector, &out);
    ORIGINAL_STACK_PAIR_FOR(WRITER_PLAYER_MOVE, 0x1F800310, (uint32_t)out.z, (uint32_t)matrix.words[0]); /* original stack */
    *(LongVector *)result = out;
    return result;
}

/* 0x80041B1C */
LongVector RotateVectorYXZ(EntityRotation *angles, int localX, int localY, int localZ)
{
    LongVector localVector;
    LongVector out;
    RotationMatrix matrix;
    matrix.words[0] = 4096;
    matrix.words[1] = 0;
    matrix.words[2] = 4096;
    matrix.words[3] = 0;
    matrix.words[4] = 4096;
    matrix.matrix.translation[0] = 0;
    matrix.matrix.translation[1] = 0;
    matrix.matrix.translation[2] = 0;
    RotMatrixYXZ((SVECTOR *)angles, &matrix.matrix);
    localVector.x = localX << 12;
    localVector.y = localY << 12;
    localVector.z = localZ << 12;
    ApplyMatrixLV(&matrix.matrix, &localVector, &out);
    return out;
}
