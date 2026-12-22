#include "player_status_spark_work.h"
#include "scalar_types.h"
#include "state_tables.h"

/* 0x800DD1A0 */
uint8_t g_statusSparkPointPairs[16] = {
    2, 5, 3, 12, 6, 9, 11, 14, 10, 13, 11, 14, 4, 10, 7, 13,
};

void PlayerStatusSparks_Init(Model *self, PlayerStatusSparkWork *data);
void PlayerStatusSparks_SparkWhileNumb(Model *self, PlayerStatusSparkWork *data);
void PlayerStatusSparks_FadeOut(Model *self, PlayerStatusSparkWork *data);

/* 0x800DD1B8 */
PlayerStatusSparkFunc g_playerStatusSparksStates[] = {
    PlayerStatusSparks_Init,
    PlayerStatusSparks_SparkWhileNumb,
    PlayerStatusSparks_FadeOut,
};
