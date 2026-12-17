#include "callbacks_entity.h"
#include "common_unit_work.h"
#include "entity.h"
#include "event_scene.h"
#include "fixed_point.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "geetz_wingtip_trail_work.h"
#include "jagd_krabbe.h"
#include "player_record.h"
#include "scalar_types.h"
#include "state_tables.h"

typedef void (*AttackCallback3)(uint8_t *, uint8_t *, void *);

/* 0x800ED134 */
void UpdateBarrellPhoto(Model *self)
{
    uint8_t *data;
    uint8_t *variant;
    int value;
    data = self->data.bytes;
    if (self->state == 0) {
        variant = &self->variant;
        if (AttachEntityModelVariant(self, variant) == 0) {
            RemoveModel(self);
            return;
        }
        ZeroWordRange(data, &self->data.words[3]);
        self->collisionShape = &g_barrellPhotoCollisionShape;
        value = self->variant;
        self->airborne = 0;
        self->rotation.roll = 0;
        self->rotation.pitch = 0;
        self->velocity.z = 0;
        self->velocity.y = 0;
        self->velocity.x = 0;
        if (value == 1)
            self->rotation.pitch = self->spawn.values.spawnValue2;
        ENTITY_START_STATE(self, 1);
    }
    ((AttackCallback3 *)g_barrellPhotoStates)[*(signed char *)&self->spawn.settings.spawnSetting]((uint8_t *)self, data,
                                                                                                  &g_eventScene);
}

/* 0x800ED204 */
void BarrellPhoto_PlaceAndScaleOnCues(Model *self, void *data, EventScene *scene)
{
    switch (scene->actorTimeData.actor.actorCue) {
        case 0:
        case 1:
        case 2:
        case 3:
        case 4:
        case 5:
        case 6:
        case 8:
        case 9:
        case 10:
        case 11:
        case 12:
            break;
        case 7:
            if (scene->actorTimeData.actor.actorTime == 0) {
                self->position.components.x.parts.units = 23;
                self->position.components.y.parts.units = -81;
                self->position.components.z.parts.units = 394;
                self->rotation.pitch = 3520;
                self->rotation.heading = 3872;
            }
            break;
        case 13:
            self->scale.x = 1024;
            self->scale.y = 1024;
            self->scale.z = 1024;
            return;
    }
}
