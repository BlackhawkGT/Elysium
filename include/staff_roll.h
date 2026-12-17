#ifndef MML2_STAFF_ROLL_H
#define MML2_STAFF_ROLL_H

#include "event_scene.h"
#include "main_audio_stream.h"

typedef struct StaffRollPicture {
    signed char overlay;
    uint8_t duration;
    int16_t holdFrames;
    int16_t textureX;
    int16_t textureY;
    int16_t clutRow;
    uint8_t page;
    uint8_t colorMode;
    int16_t x;
    int16_t y;
} StaffRollPicture;

typedef struct StaffRollState {
    StaffRollPicture *picture;
    uint8_t brightness;
    uint8_t fadeStepFlag;
    uint16_t tint;
    uint8_t tintChange;
    uint8_t beatFrames;
    int16_t beats;
} StaffRollState;

typedef struct StaffRollData {
    int16_t nextBeat;
    int16_t fadeFrames;
    StaffRollState roll;
} StaffRollData;

typedef union StaffRollScene {
    EventScene object;
    struct {
        uint8_t _00[0xc];
        StaffRollData data;
    } staff;
} StaffRollScene;

typedef union StaffRollStream {
    AudioStreamState object;
    struct {
        uint8_t _00[offsetof(AudioStreamState, channels) + offsetof(AudioStreamChannel, loadedPart)];
        int32_t beats;
    } beat;
} StaffRollStream;

#define STAFF_ROLL_DATA(scene) (&((StaffRollScene *)(scene))->staff.data)
#define STAFF_ROLL_BEATS(stream) (((StaffRollStream *)(stream))->beat.beats)

typedef void (*StaffRollPictureStep)(EventScene *, AudioStreamState *);

typedef union StaffRollPictureOverlay {
    struct {
        int16_t u, v, w, h;
    } geometry;
    StaffRollPictureStep callbackWords[2];
} StaffRollPictureOverlay;

/* The picture steps and the overlay rows are one object. The overlay table (g_staffRollPictureOverlays) begins
   inside the step table, so the last picture draws a row made from two picture-step addresses. The Japanese version
   has 4 overlay rows after the steps, the US version 1. */
typedef union StaffRollPictureTables {
    struct {
        StaffRollPictureStep pictureSteps[4];
        StaffRollPictureOverlay geometryOverlays[4];
    } stored;
    struct {
        StaffRollPictureOverlay overlays[6];
    } drawn;
} StaffRollPictureTables;

extern StaffRollPictureTables g_staffRollPictureTables;
extern StaffRollPictureTables g_staffRollPictureTablesJapanese;
#define g_staffRollPictureSteps (g_staffRollPictureTables.stored.pictureSteps)
#define g_staffRollPictureOverlays (g_staffRollPictureTables.drawn.overlays + 1)
#define g_staffRollPictureOverlaysJapanese (g_staffRollPictureTablesJapanese.drawn.overlays + 1)

extern StaffRollPicture g_staffRollPictures[];
extern StaffRollPicture g_staffRollPicturesJapanese[];

void Stage57Event_RunStaffRollPictures(EventScene *scene);
void Stage57Event_StartPicturesAndMusic(EventScene *scene, AudioStreamState *stream);
void Stage57Event_WaitForPictureBeat(EventScene *scene, AudioStreamState *stream);
void Stage57Event_ShowPicturesToMusic(EventScene *scene, AudioStreamState *stream);
void Stage57Event_FadeOutAfterPictures(EventScene *scene, AudioStreamState *stream);
void Stage57Event_DimOrBrightenTint(EventScene *scene);

#endif
