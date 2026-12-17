#include "frame_counter.h"
#include "angles.h"
#include "audio_state.h"
#include "callbacks.h"
#include "callbacks_entity.h"
#include "common_unit_work.h"
#include "damaged_ship_smoke_work.h"
#include "dialogue_event.h"
#include "drache_ships.h"
#include "effects_small.h"
#include "entity.h"
#include "event_scene.h"
#include "fixed_point.h"
#include "flag_names.h"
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
#include "player_record.h"
#include "player_views.h"
#include "scalar_types.h"
#include "scene_data.h"
#include "scene_entity_functions.h"
#include "shop_menu.h"
#include "stage_data.h"
#include "state_tables.h"
#include "struct_copies.h"
#include "townsperson.h"
#include "weapon_functions.h"
#include "world_functions.h"
#include "after_forbidden_props_functions.h"
#include "stage_prop_functions.h"
#include "ruminoa_shop_props.h"
#include "entity_allocators.h"

/* 0x800E907C */
void RuminoaShopProps_RunVariant(Model *self)
{
    self->previousPosition = self->position.coordinates;
    SAVE_PREVIOUS_FACING(self);
    self->tint = ENTITY_TINT_NORMAL;
    switch (self->variant) {
        case 0:
            self->rotation.heading += 16;
            if (self->rotation.heading >= ANGLE_180) {
                self->rotation.heading -= ANGLE_360;
            }
            break;
        case 1:
            if (self->velocity.x > 0) {
                if (self->position.components.z.parts.units > 272) {
                    self->velocity.x = -8;
                }
            } else {
                if (self->position.components.z.parts.units < -272) {
                    self->velocity.x = 8;
                }
            }
            MoveEntityLocal((struct EntityBody *)self, self->velocity.x, 0, 0);
            self->travelHeadingData.wavePhase++;
            if (self->travelHeadingData.wavePhase >= 256) {
                self->travelHeadingData.wavePhase = 0;
            }
            self->position.components.y.value += rcossin_tbl[(self->travelHeadingData.wavePhase * 0x20) & 0x1fe0] * 8;
            break;
    }
    QueueCollisionProbe(self, 1, -1, 0);
}

/* 0x800F5B10 */
int DefensePlatformBProps_WaitForInteraction(Model *self)
{
    switch ((signed char)self->spawn.settings.spawnSetting2) {
        case 0:
            if (TryPlayerInteractWithModel(self) == 1) {
                self->spawn.settings.spawnSetting2 = 1;
                SetGameFlag(0x683);
                return 1;
            }
            break;
        case 1:
            return 1;
        case 2:
            return 2;
    }
    return 0;
}

/* 0x800F2328 */
void KimotomaEProps_TakeDamage(Model *self)
{
    PropData *hitResult;
    uint32_t damage;
    Model *smoke;
    short center[3];
    hitResult = PROP_DATA(self);
    self->tint = ENTITY_TINT_NORMAL;
    damage = hitResult->hit.flags & HIT_DAMAGE;
    if (damage != 0) {
        self->tint = ENTITY_TINT_FLASH;
        if (AddEntityLife(self, -damage) != 0) {
            smoke = CreateCommonModel();
            if (smoke != 0) {
                smoke->spawnFlags |= 2;
                smoke->flags = 1;
                smoke->type = 7;
                smoke->variant = 0;
                smoke->position = self->position;
                smoke->spawn.values.spawnValue = 180;
                smoke->spawn.values.spawnValue2 = 0;
                smoke->position.components.y.parts.units -= 160;
            }
            ClearCollisionLinksForOwner(self);
            RemoveModel(self);
        }
    }
    center[0] = self->position.components.x.parts.units;
    center[1] = self->position.components.y.parts.units - 160;
    center[2] = self->position.components.z.parts.units;
    hitResult->hit.flags = 0;
    hitResult->hit.x = self->previousPosition.x.parts.units;
    hitResult->hit.z = self->previousPosition.z.parts.units;
    AddHitSphere(center, &hitResult->hit, (uint32_t)self->index << 24 | (HIT_NO_LOCK_ON | 0x400028),
                 HIT_NO_DANGER_WARNING | HIT_TOUCH);
    QueueCollisionProbe(self, 1, -1, 0);
}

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

/* 0x800EAFCC */
void YosyonkeBProps_SlideUntilCueTime(Model *self)
{
    EventScene *scene = &g_eventScene;
    if (self->variant == 0 && self->step == 0) {
        MoveEntityLocal((struct EntityBody *)self, 128, 0, 0);
        if (scene->cueTime == 45) {
            self->step = 1;
        }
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

/* 0x800F6508 */
void IcefieldProps_SpinAndBob(Model *self)
{
    short bob;
    ResidualVector *center = &g_workPoint.parts;
    PropData *data = PROP_DATA(self);
    self->rotation.heading += 10;
    bob = g_sinTable64[g_frameCounter & 0x3f];
    self->position.components.y.value = bob << 9;
    self->position.components.y.value += data->liftFlagsData.propFlags << 16;
    *(uint32_t *)data = 0;
    center->x = self->position.components.x.parts.units;
    center->y = self->position.components.y.parts.units - 448;
    center->z = self->position.components.z.parts.units;
    AddHitSphere(&center->x, &data->hit, (uint32_t)self->index << 24 | (HIT_NO_LOCK_ON | 0x400067),
                 HIT_NO_DANGER_WARNING | HIT_ARMOR | HIT_KNOCKDOWN | 0xff000000);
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

/* 0x800F447C */
void FlyingShipDockProps_WaitForLift(Model *self)
{
    Model *platform;
    PropData *data = PROP_DATA(self);
    if (self->phase == 0) {
        data->liftFlagsData.lift.dockFlags = 0;
        ENTITY_START_PHASE(self, 1);
    }
    if (data->liftFlagsData.lift.liftFlags == 0) {
        platform = &g_models[(signed char)self->spawn.settings.spawnSetting2 - MODEL_FIRST_INDEX];
        if ((platform->flags & ENTITY_ACTIVE) != 0) {
            self->position.components.y.value = platform->position.components.y.value;
        }
    }
    TryPlayerLiftStageProp(self, data);
}
