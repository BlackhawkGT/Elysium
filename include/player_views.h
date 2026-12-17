#ifndef MML2_PLAYER_VIEWS_H
#define MML2_PLAYER_VIEWS_H

#include "player_struct.h"
#include "player_equipment_levels.h"

typedef union PlayerMovementState {
    struct {
        uint8_t airborne;
        uint8_t wasAirborne;
        uint8_t onEntity;
        uint8_t wasOnEntity;
    } values;
    uint32_t word;
} PlayerMovementState;

typedef union PlayerPrimaryAnimationState {
    struct {
        uint8_t animationPose;
        uint8_t frameTimer;
        uint8_t animationEvents;
        uint8_t animationStatus;
    } values;
    uint32_t word;
} PlayerPrimaryAnimationState;

typedef union PlayerNextPoseState {
    struct {
        signed char nextPose;
        uint8_t blend;
    } values;
    uint16_t halfword;
} PlayerNextPoseState;

typedef union PlayerActionState {
    struct {
        uint8_t actionStep;
        uint8_t actionPhase;
    } values;
    uint16_t halfword;
} PlayerActionState;

typedef union PlayerSkatingState {
    struct {
        signed char skating;
        signed char skateButtonFrames;
    } values;
    uint16_t halfword;
} PlayerSkatingState;

typedef union PlayerFireState {
    struct {
        uint8_t firePhase;
        uint8_t _13F;
    } values;
    uint16_t halfword;
} PlayerFireState;

typedef union PlayerThrowState {
    struct {
        signed char throwPhase;
        uint8_t _143;
    } values;
    uint16_t halfword;
} PlayerThrowState;

typedef union PlayerLockOnIndices {
    struct {
        uint8_t lockOnIndex;
        uint8_t nearbyTargetIndex;
        uint8_t previousLockOnIndex;
        uint8_t _CF;
    } values;
    uint32_t word;
} PlayerLockOnIndices;

typedef union PlayerLockOnTimers {
    struct {
        signed char lockOnSoundTimer;
        uint8_t lockOnHoldTimer;
    } values;
    uint16_t halfword;
} PlayerLockOnTimers;

typedef union PlayerPackedVector {
    struct {
        int16_t x;
        int16_t y;
        int16_t z;
        int16_t pad;
    } components;
    struct {
        uint32_t xy;
        int16_t z;
        int16_t pad;
    } packed;
    struct {
        uint32_t xy;
        uint32_t zAndPad;
    } words;
} PlayerPackedVector;

typedef union PlayerValues {
    Player player;
    struct {
        uint8_t _00[offsetof(Player, turnQuarter)];
        signed char turnQuarter;
        signed char previousTurnQuarter;
    } turn;
    struct {
        uint8_t _00[offsetof(Player, forwardButton)];
        uint16_t buttons[16];
    } buttonMap;
    struct {
        uint8_t _00[offsetof(Player, weaponLevels)];
        WeaponLevels weaponLevels[20];
    } equipment;
    struct {
        uint8_t _00[0xA];
        PlayerActionState state;
    } action;
    struct {
        uint8_t _00[offsetof(Player, skating)];
        PlayerSkatingState state;
    } skating;
    struct {
        uint8_t _00[offsetof(Player, firePhase)];
        PlayerFireState state;
    } fire;
    struct {
        uint8_t _00[offsetof(Player, throwPhase)];
        PlayerThrowState state;
    } throw;
    struct {
        uint8_t _00[offsetof(Player, rotation.pitch)];
        struct {
            uint32_t pitchAndHeading;
            uint32_t rollAndMoveHeading;
        } words;
    } rotation;
    struct {
        uint8_t _00[offsetof(Player, velocity.x)];
        PlayerPackedVector vector;
    } velocity;
    struct {
        uint8_t _00[offsetof(Player, acceleration.x)];
        PlayerPackedVector vector;
    } acceleration;
    struct {
        uint8_t _00[offsetof(Player, addedVelocity.x)];
        PlayerPackedVector vector;
    } addedVelocity;
    struct {
        uint8_t _00[offsetof(Player, animationPose)];
        PlayerPrimaryAnimationState state;
    } primaryAnimation;
    struct {
        uint8_t _00[offsetof(Player, nextPose)];
        PlayerNextPoseState state;
    } nextPose;
    struct {
        uint8_t _00[offsetof(Player, airborne)];
        PlayerMovementState state;
    } movement;
    struct {
        uint8_t _00[offsetof(Player, lockOnIndex)];
        PlayerLockOnIndices indices;
        PlayerLockOnTimers timers;
    } lockOn;
    struct {
        uint8_t _00[offsetof(Player, rotationOffset.pitch)];
        uint32_t rotationOffset[2];
        uint8_t _F8[offsetof(Player, eyeFrame) - offsetof(Player, rotationOffset.pitch) - 8];
        uint8_t eyesHeld;
        uint8_t mouthHeld;
    } scene;
} PlayerValues;

#define PLAYER_DATA(player) ((PlayerValues *)(player))

#endif
