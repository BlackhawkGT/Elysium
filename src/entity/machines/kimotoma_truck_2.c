#include "frame_counter.h"
#include "angles.h"
#include "effects_small.h"
#include "entity.h"
#include "event_scene.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "machine_functions.h"
#include "models_misc.h"
#include "player_views.h"
#include "scalar_types.h"
#include "tanks.h"
#include "townsperson.h"
#include "world_functions.h"
#include "kimotoma_truck_effects.h"

/* 0x800F55FC */
void KimotomaTruck_DriveBackAcross(Model *self, EventScene *scene)
{
    if (self->phase == 0) {
        FIObjectPlaced(self); /* frame interpolation */
        self->position.components.x.value = -0x7000000;
        self->position.components.z.value = -0xc000000;
        self->rotation.heading = ANGLE_180;
        self->phase++;
    }
    MovePositionAtHeading(&self->position.coordinates, self->rotation.heading, 0, 0, -768);
    AttachPlayerToKimotomaTruck(self, 0, -1792, -896);
    if (scene->cue == 5) {
        self->step = 5;
        ENTITY_RESET_PHASE(self);
    }
    if ((g_frameCounter & 3) == 0) {
        KimotomaTruck_SpawnAnimatedSpriteAtSpot(self, 0, 192);
        KimotomaTruck_SpawnAnimatedSpriteAtSpot(self, 1, 192);
        KimotomaTruck_SpawnAnimatedSpriteAtSpot(self, 2, 192);
        KimotomaTruck_SpawnAnimatedSpriteAtSpot(self, 3, 192);
    }
}
#include "kimotoma_truck_ride.h"

/* 0x800F56F4 */
void KimotomaTruck_DriveAndShiftPlayer(Model *self, EventScene *scene)
{
    int cueTime;
    int16_t *ridePosition;
    if (self->phase == 0) {
        FIObjectPlaced(self); /* frame interpolation */
        self->position.components.z.value = -0x2000000;
        self->phase++;
    }
    MovePositionAtHeading(&self->position.coordinates, self->rotation.heading, 0, 0, -768);
    cueTime = scene->cueTime;
    if (cueTime < 10) {
        AttachPlayerToKimotomaTruck(self, 0, -1792, -896);
    } else if (cueTime <= 23) {
        ridePosition = g_kimotomaTruckRidePositions[cueTime - 10];
        AttachPlayerToKimotomaTruck(self, -ridePosition[0], -1792, ridePosition[1] - 896);
    }
    if ((g_frameCounter & 3) == 0) {
        KimotomaTruck_SpawnAnimatedSpriteAtSpot(self, 0, 192);
        KimotomaTruck_SpawnAnimatedSpriteAtSpot(self, 1, 192);
        KimotomaTruck_SpawnDustAtSpot(self, 2, 64);
        KimotomaTruck_SpawnDustAtSpot(self, 3, 64);
    }
    if (self->position.components.z.parts.units > 3072) {
        self->step = 6;
        ENTITY_RESET_PHASE(self);
    }
}
