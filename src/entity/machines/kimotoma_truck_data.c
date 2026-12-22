#include "entity_pool_updates.h"
#include "handler_tables.h"
#include "kimotoma_truck_scene.h"
#include "scalar_types.h"
#include "state_tables.h"

void KimotomaTruck_Init(Model *self);
void KimotomaTruck_RunVariant(Model *self);
void KimotomaTruck_IdleEngine(Model *self, EventScene *scene);
void KimotomaTruck_SpinAndSpeedOff(Model *self, EventScene *scene);
void KimotomaTruck_SkidOnTwoWheels(Model *self, EventScene *scene);
void KimotomaTruck_DriveOnFloor(Model *self, EventScene *scene);
void KimotomaTruck_DriveBackAcross(Model *self, EventScene *scene);
void KimotomaTruck_DriveAndShiftPlayer(Model *self, EventScene *target);
void KimotomaTruck_Explode(Model *self);

/* 0x800FEA4C */
ModelFunc g_kimotomaTruckStates[] = {
    KimotomaTruck_Init,
    KimotomaTruck_RunVariant,
};

/* 0x800FEA54 */
Handler g_kimotomaTruckSteps[] = {
    KimotomaTruck_IdleEngine,   KimotomaTruck_SpinAndSpeedOff, KimotomaTruck_SkidOnTwoWheels,
    KimotomaTruck_DriveOnFloor, KimotomaTruck_DriveBackAcross, KimotomaTruck_DriveAndShiftPlayer,
    KimotomaTruck_Explode,
};

/* 0x800FEAA8 */
int16_t g_kimotomaTruckBlasts[4][4] = {
    { 0, 0, 0, 768 },
    { -512, -128, 0, 384 },
    { 640, -64, 0, 512 },
    { -896, 0, 128, 128 },
};

/* 0x800FEAC8 */
int16_t g_kimotomaTruckBlastMotions[6][4] = {
    { 0, -640, -576, 0 },    { 0, -960, -320, 512 },   { 0, -1024, -544, 1536 },
    { 0, -896, -544, 2560 }, { 0, -1024, -384, 3072 }, { 0, -896, -640, 3584 },
};

/* 0x800FEA70 */
int16_t g_kimotomaTruckRidePositions[14][2] = {
    { 0, 0 },     { 16, 25 },   { 48, 99 },   { 96, 192 },  { 144, 281 }, { 192, 352 }, { 272, 384 },
    { 320, 384 }, { 368, 384 }, { 432, 384 }, { 464, 384 }, { 512, 384 }, { 528, 384 }, { 544, 384 },
};
