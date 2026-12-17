#ifndef MML2_CARRYABLE_ACTOR_DATA_H
#define MML2_CARRYABLE_ACTOR_DATA_H

#include "scalar_types.h"
#include "hit_record.h"

typedef struct CarryableActorData {
    union {
        struct {
            struct EntityBody *parent; /* its parent or home entity */
            HitRecord hit;
            uint32_t hitDirection;
        } shooter;
        struct {
            HitRecord hit;
            uint32_t hitDirection;
        } collision;
        struct {
            uint8_t animationFrame;
            uint8_t _01[3];
            HitRecord hit;
            uint32_t hitDirection;
        } second;
    } parentData;
    union {
        int16_t timer;
        struct {
            uint8_t contact;
            uint8_t turnSide;
        } contactAndTurn;
    } timerData;
    union {
        int16_t moveHeading;
        int16_t stateTimer;
    } moveHeadingData;
    union {
        int16_t heading;
        struct {
            uint8_t status;
            signed char action;
        } bytes;
    } headingData;
    union {
        struct {
            uint8_t animationStartFrame;
            uint8_t walkTimer;
        } animation;
        int16_t stunTimer;
    } animationStartFrameData;
    union {
        struct {
            uint8_t mood;
            uint8_t startled;
            signed char offScreenTimer;
            uint8_t landed;
        } behavior;
        struct {
            int16_t homeX;
            int16_t homeZ;
        } home;
    } moodData;
    union {
        struct {
            uint8_t shooterFlags;
            uint8_t bounceFlags;
            uint8_t shooterPhase;
            uint8_t shooterStep;
        } shooter;
        struct {
            int16_t totalHits;
            int16_t hitCooldown;
        } hits;
    } shooterFlagsData;
} CarryableActorData;

#define PIG_DATA(e) ((CarryableActorData *)&(e)->data)

#endif
