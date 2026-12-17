#include "face_animation.h"
#include "event_scene.h"
#include "game_globals.h"
#include "player_struct.h"
#include "game_functions.h"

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
