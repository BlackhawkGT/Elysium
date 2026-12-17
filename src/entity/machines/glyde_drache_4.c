#include "ps1_libc.h"
#include "angles.h"
#include "drache_ships.h"
#include "effects_small.h"
#include "entity.h"
#include "event_scene.h"
#include "game_functions.h"
#include "game_globals.h"
#include "gameplay_state.h"
#include "geetz_wingtip_trail_work.h"
#include "machine_functions.h"
#include "player_struct.h"
#include "player_views.h"
#include "random.h"
#include "scalar_types.h"
#include "struct_copies.h"
#include "world_functions.h"
#include "world_units.h"
#include "stage_shared_values.h"

/* 0x800EFCBC */
void GlydeDrache_NinoRoof_CircleAndDropBirdbots(Model *self)
{
    GlydeDracheData *data = GLYDE_DRACHE_DATA(self);
    EntityPosition center;
    EntityPosition behind;
    ResidualVector behindStep;
    short centerHeading;
    int heading;
    int quarterHeading;
    int delta;
    uint32_t freeSpots;
    int spot;
    if ((signed char)self->spawn.settings.spawnSetting == 2) {
        self->step = 4;
        ENTITY_RESET_PHASE(self);
        GlydeDrache_NinoRoof_LeaveArea(self);
        return;
    }
    center.x.value = 0;
    center.z.value = 0;
    centerHeading = GetHeadingTo(&center, &self->position.coordinates);
    switch (self->phase) {
        case 0:
            data->status = 0;
            *(short *)&self->turnAcceleration = self->targetZData.orbitAngle > 0 ? -96 : 96;
            self->travelHeadingData.distance = (GetDistanceXZ(&self->position.coordinates, &center) + 2048) >> 1;
            ENTITY_START_PHASE(self, 1);
        case 1:
            if (abs(self->targetZData.orbitAngle) > 0x2000) {
                self->targetZData.orbitAngle += self->turnAcceleration;
            }
            if (GetDistanceXZ(&self->position.coordinates, &center) < self->travelHeadingData.distance) {
                ENTITY_START_PHASE(self, 2);
            }
            break;
        case 2:
            self->targetZData.orbitAngle -= self->turnAcceleration;
            if (abs(self->targetZData.orbitAngle) >= 0x4000) {
                self->targetZData.orbitAngle = self->targetZData.orbitAngle > 0 ? 0x4000 : -0x4000;
                data->waitTimerData.turning.turnLimit = 0;
                behindStep = MakeHeadingVectorXZ((short)(self->rotation.heading + ANGLE_180), 144);
                behind = self->position.coordinates;
                behind.x.value = (uint32_t)behind.x.value + (short)behindStep.x * 0x10000;
                behind.z.value = (uint32_t)behind.z.value + (short)behindStep.z * 0x10000;
                self->travelHeadingData.targetHeading = GetHeadingTo(&center, &behind);
                ENTITY_START_PHASE(self, 3);
            }
            break;
        case 3:
            behindStep = MakeHeadingVectorXZ((short)(self->rotation.heading + ANGLE_180), 144);
            behind = self->position.coordinates;
            behind.x.value = (uint32_t)behind.x.value + (short)behindStep.x * 0x10000;
            behind.z.value = (uint32_t)behind.z.value + (short)behindStep.z * 0x10000;
            heading = GetHeadingTo(&center, &behind);
            quarterHeading = (heading + ANGLE_45) & 0xc00;
            delta = ShortestAngleDelta12(heading, quarterHeading);
            if ((delta == 0 ||
                 (delta ^ ShortestAngleDelta12(self->travelHeadingData.targetHeading, quarterHeading)) < 0) &&
                data->waitTimerData.turning.countdown == 0) {
                spot = 1;
                for (freeSpots = g_stageSharedValues.ninoRoof.birdbotSpots; freeSpots != 0; freeSpots >>= 1, spot++) {
                    if (freeSpots & 1) {
                        break;
                    }
                }
                if (freeSpots != 0) {
                    if (GlydeDrache_SpawnBirdbot(self, 0, quarterHeading, spot) != 0) {
                        g_stageSharedValues.ninoRoof.birdbotsDropped++;
                    }
                    NEXT_RANDOM2();
                    data->waitTimerData.turning.countdown = g_glydeDracheDropDelays[g_randomSeed & 0xf];
                } else {
                    self->spawn.settings.spawnSetting = 0;
                    ENTITY_START_PHASE(self, 4);
                }
            }
            self->travelHeadingData.targetHeading = heading;
            GlydeDrache_KeepRangeFromTarget(self, data, &center);
            break;
        case 4:
            if ((signed char)self->spawn.settings.spawnSetting != 0) {
                behindStep = MakeHeadingVectorXZ((short)(self->rotation.heading + ANGLE_180), 144);
                behind = self->position.coordinates;
                behind.x.value = (uint32_t)behind.x.value + (short)behindStep.x * 0x10000;
                behind.z.value = (uint32_t)behind.z.value + (short)behindStep.z * 0x10000;
                self->travelHeadingData.targetHeading = GetHeadingTo(&center, &behind);
                ENTITY_START_PHASE(self, 3);
            }
            GlydeDrache_KeepRangeFromTarget(self, data, &center);
            break;
    }
    self->rotation.heading =
        (signed char)data->waitTimerData.turning.turnLimit + (centerHeading + (self->targetZData.orbitAngle >> 4));
    MoveEntityLocal((struct EntityBody *)self, 0, 0, -1024);
}

uint8_t g_glydeDracheDropDelays[16] = { 8, 8, 8, 30, 8, 30, 8, 30, 30, 8, 30, 8, 30, 8, 8, 8 };
