#include "audio_state.h"
#include "effects_small.h"
#include "entity.h"
#include "entity_allocators.h"
#include "event_scene.h"
#include "fixed_point.h"
#include "flag_names.h"
#include "game_functions.h"
#include "game_globals.h"
#include "glydes_airship.h"
#include "machine_functions.h"
#include "models_misc.h"
#include "player_struct.h"
#include "player_views.h"
#include "random.h"
#include "save_data.h"
#include "scalar_types.h"
#include "sound_names.h"
#include "struct_copies.h"
#include "world_functions.h"
#include "world_units.h"

/* 0x800ECA18 */
void GlydesAirship_SpawnImpactAndShake(Actor *self, short *spot)
{
    Model *model;
    LongVector impactPoint;
    RotateVectorY(&impactPoint, self->rotation.heading, spot[0] * 16, spot[1] * 16, spot[2] * 16);
    model = CreateCommonModel();
    if (model != 0) {
        model->flags = 1;
        model->type = 7;
        model->subtype = 0;
        model->variant = 0x10;
        model->spawnFlags |= 2;
        model->position.components.x.value = self->position.components.x.value + impactPoint.x;
        model->position.components.y.value = self->position.components.y.value + impactPoint.y;
        model->position.components.z.value = self->position.components.z.value + impactPoint.z;
        model->spawn.values.spawnValue = 0x80;
        model->spawn.values.spawnValue2 = 0;
        StartCameraShake(CAMERA_SHAKE_FORCE, 1024, 32);
    }
    model = CreateStageModel();
    if (model != 0) {
        model->flags = 1;
        model->type = 3;
        model->variant = 0;
        model->spawnFlags |= 2;
        model->position.components.x.value = self->position.components.x.value + impactPoint.x;
        model->position.components.y.value = self->position.components.y.value + impactPoint.y;
        model->position.components.z.value = self->position.components.z.value + impactPoint.z;
        model->spawn.settings.spawnSetting = 0;
        model->spawn.settings.spawnSetting2 = 0;
        model->spawn.values.spawnValue2 = 0;
    }
}

/* 0x800ECB5C */
void GlydesAirship_NinoRoof_ExplodeAndSink(Actor *self)
{
    Model *model;
    unsigned int puffsLeft;
    unsigned int debrisLeft;
    short *spot;
    EventScene *scene = &g_eventScene;
    switch (scene->cueTime) {
        case 15:
            StartCameraShake(CAMERA_SHAKE_FORCE, 512, 32);
            PlaySound(SOUND_LARGE_EXPLOSION);
        case 18:
        case 21:
            spot = &g_glydesAirshipNinoRoofPuffSpots[0][0];
            puffsLeft = 2;
            do {
                model = CreateCommonModel();
                if (model != 0) {
                    model->flags = 1;
                    model->type = 7;
                    model->subtype = 0;
                    model->variant = 0x10;
                    model->spawnFlags |= 2;
                    model->position.components.x.value =
                        (uint32_t)self->position.components.x.value + spot[0] * 0x10000;
                    model->position.components.y.value =
                        (uint32_t)self->position.components.y.value + spot[1] * 0x10000;
                    model->position.components.z.value =
                        (uint32_t)self->position.components.z.value + spot[2] * 0x10000;
                    model->spawn.values.spawnValue = spot[3];
                    model->spawn.values.spawnValue2 = 0;
                }
                spot += 4;
            } while (puffsLeft-- > 0);
            spot = (short *)g_glydesAirshipNinoRoofDebrisLaunches;
            debrisLeft = 3;
            do {
                model = CreateStageModel();
                if (model != 0) {
                    model->flags = 1;
                    model->type = 0x26;
                    model->subtype = 0;
                    model->variant = 2;
                    model->spawnFlags |= 2;
                    model->position.components.x.value = self->position.components.x.value;
                    model->position.components.y.value = self->position.components.y.value;
                    model->position.components.z.value = self->position.components.z.value;
                    model->rotation.heading = spot[3];
                    *(AirshipDebrisLaunch *)&model->velocity = *(AirshipDebrisLaunch *)spot;
                    model->travelHeadingData.timer = 240;
                }
                model = CreateStageModel();
                if (model != 0) {
                    model->flags = 1;
                    model->type = 0x26;
                    model->subtype = 0;
                    model->variant = 1;
                    model->spawnFlags |= 2;
                    model->position.components.x.value = self->position.components.x.value;
                    model->position.components.y.value = self->position.components.y.value;
                    model->position.components.z.value = self->position.components.z.value;
                    model->rotation.heading = (uint16_t)self->step * 256 + spot[3];
                    *(AirshipDebrisLaunch *)&model->velocity = *(AirshipDebrisLaunch *)spot;
                }
                spot += 4;
            } while (debrisLeft-- > 0);
            self->step++;
            break;
        case 22:
            model = CreateStageModel();
            if (model != 0) {
                model->flags = 1;
                model->type = 3;
                model->subtype = 0;
                model->variant = 9;
                model->spawnFlags |= 2;
                FLYING_SMOKE_DATA(model)->owner = (EntityBody *)self;
                model->spawn.spawnSettings = 0;
            }
    }
    if (scene->cueTime > 22) {
        self->velocity.y += 16;
        if (self->velocity.y > 384) {
            self->velocity.y = 384;
        }
        self->position.components.y.value += self->velocity.y * 4096;
        if (self->position.components.y.parts.units > 16384) {
            self->position.components.y.parts.units = 16384;
        }
        self->rotation.pitch -= 6;
        if (self->rotation.pitch < -768) {
            self->rotation.pitch = -768;
        }
    }
}

int16_t g_glydesAirshipNinoRoofPuffSpots[3][4] = {
    /* 0 */ { 0, 0, 0, 480 },
    /* 1 */ { 384, -480, 0, 256 },
    /* 2 */ { -512, 384, 0, 192 },
};

AirshipDebrisLaunch g_glydesAirshipNinoRoofDebrisLaunches[4] = {
    { 0, -768, -256, 1024 },
    { 0, -1024, -64, 0 },
    { 0, -256, -512, 2048 },
    { 0, 0, -384, 0 },
};

/* 0x800EC9A8 */
void GlydesAirship_NinoRoof_TakeThreeHits(Actor *self)
{
    /* Dead code - this stack space is never used. */
    uint8_t unused[24];
    switch (g_eventSceneCueTime) {
        case 10:
            GlydesAirship_SpawnImpactAndShake(self, g_glydesAirshipNinoRoofImpactSpots);
            break;
        case 35:
            GlydesAirship_SpawnImpactAndShake(self, g_glydesAirshipNinoRoofSecondImpactSpot);
            break;
        case 70:
            GlydesAirship_SpawnImpactAndShake(self, g_glydesAirshipNinoRoofThirdImpactSpot);
            break;
    }
}
