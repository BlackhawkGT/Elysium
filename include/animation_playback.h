#ifndef MML2_ANIMATION_PLAYBACK_H
#define MML2_ANIMATION_PLAYBACK_H

#include "model_matrix_work.h"

#include "ps1_libgte.h"
#include "libgte.h"

struct PartAngles;
struct Player;

void ApplyAnimatedModelTransform(Actor *object, struct EntityMatrix *input);
void BlendModelPose(Actor *object, signed char nextFrame, signed char weight);
void TransformPlayerPart(struct Player *object, int part, const struct PartAngles *angles, const short *offset);
void TransformPlayerPartYXZ(struct Player *object, int part, const struct PartAngles *angles, const short *offset);

/* Moves an animation on once its frame timer runs out. A keyframe whose control byte (byte 3) has the top bit set
   either holds for the frames in byte 1 (0xFF) or jumps back to keyframe (control & 0x7F); any other keyframe is
   followed by the next one, and onNextKeyframe runs after it is loaded. */
#define STEP_ANIMATION_KEYFRAME(keyframe, current, frames, pose, timer, frameIndex, control, onNextKeyframe) \
    do {                                                                                                     \
        control = (keyframe)->status;                                                                        \
        if ((signed char)control & 0x80) {                                                                   \
            if (control == 0xff) {                                                                           \
                timer = (keyframe)->duration;                                                                \
            } else {                                                                                         \
                current = (frames) + (control & 0x7f);                                                       \
                pose = *(uint32_t *)(current);                                                               \
                frameIndex = 0;                                                                              \
            }                                                                                                \
        } else {                                                                                             \
            (current)++;                                                                                     \
            keyframe = current;                                                                              \
            pose = *(uint32_t *)(keyframe);                                                                  \
            frameIndex++;                                                                                    \
            onNextKeyframe;                                                                                  \
        }                                                                                                    \
    } while (0)

/* A keyframe with bit 4 set (and bit 7 clear) blends into the next pose that differs from its own; the low four
   bits give the blend speed. */
#define FIND_BLEND_TARGET(keyframe, flags, first, next, blend, nextPose) \
    flags = (keyframe)->status;                                          \
    if (((signed char)flags & 0x90) == 0x10) {                           \
        blend = flags & 0xf | 0x80;                                      \
        first = (keyframe)->pose;                                        \
        do {                                                             \
            next = (++(keyframe))->pose;                                 \
        } while (first == (signed char)next);                            \
        nextPose = next;                                                 \
    }

#endif
