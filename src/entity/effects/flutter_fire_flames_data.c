#include "game_functions.h"
#include "handler_tables.h"
#include "state_tables.h"

void FlutterFireFlames_Init(Model *self);
void FlutterFireFlames_EmitParticlesBlinking(Model *self);
void FlutterFireFlames_EmitParticlesUntilGone(Model *self);

/* 0x800EF694 */
ModelFunc g_flutterFireFlamesStates[] = {
    FlutterFireFlames_Init,
    FlutterFireFlames_EmitParticlesBlinking,
    FlutterFireFlames_EmitParticlesUntilGone,
};
