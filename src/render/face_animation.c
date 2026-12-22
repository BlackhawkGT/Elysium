#include "angles.h"
#include "entity.h"
#include "event_scene.h"
#include "face_animation.h"
#include "game_functions.h"
#include "game_globals.h"
#include "model_part_transform_views.h"
#include "player_struct.h"
#include "scalar_types.h"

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

/* 0x800412E4 */
void SetPackedMotionTrackFields(uint32_t *packed, int uOffset, uint8_t vOffset, int texturePage)
{
    *packed = (*packed & 0x3fff0000) | ((uint8_t)uOffset | ((uint32_t)vOffset << 8) | ((uint32_t)texturePage << 30));
}

/* 0x80041354 */
void AdvanceMotionTrack(FaceMotion *face)
{
    Player *player = &g_player;
    FaceStep *frame;
    if (face->eyes.held == 0 && face->eyes.motions != 0) {
        frame = &face->eyes.motions[face->eyes.motion][face->eyes.step];
        player->eyeFrame = frame->frame;
        if (++face->eyes.timer >= frame->frames) {
            switch (frame->command) {
                case 1:
                    face->eyes.held = 1;
                    break;
                case 2:
                    face->eyes.step = 0;
                    break;
                case 4:
                    face->eyes.step += frame->argument;
                    break;
                default:
                    face->eyes.step++;
                    break;
            }
            face->eyes.timer = 0;
        }
    }
    if (face->mouth.held == 0 && face->mouth.motions != 0) {
        frame = &face->mouth.motions[face->mouth.motion][face->mouth.step];
        player->mouthFrame = frame->frame;
        if (++face->mouth.timer >= frame->frames) {
            switch (frame->command) {
                case 1:
                    face->mouth.held = 1;
                    break;
                case 2:
                    face->mouth.step = 0;
                    break;
                case 4:
                    face->mouth.step += frame->argument;
                    break;
                default:
                    face->mouth.step++;
                    break;
            }
            face->mouth.timer = 0;
        }
    }
}

/* 0x80041528 */
void AdvanceFaceAnimation(Actor *entity, FaceMotion *tracks)
{
    FaceStep *frame;
    FaceStep *frames;
    signed char command;
    if (tracks->eyes.held == 0 && tracks->eyes.motions != 0) {
        frames = tracks->eyes.motions[tracks->eyes.motion];
        frame = frames + tracks->eyes.step;
        SetEyesFrame(entity, frame->frame);
        if (++tracks->eyes.timer >= frame->frames) {
            command = frame->command;
            switch (command) {
                case 1:
                    tracks->eyes.held = 1;
                    break;
                case 2:
                    tracks->eyes.step = 0;
                    break;
                case 4:
                    tracks->eyes.step += frame->argument;
                    break;
                default:
                    tracks->eyes.step++;
                    break;
            }
            tracks->eyes.timer = 0;
        }
    }
    if (tracks->mouth.held == 0 && tracks->mouth.motions != 0) {
        frames = tracks->mouth.motions[tracks->mouth.motion];
        frame = frames + tracks->mouth.step;
        SetMouthFrame(entity, frame->frame);
        if (++tracks->mouth.timer >= frame->frames) {
            command = frame->command;
            switch (command) {
                case 1:
                    tracks->mouth.held = 1;
                    break;
                case 2:
                    tracks->mouth.step = 0;
                    break;
                case 4:
                    tracks->mouth.step += frame->argument;
                    break;
                default:
                    tracks->mouth.step++;
            }
            tracks->mouth.timer = 0;
        }
    }
}
