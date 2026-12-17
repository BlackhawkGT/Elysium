#include "effect_functions.h"
#include "entity.h"
#include "game_functions.h"
#include "game_macros.h"
#include "scalar_types.h"
#include "sera_dash_spark_work.h"
#include <INLINE_C.H>
#include "ps1_libc.h"

extern SeraDashSparkFunc g_seraDashSparksStates[];

/* 0x800EE240 */
void UpdateSeraDashSparks(Model *self)
{
    g_seraDashSparksStates[self->state](self, (SeraDashSparkWork *)&self->rotation);
}
