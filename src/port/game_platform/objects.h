#pragma once
/* Which of the game's lists an object is in, its place, and the function its update runs */
#include <stddef.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

/* For the drawing report. Gives an object's list ("actor", "unit", ...), its place in it, and the function its update
   runs. MegaMan and the lock-on are outside the lists, with -1 and 0. */
uintptr_t ObjectUpdateFunction(const void *object, const char **list, int *index);
enum { OBJECT_ACTORS, OBJECT_OBJECTS, OBJECT_MODELS, OBJECT_UNITS, OBJECT_SMALL_ENTITIES, OBJECT_EFFECTS, OBJECT_LISTS };
/* Each list with its entities' size and data area, and the same on the US PS1, which keeps the list at `original` */
typedef struct ObjectListLayout {
    uint8_t *first;
    int count;
    size_t size, data, dataSize;
    uint32_t original, originalSize, originalData, originalDataSize;
} ObjectListLayout;
extern const ObjectListLayout g_objectLists[OBJECT_LISTS];
/* -1 for none */
int ObjectList(const void *object, int *size);
/* The list of g_objectLists an entity is in and its place there, -1 for anything else */
int ObjectListPlace(const void *object, int *place);
/* In whole units */
void ObjectPlace(const void *object, int list, int *place);

#ifdef __cplusplus
}
#endif
