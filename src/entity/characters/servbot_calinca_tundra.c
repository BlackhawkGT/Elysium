#include "callbacks_entity.h"
#include "character_functions.h"
#include "entity.h"
#include "entity_views.h"
#include "fixed_point.h"
#include "flag_names.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "player.h"
#include "player_views.h"
#include "random.h"
#include "save_state_views.h"
#include "scalar_types.h"
#include "scene_entity_functions.h"
#include "servbot.h"
#include "weapon_functions.h"
#include "world_functions.h"

/* 0x800EBD4C */
void Servbot_CalincaTundra_Init(Actor *self)
{
    ServbotTundraData *data = SERVBOT_TUNDRA_DATA(self);
    int look;
    int variant;
    if (AttachEntityModelDefault(self) == 0) {
        RemoveActor(self);
        return;
    }
    variant = self->variant;
    self->flags |= ENTITY_VISIBLE;
    self->engineFlags |= ENGINE_KEEP_ON_AREA_CHANGE;
    self->animation = 24;
    self->previousAnimation = ANIMATION_NONE;
    self->collisionShape = &g_servbotCalincaTundraCollisionShape;
    self->extraCollisionShapes = 0;
    *(uint32_t *)&self->velocity = 0;
    self->extraCollisionShapeCount = 2;
    *(uint32_t *)&self->velocity.z = 0;
    self->rotation.roll = 0;
    self->rotation.pitch = 0;
    self->velocity.y = 0;
    self->acceleration.y = 64;
    self->acceleration.z = 16;
    self->state = 1;
    self->phase = 0;
    if (variant != 0) {
        self->airborne = 1;
        self->velocity.y = -512;
        self->velocity.z = -256;
        self->acceleration.y = 64;
        self->animation = 16;
    }
    data->leaveTimer = 60;
    data->soundDelay = 45;
    data->soundPlayed = 0;
    look = NEXT_RANDOM2() & 0xf;
    data->look = look;
    SetEyesFrame(self, g_servbotEyeFrames[look]);
    Servbot_BounceThenDisappear(self);
}

/* 0x800EC4D8 */
void Servbot_CalincaTundra_Variant1_Init(Actor *self)
{
    ServbotPerchedData *data = SERVBOT_PERCHED_DATA(self);
    if (AttachEntityModelDefault(self) == 0) {
        RemoveActor(self);
        return;
    }
    self->previousAnimation = ANIMATION_NONE;
    *(uint32_t *)&self->velocity.z = 0;
    self->collisionShape = &g_servbotCalincaTundraVariant1CollisionShape;
    self->extraCollisionShapeCount = 2;
    self->extraCollisionShapes = 0;
    *(uint32_t *)&self->velocity = 0;
    self->rotation.roll = 0;
    self->rotation.pitch = 0;
    self->velocity.y = 0;
    self->velocity.z = -48;
    self->acceleration.y = 64;
    self->flags |= ENTITY_VISIBLE;
    self->animation = 1;
    self->acceleration.z = 16;
    self->state = 1;
    self->airborne = 1;
    self->step = 0;
    self->phase = 0;
    self->engineFlags |= ENGINE_KEEP_ON_AREA_CHANGE;
    self->previousPosition = self->position.coordinates;
    data->leaveTimer = 60;
    data->timer = self->pitchSpeed;
    self->pitchSpeed = 50;
    data->perchZ = 0;
    data->perchY = 0;
    data->perchX = 0;
    data->status = 0;
    data->hit.flags = 0;
    Servbot_CalincaTundra_Variant1_RunStep(self);
}
