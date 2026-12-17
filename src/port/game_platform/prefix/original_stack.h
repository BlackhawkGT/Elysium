#pragma once
/* The PS1's stack words by their PS1 address, 0x1F800300 to 0x1F8003DF (in play the stack is in the CPU's fast
   memory), for the reads of locals the code never set, with the bug fixes off and in the demos. A word's
   address follows from how deep the function lies, since the game loop runs the updates with its stack at
   0x1F8003E0 and each call takes its frame's size off. */
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

extern uint32_t g_originalStack[0x38];
#define ORIGINAL_STACK(address) g_originalStack[((address) - 0x1F800300) / 4]
/* Two halfwords in one stack word */
#define ORIGINAL_STACK_HALVES(high, low) ((uint32_t)(uint16_t)(high) << 16 | (uint16_t)(low))

/* What the PS1's stack holds at an address for a read the code never set, or 0 with the bug fixes on */
uint32_t ReadOriginalStack(uint32_t address);
/* The x and z of a position the code never sets, from `at` and 8 bytes on */
#define READ_ORIGINAL_STACK_POSITION(position, at)                                                                     \
    ((position).x.value = (int)ReadOriginalStack(at), (position).z.value = (int)ReadOriginalStack((at) + 8))
/* The fractions of x and z of a position the code sets only in whole units, from `at` and 8 bytes on */
#define READ_ORIGINAL_STACK_FRACTIONS(position, at)                                                                    \
    ((position).x.parts.fraction = (uint16_t)ReadOriginalStack(at),                                                    \
     (position).z.parts.fraction = (uint16_t)ReadOriginalStack((at) + 8))

/* Who runs a shared function that leaves values there only for some callers */
extern int g_originalStackWriter;
/* A write made only for one of those callers, and a call made as one of them */
#define ORIGINAL_STACK_FOR(writer, address, value)                                                                     \
    (g_originalStackWriter == (writer) ? (void)(ORIGINAL_STACK(address) = (value)) : (void)0)
#define AS_ORIGINAL_STACK_WRITER(writer, call)                                                                         \
    (g_originalStackWriter = (writer), (call), g_originalStackWriter = 0)
/* Two words, the second 8 bytes after the first */
#define ORIGINAL_STACK_PAIR(address, first, second)                                                                    \
    (ORIGINAL_STACK(address) = (first), ORIGINAL_STACK((address) + 8) = (second))
#define ORIGINAL_STACK_PAIR_FOR(writer, address, first, second)                                                        \
    (g_originalStackWriter == (writer) ? (void)ORIGINAL_STACK_PAIR(address, first, second) : (void)0)
#define WRITER_PLAYER_FLOOR 1    /* MegaMan's floor lookup */
#define WRITER_ACTOR_ANIMATION 2 /* the animation of Appo and Dah or a small Midosu */
#define WRITER_ACTOR_SHADOW 3    /* the shadow's floor lookup of Appo and Dah or a small Midosu */
#define WRITER_STRAIGHT_BULLET 4 /* a straight bullet's map collision */
#define WRITER_TOWNSPERSON_ANIMATION 5 /* a townsperson's animation */
#define WRITER_MIDOSU_FLOOR 6 /* a normal Midosu's floor lookups, for its shadow and in its setup */
#define WRITER_PLAYER_MOVE 7 /* MegaMan's move and map collision in normal play */
#define WRITER_LEOPORDO_MOVE 8 /* the Leopordo's map collision and floor lookup */
#define WRITER_LEOPORDO_GROUND 9 /* the Leopordo's ground tests */
#define WRITER_DEFENSE_PLATFORM_ANIMATION 10 /* the next root transform in Defense Platform B (stage 16) */

/* Values the PS1 keeps in its registers during play, which the functions called save on the stack */
#define ORIGINAL_FRAME_POINTER 0x801FEC00u        /* the game loop's frame pointer */
#define ORIGINAL_GAME_LOOP_S2 0x80078D18u         /* the game loop's register s2 */
#define ORIGINAL_OBJECT_TABLE_ADDRESS 0x8006B3B4u    /* the main object table, in the objects' pass's register s2 */
#define ORIGINAL_EVENT_SCENE_ADDRESS 0x8007CED0u          /* the event scene, in the game loop's register s4 */
#define ORIGINAL_PLAYER_ADDRESS 0x8008C0B0u               /* MegaMan */
#define ORIGINAL_CONTROLLER_ADDRESS 0x8009BED0u           /* the first controller's state */
#define ORIGINAL_MAP_COLLISION_RETURN 0x800B358Cu /* where MoveEntityWithMapCollision's collision test returns to */

/* An actor's, a scene object's and a small entity's addresses on the US PS1 */
uint32_t OriginalActorAddress(const void *actor);
uint32_t OriginalObjectAddress(const void *object);
uint32_t OriginalSmallEntityAddress(const void *entity);

/* The game loop's register s6 (0 in play) and frame pointer, at `at` and 8 bytes on, which the first function
   called at that depth saves */
void WriteOriginalStackLoopRegisters(uint32_t at);
/* The address MoveEntityWithMapCollision moves and its collision test's return address, which the test saves at
   `at` and 8 bytes on */
void WriteOriginalStackAfterMapCollision(uint32_t at, uint32_t mover);
/* What an actor's pose decoding leaves around `at`, for an update that keeps nothing in s4 and s6. A frame that
   blends two poses (bit 0x10 of its fourth byte without 0x80) saves s4 8 bytes before `at`, s6 at `at` and the
   return address 8 bytes on; another saves the actor's address and the update's s2. */
void WriteOriginalStackAfterPoseDecode(uint32_t at, const void *actor, uint32_t s2);
/* A map cell's collision shape test, by its type. In the Leopordo's line test and floor lookup the box lies at
   0x1F800300. On a line the first two types save the caller's s0 at 0x1F800350, where a straight bullet reads
   it. */
int RunCellBoxTest(int type, void *box, int kind);
int RunCellBoxTestOnLine(int type, void *box, int kind, uint32_t s0);
/* What the floor lookup leaves before its search, for a shadow and for a Midosu */
void WriteOriginalStackBeforeFloorSearch(int fallDistance);
/* The sweep's map piece offset, for a straight bullet and for MegaMan's move */
void WriteOriginalStackAfterSweepOffset(int x, int y);
/* What the PS1's animation call in MegaMan's input update saves */
void WriteOriginalStackAfterPlayerInput(int readsController);
/* What opening a message trigger's message leaves at 0x1F800370 to 0x1F800378, by the trigger's kind, in the
   stages where a Midosu reads them. opened is OpenMessageBox's result. */
void WriteOriginalStackAfterMessageTrigger(const void *trigger, int opened);
/* The next root transform's caller in Defense Platform B (stage 16). stack is its stack pointer at the call, s4
   and s6 its registers then, which ApplyAnimatedModelTransform saves. */
void SetOriginalStackRootTransformCaller(uint32_t stack, uint32_t s4, uint32_t s6);
/* The first words of a root transform's rotation, where the caller's depth puts them */
struct EntityMatrix;
void WriteOriginalStackAfterRootTransform(const struct EntityMatrix *matrix);
/* What the floor lookup of a shadow in Defense Platform B (stage 16) leaves below an update of updateFrame
   bytes that calls AddShadow itself. Those of 40 bytes leave the game loop's s5 and s6 in place; those of 64
   (Zimmerman and the carrying Birdbots) don't. */
void WriteOriginalStackBeforeShadow(void *entity, int flags, int scale, int mode, int updateFrame);
/* The matrix of a model part that GetPointAlongModelPart copies to `at` and the 28 bytes after it */
void WriteOriginalStackAfterPartPoint(uint32_t at, void *object, int part);
/* The fractions of x and z of a position the code sets only in whole units, from `at` and 8 bytes on, in
   Defense Platform B (stage 16) */
struct EntityPosition;
void ReadDefensePlatformFractions(struct EntityPosition *position, uint32_t at);
/* Those of a Birdbot's target in Defense Platform B, which lies this many bytes below the stack of the update
   that runs it */
struct Actor;
void ReadOriginalStackForBirdbotTarget(const struct Actor *birdbot, struct EntityPosition *target, int below);

/* What the floor lookup of an entity's shadow saves at `at` and 8 bytes on, if it looks up the floor */
void WriteOriginalStackForShadowFloor(void *entity, uint32_t at, uint32_t first, uint32_t second);
/* The same for a Snow Rabbit, which leaves 0x160, 0 and 0 at 0x1F800360 to 0x1F800368 */
void WriteOriginalStackForSnowRabbitShadow(void *rabbit);
/* GetDistanceXZ's difference of x and its return address, which it saves at `at` and 8 bytes on */
union EntityPositionData;
void WriteOriginalStackAfterDistance(uint32_t at, const union EntityPositionData *from,
                                     const union EntityPositionData *to, uint32_t return_address);
/* What a move of a scene object saves at 0x1F800348 and 0x1F800350, the z it moved and the object's address.
   `from_z` is the z before. */
void WriteOriginalStackAfterObjectMove(const void *object, const union EntityPositionData *position, uint32_t from_z);
/* What Midosu_CheckHit's sound call leaves at 0x1F800378 in the stages where a Midosu reads it, when the hit counted */
void WriteOriginalStackAfterMidosuHit(int hit_result);

struct EntityBody;
int ShadowLooksUpFloor(struct EntityBody *entity);
/* Whether the Game page's bug fixes apply (never in the title screen's demos, which replay the PS1's recordings) */
extern int g_fixOriginalBugs;
int FixingOriginalBugs(void);

#ifdef __cplusplus
}
#endif
