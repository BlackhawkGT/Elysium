#include "entity.h"
#include "sera_dash_spark_work.h"

/* 0x800EE27C */
void SeraDashSparks_Init(Model *self, SeraDashSparkWork *data)
{
    data->owner = self->spawn.owner;
    data->timeLeft = 0;
    data->count = 0;
    data->nextSpark = 0;
    ++self->state;
}
