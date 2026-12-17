#pragma once
/* The game's side of the spawn menu (F4) */

#ifdef __cplusplus
extern "C" {
#endif

/* An object made from a spawn as SpawnAreaEntities makes it, at a place in whole units, or null when its list
   is full */
enum {
    MAKE_EFFECT = 0x10,
    MAKE_ACTOR = 0x20,
    MAKE_OBJECT = 0x40,
    MAKE_MODEL = 0x60,
    MAKE_COMMON_MODEL = 0x61,
    MAKE_UNIT = 0xA0,
    MAKE_COMMON_UNIT = 0xA1,
    MAKE_SMALL_ENTITY = 0xE0
};
struct EntitySpawn;
void *SpawnObject(const struct EntitySpawn *spawn, int x, int y, int z, int angle);
/* A copy of an object's bytes in the same list, moved by (dx, dy, dz) in whole units */
void *SpawnObjectCopy(int list, const void *object, int dx, int dy, int dz);

#ifdef __cplusplus
}
#endif
