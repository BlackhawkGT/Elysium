#include "after_forbidden_props_functions.h"
#include "after_forbidden_props_states.h"
#include "angles.h"
#include "audio_state.h"
#include "barrell_scene.h"
#include "callbacks.h"
#include "callbacks_entity.h"
#include "common_unit_work.h"
#include "damaged_ship_smoke_work.h"
#include "dialogue_event.h"
#include "drache_ships.h"
#include "effects_small.h"
#include "entity.h"
#include "entity_allocators.h"
#include "event_scene.h"
#include "fixed_point.h"
#include "flag_names.h"
#include "frame_counter.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "geetz_wingtip_trail_work.h"
#include "hit_record.h"
#include "jagd_krabbe.h"
#include "map_piece.h"
#include "menu_data.h"
#include "model_animation.h"
#include "model_state_views.h"
#include "models_props.h"
#include "player.h"
#include "player_record.h"
#include "player_views.h"
#include "ruminoa_shop_props.h"
#include "scalar_types.h"
#include "scene_data.h"
#include "scene_entity_functions.h"
#include "shop_menu.h"
#include "stage_data.h"
#include "stage_prop_functions.h"
#include "state_tables.h"
#include "struct_copies.h"
#include "townsperson.h"
#include "weapon_functions.h"
#include "world_functions.h"

/* 0x800E8C2C */
void StartDialogueWhenExamined(Model *self, uint16_t message)
{
    int examined;
    if (self->phase == 0) {
        examined = IsPlayerExaminingEntity(self);
        if (examined != 0 && g_dialogueEvent.active == 0) {
            BeginDialogueWithEntity((EntityBody *)self, 0x12, 0, message & 0xff);
            self->phase++;
            return;
        }
    } else if (g_dialogueEvent.active == 0) {
        self->phase = 0;
    }
}

/* 0x800ED344 */
void AfterForbiddenIslandProps_SpinDown(Model *self)
{
    short bob;
    if (g_eventSceneFrame == 0) {
        self->turnSpeed = 144;
    }
    if (g_eventSceneFrame >= 120) {
        self->turnSpeed -= 3;
        if (self->turnSpeed < 0) {
            self->turnSpeed = 0;
        }
    }
    self->rotation.heading += self->turnSpeed >> 4;
    bob = g_sinTable64[g_frameCounter & 0x3f];
    self->position.components.y.value = bob << 9;
    self->position.components.y.value += (short)g_afterForbiddenIslandPropsData->hit.x << 16;
}

/* 0x800ED2F0 */
void AfterForbiddenIslandProps_SpinAndBob(Model *self)
{
    short bob;
    self->rotation.heading += 10;
    bob = g_sinTable64[g_frameCounter & 0x3f];
    self->position.components.y.value = bob << 9;
    self->position.components.y.value += (short)g_afterForbiddenIslandPropsData->hit.x << 16;
}

/* 0x800ED4FC */
void AfterForbiddenIslandProps_SpinAndHover(Model *self)
{
    if (g_eventSceneFrame == 0) {
        self->turnSpeed = -3840;
    }
    self->rotation.heading += self->turnSpeed >> 4;
    self->position.components.y.value = g_sinTable64[g_frameCounter & 0x3f] << 9;
    SpawnTravelingPulseGlow(self);
}

/* 0x800ED3F0 */
void AfterForbiddenIslandProps_SpinUp(Model *self)
{
    int bob;
    switch (g_eventSceneFrame) {
        case 0:
            self->turnSpeed = 0;
            break;
        case 120:
            AfterForbiddenIslandProps_SpawnSparkles(self);
            break;
    }
    if (g_eventSceneFrame >= 60) {
        self->turnSpeed -= 64;
        if (self->turnSpeed < -3840) {
            self->turnSpeed = -3840;
        }
        if ((g_frameCounter & 1) == 0) {
            SpawnTravelingPulseGlow(self);
        }
    }
    self->rotation.heading += self->turnSpeed >> 4;
    bob = g_sinTable64[g_frameCounter & 0x3f] << 9;
    self->position.components.y.value = bob;
    self->position.components.y.value = bob + ((short)g_afterForbiddenIslandPropsData->hit.x << 16);
}

/* 0x800ED158 */
void UpdateAfterForbiddenIslandProps(Model *self)
{
    g_afterForbiddenIslandPropsData = PROP_DATA(self);
    self->previousPosition = self->position.coordinates;
    SAVE_PREVIOUS_FACING(self);
    self->wasAirborne = self->airborne;
    self->wasOnEntity = self->onEntity;
    g_afterForbiddenIslandPropsStates[self->state](self);
}

/* 0x800ED1E8 */
void AfterForbiddenIslandProps_Init(Model *self)
{
    uint16_t homeHeight;
    PropData *data;
    int attached;
    attached = AttachEntityModelDefault(self);
    if (attached == 0) {
        RemoveModel(self);
        return;
    }
    self->flags |= ENTITY_VISIBLE;
    ZeroWordRange(&self->data, &self->data.words[3]);
    data = g_afterForbiddenIslandPropsData;
    homeHeight = self->position.components.y.parts.units;
    self->velocity.z = 0;
    self->velocity.y = 0;
    self->velocity.x = 0;
    self->acceleration.z = 0;
    self->acceleration.y = 0;
    self->acceleration.x = 0;
    self->turnSpeed = 0;
    self->pitchSpeed = 0;
    self->turnAcceleration = 0;
    self->pitchAcceleration = 0;
    data->hit.x = homeHeight;
    AfterForbiddenIslandProps_RunVariantSceneStep(self);
    ENTITY_START_STATE(self, 1);
}

/* 0x800ED280 */
void AfterForbiddenIslandProps_RunVariantSceneStep(Model *self)
{
    g_afterForbiddenIslandPropsVariantSteps[self->variant][g_eventSceneStep](self);
}

/* 0x800ED634 */
void AfterForbiddenIslandProps_SpawnSparkles(Model *self)
{
    Unit *effect;
    effect = CreateStageUnit();
    if (effect != 0) {
        effect->flags = 1;
        effect->type = 0x19;
        effect->spawnFlags |= SPAWN_LATE_UPDATE;
        effect->subtype = 2;
        effect->spawn.spawnerPosition = &self->position.coordinates;
        effect->position.x = 0;
        effect->position.y = -448;
        effect->position.z = 0;
        *(uint32_t *)g_afterForbiddenIslandPropsData = (uint32_t)(uintptr_t)effect;
    }
}

/* 0x800ED810 */
void AfterForbiddenIslandProps_Remove(Model *self)
{
    RemoveModel(self);
}
