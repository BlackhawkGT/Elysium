#ifndef MML2_TOWNSPERSON_H
#define MML2_TOWNSPERSON_H

#include "scalar_types.h"
#include "hit_record.h"

typedef struct TownspersonData {
    struct EntityBody *partner;
    union {
        struct {
            signed char headTilt;
            signed char headTurn;
            signed char goalTilt;
            signed char goalTurn;
        } tilt;
        uint32_t headAngles;
    } headTiltData;
    int16_t timer;
    int16_t idleTurn;
    int16_t lookX;
    int16_t lookZ;
    uint8_t behavior;
    uint8_t lookTarget;
    uint8_t lookMode;
    signed char routePoint;
    signed char previousRoutePoint;
    signed char lookHoldTimer;
    uint8_t contact;
    uint8_t _17;
    HitRecord hit;
} TownspersonData;
typedef struct TownspersonHeadLookData {
    int16_t lookY;
    uint16_t lookHeading;
    int16_t headTurnSpeed;
    uint8_t animationFlags;
    uint8_t animationFrame;
    uint8_t _08;
    uint8_t partCycle;
    uint8_t partCycleDelay;
    uint8_t headFollows;
    uint8_t _0C[0x14];
} TownspersonHeadLookData;
typedef struct TownspersonTalkerData {
    HitRecord hit;
    uint8_t talking;
    uint8_t unusedStartupByte;
    uint8_t animationFrame;
    uint8_t pose;
    uint8_t cue[0x14];
} TownspersonTalkerData;

#define TOWNSPERSON_HEAD_LOOK_DATA(e) ((TownspersonHeadLookData *)&(e)->data)

/* The head part's angles, in fast memory. */

typedef struct TownspersonYosyonkeAData {
    HitRecord hit;
    uint8_t _08[0x0A];
    uint8_t contact;
    signed char behavior;
    uint8_t _14[0x0C];
} TownspersonYosyonkeAData;

#define TOWNSPERSON_YOSYONKE_A_DATA(e) ((TownspersonYosyonkeAData *)&(e)->data)

/* Some walks set the X bit for any wall hit. */
#define TOWNSPERSON_CONTACT_WALL 0x01
#define TOWNSPERSON_CONTACT_WALL_X 0x01
#define TOWNSPERSON_CONTACT_WALL_Z 0x02
/* The map test found no map cell under the townsperson. */
#define TOWNSPERSON_CONTACT_OFF_MAP 0x08
#define TOWNSPERSON_IGNORES_BUMPS 0x02

#define TOWNSPERSON_IGNORES_EXAMINE 0x01

typedef struct TownspersonTurnerData {
    uint8_t animationFlags;
    uint8_t _01[3];
    union {
        struct {
            int16_t goalHeading;
            int16_t turnSpeed;
        } sulphurBottom;
        struct {
            int16_t unusedStartHeading;
            int16_t headTurn;
            int16_t unusedCopiedHeading;
            int16_t goalHeadTurn;
        } elysium;
    } scene;
    uint8_t _0C[0x14];
} TownspersonTurnerData;

#define TOWNSPERSON_TURNER_DATA(e) ((TownspersonTurnerData *)&(e)->data)

typedef union TownspersonChatData {
    TownspersonData object;
    struct {
        uint8_t _00[offsetof(TownspersonData, lookX)];
        int16_t chatTime;
        uint8_t _0E;
        signed char chatPartner;
    } chat;
} TownspersonChatData;

#define TOWNSPERSON_DATA(e) ((TownspersonData *)&(e)->data)
/* TownspersonData.behavior bits; the wanderer view uses these two bits differently. */
#define TOWNSPERSON_CHECK_COLLISION 0x04
#define TOWNSPERSON_SOLID_BODY 0x08
#define TOWNSPERSON_CHAT_DATA(e) ((TownspersonChatData *)&(e)->data)

typedef struct TownspersonWandererData {
    HitRecord hit;
    uint8_t _08[8];
    union {
        int16_t turnStep;
        int16_t timer;
    } turnData;
    int16_t playerX;
    int16_t playerZ;
    int16_t targetX;
    int16_t targetZ;
    uint8_t sight;
    uint8_t wallHits;
    signed char behavior;
    signed char wallCooldown;
    uint8_t _1E[2];
} TownspersonWandererData;

#define TOWNSPERSON_WANDERER_DATA(e) ((TownspersonWandererData *)&(e)->data)

typedef struct KimotomaHostageData {
    int16_t idleTime;
    int16_t cryTimer;
    uint8_t cryStage;
    uint8_t _05;
    int16_t cryTime;
    uint8_t _08[0x18];
} KimotomaHostageData;

#define KIMOTOMA_HOSTAGE_DATA(e) ((KimotomaHostageData *)&(e)->data)
void Townsperson_LookByMode(struct Actor *self);

#endif
