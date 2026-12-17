#ifndef MML2_SERVBOT_H
#define MML2_SERVBOT_H

#include "event_scene.h"
#include "scalar_types.h"
#include "hit_record.h"

typedef struct ServbotTundraData {
    uint8_t _00[0x0C];
    int16_t leaveTimer;
    int16_t soundDelay;
    uint8_t floorContact;
    uint8_t soundPlayed;
    uint8_t look;
    uint8_t _13[0x0D];
} ServbotTundraData;

#define SERVBOT_TUNDRA_DATA(e) ((ServbotTundraData *)&(e)->data)

typedef struct ServbotData {
    HitRecord hit;
    int16_t hitHeading;
    uint8_t _0A[6];
    signed char headTilt;
    signed char headTurn;
    signed char goalTilt;
    signed char goalTurn;
    int16_t lookX;
    int16_t lookZ;
    uint8_t behavior;
    uint8_t lookTarget;
    uint8_t lookMode;
    uint8_t routePoint;
    signed char previousRoutePoint;
    signed char lookHoldTimer;
    uint8_t contact;
    uint8_t ledgeReaction;
} ServbotData;
typedef struct ServbotPerchedData {
    HitRecord hit;
    uint8_t _08[4];
    int16_t perchX;
    int16_t perchY;
    int16_t perchZ;
    uint8_t _12[2];
    int16_t leaveTimer;
    int16_t timer;
    uint8_t floorContact;
    uint8_t status;
    uint8_t _1A[6];
} ServbotPerchedData;
#define SERVBOT_PERCHED_DATA(e) ((ServbotPerchedData *)&(e)->data)
#define SERVBOT_PERCHED_HOLD_ANIMATION 1
#define SERVBOT_CONTACT_WALL 0x01
#define SERVBOT_CONTACT_BOUNCE 0x02
#define SERVBOT_CONTACT_LEDGE 0x04
#define SERVBOT_CONTACT_ON_ENTITY 0x10
/* ServbotData.behavior */
#define SERVBOT_SOLID_BODY 0x04
#define SERVBOT_DATA(e) ((ServbotData *)&(e)->data)

#define SERVBOT_BOUNCES 0x40

typedef struct ServbotThrowerData {
    HitRecord hit;
    uint8_t _08[9];
    uint8_t beaten;
    int16_t throwTimer;
    int16_t throwsLeft;
    uint8_t _16[4];
    int16_t homeHeading;
    uint8_t _1C[4];
} ServbotThrowerData;

#define SERVBOT_THROWER_DATA(e) ((ServbotThrowerData *)&(e)->data)

typedef struct ServbotSceneTrackData {
    FaceMotion face;
    uint8_t cue;
    uint8_t animationFrame;
    int16_t timer;
    int16_t groundY;
    int16_t hopHeight;
    union {
        int16_t frameCount;
        uint8_t frameCountLow;
    } frameCountData;
    uint8_t _1A[6];
} ServbotSceneTrackData;

#define SERVBOT_SCENE_TRACK_DATA(e) ((ServbotSceneTrackData *)&(e)->data)

#define SERVBOT_IGNORES_HITS 0x10

#define SERVBOT_NO_HIT_REACTION 0x20

#define SERVBOT_NO_TALK 0x01

#define SERVBOT_CARRIED_HIT_SPHERE 0x80

#define SERVBOT_PERCHED_KNOCKED_OFF 2

/* The look modes a random turn picks from, eight per turn kind (empty for kinds that don't turn). */
extern uint8_t *g_servbotTurnChoices[8];

#endif
