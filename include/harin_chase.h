#ifndef MML2_HARIN_CHASE_H
#define MML2_HARIN_CHASE_H

#include "entity.h"
#include "hit_record.h"

typedef struct ChaseShotData {
    uint8_t _00[4];
    int16_t chaseDelay; /* frames before it starts turning toward the player */
    int16_t targetHeight;
    HitRecord hit;
    uint16_t textureU;
    int16_t bobAmplitude;
    int16_t lifetime;
    uint16_t clut;
} ChaseShotData;

#define CHASE_SHOT_DATA(e) ((ChaseShotData *)&(e)->data)

void QueueTexturedQuadAtObject(SceneObject *object);

#endif
