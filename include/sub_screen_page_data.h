#ifndef MML2_SUB_SCREEN_PAGE_DATA_H
#define MML2_SUB_SCREEN_PAGE_DATA_H

#include "scalar_types.h"

#define SUB_SCREEN_INITIAL_DATA 4

typedef struct SubScreenPageData {
    uint32_t sectorOffset;
    uint32_t sizeBytes;
} SubScreenPageData;

typedef struct MapPageFileRange {
    uint32_t offset;
    uint32_t size;
} MapPageFileRange;

extern SubScreenPageData g_subScreenPageData[];

#endif
