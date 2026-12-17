/* The stale values in a new entity's data area, as the 32-bit layout (the PS1's) holds them (prefix/stale_values.h) */

#include <stddef.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>

#include "entity.h"
#include "game_globals.h"
#include "player_struct.h"

#include "game_platform/objects.h"

#if POINTERS_ARE_8_BYTES


/* A place of one of the lists, with the 32-bit data area as the entities there have left it */
typedef struct Place {
    uint8_t image[64];      /* the data area in the 32-bit layout */
    uint8_t made[64];       /* the 64-bit data area when the entity was made */
    const StaleValueKind *kind;
    uint8_t waiting;        /* made, its first update still to come */
} Place;

static Place g_actorPlaces[32], g_objectPlaces[32], g_modelPlaces[64], g_unitPlaces[64], g_smallPlaces[32],
    g_effectPlaces[16];
static Place *const g_places[OBJECT_LISTS] = {g_actorPlaces, g_objectPlaces, g_modelPlaces,
                                              g_unitPlaces,  g_smallPlaces,  g_effectPlaces};

static Place *place_of(const void *entity, uint8_t **data, size_t *data_size)
{
    int place;
    const int list = ObjectListPlace(entity, &place);
    const ObjectListLayout *layout;
    if (list < 0) {
        return 0;
    }
    layout = &g_objectLists[list];
    *data = layout->first + (size_t)place * layout->size + layout->data;
    *data_size = layout->dataSize > 64 ? 64 : layout->dataSize;
    return &g_places[list][place];
}

/* The PS1's address for an address left in the data area, for an entity, its data area, MegaMan or a place in the
   PS1's main memory. Others give their low 32 bits, or 1 should those be 0, so that they stay nonzero. */
static uint32_t original_address(uintptr_t address)
{
    const uint8_t *p = (const uint8_t *)address;
    if (!address) {
        return 0;
    }
    for (int i = 0; i < OBJECT_LISTS; ++i) {
        const ObjectListLayout *list = &g_objectLists[i];
        if (p >= list->first && p < list->first + list->count * list->size) {
            const size_t n = (size_t)(p - list->first) / list->size;
            const uint8_t *entity = list->first + n * list->size;
            if (p == entity) {
                return list->original + (uint32_t)n * list->originalSize;
            }
            if (p == entity + list->data) {
                return list->original + (uint32_t)n * list->originalSize + list->originalData;
            }
        }
    }
    if (p == (const uint8_t *)&g_player) {
        return ORIGINAL_PLAYER_ADDRESS;
    }
    return (uint32_t)address ? (uint32_t)address : 1u;
}

static int by_update(const void *a, const void *b)
{
    const uintptr_t x = (uintptr_t)((const StaleValueKind *)a)->update, y = (uintptr_t)((const StaleValueKind *)b)->update;
    return x < y ? -1 : x > y;
}

static const StaleValueKind *kind_of(uintptr_t update)
{
    static StaleValueKind *sorted;
    if (!sorted) {
        sorted = (StaleValueKind *)malloc(sizeof(StaleValueKind) * (size_t)g_staleValueKindCount);
        memcpy(sorted, g_staleValueKinds, sizeof(StaleValueKind) * (size_t)g_staleValueKindCount);
        qsort(sorted, (size_t)g_staleValueKindCount, sizeof(StaleValueKind), by_update);
    }
    const StaleValueKind key = {(const void *)update, 0, 0};
    return (const StaleValueKind *)bsearch(&key, sorted, (size_t)g_staleValueKindCount, sizeof(StaleValueKind), by_update);
}

void KeepStaleValues(const void *entity)
{
    uint8_t *data;
    size_t size;
    Place *place = place_of(entity, &data, &size);
    if (!place) {
        return;
    }
    /* An entity removed before its first update left the data as its maker wrote it, through records not known */
    const StaleValueKind *kind = place->waiting ? 0 : place->kind;
    for (int i = 0; kind && i < kind->count; ++i) {
        const StaleValuePlace *p = &g_staleValuePlaces[kind->first + i];
        if (p->address) {
            uintptr_t address;
            memcpy(&address, data + p->place64, sizeof(address));
            const uint32_t word = original_address(address);
            memcpy(place->image + p->place32, &word, 4);
        } else {
            memcpy(place->image + p->place32, data + p->place64, p->length);
        }
    }
    memcpy(place->made, data, size);
    place->kind = 0;
    place->waiting = 1;
}

void TakeStaleValues(const void *entity)
{
    uint8_t *data;
    size_t size;
    const char *list;
    int index;
    Place *place = place_of(entity, &data, &size);
    if (!place || !place->waiting) {
        return;
    }
    place->waiting = 0;
    place->kind = kind_of(ObjectUpdateFunction(entity, &list, &index));
    const StaleValueKind *kind = place->kind;
    for (int i = 0; kind && i < kind->count; ++i) {
        const StaleValuePlace *p = &g_staleValuePlaces[kind->first + i];
        const int length = p->address ? 8 : p->length;
        /* Bytes the maker wrote stay */
        if (memcmp(data + p->place64, place->made + p->place64, (size_t)length) != 0) {
            continue;
        }
        if (!p->address) {
            memcpy(data + p->place64, place->image + p->place32, p->length);
        } else {
            uint32_t word;
            memcpy(&word, place->image + p->place32, 4);
            /* An address can't be made of the PS1's, but whether it is 0 can */
            if (!word) {
                memset(data + p->place64, 0, 8);
            }
        }
    }
}

void ForgetStaleValues(void)
{
    memset(g_actorPlaces, 0, sizeof(g_actorPlaces));
    memset(g_objectPlaces, 0, sizeof(g_objectPlaces));
    memset(g_modelPlaces, 0, sizeof(g_modelPlaces));
    memset(g_unitPlaces, 0, sizeof(g_unitPlaces));
    memset(g_smallPlaces, 0, sizeof(g_smallPlaces));
    memset(g_effectPlaces, 0, sizeof(g_effectPlaces));
}

void ForgetStaleValuesOf(const void *entity)
{
    uint8_t *data;
    size_t size;
    Place *place = place_of(entity, &data, &size);
    if (place) {
        memset(place, 0, sizeof(*place));
    }
}

#else

/* The 32-bit build keeps the PS1's layout, so its stale values are already where the PS1 has them */
void KeepStaleValues(const void *entity)
{
    (void)entity;
}

void TakeStaleValues(const void *entity)
{
    (void)entity;
}

void ForgetStaleValues(void)
{
}

void ForgetStaleValuesOf(const void *entity)
{
    (void)entity;
}

#endif
