#ifndef MML2_MESSAGE_FRAME_DATA_H
#define MML2_MESSAGE_FRAME_DATA_H

#include "scalar_types.h"

typedef struct MessageBorderColors {
    uint32_t colors[3];
} MessageBorderColors;

extern MessageBorderColors g_messageBoxBorderColors;

#endif
