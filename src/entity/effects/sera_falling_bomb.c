#include "angles.h"
#include "callbacks_entity.h"
#include "common_unit_work.h"
#include "effect_functions.h"
#include "effects_small.h"
#include "entity.h"
#include "entity_views.h"
#include "event_scene.h"
#include "fixed_point.h"
#include "flag_names.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "game_records.h"
#include "geetz_wingtip_trail_work.h"
#include "hit_record.h"
#include "main_resource_sound_dispatch.h"
#include "player.h"
#include "player_record.h"
#include "player_struct.h"
#include "scalar_types.h"
#include "small_actors.h"
#include "state_tables.h"
#include "sukaritt.h"
#include "zimmerman_glyde_gun.h"
#include "sound_names.h"
#include "entity_allocators.h"
#include "entity_animation_functions.h"
#include "entity_model_parts.h"
#include "model_part_transform_views.h"
#include "position_math_functions.h"

/* 0x800EBFE8 */
void SeraFallingBomb_Fall(Actor *self, SeraFallingBombData *data)
{
    EntityPosition *position;
    HitRecord *hitResult;
    struct {
        short to[4];
        short from[4];
    } points;
    position = &self->position.coordinates;
    self->previousPosition = *position;
    MovePositionByRotation(position, &self->rotation, 0, 0, -self->velocity.z);
    if (self->position.components.y.parts.units > -1792 && data->frameCount == 0) {
        PlaySoundAt(SOUND_SERA_FALLING_BOMB, position);
        data->frameCount++;
    }
    points.to[0] = self->position.components.x.parts.units;
    points.to[1] = self->position.components.y.parts.units;
    points.to[2] = self->position.components.z.parts.units;
    points.from[0] = self->previousPosition.x.parts.units;
    points.from[1] = self->previousPosition.y.parts.units;
    points.from[2] = self->previousPosition.z.parts.units;
    hitResult = &data->hit;
    hitResult->flags = 0;
    data->hit.x = self->previousPosition.x.parts.units;
    data->hit.z = self->previousPosition.z.parts.units;
    AddHitCapsule(points.to, 80, points.from, 80, hitResult, (uint32_t)self->index << 24 | 0x601000,
                  g_entityStats[(uint32_t)data->owner->type]->hitRadiusData.hitRadius | HIT_ATTACK);
    self->airborne = 1;
    self->onEntity = 0;
    self->groundEntity = 0;
    if (self->position.components.y.parts.units > -256) {
        self->step = 0;
        self->subPhase = 0;
        self->state++;
        return;
    }
    if (data->owner->life < 0) {
        self->subPhase = 0;
        RemoveActor(self);
    }
}

/* 0x800EC1A0 */
void SeraFallingBomb_Explode(Actor *self, SeraFallingBombData *data)
{
    Unit *effectUnit;
    Model *model;
    uint32_t fade;
    switch (self->step) {
        case 0:
            model = CreateCommonModel();
            if (model != 0) {
                model->flags = 1;
                model->type = 7;
                model->variant = 1;
                model->spawnFlags |= 2;
                model->position.components.x.value = self->position.components.x.value;
                model->position.components.y.value = 0;
                model->position.components.z.value = self->position.components.z.value;
                model->spawn.values.spawnValue = 384;
                model->spawn.values.spawnValue2 =
                    (uint16_t)(g_entityStats[(uint32_t)data->owner->type]->hitRadiusData.hitRadius >> 2);
            }
            effectUnit = CreateStageUnit();
            if (effectUnit != 0) {
                effectUnit->flags = 1;
                effectUnit->type = 0x24;
                effectUnit->variant = 4;
                effectUnit->spawnFlags |= 6;
                effectUnit->position.x = self->position.components.x.parts.units;
                effectUnit->position.y = 0;
                effectUnit->position.z = self->position.components.z.parts.units;
                effectUnit->extra.size = 640;
                effectUnit->spawn.settings.spawnSetting = 0xf;
                effectUnit->spawn.settings.spawnSetting2 = 1;
                effectUnit->spawn.settings.spawnSetting3 = 0x1f;
                effectUnit->spawn.settings.spawnSetting4 = 0x60;
            }
            self->flags &= ~ENTITY_VISIBLE;
            data->fadeLeft = 6;
            self->step++;
            break;
        case 1:
            break;
        default:
            return;
    }
    fade = data->fadeLeft;
    EmitTexturedScreenPrimitive((fade << 4) | 0x22000000 | (fade << 12) | (fade << 20));
    data->fadeLeft--;
    if (data->fadeLeft == 0) {
        RemoveActor(self);
    }
}

/* 0x800EBDF4 */
void UpdateSeraFallingBomb(Actor *self)
{
    g_seraFallingBombStates[(uint32_t)self->state](self, SERA_FALLING_BOMB_DATA(self));
    if ((self->flags & ENTITY_ACTIVE) != 0) {
        if (self->animation != self->previousAnimation) {
            SetPrimaryAnimationFrameAndUpdate(self, (uint32_t)self->animation, (int)(signed char)self->animationPose);
            return;
        }
        StepPrimaryAnimation(self);
    }
}

/* 0x800EBE7C */
void SeraFallingBomb_Init(Actor *self, SeraFallingBombData *data)
{
    /* Dead code - this stack space is never used. */
    uint8_t unused[16];
    Unit *unit;
    PartPosition *modelPartPosition;
    uint8_t scale[4];
    if (AttachEntityModelDefault(self) == 0) {
        RemoveActor(self);
    }
    data->owner = self->spawn.owner;
    unit = CreateStageUnit();
    if (unit != 0) {
        unit->flags = 1;
        unit->type = 0x24;
        unit->variant = 3;
        unit->spawnFlags |= 6;
        unit->position.x = self->position.components.x.parts.units;
        unit->position.y = 0;
        unit->position.z = self->position.components.z.parts.units;
        unit->spawn.owner = (EntityBody *)self;
    } else {
        RemoveActor(self);
    }
    *(WorldPoint *)&self->previousPosition = *(WorldPoint *)&self->position;
    self->rotation.pitch = ANGLE_90;
    self->velocity.z = 3072;
    self->rotation.heading = 0;
    self->rotation.roll = 0;
    self->velocity.x = 0;
    self->velocity.y = 0;
    self->scale.x = 1024;
    self->scale.y = 1024;
    self->scale.z = 1024;
    self->animation = 0;
    self->previousAnimation = ANIMATION_NONE;
    self->animationPose = 0;
    self->entityCollision = 0;
    data->hit.flags = 0;
    data->fadeLeft = 0;
    data->_02 = 0;
    data->frameCount = 0;
    UpdateMotionVectorState(self);
    scale[2] = 112;
    scale[1] = 112;
    scale[0] = 112;
    SetModelPartScale(self, 1, (uint32_t *)scale);
    modelPartPosition = GetModelPartPosition(self, 1);
    modelPartPosition->blend = ENTITY_TINT_HALF;
    SetModelPartTransparency(self, 1, 1, 1);
    self->state++;
    self->subPhase++;
}
