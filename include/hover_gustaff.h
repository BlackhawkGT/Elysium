#ifndef MML2_HOVER_GUSTAFF_H
#define MML2_HOVER_GUSTAFF_H

#include "event_scene.h"
#include "hit_record.h"
#include "scalar_types.h"
#include "state_tables.h"

typedef struct HoverGustaffData {
    HitRecord hit;
    HitRecord secondHit;
    union {
        struct {
            int16_t savedHeading;
            int16_t targetHeading;
        } heading;
        struct SceneObject *carried;
    } savedHeadingData;
#if POINTERS_ARE_8_BYTES
    uint8_t addressRoom[4]; /* for the carried model in DrillBonData */
#endif
    union {
        uint16_t status;
        struct {
            uint8_t statusLow;
            uint8_t animationFrame;
        } bytes;
    } statusData;
    uint8_t target;
    uint8_t areaSignal;
    int16_t damageTaken;
    uint8_t hurt;
    uint8_t wallHit;
    uint8_t timer;
    uint8_t count;
    uint8_t defeated;
    uint8_t _1F;
} HoverGustaffData;
#define HOVER_GUSTAFF_DATA(e) ((HoverGustaffData *)&(e)->data)

/* A bit of HoverGustaffData.hurt. */
#define HOVER_GUSTAFF_DEFEATED 1
/* While set, its hits are taken as damage. */
#define HOVER_GUSTAFF_TAKES_DAMAGE 0x04

typedef struct HoverGustaffSaulKadaRuinsBVariant2Data {
    uint32_t timer;
    uint8_t unused[28];
} HoverGustaffSaulKadaRuinsBVariant2Data;

extern ActorSceneFunc g_hoverGustaffSaulKadaRuinsBVariant2Variants[];

void HoverGustaff_SaulKadaRuinsB_Variant2_RunVariant(Actor *self, EventScene *scene);
void HoverGustaff_SaulKadaRuinsB_Variant2_UpdateMotion(Actor *self, EventScene *scene);
void HoverGustaff_SaulKadaRuinsB_Variant2_UpdateMovement(Actor *self, EventScene *scene);
void HoverGustaff_SaulKadaRuinsB_Variant2_UpdateEntrance(Actor *self, EventScene *scene);

#endif
