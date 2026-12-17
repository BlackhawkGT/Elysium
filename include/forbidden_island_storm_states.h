#ifndef MML2_FORBIDDEN_ISLAND_STORM_STATES_H
#define MML2_FORBIDDEN_ISLAND_STORM_STATES_H

#include "effect_functions.h"
#include "entity.h"
#include "handler_tables.h"
#include "model_matrix_work.h"
#include "rainbow_draw.h"
#include "struct_copies.h"

extern ModelWorkFunc g_forbiddenIslandStormStates[2];
extern Handler g_forbiddenIslandStormVariants[7];

void UpdateForbiddenIslandStorm(Model *self);
void ForbiddenIslandStorm_Init(Model *self, void *data);
void ForbiddenIslandStorm_RunVariant(Model *self, void *data);
void ForbiddenIslandStorm_DrawNineSpriteRings(Model *self, EntityMatrix *data);
void ForbiddenIslandStorm_DrawSparseSpriteRings(Model *self, EntityMatrix *data);
void ForbiddenIslandStorm_DrawFourSpriteRings(Model *self, EntityMatrix *data);
void ForbiddenIslandStorm_DrawBackdropWithTwoStrips(Model *self, EntityMatrix *data);
void ForbiddenIslandStorm_DrawTallBackdropWithStrip(Model *self, EntityMatrix *data);
void ForbiddenIslandStorm_DrawGreenQuad(void);

int IsMapPointOffScreen(PaddedShortVector *input, PaddedShortVector *scaled, LongVector *projected,
                        RainbowPoint *screen);

/* Texture page and palette positions of one storm backdrop layer. */
typedef struct BackdropTexture {
    int16_t tx;
    int16_t ty;
    int16_t cx;
    int16_t cy;
    int16_t cx2;
    int16_t cy2;
} BackdropTexture;

extern BackdropTexture g_forbiddenIslandStormBackdropTextures[];
extern uint8_t g_forbiddenIslandStormTwoStripBackdropRows[];
extern uint8_t g_forbiddenIslandStormDriftingBackdropRows[];
extern uint8_t g_forbiddenIslandStormTallBackdropRows[];
extern int16_t g_forbiddenIslandStormQuadCorners[4][4]; /* x, y, z, pad */

/* Ring tables of the swirling cloud rings (variants 0, 1 and 2). */
extern int16_t g_forbiddenIslandStormNineRingHeights[10];
extern uint16_t g_forbiddenIslandStormNineRingRadii[10];
extern int16_t g_forbiddenIslandStormNineRingSizes[10];
extern uint8_t g_forbiddenIslandStormNineRingSpriteColumns[8];
extern signed char g_forbiddenIslandStormNineRingPaletteShifts[12];
extern int16_t g_forbiddenIslandStormSparseRingHeights[8];
extern uint16_t g_forbiddenIslandStormSparseRingRadii[8];
extern int16_t g_forbiddenIslandStormSparseRingSizes[8];
extern signed char g_forbiddenIslandStormSparseRingPaletteShifts[8];
extern int16_t g_forbiddenIslandStormFourRingHeights[6];
extern uint16_t g_forbiddenIslandStormFourRingRadii[6];
extern int16_t g_forbiddenIslandStormFourRingSizes[6];
extern uint8_t g_forbiddenIslandStormFourRingSpriteColumns[8];
extern signed char g_forbiddenIslandStormFourRingPaletteShifts[8];

#endif
