#ifndef MML2_MESSAGE_BUTTON_NAMES_H
#define MML2_MESSAGE_BUTTON_NAMES_H

#include "scalar_types.h"

typedef struct MessageButtonNames {
    uint8_t names[12];
} MessageButtonNames;

extern MessageButtonNames g_layoutButtonNames[];
extern uint16_t g_buttonNameTexts[];

#endif
