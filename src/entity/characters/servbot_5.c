#include "angles.h"
#include "callbacks_entity.h"
#include "common_unit_work.h"
#include "effects_small.h"
#include "entity.h"
#include "event_scene.h"
#include "fixed_point.h"
#include "flag_names.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "jagd_krabbe.h"
#include "player.h"
#include "player_struct.h"
#include "random.h"
#include "scalar_types.h"
#include "servbot.h"
#include "servbot_ending.h"
#include "state_tables.h"

/* 0x800E849C */
void Servbot_Ending_Init(Actor *self, void *context)
{
    uint8_t firstStep;
    ServbotSceneTrackData *data = SERVBOT_SCENE_TRACK_DATA(self);
    if (AttachEntityModelDefault(self) == 0) {
        RemoveActor(self);
        return;
    }
    firstStep = self->spawn.settings.spawnSetting;
    self->flags |= (ENTITY_VISIBLE | ENTITY_DRAWN_OFF_SCREEN);
    self->animation = 0;
    self->previousAnimation = ANIMATION_NONE;
    self->collisionShape = &g_servbotEndingCollisionShape;
    self->extraCollisionShapes = 0;
    self->extraCollisionShapeCount = 0;
    *(uint32_t *)&self->velocity = 0;
    *(uint32_t *)&self->velocity.z = 0;
    self->rotation.roll = 0;
    self->rotation.pitch = 0;
    self->airborne = 0;
    self->onEntity = 0;
    self->groundEntity = 0;
    self->entityCollision = 0;
    self->state = 1;
    self->step = firstStep;
    self->phase = 0;
    self->subPhase = 0;
    data->cue = 0;
    InitializeDualMotionTrack(data, g_servbotEndingEyeAnimations, 0);
    SetEyeAnimation(data, 0, 0);
    Servbot_Ending_RunStep(self, context);
}
