#ifndef MML2_DEFENSE_PLATFORM_SPAWNER_CONTROLS_H
#define MML2_DEFENSE_PLATFORM_SPAWNER_CONTROLS_H

#include "entity.h"

typedef union DefensePlatformSpawnerData {
    struct {
        uint8_t actorIndices[3];
        uint8_t platformIndex;
        uint8_t signalIndex;
        uint8_t _05[3];
    } defensePlatformA;
    struct {
        uint8_t actorIndices[2];
        uint8_t platformIndex;
        uint8_t signalIndex;
        uint8_t _04[4];
    } defensePlatformB;
} DefensePlatformSpawnerData;

#define DEFENSE_PLATFORM_SPAWNER_DATA(e) ((DefensePlatformSpawnerData *)&(e)->data)

void DefensePlatformASpawner_Variant0(SmallEntity *spawner);
void DefensePlatformBSpawner_Variant0(SmallEntity *spawner);

#endif
