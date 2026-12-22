#include "callbacks_entity.h"
#include "entity.h"
#include "event_scene.h"
#include "fixed_point.h"
#include "flag_names.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "geetz_wingtip_trail_work.h"
#include "jagd_krabbe.h"
#include "rising_pillar_states.h"
#include "scalar_types.h"
#include "state_tables.h"

/* 0x800FC72C */
void RisingPillar_SlideOnCue(Model *self, void *data, EventScene *scene)
{
    if (scene->actorTimeData.actor.actorCue == 4 && scene->actorTimeData.actor.actorTime == 5) {
        self->velocity.x = 18;
    }
    if (self->position.components.x.parts.units < 0) {
        self->position.components.x.parts.units += self->velocity.x;
        return;
    }
    self->position.components.x.parts.units = 0;
    self->velocity.x = 0;
}

/* 0x800FC590 */
void RisingPillar_RiseOnCue(Model *self, void *data, EventScene *scene)
{
    switch (scene->actorTimeData.actor.actorCue) {
        case 1:
            switch (scene->actorTimeData.actor.actorTime) {
                case 64:
                    StartCameraShake(CAMERA_SHAKE_FORCE, 6144, 640);
                    StartVibration(0x501, 0x1080aff);
                    break;
                case 70:
                    self->velocity.y = 8;
                    break;
                case 73:
                    StartCameraShake(CAMERA_SHAKE_FORCE, 128, 0);
                    StartVibration(0, 0x1000050);
                    break;
            }
            break;
    }
    if (self->velocity.y != 0) {
        if (self->position.components.y.parts.units > -896) {
            self->position.components.y.parts.units -= self->velocity.y;
            return;
        }
        self->position.components.y.parts.units = -896;
        self->velocity.y = 0;
        StartCameraShake(CAMERA_SHAKE_FORCE, 6144, 640);
        StartVibration(0x501, 0x1080aff);
    }
}

/* 0x800FC698 */
void RisingPillar_SlideAndShakeOnCue(Model *self, void *data, EventScene *scene)
{
    if (scene->actorTimeData.actor.actorCue == 4 && scene->actorTimeData.actor.actorTime == 5) {
        self->velocity.x = -18;
    }
    if (self->velocity.x) {
        if (self->position.components.x.parts.units > 512) {
            self->position.components.x.parts.units += self->velocity.x;
            return;
        }
        self->position.components.x.parts.units = 512;
        self->velocity.x = 0;
        StartCameraShake(CAMERA_SHAKE_FORCE, 3072, 256);
        StartVibration(0x501, 0x1000ac0);
    }
}

/* 0x800FC4D4 */
void UpdateRisingPillar(Model *self)
{
    void *data = &self->data;
    if (!self->state) {
        if (!AttachEntityModelVariant(self, &self->variant)) {
            RemoveModel(self);
            return;
        }
        ZeroWordRange(data, &self->data.words[3]);
        self->collisionShape = &g_risingPillarCollisionShape;
        self->airborne = 0;
        self->rotation.roll = 0;
        self->rotation.pitch = 0;
        self->velocity.z = 0;
        self->velocity.y = 0;
        self->velocity.x = 0;
        ENTITY_START_STATE(self, 1);
    }
    g_risingPillarVariants[self->variant](self, data, (EventScene *)&g_eventSceneFlags);
}
