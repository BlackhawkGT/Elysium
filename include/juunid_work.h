#ifndef MML2_JUUNID_WORK_H
#define MML2_JUUNID_WORK_H

#include "entity.h"

typedef struct JuunidMotionWork {
    ShortVector acceleration;
    int16_t scaleOffset;
    uint16_t pitchSpeed;
    uint8_t contactFlags;
    uint8_t behaviorFlags;
    uint16_t pitchAcceleration;
    uint16_t turnAcceleration;
} JuunidMotionWork;

#define JUUNID_MOTION(e) ((JuunidMotionWork *)&(e)->acceleration)

/* JuunidMotionWork.behaviorFlags bits. */
#define JUUNID_NO_HIT_SPHERE 0x01
#define JUUNID_IGNORES_HITS 0x02
/* Set when it starts to roll with the player ahead; it then turns without reversing. */
#define JUUNID_PLAYER_AHEAD 0x08
/* Its spheres attack, and it keeps spinning as it dies. */
#define JUUNID_ROLLING 0x20
#define JUUNID_NO_LOCK_ON 0x80

#endif
