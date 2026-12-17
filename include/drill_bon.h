#ifndef MML2_DRILL_BON_H
#define MML2_DRILL_BON_H

#include "cell_area.h"
#include "scalar_types.h"
#include "hit_record.h"

typedef struct DrillBonData {
    union {
        HitRecord hit;
        struct {
            struct Model *carriedModel;
            uint8_t carrying;
        } carry;
        int16_t landingHeight;
        struct {
            uint8_t pad[4];
            uint8_t animating;
        } animation;
    } hitData;
    HitRecord drillHit;
    int16_t timer;
    int16_t hoverWave;
    union {
        struct {
            int16_t floorHeight;
            int16_t previousFloorHeight;
        } heights;
        struct {
            uint8_t flyFlags;
            uint8_t _15;
            uint8_t targetIndex;
            uint8_t areaSignal;
        } target;
    } heightData;
    int16_t damageTaken;
    signed char cooldown;
    uint8_t status;
    uint8_t roamPoint;
    uint8_t flags;
    uint8_t contact;
    uint8_t _1F;
} DrillBonData;

#define DRILL_BON_DATA(e) ((DrillBonData *)&(e)->data)

/* heightData.target.flyFlags bits. */
#define DRILL_BON_HOLD_ANIMATION 0x01
#define DRILL_BON_PREFERRED_TARGET 0x04
#define DRILL_BON_AT_FLIGHT_HEIGHT 0x20

/* DrillBonData.contact bits. */
#define DRILL_BON_CONTACT_WALL 0x01
#define DRILL_BON_CONTACT_LANDED 0x04

typedef struct DrillBonRoamPoint {
    int16_t x, y, z, pad;
} DrillBonRoamPoint;

typedef struct DrillBonRoamArea {
    CellArea bounds;
    DrillBonRoamPoint pos[2];
} DrillBonRoamArea;

struct Actor;
void DrillBon_HoverOverFloor(struct Actor *self);
uint8_t DrillBon_PickTarget(struct Actor *self);
char DrillBon_ChaseTargetActor(struct Actor *self);

#endif
