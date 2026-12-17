#ifndef MML2_KIMOTOMA_E_PLACEMENT_H
#define MML2_KIMOTOMA_E_PLACEMENT_H
#include "scalar_types.h"
#include "entity_spawn.h"

typedef struct KimotomaEFlagPair {
    uint16_t stageFlag, gameFlag;
} KimotomaEFlagPair;
/* The flag loop reads 18 pairs, so the 18th is the start of the first crowd spawn. */
typedef union KimotomaEPlacementData {
    struct {
        KimotomaEFlagPair flags[17];
        EntitySpawn crowd[9];
    } records;
    uint16_t flagWords[36];
} KimotomaEPlacementData;
extern KimotomaEPlacementData g_kimotomaEPlacementData;
#define g_kimotomaEDefeatFlags (g_kimotomaEPlacementData.flagWords)
#define g_kimotomaEClearedFlags (g_kimotomaEPlacementData.flagWords[12])
#define g_kimotomaEGroupFlags (g_kimotomaEPlacementData.flagWords + 13)
#define g_kimotomaEArea1Crowd (g_kimotomaEPlacementData.records.crowd)
#endif
