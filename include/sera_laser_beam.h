#ifndef MML2_SERA_LASER_BEAM_H
#define MML2_SERA_LASER_BEAM_H

#include "entity.h"
#include "hit_record.h"

typedef struct SeraLaserBeamWork {
    int16_t timer;
    int16_t segmentCount;
    int16_t partIndex;
    int16_t partHeight;
    int16_t partRadius;
    int16_t _0A;
    HitRecord hit;
    struct EntityBody *owner;
} SeraLaserBeamWork;

void SeraLaserBeam_FollowParentPart(Model *self, SeraLaserBeamWork *data);
void SeraLaserBeam_DrawGlowSprites(Model *self, SeraLaserBeamWork *data);
void SeraLaserBeam_DrawBeam(Model *self, SeraLaserBeamWork *data);
void SeraSparkRing_GetFlashColor(uint32_t *out, uint32_t phase, uint32_t mode);

/* The ring segments' start angles, one sixth of a turn apart. */
extern int16_t g_seraLaserBeamRingAngles[7];

#endif
