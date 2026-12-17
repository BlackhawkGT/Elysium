#ifndef MML2_ENTITY_DESCRIPTOR_CREATION_H
#define MML2_ENTITY_DESCRIPTOR_CREATION_H

#include "entity.h"

typedef struct CompactEntityPose {
    ShortVector position;
    uint16_t yaw;
} CompactEntityPose;

typedef struct Descriptor {
    uint8_t flags, slot, pool, spawnFlags;
    uint32_t typeWord, spawnSettings;
    int16_t position[3];
    uint16_t yaw;
} Descriptor;

/* The player's body kind and mesh set are written as 16-bit values, which also clear the byte after each. */
typedef struct PlayerBodyHalves {
    uint8_t _00[4];
    uint16_t bodyKind;
    uint16_t variant;
} PlayerBodyHalves;

void SpawnAreaEntities(const Descriptor *source, int mode);

/* SpawnStageEntity reads only the descriptor; some callers pass a second argument. */
typedef void *(*SpawnStageEntityWithExtra)();

#endif
