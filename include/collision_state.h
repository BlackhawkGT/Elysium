#ifndef MML2_COLLISION_STATE_H
#define MML2_COLLISION_STATE_H

#include "save_state_views.h"
#include "gameplay_state.h"

#define g_visitedMapCellsEnd (g_collisionWorkspace + sizeof(g_collisionWorkspace) - sizeof(uint32_t))
#define g_savedVisitedMapCells ((uint8_t *)FILE_MEMORY(0x801DED20))

typedef struct HudState {
    uint32_t unused[2];
    union {
        uint32_t word;
        struct {
            int16_t frame;
            uint16_t unused;
        } halves;
        uint8_t bytes[4];
    } lifeGaugeFrameData;
} HudState;

extern HudState g_hudState;

#define g_lifeGaugeFrame (g_hudState.lifeGaugeFrameData.word)
#define g_dangerWarning (g_gameplayState.dangerWarning.signedValue)

void ResetGauges(void);

#endif
