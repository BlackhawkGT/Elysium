#ifndef MML2_BAL_KACCHE_TRIGGER_H
#define MML2_BAL_KACCHE_TRIGGER_H

#include "cell_area.h"
#include "entity.h"

typedef struct BalKaccheTriggerAreas {
    CellArea start;
    CellArea stayA;
    CellArea stayB;
} BalKaccheTriggerAreas;

typedef struct BalKaccheTriggerData {
    uint8_t *children[3];
    uint8_t areaSignal;
    uint8_t activeChild;
    uint8_t unused[2];
} BalKaccheTriggerData;

typedef union BalKaccheTriggerEntity {
    SmallEntity object;
    struct {
        uint8_t _00[offsetof(SmallEntity, position.x)];
        BalKaccheTriggerData data;
    } trigger;
} BalKaccheTriggerEntity;

#define BAL_KACCHE_TRIGGER(entity) (&((BalKaccheTriggerEntity *)(entity))->trigger.data)

extern BalKaccheTriggerAreas g_balKaccheTriggerAreas[2];

#endif
