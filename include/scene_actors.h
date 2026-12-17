#ifndef MML2_SCENE_ACTORS_H
#define MML2_SCENE_ACTORS_H

#include "event_scene.h"
#include "scalar_types.h"

typedef struct GuildmasterSceneData {
    uint8_t _00[4];
    int16_t timer;
    uint8_t partsSwapped;
    uint8_t holdAnimationAtDock;
    uint8_t holdAnimation;
    uint8_t _09[0x17];
} GuildmasterSceneData;
typedef struct SceneActorData {
    union {
        FaceMotion face;
        struct {
            uint8_t *partSwaps;
            uint8_t cueReacted;
        } swaps;
        uint8_t unusedStartupByte;
    } faceData;
    union {
        uint8_t motionCueIndices[2];
        uint16_t motionCueIndicesPair;
        struct {
            uint8_t animationFlags;
            uint8_t animationFrame;
            union {
                int16_t sceneTimer;
                struct {
                    uint8_t sceneStep;
                    uint8_t holdCurrentFrame;
                } steps;
            } sceneTimerData;
        } animation;
        uint32_t animationStart;
    } motionCueIndicesData;
#if POINTERS_ARE_8_BYTES
    uint8_t parentRoom[4]; /* JakkoSceneData keeps its parent's address before the shadow */
#endif
    union {
        struct {
            signed char shadowX;
            signed char shadowY;
            signed char shadowZ;
            signed char shadowSize;
        } shadow;
        struct {
            uint8_t primaryKey;
            uint8_t secondaryKey;
            uint8_t cuePlayed;
        } key;
        uint8_t keyIndices[2];
        uint32_t frameCount;
        int16_t keys;
        struct {
            uint16_t _00;
            int16_t dustTimer;
        } dust;
    } shadowXData;
    int16_t shadowWidth;
    int16_t shadowDepth;
    uint8_t heldFrame;
    uint8_t partMode;
    uint8_t partCycleStep;
    uint8_t previousCycleStep;
} SceneActorData;
#define GUILDMASTER_DATA(e) ((GuildmasterSceneData *)&(e)->data)
#define GUILDMASTER_NINO_ARRIVAL_PARTS_SWAPPED(self) ((self)->data.bytes[7])
#define SCENE_ACTOR_DATA(e) ((SceneActorData *)&(e)->data)

typedef struct EndingBirdData {
    int16_t swingAngle;
    uint8_t _02[0x1e];
} EndingBirdData;
#define ENDING_BIRD_DATA(e) ((EndingBirdData *)&(e)->data)

typedef struct FlutterSceneData {
    int16_t bobCount;
    int16_t restY;
    uint8_t _04[0x1c];
} FlutterSceneData;

typedef struct GunTurretData {
    int16_t timer;
    int16_t pitch;
    struct Model *model;
    uint8_t _08[0x18];
} GunTurretData;

typedef struct SceneActorAnimationData {
    uint8_t animationFlags;
    signed char heldFrame;
    uint8_t animationFrame;
    uint8_t _03[0x1d];
} SceneActorAnimationData;
#define SCENE_ACTOR_ANIMATION_DATA(e) ((SceneActorAnimationData *)&(e)->data)

struct Actor;
typedef void (*SceneActorFunc)(struct Actor *self, SceneActorData *track, EventScene *scene);
typedef void (*SceneActorAnimationFunc)(struct Actor *self, SceneActorAnimationData *motion, EventScene *scene);

typedef struct JohnnySceneData {
    FaceMotion face;
    int16_t timer;
    uint8_t holdAnimation;
    uint8_t _13[0xd];
} JohnnySceneData;
#define JOHNNY_SCENE_DATA(e) ((JohnnySceneData *)&(e)->data)
#define SCENE_ACTOR_ON_FLOOR 0x4
#define SCENE_ACTOR_DRAW_SHADOW 0x2
#define SCENE_ACTOR_HOLD_ANIMATION 0x1
#define SCENE_ACTOR_HOLD_FRAME 0x8

#endif
