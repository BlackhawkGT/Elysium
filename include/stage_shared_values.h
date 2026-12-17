/* The stage's shared values (g_stageSharedValues) are 16 words that each stage, and the event scenes played in it, use
   in its own way. UpdateFlutterE_Deck clears all 16; UpdateStage59To5B clears 61 words from here (see
   RaceSharedStorage). */
#ifndef MML2_STAGE_SHARED_VALUES_H
#define MML2_STAGE_SHARED_VALUES_H

#include "flutter_fire.h"
#include "manda_quiz_spawns.h"
#include "race_state.h"
#include "scalar_types.h"

typedef union StageSharedValues {
    uint32_t words[16];
    FlutterFireState flutterFire; /* the fire on the Flutter (Flutter E) */
    RaceState race;               /* the races (stages 0x59 to 0x5B) */
    QuizSession mayorsHome;       /* the Pokte mayor's home (stage 0x32) */
    struct {
        uint8_t *area12Opponent; /* left by event scene 0x52; once its life drops below 0, event 0x53 starts */
        struct EntityBody *area1Character; /* spawned in area 1 (first visit, later or return); scene 0x50 moves it */
    } abandonedMine;
    struct {
        uint32_t birdbotSpots;    /* bit n is set while stage flag n + 1 is, meaning a Birdbot may drop at spot n + 1 */
        uint32_t birdbotsDropped; /* Birdbots the Glyde Drache dropped */
        uint32_t unusedSetupWord;
    } ninoRoof;
    struct {
        uint32_t _00[8];
        int32_t repairCost;   /* zenny the damaged spots still cost (1,000 or 2,000 each) */
    } pokteVillage;           /* Pokte Village (stage 0x25) */
    int32_t trainLife;        /* the train's life on the Calinca tundra, kept for the next time it appears */
    int32_t examTimeLeft;     /* frames left in the Digger's license exam (stage 0x55) */
    uint32_t savedRandomSeed; /* the random seed, put back after event scenes 0x6C and 0x75 */
    uint32_t screenFlash;     /* frames left of the white flash in the Yosyonke gallery (16 at the start) */
    uint32_t area11Ambush;    /* set when the ambush in area 11 of the Nino Ruins' deepest floor starts */
} StageSharedValues;          /* 0x40 bytes */

#include "gameplay_runtime_state.h"

#endif
