#ifndef MML2_FACE_ANIMATION_H
#define MML2_FACE_ANIMATION_H

#include "scalar_types.h"

typedef struct FaceCue {
    uint16_t frame;
    uint8_t animation;
    uint8_t step;
} FaceCue;

#define FACE_CUES_END 0xFFFF

typedef struct FaceStep {
    signed char frame;
    signed char frames;
    signed char command;
    signed char argument;
} FaceStep;

typedef FaceStep *FaceAnimation;

void SetPackedMotionTrackFields(uint32_t *packed, int uOffset, uint8_t vOffset, int texturePage);

/* Values of FaceStep.command. */
#define FACE_NEXT 0 /* go on to the next step */
#define FACE_STOP 1 /* stop, and the frame stays */
#define FACE_LOOP 2 /* start the animation over (step 0) */
#define FACE_JUMP 4 /* move by `argument` steps */

#define FACE_SHOW(frame, frames) { frame, frames, FACE_NEXT, 0 }
#define FACE_SHOW_STOP(frame, frames) { frame, frames, FACE_STOP, 0 }
#define FACE_SHOW_LOOP(frame, frames) { frame, frames, FACE_LOOP, 0 }
#define FACE_SHOW_JUMP(frame, frames, by) { frame, frames, FACE_JUMP, by }

#endif
