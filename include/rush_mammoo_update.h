#ifndef MML2_RUSH_MAMMOO_UPDATE_H
#define MML2_RUSH_MAMMOO_UPDATE_H

#include "entity.h"
#include "state_tables.h"
#include "struct_copies.h"

typedef union RushMammooUpdateData {
    Actor actor;
    struct {
        uint8_t _00[offsetof(Actor, rotation.pitch)];
        EntityFacing current;
        EntityFacing previous;
    } facing;
    struct {
        uint8_t _00[offsetof(Actor, airborne)];
        signed char airborne;
    } movement;
} RushMammooUpdateData;

#define RUSH_MAMMOO_UPDATE_DATA(actor) ((RushMammooUpdateData *)(actor))

extern ActorFunc g_rushMammooStates[3];

uint32_t UpdateOffscreenFlag(Actor *self, uint32_t distance);

#endif
