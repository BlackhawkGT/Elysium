#ifndef MML2_ENTITY_POOL_ALLOCATION_VIEWS_H
#define MML2_ENTITY_POOL_ALLOCATION_VIEWS_H

#include "entity_allocation_views.h"

typedef union SceneObjectAllocationData {
    SceneObject object;
    EntityAllocationFields initialization;
} SceneObjectAllocationData;

typedef union ModelAllocationData {
    Model object;
    EntityAllocationFields initialization;
} ModelAllocationData;

typedef union UnitAllocationData {
    Unit object;
    struct {
        uint8_t _00[4];
        uint32_t typeWord;
        uint32_t stateWord;
#if POINTERS_ARE_8_BYTES
        uint8_t addressRoom[4]; /* the spawn union holds an address */
#endif
        uint32_t owner;
    } initialization;
} UnitAllocationData;

typedef struct SceneObjectPoolData {
    SceneObject entries[32];
} SceneObjectPoolData;

typedef struct ModelPoolData {
    Model entries[64];
} ModelPoolData;

typedef struct UnitPoolData {
    Unit entries[64];
} UnitPoolData;

typedef struct ModelLiveMaskWords {
    uint32_t words[2];
} ModelLiveMaskWords;

#define MODEL_LIVE_MASK_WORDS (((ModelLiveMaskWords *)&g_modelLiveMask)->words)
#define SCENE_OBJECT_POOL (((SceneObjectPoolData *)&g_objects)->entries)
#define MODEL_POOL_ENTRIES (((ModelPoolData *)g_models)->entries)
#define UNIT_POOL_ENTRIES (((UnitPoolData *)g_units)->entries)

#endif
