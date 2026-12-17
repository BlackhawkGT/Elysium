#ifndef MML2_ENTITY_SIGHT_CHECK_VIEWS_H
#define MML2_ENTITY_SIGHT_CHECK_VIEWS_H

#include "effects_small.h"
#include "entity.h"
#include "player_struct.h"
#include "struct_copies.h"

typedef union SightCheckData {
    SmallEntity object;
    struct {
        uint8_t _00[8];
        uint8_t *result;
    } state;
    struct {
        uint8_t _00[offsetof(SmallEntity, position.x)];
        PartPosition from;
    } position;
    struct {
        uint8_t _00[offsetof(SmallEntity, data.words)];
        SmallEffectData data;
    } work;
} SightCheckData;

/* The sight line ends at a point from GetEntityPartPosition, or at the two words the check was started with. */
typedef union SightCheckTarget {
    PaddedShortVector point;
    uint32_t words[2];
} SightCheckTarget;

extern SightCheckTarget g_sightTarget;

#endif
