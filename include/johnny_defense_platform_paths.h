#ifndef MML2_JOHNNY_DEFENSE_PLATFORM_PATHS_H
#define MML2_JOHNNY_DEFENSE_PLATFORM_PATHS_H

#include "entity.h"
#include "scalar_types.h"

typedef struct JohnnyDefensePlatformPath {
    int32_t count;
    int16_t (*targets)[2];
    EntityPosition *points;
} JohnnyDefensePlatformPath;

extern JohnnyDefensePlatformPath g_johnnyDefensePlatformPaths[2];

#endif
