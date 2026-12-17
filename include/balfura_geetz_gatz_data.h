#ifndef MML2_BALFURA_GEETZ_GATZ_DATA_H
#define MML2_BALFURA_GEETZ_GATZ_DATA_H

#include "geetz_wingtip_trail_work.h"
#include "hit_record.h"
#include "entity_stats.h"
#include "scalar_types.h"

typedef struct GeetzData {
    struct GeetzSideParts *sideParts;
    EntityStats *stats;
    union {
        uint32_t status;
        uint8_t statusLow;
    } statusData;
    int16_t timer;
    int16_t shotCount;
    int16_t headingToTarget;
    int16_t pitchToTarget;
    int16_t pitchToPlayer;
    int16_t distanceToTarget;
    int16_t goalPitch;
    int16_t sidePartTimer;
    int16_t heightWobble;
    int16_t steer;
} GeetzData;

typedef struct GeetzSideParts {
    HitRecord hit;
    GeetzWingtipPoint points[2];
    GeetzWingtipPoint shockwavePoints[5];
    int16_t pendingDamage;
    int16_t flinchDamage;
    int16_t smokeTimer;
    int16_t shotSpread;
    int16_t messageMask;
    int16_t lastTaunt;
    uint8_t tail[0x34];
} GeetzSideParts;

#define BALFURA_BOSS_DATA(e) ((GeetzData *)&(e)->data)

typedef struct BalfuraData {
    struct SmallEntity *parent;
    union {
        uint32_t status;
        uint8_t statusLow;
    } statusData;
    int16_t timer;
    union {
        int16_t bobTimer;
        uint8_t bobTimerLow;
    } bobTimerData;
    uint32_t distance;
    int16_t distanceXZ;
    int16_t headingToPoint;
    HitRecord hit;
    EntityStats *stats;
} BalfuraData;

typedef struct GatzSceneData {
    uint8_t animationFlags;
    uint8_t animationFrame;
    int16_t frameCount;
    uint8_t heldFrame;
    uint8_t rollSpeed;
    uint8_t soundStep;
    uint8_t _07;
    uint32_t sound;
    uint32_t soundPitch;
    uint8_t _10[0x10];
} GatzSceneData;

#define BALFURA_DATA(e) ((BalfuraData *)&(e)->data)

#define GATZ_SCENE_DATA(e) ((GatzSceneData *)&(e)->data)

typedef struct GeetzSulphurBottomData {
    uint32_t frameCount;
    int32_t flightPoint;
    uint8_t animationFlags;
    uint8_t previousPose;
    uint8_t _0A[0x16];
} GeetzSulphurBottomData;

#define GEETZ_SULPHUR_BOTTOM_DATA(e) ((GeetzSulphurBottomData *)&(e)->data)

/* GeetzData.statusData.status bits. */
#define GEETZ_DEFEATED 0x1
#define GEETZ_HOLD_ANIMATION 0x2
/* The attack pass has gone by the player and Geetz climbs away. */
#define GEETZ_PAST_PLAYER 0x4
/* Picked at random for each turn: bank to roll +1024 instead of -1024. */
#define GEETZ_POSITIVE_BANK 0x8
/* The climbing animation started on the way out. */
#define GEETZ_CLIMB_STARTED 0x10
/* Set at the bank animation's held frame; keeps Geetz at least 12600 from the player until the turn ends. */
#define GEETZ_WIDE_TURN 0x20
/* Set when the bank is full and the wingtip trails spawn; cleared when the turn ends. */
#define GEETZ_WINGTIP_TRAILS_SPAWNED 0x40
/* Set while the trails follow the wingtips; once the turn ends the trails are removed 30 frames later. */
#define GEETZ_WINGTIP_TRAILS_SHOWN 0x80
#define GEETZ_BANK_CHOSEN 0x100
#define GEETZ_ATTACK_CHOSEN 0x200
#define GEETZ_FIRE_SHOCKWAVES 0x400
#define GEETZ_FIRE_FROM_SIDE_PARTS 0x800
#define GEETZ_BELOW_HALF_LIFE 0x1000
#define GEETZ_BELOW_QUARTER_LIFE 0x2000
#define GEETZ_FLINCHED 0x4000
/* Flies to the landing spot instead of the player. */
#define GEETZ_LANDING 0x8000
#define GEETZ_ON_GROUND 0x10000
#define GEETZ_HURT 0x20000
#define GEETZ_TAIL_SWEEP 0x40000
/* A pass with no attack was chosen; the next such pick fires from the side parts instead. */
#define GEETZ_PLAIN_PASS 0x80000
/* Plays the dive sound once on the way in and the taunt once on the way out. */
#define GEETZ_PASS_SOUND_PLAYED 0x100000
/* Set after a taunt; the next pass skips the taunt and clears it. Taunts sometimes clear it right away. */
#define GEETZ_SKIP_NEXT_TAUNT 0x200000
#define GEETZ_MESSAGE_0A_SHOWN 0x400000
#define GEETZ_MESSAGE_14_SHOWN 0x1000000
/* All four of the first random messages have been shown. */
#define GEETZ_FIRST_MESSAGES_USED 0x2000000
#define GEETZ_FIRST_MESSAGE_SHOWN 0x4000000
#define GEETZ_BATTLE_MESSAGE_STARTED 0x800000

#endif
