#include "effect_functions.h"
#include "forbidden_island_storm_states.h"
#include "handler_tables.h"
#include "state_tables.h"

void ForbiddenIslandStorm_Init(Model *self, void *data);
void ForbiddenIslandStorm_RunVariant(Model *self, void *data);
void ForbiddenIslandStorm_DrawNineSpriteRings(Model *self, EntityMatrix *data);
void ForbiddenIslandStorm_DrawSparseSpriteRings(Model *self, EntityMatrix *data);
void ForbiddenIslandStorm_DrawFourSpriteRings(Model *self, EntityMatrix *data);
void ForbiddenIslandStorm_DrawBackdropWithTwoStrips(Model *self, EntityMatrix *scrolls);
void ForbiddenIslandStorm_DrawDriftingBackdrop(Model *self, EntityMatrix *scrolls);
void ForbiddenIslandStorm_DrawTallBackdropWithStrip(Model *self, EntityMatrix *scrolls);
void ForbiddenIslandStorm_DrawGreenQuad(void);

/* 0x800F13B4 in DAT/ST02T.BIN */
ModelWorkFunc g_forbiddenIslandStormStates[] = {
    ForbiddenIslandStorm_Init,
    ForbiddenIslandStorm_RunVariant,
};

/* 0x800F13BC in DAT/ST02T.BIN */
Handler g_forbiddenIslandStormVariants[] = {
    ForbiddenIslandStorm_DrawNineSpriteRings,  ForbiddenIslandStorm_DrawSparseSpriteRings,
    ForbiddenIslandStorm_DrawFourSpriteRings,  ForbiddenIslandStorm_DrawBackdropWithTwoStrips,
    ForbiddenIslandStorm_DrawDriftingBackdrop, ForbiddenIslandStorm_DrawTallBackdropWithStrip,
    ForbiddenIslandStorm_DrawGreenQuad,
};
