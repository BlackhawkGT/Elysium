#include "stage_loading.h"
#include "entity.h"
#include "game_functions.h"

/* 0x80046BCC */
int FindAreaZone(EntityPosition *position)
{
    AreaZoneBounds *zone = g_areaZones;
    int dx;
    int dz;
    int i;
    i = 1;
    if (zone == 0) {
        return 0;
    }
    while (zone->type >= 0) {
        dx = ((int)position->x.parts.units >> 9) - zone->x;
        dz = ((int)position->z.parts.units >> 9) - zone->z;
        if (zone->type == 0) {
            if ((uint32_t)dx < (uint32_t)zone->w && (uint32_t)dz < (uint32_t)zone->h) {
                return i;
            }
        } else {
            if ((uint32_t)dx > (uint32_t)zone->w || (uint32_t)dz > (uint32_t)zone->h) {
                return i;
            }
        }
        zone++;
        i++;
    }
    return 0;
}

/* 0x80046C9C */
uint32_t CollideEntityWithAreaZone(EntityBody *entity, int zone)
{
    AreaZoneBounds *bounds = g_areaZones;
    uint32_t blockedSides;
    int x0;
    int x1;
    int z0;
    int z1;
    int x;
    int z;
    int dx;
    int dz;
    blockedSides = 0;
    if (bounds == 0) {
        return 0;
    }
    bounds += zone - 1;
    x0 = bounds->x * 512;
    x1 = x0 + bounds->w * 512 - 1;
    z0 = bounds->z * 512;
    z1 = z0 + bounds->h * 512 - 1;
    dx = entity->position.coordinates.x.parts.units - (x = entity->previousPosition.x.parts.units);
    dz = entity->position.coordinates.z.parts.units - (z = entity->previousPosition.z.parts.units);
    if (bounds->type == 0) {
        if (dx > 0 && (uint32_t)(x0 - x) < (uint32_t)dx) {
            entity->position.coordinates.x.parts.units = x0 - 1;
            blockedSides = 0x100;
        }
        if (dx < 0 && (uint32_t)(x1 - x) > (uint32_t)dx) {
            entity->position.coordinates.x.parts.units = x1 + 1;
            blockedSides |= 0x200;
        }
        if (dz > 0 && (uint32_t)(z0 - z) < (uint32_t)dz) {
            entity->position.coordinates.z.parts.units = z0 - 1;
            blockedSides |= 0x400;
        }
        if (dz < 0 && (uint32_t)(z1 - z) > (uint32_t)dz) {
            entity->position.coordinates.z.parts.units = z1 + 1;
            blockedSides |= 0x800;
        }
    } else {
        if (dx > 0 && (uint32_t)(x1 - x) < (uint32_t)dx) {
            entity->position.coordinates.x.parts.units = x1 - 1;
            blockedSides = 0x100;
        }
        if (dx < 0 && (uint32_t)(x0 - x) > (uint32_t)dx) {
            entity->position.coordinates.x.parts.units = x0 + 1;
            blockedSides |= 0x200;
        }
        if (dz > 0 && (uint32_t)(z1 - z) < (uint32_t)dz) {
            entity->position.coordinates.z.parts.units = z1 - 1;
            blockedSides |= 0x400;
        }
        if (dz < 0 && (uint32_t)(z0 - z) > (uint32_t)dz) {
            entity->position.coordinates.z.parts.units = z0 + 1;
            blockedSides |= 0x800;
        }
    }
    return blockedSides;
}
