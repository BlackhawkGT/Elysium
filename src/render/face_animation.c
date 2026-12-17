#include "angles.h"
#include "entity.h"
#include "event_scene.h"
#include "scalar_types.h"
#include "game_globals.h"
#include "player_struct.h"
#include "model_part_transform_views.h"

typedef union FaceMotionWords {
    FaceMotion object;
    struct {
        uint8_t _00[offsetof(FaceMotion, eyes.motion)];
        uint32_t eyes;
        uint8_t _08[offsetof(FaceMotion, mouth.motion) - offsetof(FaceMotion, eyes.motion) - 4];
        uint32_t mouth;
    } words;
} FaceMotionWords;

/* 0x80041344 */
void SetMouthAnimation(void *face, unsigned animation, unsigned step)
{
    FaceMotion *faceMotion = face;
    *(uint32_t *)&faceMotion->mouth.motion = 0;
    faceMotion->mouth.motion = (uint8_t)animation;
    faceMotion->mouth.step = (uint8_t)step;
}

/* 0x80041314 */
void InitializeDualMotionTrack(void *track, struct FaceStep **primary, struct FaceStep **secondary)
{
    FaceMotion *faceMotion = track;
    faceMotion->eyes.motions = primary;
    faceMotion->mouth.motions = secondary;
    *(uint32_t *)&faceMotion->eyes.motion = 0;
    *(uint32_t *)&faceMotion->mouth.motion = 0;
    faceMotion->eyes.held = 1;
    faceMotion->mouth.held = 1;
}

/* 0x80042074 */
int ShortestAngleDelta12(int from, int to)
{
    int delta = (to & ANGLE_MASK) - (from & ANGLE_MASK);
    if ((unsigned)(delta + ANGLE_180) > ANGLE_360)
        delta = (-delta ^ ANGLE_MASK) + 1;
    return delta;
}

/* 0x800411C0 */
void SetEyesFrame(Actor *object, int frame)
{
    UpdateMotionTrackValue(&object->faceTextures[0], frame);
}

/* 0x800411E0 */
void SetMouthFrame(Actor *object, int frame)
{
    UpdateMotionTrackValue(&object->faceTextures[1], frame);
}

/* 0x80041334 */
void SetEyeAnimation(void *face, unsigned animation, unsigned step)
{
    FaceMotion *faceMotion = face;
    ((FaceMotionWords *)faceMotion)->words.eyes = 0;
    faceMotion->eyes.motion = (uint8_t)animation;
    faceMotion->eyes.step = (uint8_t)step;
}

/* 0x80041750 */
void HoldEyes(Actor *object, void *track, int frame)
{
    FaceMotion *faceMotion = track;
    ((FaceMotionWords *)faceMotion)->words.eyes = 0;
    faceMotion->eyes.held = 1;
    SetEyesFrame(object, frame);
}

/* 0x8004177C */
void HoldMouth(Actor *object, void *track, int frame)
{
    FaceMotion *faceMotion = track;
    ((FaceMotionWords *)faceMotion)->words.mouth = 0;
    faceMotion->mouth.held = 1;
    SetMouthFrame(object, frame);
}

/* 0x80041720 */
void HoldPlayerEyes(FaceMotion *faceMotion, unsigned frame)
{
    ((FaceMotionWords *)faceMotion)->words.eyes = 0;
    faceMotion->eyes.held = 1;
    g_player.eyeFrame = (uint8_t)frame;
}

/* 0x80041738 */
void HoldPlayerMouth(FaceMotion *faceMotion, unsigned frame)
{
    ((FaceMotionWords *)faceMotion)->words.mouth = 0;
    faceMotion->mouth.held = 1;
    g_player.mouthFrame = (uint8_t)frame;
}
