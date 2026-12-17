#ifndef MML2_JAKKO_H
#define MML2_JAKKO_H

#include "event_scene.h"
#include "scalar_types.h"
#include "hit_record.h"

typedef struct JakkoData {
    HitRecord hit;
    uint8_t status;
    uint8_t contact;
    int16_t aimPitch;
    uint8_t _0C[4];
    union {
        int16_t timer;
        uint8_t timerLow;
    } extra;
    uint8_t wallHits;
    uint8_t _13;
    uint16_t circleDirection;
    uint8_t moveFlags;
    uint8_t shotCooldown;
    int16_t dropSpeed;
    int16_t circleHeading;
    int16_t circleDistance;
    int16_t circleHeight;
} JakkoData;
typedef struct JakkoMandaRuinsData {
    HitRecord hit;
    uint8_t mode;
    uint8_t contact;
    int16_t homeX;
    int16_t homeY;
    int16_t homeZ;
    int16_t targetX;
    int16_t targetY;
    int16_t targetZ;
    int16_t savedPitch;
    int16_t savedHeading;
    union {
        int16_t hoverTime;
        uint8_t hoverTimeLow;
    } hoverTimeData;
    uint8_t shotTimer;
    signed char damageResult;
    uint8_t _1E[2];
} JakkoMandaRuinsData;
#define JAKKO_DATA(e) ((JakkoData *)&(e)->data)
#define JAKKO_MANDA_RUINS_DATA(e) ((JakkoMandaRuinsData *)&(e)->data)

typedef struct JakkoSceneData {
    FaceMotion face;
    union {
        struct {
            uint8_t animationFlags;
            uint8_t animationFrame;
        } animation;
        struct Actor *parent;
    } animationFlagsData;
    union {
        struct {
            signed char shadowX;
            signed char shadowY;
            signed char shadowZ;
            signed char shadowSize;
        } shadow;
        struct {
            uint8_t sceneFlag;
            uint8_t _15[2];
            uint8_t cuePlayed;
        } scene;
    } shadowXData;
    int16_t shadowWidth;
    int16_t shadowDepth;
    uint8_t _1C[4];
} JakkoSceneData;

#define JAKKO_SCENE_DATA(e) ((JakkoSceneData *)&(e)->data)

extern uint16_t g_jakkoCircleTimes[8];
void Jakko_SwoopIn(struct Actor *self);

#endif
