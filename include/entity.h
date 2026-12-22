#ifndef MML2_ENTITY_H
#define MML2_ENTITY_H

#include "collision_shape.h"
#include "fixed_point.h"
#include "hit_record.h"
#include "scalar_types.h"

#define PART_HIDDEN 0x80

typedef struct ActorPart {
    uint8_t positionJoint;
    signed char parent;
    uint8_t joint;
    uint8_t display;
} ActorPart;

typedef struct EntityHeader {
    uint8_t flags;
    uint8_t engineFlags;
    uint8_t index;
    uint8_t spawnFlags;
    uint8_t type;
    uint8_t subtype;
    uint8_t variant;
    uint8_t statsRow;
    uint8_t state;
    uint8_t step;
    uint8_t phase;
    uint8_t subPhase;
    union {
        struct {
            uint8_t spawnSetting;
            uint8_t spawnSetting2;
            uint8_t spawnSetting3;
            uint8_t spawnSetting4;
        } settings;
        struct {
            int16_t spawnValue;
            int16_t spawnValue2;
        } values;
        uint32_t spawnSettings;
        struct EntityBody *owner;
    } spawn;
} EntityHeader;

typedef struct EntityMatrix {
    int16_t rotation[3][3];
    int16_t spare;
    int32_t translation[3];
} EntityMatrix;

typedef struct EntityRotation {
    int16_t pitch;
    int16_t heading;
    int16_t roll;
} EntityRotation;

typedef struct ShortVector {
    int16_t x;
    int16_t y;
    int16_t z;
} ShortVector;

typedef struct PaddedShortVector {
    int16_t x;
    int16_t y;
    int16_t z;
    int16_t pad;
} PaddedShortVector;

typedef PaddedShortVector PaddedPoint;

typedef struct EntityPosition {
    EntityCoord x;
    EntityCoord y;
    EntityCoord z;
} EntityPosition;

/* What WatchLinkedEntityCollision keeps in its data. */
typedef struct SmallEntityWatch {
    struct EntityBody *entity; /* the entity it watches */
    uint8_t spawnFlag;         /* that entity's SPAWN_STAGE_TYPE bit when the watch began */
} SmallEntityWatch;

typedef struct SmallEntity {
    uint8_t flags;
    uint8_t engineFlags;
    uint8_t index;
    uint8_t spawnFlags;
    uint8_t type;
    uint8_t subtype;
    uint8_t variant;
    uint8_t statsRow;
    uint8_t state;
    uint8_t step;
    uint8_t phase;
    uint8_t subPhase;
    union {
        struct {
            uint8_t spawnSetting;
            uint8_t spawnSetting2;
            uint8_t spawnSetting3;
            uint8_t spawnSetting4;
        } settings;
        struct {
            int16_t spawnValue;
            int16_t spawnValue2;
        } values;
        uint32_t spawnSettings;
        struct EntityBody *owner;
    } spawn;
    ShortVector position;
    union {
        int16_t heading;
        int16_t gameFlag;
        int16_t ownerIndex;
        int16_t height;
        int16_t boxBottom;
    } extra;
    union {
        uint32_t words[2];
        int16_t halves[4];
        uint8_t bytes[8];
        uint8_t *pointers[2];
        SmallEntityWatch watch;
#if POINTERS_ARE_8_BYTES
        uint8_t controllerRoom[0x18]; /* the room the wave fight's and Bal Kacche's controllers need */
#endif
    } data;
} SmallEntity;

typedef struct Unit {
    uint8_t flags;
    uint8_t engineFlags;
    uint8_t index;
    uint8_t spawnFlags;
    uint8_t type;
    uint8_t subtype;
    uint8_t variant;
    uint8_t statsRow;
    uint8_t state;
    uint8_t step;
    uint8_t phase;
    uint8_t subPhase;
    union {
        struct {
            uint8_t spawnSetting;
            uint8_t spawnSetting2;
            uint8_t spawnSetting3;
            uint8_t spawnSetting4;
        } settings;
        struct {
            int16_t spawnValue;
            int16_t spawnValue2;
        } values;
        uint32_t spawnSettings;
        struct EntityBody *owner;
        EntityPosition *spawnerPosition;  /* the position a cutscene light follows */
        ShortVector *spawnerPartPosition; /* the model part a cutscene light follows */
    } spawn;
    ShortVector position;
    union {
        int16_t heading;
        int16_t size;
        int16_t verticalSpeed;
        int16_t ownerIndex;
        uint16_t part;
        int16_t timer;
        int16_t damage;
        int16_t endZ;
        int16_t color;
        int16_t stopDistance;
    } extra;
    union {
        uint32_t words[4];
        int16_t halves[8];
        uint8_t bytes[16];
        uint8_t *pointers[4];
    } data;
} Unit;

typedef union EntityPositionData {
    struct {
        EntityCoord x;
        EntityCoord y;
        EntityCoord z;
    } components;
    EntityPosition coordinates;
    struct {
        union {
            struct Player *player;
            int16_t *point;
        } source;
        uint16_t yOffset;
        int16_t xOffset;
        uint16_t unused;
        int16_t zOffset;
    } attachment;
} EntityPositionData;

typedef struct Actor {
    uint8_t flags;
    uint8_t engineFlags;
    uint8_t index;
    uint8_t spawnFlags;
    uint8_t type;
    uint8_t subtype;
    uint8_t variant;
    uint8_t statsRow;
    uint8_t state;
    uint8_t step;
    uint8_t phase;
    uint8_t subPhase;
    union {
        struct {
            uint8_t spawnSetting;
            uint8_t spawnSetting2;
            uint8_t spawnSetting3;
            uint8_t spawnSetting4;
        } settings;
        struct {
            int16_t spawnValue;
            int16_t spawnValue2;
        } values;
        uint32_t spawnSettings;
        struct EntityBody *owner;
        uint8_t *removedFlag; /* the spawner's flag this Servbot or mole reports its removal in */
    } spawn;
    EntityPositionData position;
    EntityPosition previousPosition;
    EntityRotation rotation;
    int16_t moveHeading;
    EntityRotation previousRotation;
    int16_t previousMoveHeading;
    ShortVector velocity;
    union {
        int16_t headPitch;
        int16_t travelHeading;
        int16_t targetHeading;
        int16_t targetX;
        int16_t homeX;
        int16_t startZ;
        int16_t routeCoordinate;
        int16_t targetCell;
        int16_t roamPoint;
        int16_t speedLimit;
        int16_t turnStep;
        int16_t size;
        int16_t timer;
        int16_t stepChanged;
        int16_t typeWorkWord;
    } headPitchData;
    ShortVector acceleration;
    union {
        int16_t headTurn;
        int16_t aimPitch;
        int16_t targetZ;
        int16_t homeZ;
        int16_t hitHeading;
        int16_t running;
        int16_t wavePhase;
        int16_t counter;
        int16_t typeWorkExtraWord;
    } headTurnData;
    int16_t pitchSpeed;
    int16_t turnSpeed;
    uint16_t pitchAcceleration;
    uint16_t turnAcceleration;
    signed char airborne;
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
    uint8_t *model;
    uint32_t *poses;
    uint32_t *animations;
    int16_t *jointPositions;
    uint32_t *meshTextures;
    void *modelCollisionShapes;
    uintptr_t vertexColors[3];
    uint8_t partCount;
    uint8_t mediumPartCount;
    uint8_t lowPartCount;
    uint8_t jointCount;
    uint32_t partGroups;
    uint8_t *lastModelPartGroup;
    uint16_t mediumDetailDistance;
    uint16_t lowDetailDistance;
    uint32_t faceTextures[2]; /* the eyes' and the mouth's texture frames, picked by a part's display bits */
    ShortVector scale;
    uint16_t tint;
    uint8_t axisScale[3];
    uint8_t transparency;
    ActorPart parts[21];
    uint8_t _140[0xC];
    union {
        uint32_t words[8];
        int16_t halves[16];
        uint8_t bytes[32];
#if POINTERS_ARE_8_BYTES
        uint8_t galgalfummiRoom[0x38]; /* the room GalgalfummiData needs with 8-byte pointers */
#endif
    } data;
} Actor;

typedef struct Effect {
    uint8_t flags;
    uint8_t engineFlags;
    uint8_t index;
    uint8_t spawnFlags;
    uint8_t type;
    uint8_t subtype;
    uint8_t variant;
    uint8_t statsRow;
    uint8_t state;
    uint8_t step;
    uint8_t phase;
    uint8_t subPhase;
    union {
        struct {
            uint8_t spawnSetting;
            signed char spawnSetting2;
            uint8_t spawnSetting3;
            uint8_t spawnSetting4;
        } settings;
        struct {
            int16_t spawnValue;
            int16_t spawnValue2;
        } values;
        uint32_t spawnSettings;
        struct EntityBody *owner;
    } spawn;
    EntityPositionData position;
    EntityPosition previousPosition;
    EntityRotation rotation;
    int16_t moveHeading;
    EntityRotation previousRotation;
    int16_t previousMoveHeading;
    ShortVector velocity;
    int16_t typeWorkWord;
    ShortVector acceleration;
    int16_t typeWorkExtraWord;
    uint16_t pitchSpeed;
    int16_t turnSpeed;
    uint16_t pitchAcceleration;
    uint16_t turnAcceleration;
    signed char airborne;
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
    uint8_t *model;
    uint32_t *_98;
    void *modelCollisionShapes;
    uintptr_t vertexColors[3];
    int16_t mediumDetailDistance;
    int16_t lowDetailDistance;
    ShortVector scale;
    uint16_t tint;
    uint8_t axisScale[3];
    uint8_t transparency;
    union {
        uint32_t words[8];
        int16_t halves[16];
        uint8_t bytes[32];
    } data;
    HitRecord hit;
    ShortVector hitPoint;
    int16_t _EA;
    ShortVector aimPoint;
    int16_t _F2;
    ShortVector aimOffset;
    int16_t _FA;
    uint8_t *target;
} Effect;

typedef struct EntityBody {
    uint8_t flags;
    uint8_t engineFlags;
    uint8_t index;
    uint8_t spawnFlags;
    uint8_t type;
    uint8_t subtype;
    uint8_t variant;
    uint8_t statsRow;
    uint8_t state;
    uint8_t step;
    uint8_t phase;
    uint8_t subPhase;
    union {
        struct {
            uint8_t spawnSetting;
            uint8_t spawnSetting2;
            uint8_t spawnSetting3;
            uint8_t spawnSetting4;
        } settings;
        struct {
            uint16_t spawnValue;
            int16_t spawnValue2;
        } values;
        uint32_t spawnSettings;
        struct EntityBody *owner;
    } spawn;
    EntityPositionData position;
    EntityPosition previousPosition;
    EntityRotation rotation;
    int16_t moveHeading;
    EntityRotation previousRotation;
    int16_t previousMoveHeading;
    ShortVector velocity;
    int16_t typeWorkWord;
    ShortVector acceleration;
    int16_t typeWorkExtraWord;
    uint16_t pitchSpeed;
    int16_t turnSpeed;
    uint16_t pitchAcceleration;
    int16_t turnAcceleration;
    signed char airborne;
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
} EntityBody;

typedef struct Model {
    uint8_t flags;
    uint8_t engineFlags;
    uint8_t index;
    uint8_t spawnFlags;
    uint8_t type;
    uint8_t subtype;
    uint8_t variant;
    uint8_t statsRow;
    uint8_t state;
    uint8_t step;
    uint8_t phase;
    uint8_t subPhase;
    union {
        struct {
            uint8_t spawnSetting;
            uint8_t spawnSetting2;
            uint8_t spawnSetting3;
            uint8_t spawnSetting4;
        } settings;
        struct {
            int16_t spawnValue;
            int16_t spawnValue2;
        } values;
        uint32_t spawnSettings;
        struct EntityBody *owner;
        struct GeetzWingtipPoint *wingtip;
        struct MapPieceDef *pieceDefinition;
        struct BrokenMapPieceTextures *pieceTextures;
    } spawn;
    EntityPositionData position;
    EntityPosition previousPosition;
    EntityRotation rotation;
    int16_t moveHeading;
    EntityRotation previousRotation;
    int16_t previousMoveHeading;
    ShortVector velocity;
    union {
        int16_t travelHeading;
        int16_t targetHeading;
        int16_t flightPitch;
        int16_t targetX;
        int16_t homeX;
        int16_t targetHeight;
        int16_t distance;
        int16_t turnStep;
        int16_t wavePhase;
        int16_t spinAngle;
        int16_t throwHeading;
        int16_t collisionMode;
        int16_t reversed;
        int16_t timer;
        int16_t soundTimer;
        int16_t bobStep;
        int16_t riseStep;
        int16_t rollStep;
        int16_t typeWorkWord;
    } travelHeadingData;
    ShortVector acceleration;
    union {
        int16_t targetZ;
        int16_t targetY;
        int16_t homeY;
        int16_t flightHeading;
        int16_t orbitAngle;
        int16_t aimAngle;
        int16_t turnRemaining;
        int16_t scaleOffset;
        int16_t contacts;
        int16_t countdown;
        int16_t typeWorkExtraWord;
    } targetZData;
    uint16_t pitchSpeed;
    int16_t turnSpeed;
    uint16_t pitchAcceleration;
    uint16_t turnAcceleration;
    signed char airborne;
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
    uint8_t *model;
    union {
        uint32_t *meshTextures;
        uint8_t *tongueOwner;
        int16_t breathHitPosition[2];
    } meshTexturesData;
    union {
        void *modelCollisionShapes;
        uint32_t tongueHit;
        uint32_t breathSegments;
    } modelCollisionShapesData;
    uintptr_t vertexColors[3];
    int16_t mediumDetailDistance;
    int16_t lowDetailDistance;
    ShortVector scale;
    uint16_t tint;
    uint8_t axisScale[3];
    uint8_t transparency;
    union {
        uint32_t words[4];
        int16_t halves[8];
        uint8_t bytes[16];
        uint8_t *pointers[4];
#if POINTERS_ARE_8_BYTES
        uint8_t tongueRoom[0x40]; /* the room Galgalfummi's tongue needs with 8-byte pointers */
#endif
    } data;
} Model;

typedef struct SceneObject {
    uint8_t flags;
    uint8_t engineFlags;
    uint8_t index;
    uint8_t spawnFlags;
    uint8_t type;
    uint8_t subtype;
    uint8_t variant;
    uint8_t statsRow;
    uint8_t state;
    uint8_t step;
    uint8_t phase;
    uint8_t subPhase;
    union {
        struct {
            uint8_t spawnSetting;
            uint8_t spawnSetting2;
            uint8_t spawnSetting3;
            uint8_t spawnSetting4;
        } settings;
        struct {
            int16_t spawnValue;
            int16_t spawnValue2;
        } values;
        uint32_t spawnSettings;
        struct EntityBody *owner;
    } spawn;
    EntityPositionData position;
    EntityPosition previousPosition;
    EntityRotation rotation;
    int16_t moveHeading;
    EntityRotation previousRotation;
    int16_t previousMoveHeading;
    ShortVector velocity;
    union {
        int16_t sizeGrowth;
        int16_t blastSize;
        int16_t typeWorkWord;
    } sizeGrowthData;
    ShortVector acceleration;
    int16_t typeWorkExtraWord;
    uint16_t pitchSpeed;
    int16_t turnSpeed;
    uint16_t pitchAcceleration;
    uint16_t turnAcceleration;
    signed char airborne;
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
    uint8_t *model;
    uint32_t *_98;
    void *modelCollisionShapes;
    uintptr_t vertexColors[3];
    int16_t mediumDetailDistance;
    int16_t lowDetailDistance;
    ShortVector scale;
    uint16_t tint;
    uint8_t axisScale[3];
    uint8_t transparency;
    union {
        uint32_t words[8];
        int16_t halves[16];
        uint8_t bytes[32];
        struct SpinningMissileData {
            int16_t timer;
            uint16_t reserved02;
            EntityRotation flightRotation;
            uint16_t _0A;
            HitRecord hit;
            struct EntityBody *owner;
            uint8_t _18[8];
        } spinningMissile;
        struct LinkedMissileData {
            int16_t timer;
            uint16_t reserved02;
            HitRecord hit;
            struct EntityBody *owner;
            uint8_t _10[16];
        } linkedMissile;
        struct {
            union {
                uint32_t hit;
                struct Actor *parent;
            } hitData;
            union {
                struct {
                    uint16_t hitX;
                    uint16_t hitZ;
                } coordinates;
                uint32_t linkedHit;
            } hitXData;
            int16_t linkedHitX;
            int16_t linkedHitZ;
            union {
                struct Model *linkedModel;
                int16_t timer;
            } linkedModelData;
            EntityRotation linkedRotation;
            int16_t linkedRotationPadding;
            uint16_t homingAge;
            uint16_t linkedSpawnValue;
            uint8_t tail[4];
        } blitzkriegMissile;
        struct {
            struct Actor *launcher; /* cleared again when the torpedo starts */
        } homingTorpedo;
#if POINTERS_ARE_8_BYTES
        uint8_t beamRoom[0x60]; /* the room Sera's sweeping beam needs with 8-byte pointers */
#endif
    } data;
} SceneObject;

struct AquaBlasterSprayData {
    uint16_t range, attack, level, counter;
    uint16_t trailLength, age, trailTimer, unused;
    struct Effect *trail;
    PaddedShortVector points[16];
    uint8_t spare[8];
};

struct AquaBlasterTrailData {
    PaddedShortVector origin;
    int16_t pitch[16];
    int16_t heading[16];
    HitRecord hits[16];
    uint8_t spare[16];
};

#define ENGINE_ALWAYS_IN_VIEW 0x10
#define ENGINE_DRAW 0x02
/* Effects and objects draw their model only when flags and engineFlags both have 0x02 and 0x04 set. */
#define ENGINE_DRAW_MODEL 0x04
#define ENGINE_KEEP_ON_AREA_CHANGE 0x08
#define ENGINE_UPDATE 0x01
#define ENTITY_DRAWN_OFF_SCREEN 0x40
#define ENTITY_MODEL_ATTACHED 0x04
#define ENTITY_NO_FOG 0x20
/* Map fog at full strength instead of the lighter default. */
#define ENTITY_FULL_FOG 0x10
#define ENTITY_FOG_MODE (ENTITY_FULL_FOG | ENTITY_NO_FOG)
/* One halfword store: clears the phase and subPhase. */
#define ENTITY_RESET_PHASE(e) (*(uint16_t *)&(e)->phase = 0)
#define ENTITY_START_PHASE(e, p) (*(uint16_t *)&(e)->phase = (p))
/* One word store: sets the state and clears the step, phase and subPhase. */
#define ENTITY_START_STATE(e, s) (*(uint32_t *)&(e)->state = (s))
/* One halfword store: sets the state and step, and leaves the phase. */
#define ENTITY_SET_STATE(e, s) (*(uint16_t *)&(e)->state = (s))
#define ENTITY_TINT_NORMAL 0x4210
#define ENTITY_TINT_HALF 0x2108
#define HIT_DAMAGE 0xfff
#define SPAWN_LATE_UPDATE 0x04
#define SPAWN_STAGE_TYPE 0x08
/* spawn.owner of an object that has no owner */
#define NO_OWNER ((struct EntityBody *)-1)
#define ANIMATION_FINISHED 0x80
#define HIT_HEAVY 0x400000
/* Map collision results: the sides that stopped a move. A +x wall is one met while moving toward +x. */
#define COLLISION_WALL_PLUS_X 0x100
#define COLLISION_WALL_MINUS_X 0x200
#define COLLISION_WALL_PLUS_Z 0x400
#define COLLISION_WALL_MINUS_Z 0x800
#define COLLISION_WALL_X 0x300
#define COLLISION_WALL_Z 0xc00
#define COLLISION_WALL 0xf00
/* Entity-pair results in entityCollision: the axis along which the other body pushed this one back. Unlike the
   map test, the pair test puts z in 0x300 and x in 0xc00. */
#define ENTITY_CONTACT_Z 0x300
#define ENTITY_CONTACT_X 0xc00
#define ENTITY_COMBINE_MATRIX 0x80

#define TRAVELING_GLOW_STOP_DISTANCE(unit) ((unit)->extra.stopDistance)

#define COLLISION_CEILING 0x2000
#define ENGINE_OUT_OF_VIEW 0x20
#define COLLISION_FLOOR 0x1000
/* The line test's start point is outside every map cell. */
#define COLLISION_OFF_MAP 0x20000000
#define ENTITY_VISIBLE 0x02

/* An entity's index is the first index of its pool plus its slot in that pool's array. */
#define EFFECT_FIRST_INDEX 0x10
#define ACTOR_FIRST_INDEX 0x20
#define OBJECT_FIRST_INDEX 0x40
#define MODEL_FIRST_INDEX 0x60
#define UNIT_FIRST_INDEX 0xA0
#define SMALL_ENTITY_FIRST_INDEX 0xE0

#endif
