#include "ps1_libgte.h"
#include "audio_spatial.h"

/* 0x8001FB54 */
int TransformSequenceVectorXZ(int x, int z)
{
    struct SequenceVector origin;
    int result;
    GetSequenceSpatialVector(&g_audioState, &origin);
    x = (uint32_t)x - (uint32_t)origin.x;
    x >>= 16;
    z = (uint32_t)z - (uint32_t)origin.z;
    z >>= 16;
    result = SquareRoot0((uint32_t)x * x + (uint32_t)z * z);
    if (result > AUDIO_DISTANCE_LIMIT)
        return -1;
    return result;
}

/* 0x8001FBD8 */
int TransformSequenceVector(int x, int y, int z)
{
    struct SequenceVector origin;
    int result;
    GetSequenceSpatialVector(&g_audioState, &origin);
    x = (uint32_t)x - (uint32_t)origin.x;
    x >>= 16;
    y = (uint32_t)y - (uint32_t)origin.y;
    y >>= 16;
    z = (uint32_t)z - (uint32_t)origin.z;
    z >>= 16;
    result = SquareRoot0((uint32_t)x * x + (uint32_t)y * y + (uint32_t)z * z);
    if (result > AUDIO_DISTANCE_LIMIT)
        return -1;
    return result;
}
