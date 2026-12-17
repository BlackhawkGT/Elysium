#ifndef MML2_PICKUP_GEOMETRY_H
#define MML2_PICKUP_GEOMETRY_H

#include "models_misc.h"
#include "collision_shape.h"

typedef union DroppedPickupGeometryWords {
    DroppedPickupData pickup;
    struct {
        uint32_t angleAndHeight;
        uint32_t unusedStartup;
        uint32_t bobAndColor;
        uint32_t lifetimeAndPhase;
    } words;
} DroppedPickupGeometryWords;

typedef struct PickupGeometryPacket {
    uint32_t settings;
    uint32_t xy;
    uint32_t z;
    uint32_t angleAndHeight;
    uint32_t unused;
} PickupGeometryPacket;

#define DROPPED_PICKUP_GEOMETRY_DATA(data) ((DroppedPickupGeometryWords *)(data))

extern CollisionShape g_pickupCollisionShape;

#endif
