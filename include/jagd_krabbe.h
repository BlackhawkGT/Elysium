#ifndef MML2_JAGD_KRABBE_H
#define MML2_JAGD_KRABBE_H

#include "collision_shape.h"
#include "hit_record.h"
#include "entity_stats.h"
#include "scalar_types.h"

typedef struct JagdKrabbeExtra {
    HitRecord bodyHit;
    uint8_t _08[8];
    HitRecord leftClawHit;
    uint8_t _18[8];
    HitRecord rightClawHit;
    uint8_t _28[8];
    CollisionShape collisionBox;
    int16_t moveHeading;
    int16_t previousMoveHeading;
    int16_t leftClawLife;
    int16_t rightClawLife;
    int16_t pendingDamage;
    int16_t staggerDamage;
    uint8_t _48[2];
    int16_t spawnTurn;
    signed char lastAttack;
    signed char bouncesLeft;
    int16_t linesSaid;
    int16_t tauntTimer;
    int16_t attackCooldown;
    uint8_t unusedTail[0xc];
} JagdKrabbeExtra;
typedef struct JagdKrabbeData {
    union {
        struct {
            uint32_t hit;
            EntityStats *stats;
            JagdKrabbeExtra *extra;
            uint32_t status;
            int16_t timer;
            int16_t _12;
            int16_t playerDistance;
            int16_t playerHeading;
            int16_t playerPitch;
            int16_t jumpSpeed;
            uint8_t _1C[4];
        } battle;
        struct {
            uint8_t flags;
            uint8_t sceneFlags;
            int16_t baseHeight;
            int16_t waveAngle;
            int16_t shrink;
            int16_t baseY;
            uint8_t _0A[0x16];
        } scene;
        struct {
            uint8_t flags;
            uint8_t sceneFlags;
            int16_t baseHeight;
            int32_t landingDust;
        } arrival;
        struct {
            uint8_t _00[4];
            uint8_t partEffectActive[13];
            uint8_t _11[15];
        } defeat;
    } battleData;
} JagdKrabbeData;
#define JAGD_KRABBE_DATA(e) ((JagdKrabbeData *)&(e)->data)

#define JAGD_KRABBE_DEFEATED 0x00000001
#define JAGD_KRABBE_LEFT_CLAW_LOST 0x00000008
#define JAGD_KRABBE_RIGHT_CLAW_LOST 0x00000010
#define JAGD_KRABBE_ON_FLOOR 0x00000020
/* The twin shots go out behind it, at a player standing at its back. */
#define JAGD_KRABBE_FIRE_BACKWARD 0x00001000
/* Set after it fires at the player; the next shot attack turns away and fires backward. */
#define JAGD_KRABBE_TURN_AWAY_NEXT 0x00002000
#define JAGD_KRABBE_ATTACKING 0x00004000
#define JAGD_KRABBE_HURT 0x40000000

#define JAGD_KRABBE_NO_STAGGER_BUILDUP 0x08000000
#define JAGD_KRABBE_SAY_HALF_LIFE_LINE 0x00100000
#define JAGD_KRABBE_SAY_THIRD_LIFE_LINE 0x00200000
#define JAGD_KRABBE_UNDER_QUARTER_LIFE 0x00400000
#define JAGD_KRABBE_SAY_SIXTH_LIFE_LINE 0x00800000

#define JAGD_KRABBE_BOUNCES_OFF_WALLS 0x8000
#define JAGD_KRABBE_IGNORES_DAMAGE 0x4000000

#define JAGD_KRABBE_MEDIUM_JUMP 0x20000

#define JAGD_KRABBE_LONG_JUMP 0x40000

#define JAGD_KRABBE_SECOND_LINE_GROUP 0x80000

/* sceneFlags bits in the cutscene layouts. */
/* Sets the animation to the frame in flags every frame. */
#define JAGD_KRABBE_SCENE_HOLD_ANIMATION 0x01
#define JAGD_KRABBE_SCENE_CASTS_SHADOW 0x02

struct Actor;
void JagdKrabbe_SpawnPartEffects(struct Actor *self, uint32_t part);

#endif
