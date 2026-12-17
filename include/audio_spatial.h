#ifndef MML2_AUDIO_SPATIAL_H
#define MML2_AUDIO_SPATIAL_H

#include "main_state_words.h"
#include "position_math_functions.h"

#define AUDIO_DISTANCE_LIMIT (7000 * g_soundRangeScale) /* sound range */

typedef struct SequenceVector {
    int x, y, z;
} SequenceVector;

void GetSequenceSpatialVector(AudioState *channel, struct SequenceVector *out);
int TransformSequenceVectorXZ(int x, int z);
int TransformSequenceVector(int x, int y, int z);

#endif
