#include "geetz_flight_points.h"
#include "entity.h"
#include "event_scene.h"
#include "balfura_geetz_gatz_data.h"
#include "game_functions.h"
#include "angles.h"
#include "random.h"
#include "machine_functions.h"
#include "geetz_sulphur_update.h"
#include "entity_allocators.h"
void Geetz_SpawnPartSmoke();


/* 0x800ECF1C */
void Geetz_SulphurBottom_Variant1(Actor *self, struct EventScene *context)
{
    Model *puff;
    GeetzSulphurBottomData *data = GEETZ_SULPHUR_BOTTOM_DATA(self);
    switch (self->step) {
        case 0:
            if (++data->frameCount > 40) {
                if (++data->flightPoint == 5) {
                    self->step++;
                }
                self->position.components.x.parts.units = g_geetzFlightPoints[self->variant][data->flightPoint].x;
                self->position.components.y.parts.units = g_geetzFlightPoints[self->variant][data->flightPoint].y;
                self->position.components.z.parts.units = g_geetzFlightPoints[self->variant][data->flightPoint].z;
                *(FlightRotation *)&self->rotation = g_geetzFlightPoints[self->variant][data->flightPoint].rot;
                data->frameCount = 0;
            }
            MoveEntityByRotation((struct EntityBody *)self, 0, 0, -8192);
            if (data->frameCount > 3 && data->frameCount < 6) {
                puff = CreateCommonModel();
                if (puff != 0) {
                    puff->flags = 1;
                    puff->type = 7;
                    puff->variant = 0x10;
                    puff->position.components.x.parts.units =
                        (NEXT_RANDOM2() & 0x1ff) + self->position.components.x.parts.units;
                    puff->position.components.y.parts.units =
                        (NEXT_RANDOM2() & 0x7f) + self->position.components.y.parts.units;
                    puff->position.components.z.parts.units =
                        (NEXT_RANDOM2() & 0x1ff) + self->position.components.z.parts.units;
                    puff->spawn.values.spawnValue = (NEXT_RANDOM2() & 3) * 16 + 128;
                    puff->spawn.values.spawnValue2 = 0;
                }
            }
            break;
        case 1:
            MoveEntityByRotation((struct EntityBody *)self, 0, 0, -8192);
            if (++data->frameCount > 1) {
                self->animation = 18;
                self->rotation.pitch = 0;
                self->rotation.heading = ANGLE_270;
                self->rotation.roll = 0;
                self->step++;
                return;
            }
            break;
        case 2:
            self->position.components.x.parts.units += 8;
            self->position.components.y.parts.units += 8;
            if (++data->frameCount > 8) {
                self->step++;
                data->frameCount = 0;
                return;
            }
            break;
    }
}

/* 0x800ECB2C */
void Geetz_MoveAlongWaypoints(Actor *self, EventScene *scene)
{
    GeetzSulphurBottomData *data = GEETZ_SULPHUR_BOTTOM_DATA(self);
    Model *puff;
    switch (scene->cue) {
        case 1:
            switch (self->step) {
                case 0:
                    if (++data->frameCount > 40) {
                        if (++data->flightPoint == 5) {
                            self->step++;
                        }
                        self->position.components.x.parts.units =
                            g_geetzFlightPoints[self->variant][data->flightPoint].x;
                        self->position.components.y.parts.units =
                            g_geetzFlightPoints[self->variant][data->flightPoint].y;
                        self->position.components.z.parts.units =
                            g_geetzFlightPoints[self->variant][data->flightPoint].z;
                        *(FlightRotation *)&self->rotation = g_geetzFlightPoints[self->variant][data->flightPoint].rot;
                        data->frameCount = 0;
                    }
                    MoveEntityByRotation((struct EntityBody *)self, 0, 0, -8192);
                    if (data->frameCount > 3 && data->frameCount < 6) {
                        puff = CreateCommonModel();
                        if (puff != 0) {
                            puff->flags = 1;
                            puff->type = 7;
                            puff->variant = 0x10;
                            puff->position.components.x.parts.units =
                                (NEXT_RANDOM2() & 0x1ff) + self->position.components.x.parts.units;
                            puff->position.components.y.parts.units =
                                (NEXT_RANDOM2() & 0x7f) + self->position.components.y.parts.units;
                            puff->position.components.z.parts.units =
                                (NEXT_RANDOM2() & 0x1ff) + self->position.components.z.parts.units;
                            puff->spawn.values.spawnValue = (NEXT_RANDOM2() & 3) * 16 + 128;
                            puff->spawn.values.spawnValue2 = 0;
                        }
                    }
                    break;
                case 1:
                    MoveEntityByRotation((struct EntityBody *)self, 0, 0, -8192);
                    if (++data->frameCount > 1) {
                        self->animation = 17;
                        self->rotation.pitch = 0;
                        self->rotation.roll = 0;
                        data->frameCount = 0;
                        self->step++;
                        return;
                    }
                    break;
                case 2:
                    self->position.components.x.parts.units -= 8;
                    self->position.components.y.parts.units -= 8;
                    if (++data->frameCount > 8) {
                        self->step++;
                        data->frameCount = 0;
                        return;
                    }
                    break;
            }
            break;
        case 5:
            switch (self->phase) {
                case 0:
                    if (scene->cueTime == 1) {
                        self->animation = 19;
                        Geetz_SpawnPartSmoke((EntityBody *)self, 0);
                        Geetz_SpawnPartSmoke((EntityBody *)self, 4);
                        Geetz_SpawnPartSmoke((EntityBody *)self, 7);
                        Geetz_SpawnPartSmoke((EntityBody *)self, 9);
                        Geetz_SpawnPartSmoke((EntityBody *)self, 13);
                        self->spawn.settings.spawnSetting = 1;
                        self->tint = ENTITY_TINT_HALF;
                        self->phase = 1;
                        return;
                    }
                    break;
                case 1:
                    MovePositionAtHeading(&self->position.coordinates, self->rotation.heading, 0, self->velocity.y,
                                          1024);
                    self->velocity.y += 64;
                    if (++data->frameCount > 60) {
                        self->phase = 2;
                        return;
                    }
                    break;
                case 2:
                    break;
            }
            break;
    }
}
