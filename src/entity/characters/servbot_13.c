#include "audio_state.h"
#include "entity.h"
#include "event_scene.h"
#include "fixed_point.h"
#include "flag_names.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "scalar_types.h"
#include "scene_entity_functions.h"
#include "servbot.h"
#include "state_tables.h"

/* 0x800EB278 */
void Servbot_Init(Actor *self)
{
    int liveActors;
    Actor *actor;
    ServbotData *data = SERVBOT_DATA(self);
    ENTITY_START_STATE(self, 1);
    if (AttachEntityModelVariant(self, &self->variant) == 0) {
        RemoveActor(self);
        return;
    }
    self->previousAnimation = ANIMATION_NONE;
    self->animation = 0;
    *(uint32_t *)&self->velocity = 0;
    *(uint32_t *)&self->velocity.z = 0;
    self->airborne = 0;
    self->onEntity = 0;
    self->entityCollision = 0;
    self->touchedEntity = 0;
    self->collisionShape = &g_servbotCollisionShape;
    if ((self->spawn.settings.spawnSetting2 & 8) == 0) {
        self->extraCollisionShapes = g_servbotSmallExtraShapes;
    } else {
        self->extraCollisionShapes = g_servbotLargeExtraShapes;
    }
    if ((signed char)self->spawn.settings.spawnSetting4 != -1) {
        self->extraCollisionShapeCount = 1;
    } else {
        self->extraCollisionShapeCount = 0;
    }
    self->extraCollisionShapeCount |= 2;
    ZeroWordRange(&self->data, &self->data.words[7]);
    if ((signed char)self->spawn.settings.spawnSetting != (signed char)self->spawn.settings.spawnSetting3) {
        actor = g_actors;
        for (liveActors = g_actorLiveMask; liveActors != 0; liveActors <<= 1) {
            if (liveActors < 0 && actor->type == 0xb &&
                (signed char)actor->spawn.settings.spawnSetting == (signed char)self->spawn.settings.spawnSetting3) {
                data->lookTarget = actor->index;
                break;
            }
            actor++;
        }
    }
    ENTITY_START_STATE(self, 1);
    Servbot_ChooseInitialState(self);
}

/* JP 0x800F449C; US 0x800F4A1C */
CollisionShape g_servbotCollisionShape = {
    -32, 32, -160, 0, -32, 32,
};
