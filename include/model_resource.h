/* The parts of a model resource file. Offsets count from the start of the file. */
#ifndef MML2_MODEL_RESOURCE_H
#define MML2_MODEL_RESOURCE_H

#include "scalar_types.h"

typedef struct ModelResourceDirectoryEntry {
    uint8_t poolAndSet; /* the high nibble is the entity pool, and the low nibble picks common or stage resources */
    uint8_t type;
    uint8_t variant;
    uint8_t unused;
    uint32_t modelOffset;
    uint32_t poseSetsOffset;
    uint32_t animationsOffset;
} ModelResourceDirectoryEntry;

typedef struct ModelResourceDirectory {
    int32_t count;
    ModelResourceDirectoryEntry entries[1];
} ModelResourceDirectory;

typedef struct ModelResourceDescriptor {
    uint8_t highPartCount, mediumPartCount, lowPartCount, flags;
    uint32_t highMeshOffset, mediumMeshOffset, lowMeshOffset;
    uint32_t jointPositionsOffset;
    uint32_t hierarchyOffset;
    uint32_t texturesOffset;
    uint32_t collisionShapesOffset;
    uint32_t vertexColorsOffset[3];
    int16_t mediumDetailDistance, lowDetailDistance;
    uint16_t scale[3];
    uint16_t _36;
    uint32_t faceTextureWord;
} ModelResourceDescriptor;

#endif
