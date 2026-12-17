#include "game_functions.h"
#include "entity.h"
#include "effect_functions.h"
#include "scalar_types.h"
#include "sera_teleport_sparkles.h"

extern void (*g_seraTeleportSparklesStates[])(Model *self, SparkleSet *data);

/* 0x800ED3A8 */
void UpdateSeraTeleportSparkles(Model *self)
{
    g_seraTeleportSparklesStates[self->state](self, (SparkleSet *)&self->rotation);
}
