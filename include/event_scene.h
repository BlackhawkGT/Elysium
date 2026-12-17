#ifndef MML2_EVENT_SCENE_H
#define MML2_EVENT_SCENE_H

#include "event_timeline.h"
#include "player_placement.h"
#include "scalar_types.h"

typedef struct EventEffectStep {
    int16_t x;
    int16_t y;
    int16_t z;
    int16_t time;
} EventEffectStep;

typedef struct MotionTrack {
    struct FaceStep **motions;
    signed char motion;
    signed char step;
    signed char timer;
    signed char held;
} MotionTrack;

typedef struct FaceMotion {
    MotionTrack eyes;
    MotionTrack mouth;
} FaceMotion;

typedef struct SulphurBottomDeck59SceneData {
    int32_t frame;
    struct EntityBody *model;
    uint32_t cameraShake;
    signed char sceneResumed;
    signed char modelPresent;
    union {
        uint8_t faceCues[2];
        uint16_t resetFaceCues;
    } faceCuesData;
} SulphurBottomDeck59SceneData;

/* Where the door dust of event scene 11 rises, and on which side of the room. */
typedef struct EventScene11Dust {
    PointAndHeading position;
    uint8_t side;
    uint8_t unused;
    uint16_t savedSeed;
} EventScene11Dust;

/* The map pieces under a door and next to it, flagged while the door scene runs. */
typedef struct DoorSceneData {
    uint8_t _00[8];
    uint16_t doorPiece;
    uint16_t nextPiece;
    int16_t leavesStage;
} DoorSceneData;

typedef struct EventScene9Data {
    int16_t playerSpeedY;
} EventScene9Data;

typedef struct EventScene14Data {
    uint8_t lift;
    uint8_t door;
    int16_t liftSpeed;
} EventScene14Data;

typedef struct LandingSceneData {
    int16_t landingY;
} LandingSceneData;

typedef struct Stage02SceneData {
    uint8_t _00[6];
    int16_t rectShrink;
    signed char quadFade;
    uint8_t blinkTimer;
} Stage02SceneData;

typedef struct Stage3ASceneData {
    uint32_t savedSeed;
    int16_t layerX;
    int16_t layerY;
    signed char layerStepX;
    signed char layerStepY;
    uint8_t layerShown;
    uint8_t voiceFileLoaded;
    int16_t playerSpeed;
    uint8_t soundPlaying;
    uint8_t _0F;
} Stage3ASceneData;

typedef struct Manda1BSceneData {
    uint8_t _00[8];
    int16_t playerForwardSpeed;
} Manda1BSceneData;

typedef struct Manda1CSceneData {
    uint8_t _00[8];
    int16_t playerForwardSpeed;
    uint8_t lostArms;
} Manda1CSceneData;

typedef struct MandaRuins0FSceneData {
    uint8_t _00[6];
    int16_t playerSpeed;
    int16_t ringCount;
} MandaRuins0FSceneData;

typedef struct Flutter4CSceneData {
    uint8_t _00[3];
    uint8_t messageDelay;
} Flutter4CSceneData;

/* Set once a cue has loaded the next area's file, so the last step doesn't load it again. */
typedef struct PreloadSceneData {
    uint8_t fileLoaded;
} PreloadSceneData;

typedef struct Stage46Event3CSceneData {
    uint8_t fillScreen;
    uint8_t voiceStarted;
} Stage46Event3CSceneData;

typedef struct SaulKadaVoiceSceneData {
    uint8_t _00;
    uint8_t voiceStarted;
} SaulKadaVoiceSceneData;

/* The Calinca and Calbania scenes that turn MegaMan's upper body toward a heading. */
typedef struct PlayerLookSceneData {
    uint8_t _00[4];
    int16_t heading;
    /* A short delay, then the heading the whole body turns to. */
    union {
        int16_t delay;
        int16_t heading;
    } body;
    int16_t turnSpeed;
    int16_t doorSoundDelay;
} PlayerLookSceneData;

typedef struct AbandonedMineSceneData {
    uint8_t _00[8];
    int16_t bodyHeading;
    int16_t lookHeading;
    int16_t speed;
    int16_t moving;
} AbandonedMineSceneData;

typedef struct Calinca27SceneData {
    uint8_t _00[6];
    uint8_t nextArea;
    uint8_t _07;
    int16_t doorPieces[2];
} Calinca27SceneData;

typedef struct Calinca55SceneData {
    int16_t landingY;
    int16_t landingZ;
} Calinca55SceneData;

typedef struct Calinca73SceneData {
    int16_t wait;
    uint16_t doorPiece;
    uint16_t doorSoundDelay;
} Calinca73SceneData;

typedef struct Calinca12SceneData {
    uint8_t _00[4];
    int16_t wait;
} Calinca12SceneData;

typedef struct CalincaRuins49SceneData {
    int16_t playerX;
    int16_t playerY;
    int16_t playerZ;
} CalincaRuins49SceneData;

/* Where the stage 49 scene sends MegaMan when it ends. */
typedef struct Stage49SceneData {
    int16_t stage;
    int16_t area;
    int16_t x;
    int16_t y;
    int16_t z;
    int16_t heading;
} Stage49SceneData;

typedef struct Stage39Event05SceneData {
    uint8_t question;
    uint8_t soundPlaying;
} Stage39Event05SceneData;

typedef struct MotherZone75SceneData {
    int16_t loopsLeft;
    int16_t poseTimer;
    uint8_t poseSet;
    uint8_t lastPose;
    uint8_t _06[2];
    uint8_t quakeTimer;
} MotherZone75SceneData;

typedef struct MotherZone6CSceneData {
    uint8_t _00[8];
    int16_t quakeTime;
} MotherZone6CSceneData;

typedef struct MotherZone6DSceneData {
    uint32_t savedSeed;
    int16_t playerSpeed;
} MotherZone6DSceneData;

typedef struct Stage52SceneData {
    uint32_t savedSeed;
    int16_t playerSpeed;
    uint8_t vramCopyState;
    uint8_t vramCopyRow;
} Stage52SceneData;

/* Events 1E and 1F use the same layout. */
typedef struct Calbania1DSceneData {
    uint8_t _00;
    uint8_t keepCuePhase; /* nothing sets it, so the finish step always resets the cue phase */
} Calbania1DSceneData;

typedef struct Calbania20SceneData {
    uint8_t _00[3];
    uint8_t riseStep;
} Calbania20SceneData;

typedef struct Calbania26SceneData {
    uint8_t whiteOut;
} Calbania26SceneData;

typedef struct Calbania69SceneData {
    uint8_t musicFadeStarted;
} Calbania69SceneData;

typedef struct SulphurBottom64SceneData {
    uint8_t repeated;
} SulphurBottom64SceneData;

/* The scenes that only keep the random seed, to restore it when they end. */
typedef struct RandomSeedSceneData {
    uint32_t savedSeed;
} RandomSeedSceneData;

typedef struct Stage53Event60SceneData {
    uint8_t _00[7];
    signed char voiceFileLoaded;
} Stage53Event60SceneData;

typedef struct AbandonedMine52SceneData {
    uint8_t _00[6];
    signed char modelSwapPending;
} AbandonedMine52SceneData;

/* Scenes that open on a voice clip set this once it plays; their actors wait for it. */
typedef struct VoiceSceneData {
    uint8_t voiceStarted;
} VoiceSceneData;

typedef struct EventScene {
    uint8_t flags;
    uint8_t event;
    uint8_t part;
    uint8_t cue;
    uint8_t step;
    uint8_t phase;
    uint8_t cuePhase;
    uint8_t cueSubPhase;
    uint8_t savedControlLock;
    uint8_t skipRequested;
    uint8_t _0A;
    uint8_t _0B;
    union {
        struct {
            int32_t actorTime;
            uint8_t actorPart; /* 0xFF while the actors wait */
            uint8_t actorCue;
            /* Who is talking, 0 for nobody (Glyde 2, Teisel 3, Tron 5). It is set around lines of dialogue, but
               nothing reads it. */
            uint8_t speaker;
            uint8_t _13;
        } actor;
        union {
            struct {
                struct Actor *actor;
                int16_t returnX;
                int16_t returnZ;
            } nino33;
            SulphurBottomDeck59SceneData sulphurBottomDeck59;
            EventScene11Dust doorDust;
            struct {
                EventEffectStep *schedule;
                uint8_t interval;
                uint8_t slowMotion;
                uint8_t soundStep;
                uint8_t soundHandle;
                signed char soundVolume;
                uint8_t unused;
                uint16_t channelLevel;
                uint8_t spare[4];
            } stage03;
            DoorSceneData door;
            EventScene9Data scene9;
            EventScene14Data scene14;
            LandingSceneData landing;
            Stage02SceneData stage02;
            Stage3ASceneData stage3A;
            Manda1BSceneData manda1B;
            Manda1CSceneData manda1C;
            MandaRuins0FSceneData mandaRuins0F;
            Flutter4CSceneData flutter4C;
            PreloadSceneData preload;
            Stage46Event3CSceneData stage46Event3C;
            SaulKadaVoiceSceneData saulKadaVoice;
            PlayerLookSceneData look;
            AbandonedMineSceneData abandonedMine;
            Calinca27SceneData calinca27;
            Calinca55SceneData calinca55;
            Calinca73SceneData calinca73;
            Calinca12SceneData calinca12;
            CalincaRuins49SceneData calincaRuins49;
            Stage49SceneData stage49;
            Stage39Event05SceneData stage39Event05;
            MotherZone75SceneData motherZone75;
            MotherZone6CSceneData motherZone6C;
            MotherZone6DSceneData motherZone6D;
            Stage52SceneData stage52;
            Calbania1DSceneData calbania1D;
            Calbania20SceneData calbania20;
            Calbania26SceneData calbania26;
            Calbania69SceneData calbania69;
            SulphurBottom64SceneData sulphurBottom64;
            RandomSeedSceneData seed;
            Stage53Event60SceneData stage53Event60;
            AbandonedMine52SceneData abandonedMine52;
            VoiceSceneData voiceScene;
            uint32_t words[4];
            int16_t halves[8];
            uint8_t bytes[16];
        } data;
    } actorTimeData;
    int32_t counter;
    int32_t time;
    int32_t partTime;
    int32_t cueTime;
    union {
        uint8_t *entities[32];
        struct EntityHeader *headers[32];
        struct EntityBody *bodies[32];
        struct Actor *actors[32];
        struct Model *models[32];
        struct Unit *units[32];
        union {
            uint32_t words[32];
            int16_t halves[64];
            uint8_t bytes[128];
        } extra;
    } entitiesData;
    EventStep *timeline;
    FaceMotion playerFace;
} EventScene;

extern EventScene g_eventScene;

#define EVENT_NEVER_SKIP 0x20
#define EVENT_RESET_CUE_PHASES(s) EVENT_START_CUE_PHASE(s, 0)
#define EVENT_SKIP_LOCKED 0x04
#define EVENT_START_CUE_PHASE(s, n) (*(uint16_t *)&(s)->cuePhase = (n))
#define EVENT_START_STEP(s, n) (*(uint32_t *)&(s)->step = (n))

#define EVENT_CUE_ADVANCED 0x08
#define EVENT_PAUSED 0x80
#define EVENT_SKIPPED 0x10

#endif
