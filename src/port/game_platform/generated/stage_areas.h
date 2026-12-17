#pragma once
/* For the debug menus, made from the game code by tools/make_stage_areas.py. It has each stage's spawn lists and
   doors, one list of each per area (null for none), each ending at an item whose first byte is 0xFF, and the types of
   objects its tables have. */
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

/* subtype is 0 but for actors and stage models, whose types have a function for each subtype */
typedef struct {
    uint8_t type, subtype;
    const char *name;
} TypeName;

typedef struct {
    const TypeName *types;
    int count;
} TypeList;

enum { STAGE_ACTOR_TYPES, STAGE_MODEL_TYPES, STAGE_OBJECT_TYPES, STAGE_UNIT_TYPES, STAGE_SMALL_TYPES };

typedef struct {
    uint8_t *const *areas;
    int count;
    uint8_t *const *doors; /* null for a stage without doors */
    int door_count;
    TypeList types[5];
    int door_scene; /* its event scene 6 is RunDoorScene6 */
} StageAreas;

enum { STAGE_COUNT = 93 };
extern const StageAreas g_stageAreas[STAGE_COUNT];
enum { COMMON_EFFECT_TYPES, COMMON_MODEL_TYPES, COMMON_UNIT_TYPES };
extern const TypeList g_commonTypes[3];

#ifdef __cplusplus
}
#endif
