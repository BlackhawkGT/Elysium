#ifndef MML2_PLAYER_STRUCT_H
#define MML2_PLAYER_STRUCT_H

#include "entity.h"
#include "scalar_types.h"
#include "hit_record.h"

typedef struct FaceSequenceStep {
    uint8_t frame;
    uint8_t duration;
    uint8_t randomFrames;
    signed char next;
} FaceSequenceStep;

typedef struct FaceSequence {
    FaceSequenceStep *start;
    FaceSequenceStep *current;
    signed char number;
    signed char length;
    uint8_t timer;
    uint8_t _0B;
} FaceSequence;

typedef struct PartPosition {
    int16_t x;
    int16_t y;
    int16_t z;
    int16_t blend;
} PartPosition;

typedef struct PlayerHit {
    HitRecord hit;
    int16_t fromX;
    int16_t fromHeading;
    int16_t fromZ;
    int16_t _0E;
} PlayerHit;

typedef struct Player {
    uint8_t flags;
    uint8_t engineFlags;
    uint8_t index;
    uint8_t spawnFlags;
    uint8_t bodyKind;
    uint8_t _05;
    uint8_t variant;
    uint8_t _07;
    uint8_t state;
    uint8_t action;
    uint8_t actionStep;
    uint8_t actionPhase;
    union {
        uint32_t spawnSettings;
        void *spawnOwner; /* as wide as every entity's spawn union */
    };
    EntityPositionData position;
    EntityPosition previousPosition;
    EntityRotation rotation;
    int16_t moveHeading;
    EntityRotation previousRotation;
    int16_t previousMoveHeading;
    ShortVector velocity;
    int16_t _3E;
    ShortVector acceleration;
    int16_t _46;
    int16_t pitchSpeed;
    int16_t turnSpeed;
    uint16_t pitchAcceleration;
    int16_t turnAcceleration;
    uint8_t airborne;
    uint8_t wasAirborne;
    signed char onEntity;
    uint8_t wasOnEntity;
    struct EntityBody *groundEntity;
    CollisionShape *collisionShape;
    CollisionCylinder *extraCollisionShapes;
    uint8_t extraCollisionShapeCount;
    uint8_t _61[3];
    uint32_t mapCollision;
    uint32_t entityCollision;
    struct EntityBody *touchedEntity;
    int16_t life;
    uint16_t maxLife;
    EntityMatrix matrix;
    struct AnimationFrame *animationFrames;
    struct AnimationFrame *currentFrame;
    uint8_t animationPose;
    uint8_t frameTimer;
    uint8_t animationEvents;
    uint8_t animationStatus;
    uint8_t animation;
    uint8_t previousAnimation;
    uint8_t poseSet;
    signed char animationFrame;
    struct AnimationFrame *secondaryFrames;
    struct AnimationFrame *secondaryCurrentFrame;
    uint8_t secondaryPose;
    uint8_t secondaryFrameTimer;
    signed char secondaryAnimationEvents;
    uint8_t secondaryAnimationStatus;
    uint8_t secondaryAnimation;
    uint8_t previousSecondaryAnimation;
    uint8_t secondaryPoseSet;
    signed char secondaryAnimationFrame;
    uint8_t requestedAnimation;
    signed char requestedAnimationFrame;
    uint8_t talking;
    uint8_t _B7;
    uint16_t status;
    uint8_t beingPulled;
    uint8_t maxSinkDepth;
    uint8_t slowdown;
    uint8_t slipping;
    uint8_t underwater;
    signed char drag;
    uint8_t secondaryAnimationParts;
    uint8_t noLean;
    uint8_t controlLock;
    uint8_t _C3;
    uint8_t levelPitch;
    uint8_t lockOnBlocked;
    uint8_t jumpQueued;
    uint8_t liftJumpBoost;
    uint8_t specialWeaponFiring;
    uint8_t specialWeaponActive;
    uint8_t specialWeaponInUse;
    uint8_t _CB;
    uint8_t lockOnIndex;
    uint8_t nearbyTargetIndex;
    uint8_t previousLockOnIndex;
    uint8_t _CF;
    signed char lockOnSoundTimer;
    signed char lockOnHoldTimer;
    uint8_t lockOnFrames;
    uint8_t aimedAtTarget;
    uint16_t previousMoveButtons;
    int16_t turnStep;
    ShortVector addedVelocity;
    int16_t _DE;
    ShortVector pullCenter;
    int16_t _E6;
    int16_t pullStrength;
    int16_t pullRadius;
    uint8_t invincible;
    uint8_t invincibleTimer;
    uint8_t turnQuarter;
    uint8_t previousTurnQuarter;
    EntityRotation rotationOffset;
    int16_t _F6;
    EntityPosition ledgePosition;
    int16_t upperBodyTurn;
    int16_t upperBodyTurnTarget;
    int16_t bodyTurn;
    int16_t bodyTurnTarget;
    uint16_t controllerType;
    uint16_t buttonsHeld;
    uint16_t buttonsPressed;
    uint16_t buttonsReleased;
    uint32_t buttonsDoubleTapAndRepeat; /* the controller's double-tapped and repeating buttons, as one word */
    signed char stick[4];
    uint16_t forwardButton;
    uint16_t backButton;
    uint16_t stepLeftButton;
    uint16_t stepRightButton;
    uint16_t turnLeftButton;
    uint16_t turnRightButton;
    uint16_t skateButton;
    uint16_t actionButton;
    uint16_t jumpButton;
    uint16_t mainWeaponButton;
    uint16_t specialWeaponButton;
    uint16_t lookButton;
    uint16_t levelPitchButton;
    uint16_t lockOnButton;
    uint16_t _138;
    uint16_t _13A;
    uint16_t weaponFireFlags;
    uint8_t firePhase;
    uint8_t _13F;
    uint16_t carryFlags;
    signed char throwPhase;
    uint8_t _143;
    int16_t aimFlags;
    int16_t aimHoldTimer;
    signed char skating;
    signed char skateButtonFrames;
    uint8_t unusedSkateByte;
    signed char skateSound;
    FaceSequence eyeSequence;
    FaceSequence mouthSequence;
    ShortVector lockOnAimPoint;
    int16_t _16A;
    ShortVector nearbyAimPoint;
    int16_t _172;
    uint8_t *lockOnTarget;
    uint8_t *lastLockOnTarget;
    uint8_t *nearbyTarget;
    int16_t statusTimers[4];
    int16_t recentDamage;
    int16_t recentHits;
    signed char currentSpecialWeapon;
    signed char currentMainWeapon;
    signed char equippedSpecialWeapon;
    signed char selectedMainWeapon;
    int16_t specialWeaponMaxReserve;
    int16_t specialWeaponReserve;
    int16_t specialWeaponMaxEnergy;
    int16_t specialWeaponRecharge;
    int16_t specialWeaponShotCost;
    int16_t specialWeaponEnergy;
    int16_t mainWeaponShotCount;
    signed char specialWeaponMode;
    signed char specialWeaponAllowed;
    signed char eyeFrame;
    signed char mouthFrame;
    uint8_t helmet;
    signed char shoes;
    signed char armor;
    uint8_t handMesh;
    uint8_t otherHandMesh;
    uint8_t _1A7;
    uint8_t busterParts[3];
    uint8_t armorStrength;
    uint8_t ownedBusterParts[32];
    uint8_t _1CC[4];
    uint32_t interactTarget;
    PlayerHit bodyHit;
    PlayerHit hitSphere;
    uint8_t weaponLevels[20][8];
    uint16_t hiddenParts;
    uint8_t holdAnimation;
    uint8_t _297;
    uint8_t *stageAnimations;
    uint8_t *stageMeshes;
    uint8_t _2A0[4];
    signed char nextPose;
    uint8_t blend;
    signed char secondaryNextPose;
    uint8_t secondaryBlend;
    uint32_t tint;
    uint32_t appliedTint;
    EntityMatrix partMatrices[15];
    PartPosition partPositions[15];
    uint8_t _508[8];
} Player;
#define PLAYER_START_ACTION_STEP(p, n) (*(uint16_t *)&(p)->actionStep = (n))
#define PLAYER_STATE_START 0
#define PLAYER_STATE_FREE 1
#define PLAYER_STATE_DEFEATED 2
#define PLAYER_START_STATE(p, s) (*(uint32_t *)&(p)->state = (s))

#endif
