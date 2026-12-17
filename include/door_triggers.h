#ifndef MML2_DOOR_TRIGGERS_H
#define MML2_DOOR_TRIGGERS_H

#include "area_door.h"

struct Player;

/* The trigger FindTriggerAtEntity last found under the player. */
typedef struct TouchedTrigger {
    uint16_t type;
    uint16_t arg;
    AreaDoorSpot position;
} TouchedTrigger;

extern TouchedTrigger g_touchedTrigger;

uint32_t FindTriggerAtEntity(struct Player *entity, uint16_t *trigger);
uint32_t IsDoorEnabled(AreaDoor *door);
uint32_t TryShowDoorMessage(AreaDoor *door);

#endif
