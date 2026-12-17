#ifndef MML2_INPUT_BUTTONS_FUNCTIONS_H
#define MML2_INPUT_BUTTONS_FUNCTIONS_H

#include "scalar_types.h"

struct Player;
struct ControllerState;
extern uint16_t g_defaultButtons[7][16];
void CopyDefaultButtonLayout(struct Player *object, int layout);
void LoadControllerButtonConfig(void *object);

void UpdateControllerDoubleTap(struct ControllerState *pad, unsigned mask, int slot);
void UpdateControllerDoubleTaps(struct ControllerState *pad);
void UpdateControllerRepeats(struct ControllerState *pad);

#endif
