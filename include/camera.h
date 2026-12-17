#ifndef MML2_CAMERA_H
#define MML2_CAMERA_H

#include "scalar_types.h"
#include "scene_script.h"
#include "scene_camera_data.h"

typedef struct CameraPoint {
    int32_t x;
    int32_t y;
    int32_t z;
    int32_t w;
} CameraPoint;

typedef union CameraRotation {
    struct {
        int16_t pitch;
        int16_t yaw;
        int16_t roll;
        int16_t _06;
    } angles;
    uint32_t words[2];
} CameraRotation;

typedef struct Camera {
    uint8_t state;
    uint8_t unusedStateByte;
    uint8_t unusedBlendByte;
    uint8_t blendMode;
    union {
        struct {
            uint8_t mode;
            uint8_t blendPhase;
            uint8_t _06;
            uint8_t _07;
        } bytes;
        uint32_t modeWord;
    } modeData;
    signed char blendFramesLeft;
    uint8_t _09;
    uint8_t yawMode;
    uint8_t angleMode;
    CameraPoint target;
    CameraPoint previousTarget;
    CameraPoint position;
    CameraPoint previousPosition;
    CameraPoint blendFrom;
    CameraPoint blendTo;
    CameraPoint savedTarget;
    CameraRotation rotation;
    CameraRotation previousRotation;
    uint8_t _8C[8];
    CameraView view;
    CameraView _9E;
    CameraView areaView;
    CameraView blendFromView;
    CameraView blendToView;
    CameraView savedView;
    int16_t unusedSetting; /* cleared with the area camera */
    int16_t lookPitch;
    int16_t rollOffset;
    int16_t _D6;
    int16_t shake;
    int16_t shakeHigh; /* cleared with the shake, never read */
    int16_t shakeStep;
    int16_t _DE;
    struct EntityPosition *talkPartner;
} Camera;

typedef struct CameraGlide {
    int32_t time;
    int32_t length;
    int32_t from[3];
    int32_t to[3];
} CameraGlide;

typedef struct SceneCamera {
    uint8_t _00[4];
    uint8_t follow;
    uint8_t usesPosition;
    uint8_t followEntity;
    uint8_t glides; /* The low nibble controls focus easing; the high nibble controls view easing. */
    int32_t focus[3];
    int32_t roll;
    int32_t focusShift[3];
    int32_t _24;
    int32_t focusSpeed[3];
    int32_t _34;
    int32_t positionSpeed[3];
    int32_t _44;
    int32_t position[3];
    int32_t _54;
    int32_t heading;
    int32_t pitch;
    int32_t distance;
    int32_t headingSpeed;
    int32_t pitchSpeed;
    int32_t distanceSpeed;
    CameraGlide focusGlide;
    CameraGlide viewGlide;
    SceneWord *script;
} SceneCamera;

typedef struct {
    int v[4];
} OrbitCenter;

void SetOrbitCamera(int *origin, int distance, unsigned int heading, unsigned int pitch, unsigned int roll);
void SetTalkCameraTarget(struct EntityPosition *target);

#define g_sceneCameraRoll (g_sceneCamera.roll)

#include "door_scenes.h"

#endif
