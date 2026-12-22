#include "dropship_hangar.h"
#include "dropship_parachute.h"
#include "effects_small.h"
#include "entity.h"
#include "entity_allocators.h"
#include "entity_animation_functions.h"
#include "fixed_point.h"
#include "flag_names.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "jagd_krabbe.h"
#include "machine_functions.h"
#include "menu_data.h"
#include "player.h"
#include "player_hit_views.h"
#include "player_struct.h"
#include "player_views.h"
#include "random.h"
#include "render_data.h"
#include "scalar_types.h"
#include "scene_data.h"
#include "small_actors.h"
#include "ps1_libc.h"
#include "stage_data.h"
#include "state_tables.h"
#include "struct_copies.h"
#include "weapon_functions.h"
#include "world_functions.h"
#include "world_units.h"

extern void (*g_dropshipForbiddenIslandFlightStates[])(Actor *self, int16_t *timer);

extern ActorFunc g_dropshipFlutterHangarStates[];

/* 0x800E74E4 */
void Dropship_FlutterHangar_Init(Actor *self)
{
    int attached;
    attached = AttachEntityModelDefault(self);
    if (attached == 0) {
        RemoveActor(self);
        return;
    }
    self->animation = 2;
    self->flags |= ENTITY_VISIBLE;
    self->previousAnimation = ANIMATION_NONE;
    self->collisionShape = &g_dropshipFlutterHangarCollisionShape;
    self->extraCollisionShapes = g_dropshipFlutterHangarExtraCollisionShapes;
    self->extraCollisionShapeCount = 2;
    self->rotation.roll = 0;
    self->rotation.pitch = 0;
    self->airborne = 0;
    self->onEntity = 0;
    self->groundEntity = 0;
    self->entityCollision = 0;
    self->state = 1;
}

/* 0x800E8678 */
void Dropship_ForbiddenIslandFlight_Descend(Actor *self, int16_t *timer)
{
    MoveEntityLocal((struct EntityBody *)self, 0, 256, 0);
}

/* 0x800E85BC */
void Dropship_ForbiddenIslandFlight_FallAway(Actor *self, int16_t *timer)
{
    switch (self->step) {
        case 0:
            *timer = 35;
            self->step++;
            break;
        case 1:
            (*timer)--;
            if (*timer != 0) {
                break;
            }
            self->animation = 4;
            self->animationPose = 0;
            self->step++;
            break;
    }
    self->velocity.y += 16;
    if (self->velocity.y > 1024) {
        self->velocity.y = 1024;
    }
    MoveEntityLocal((struct EntityBody *)self, 0, self->velocity.y, 0);
}

/* 0x800E83DC */
void Dropship_ForbiddenIslandFlight_Init(Actor *self, int16_t *timer)
{
    int attached;
    Actor *child;
    Unit *effect;
    attached = AttachEntityModelDefault(self);
    if (attached == 0) {
        RemoveActor(self);
        return;
    }
    self->rotation.pitch = 0;
    self->rotation.roll = 0;
    *(uint32_t *)&self->velocity = 0;
    *(uint32_t *)&self->velocity.z = 0;
    switch ((signed char)self->spawn.settings.spawnSetting) {
        case 0:
            self->animation = 2;
            ENTITY_SET_STATE(self, 1);
            break;
        case 1:
            self->animation = 3;
            self->scale.x = 256;
            self->scale.y = 256;
            self->scale.z = 256;
            ENTITY_SET_STATE(self, 2);
            break;
        case 2:
            self->animation = 4;
            self->scale.x = 64;
            self->scale.y = 64;
            self->scale.z = 64;
            ENTITY_SET_STATE(self, 3);
            break;
        case 3:
            self->animation = 5;
            ENTITY_SET_STATE(self, 4);
            break;
        case 4:
        case 5:
            child = CreateActor();
            if (child != 0) {
                child->flags = 3;
                *(uint32_t *)&child->type = 0x6e;
                child->spawn.spawnSettings = (signed char)self->spawn.settings.spawnSetting - 4;
                *(uint32_t *)&child->rotation = *(uint32_t *)&self->rotation;
                *(uint32_t *)&child->rotation.roll = *(uint32_t *)&self->rotation.roll;
                DROPSHIP_PARACHUTE_DATA(child)->parent = (struct EntityBody *)self;
            }
            effect = CreateStageUnit();
            if (effect != 0) {
                effect->flags = 1;
                *(uint32_t *)&effect->type = 0x17;
                effect->spawnFlags |= SPAWN_LATE_UPDATE;
                effect->spawn.spawnSettings = 0;
                PARACHUTE_CORD_DATA(effect)->dropship = self;
                PARACHUTE_CORD_DATA(effect)->parachute = child;
            }
            self->animation = 5;
            if ((signed char)self->spawn.settings.spawnSetting == 4) {
                ENTITY_SET_STATE(self, 5);
            } else {
                self->scale.x = 256;
                self->scale.y = 256;
                self->scale.z = 256;
                ENTITY_SET_STATE(self, 6);
            }
            *(signed char *)&self->parts[4].display |= PART_HIDDEN;
            *(signed char *)&self->parts[5].display |= PART_HIDDEN;
            *(signed char *)&self->parts[6].display |= PART_HIDDEN;
    }
    self->previousAnimation = ANIMATION_NONE;
    self->animationPose = 0;
}

/* 0x800E8964 */
void Dropship_ForbiddenIslandFlight_RiseAndStop(Actor *self, int16_t *timer)
{
    switch (self->step) {
        case 0:
            self->velocity.y = 0;
            *(signed char *)&self->parts[1].display |= PART_HIDDEN;
            *(signed char *)&self->parts[4].display |= PART_HIDDEN;
            *(signed char *)&self->parts[5].display |= PART_HIDDEN;
            *(signed char *)&self->parts[6].display |= PART_HIDDEN;
            self->parts[7].display &= ~PART_HIDDEN;
            *timer = 60;
            self->step++;
            break;
        case 1:
            (*timer)--;
            if (*timer != 0) {
                break;
            }
            self->velocity.y = -800;
            self->step++;
            break;
        case 2:
            self->velocity.y += 4;
            if (self->velocity.y > 0) {
                self->velocity.y = 0;
                self->step++;
                break;
            }
            if (self->velocity.y == -672) {
                self->animation = 6;
                break;
            }
            break;
    }
    MoveEntityLocal((struct EntityBody *)self, 0, self->velocity.y, 0);
}

/* 0x800E86A8 */
void Dropship_ForbiddenIslandFlight_ShakeThenRise(Actor *self, int16_t *timer)
{
    uint16_t timerValue;
    Unit *rec;
    uint32_t random;
    uint32_t seed;
    switch (self->step) {
        case 0:
            *(signed char *)&self->parts[1].display |= PART_HIDDEN;
            *(signed char *)&self->parts[4].display |= PART_HIDDEN;
            *(signed char *)&self->parts[5].display |= PART_HIDDEN;
            *(signed char *)&self->parts[6].display |= PART_HIDDEN;
            self->parts[7].display &= ~PART_HIDDEN;
            *timer = 30;
            self->step++;
            break;
        case 1:
            if (--*timer == 0) {
                *timer = 60;
                self->step++;
            }
            break;
        case 2:
            (*timer)--;
            if (*timer == 0) {
                self->rotation.pitch = 0;
                self->rotation.roll = 0;
                self->velocity.y = 0;
                *timer = 30;
                self->step++;
                break;
            }
            seed = NEXT_RANDOM_SEED2(g_randomSeed);
            random = seed & 3;
            self->rotation.pitch = ((int)(random & (random >> 1)) * 2 - 1) * 8;
            self->rotation.roll = -8;
            timerValue = *timer;
            g_randomSeed = seed;
            if ((timerValue & 3) == 0) {
                StartCameraShake(CAMERA_SHAKE_FORCE, 1024 - ((int16_t)timerValue * 8), 128);

                StartVibration(0x301, (0xc0 - *timer) & 0xff | 0x100c00);
                rec = CreateCommonUnit();
                if (rec != 0) {
                    rec->flags = 1;
                    *(uint32_t *)&rec->type = 0x1a0003;
                    rec->spawnFlags |= SPAWN_LATE_UPDATE;
                    rec->position.x = self->position.components.x.parts.units;
                    random = NEXT_RANDOM2();
                    rec->position.y = self->position.components.y.parts.units + 128;
                    rec->position.z = self->position.components.z.parts.units;
                    rec->spawn.values.spawnValue = random & 0xfff;
                    rec->spawn.values.spawnValue2 = 0;
                }
            }
            break;
        case 3:
            if (*timer != 0 && (--*timer & 3) == 0) {
                StartCameraShake(CAMERA_SHAKE_FORCE, (*timer + 32) * 16, 128);
                StartVibration(0x301, (*timer * 2 + 0x40) & 0xff | 0x100c00);
            }
            self->velocity.y -= 3;
            MoveEntityLocal((struct EntityBody *)self, 0, self->velocity.y, 0);
            break;
    }
}

/* 0x800E8314 */
void UpdateDropship_ForbiddenIslandFlight(Actor *self)
{
    self->previousAnimation = self->animation;
    self->previousPosition = self->position.coordinates;
    SAVE_PREVIOUS_FACING(self);
    g_dropshipForbiddenIslandFlightStates[self->state](self, self->data.halves);
    if ((self->flags & ENTITY_ACTIVE) != 0) {
        if (self->animation != self->previousAnimation) {
            SetPrimaryAnimationFrameAndUpdate(self, self->animation, (signed char)self->animationPose);
            return;
        }
        StepPrimaryAnimation(self);
    }
}

/* 0x800E73F8 */
void UpdateDropship_FlutterHangar(Actor *self)
{
    self->previousAnimation = self->animation;
    self->previousPosition = self->position.coordinates;
    SAVE_PREVIOUS_FACING(self);
    self->wasAirborne = self->airborne;
    self->wasOnEntity = self->onEntity;
    self->tint = ENTITY_TINT_NORMAL;
    g_dropshipFlutterHangarStates[self->state](self);
    if ((self->flags & ENTITY_VISIBLE) != 0) {
        if (self->animation == self->previousAnimation) {
            AdvancePrimaryAnimationFrame(self);
        } else {
            SetPrimaryAnimationFrame(self, self->animation, 0);
        }
        UpdateAnimationRootTransform(self);
    }
}

/* 0x800E85B4 */
void Dropship_DoNothing(Actor *self, int16_t *timer)
{
}

/* 0x800E86A0 */
void Dropship_DoNothing2(Actor *self, int16_t *timer)
{
}
