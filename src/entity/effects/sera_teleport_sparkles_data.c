#include "handler_tables.h"
#include "sera_teleport_sparkles.h"
#include "state_tables.h"

void SeraTeleportSparkles_Init(Model *self, SparkleSet *data);
void SeraTeleportSparkles_DrawUntilDone(Model *self, SparkleSet *data);

/* 0x800FB40C */
void (*g_seraTeleportSparklesStates[])(Model *self, SparkleSet *data) = {
    SeraTeleportSparkles_Init,
    SeraTeleportSparkles_DrawUntilDone,
};
