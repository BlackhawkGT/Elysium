#ifndef MML2_ENTITY_ALLOCATION_VIEWS_H
#define MML2_ENTITY_ALLOCATION_VIEWS_H

#include "entity.h"

typedef struct EntityAllocationFields {
    uint8_t _00[4];
    uint32_t typeWord;
    uint32_t stateWord;
#if POINTERS_ARE_8_BYTES
    uint8_t addressRoom[4]; /* the spawn union holds an address */
#endif
    uint32_t spawnSettings;
    uint8_t _10[offsetof(Actor, airborne) - offsetof(Actor, spawn) - 4];
    uint32_t airborneWord;
} EntityAllocationFields;

typedef union ActorAllocationData {
    Actor object;
    EntityAllocationFields initialization;
} ActorAllocationData;

typedef union EffectAllocationData {
    Effect object;
    EntityAllocationFields initialization;
} EffectAllocationData;

typedef union SmallEntityAllocationData {
    SmallEntity object;
    struct {
        uint8_t _00[4];
        uint32_t typeWord;
        uint32_t stateWord;
#if POINTERS_ARE_8_BYTES
        uint8_t addressRoom[4]; /* the spawn union holds an address */
#endif
        uint32_t owner;
    } initialization;
} SmallEntityAllocationData;

#define ENTITY_ALLOCATION_WORD(view, type, member) \
    (*(uint32_t *)((uintptr_t)(view) + (uintptr_t) & ((type *)0)->initialization.member))

#endif
