#include "drache_ships.h"
#include "effects_small.h"
#include "entity.h"
#include "fixed_point.h"
#include "flag_names.h"
#include "galgalfummi.h"
#include "struct_copies.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "menu_data.h"
#include "player_position_words.h"
#include "player_views.h"
#include "scalar_types.h"
#include "scene_data.h"
#include "sera.h"
#include "stage_data.h"
#include "weapon_functions.h"
#include "world_functions.h"
#include "sound_names.h"
void Galgalfummi_SpawnDustPuffCluster();
void Galgalfummi_SpawnFloorExplosion();


/* 0x800F36B8 */
void Galgalfummi_SpinJumpAndSlam(Actor *self)
{
    GalgalfummiData *data = (GalgalfummiData *)&self->data;
    GalgalfummiMove *jump = data->moveData;
    int16_t jumpSpeed;
    EntityPosition *landing;
    switch (self->phase) {
        case 0:
            self->animation = 7;
            self->spawn.settings.spawnSetting4 = 0;
            self->phase++;
            break;
        case 1:
            if (*(signed char *)&self->animationStatus & ANIMATION_FINISHED) {
                PlaySoundAt(SOUND_GALGALFUMMI_JUMP, &self->position.coordinates);
                Galgalfummi_SpawnDustPuffCluster(self);
                if ((data->statusData.status & GALGALFUMMI_HIGH_JUMP) == 0) {
                    jumpSpeed = 640;
                } else {
                    data->statusData.status &= ~GALGALFUMMI_HIGH_JUMP;
                    jumpSpeed = 1024;
                }
                landing = &g_galgalfummiJumpSpots[(signed char)jump->nextSpot];
                self->velocity.x = 0;
                self->velocity.y = CalcArcSpeedY(&self->position.coordinates, landing, jumpSpeed, 64, -1);
                self->velocity.z = -(jumpSpeed << 1);
                self->acceleration.x = 0;
                self->acceleration.y = 64;
                self->acceleration.z = 0;
                self->animation = 20;
                self->spawn.settings.spawnSetting4 = 0;
                self->phase++;
                data->statusData.status &= ~GALGALFUMMI_ON_FLOOR;
            }
            break;
        case 2:
            if (self->velocity.y > 0) {
                self->velocity.z = 0;
                self->phase++;
                self->spawn.settings.spawnSetting4 = 0;
                jump->jumpHeading = self->rotation.heading;
            }
            break;
        case 3:
            self->rotation.heading -= 480;
            landing = &g_galgalfummiJumpSpots[(signed char)jump->nextSpot];
            if (self->position.components.y.parts.units >= landing->y.parts.units) {
                PlaySoundAt(SOUND_GALGALFUMMI_LAND, &self->position.coordinates);
                self->position.components.x.value = landing->x.value;
                self->position.components.y.value = landing->y.value;
                self->position.components.z.value = landing->z.value;
                *(uint32_t *)&self->velocity = 0;
                *(uint32_t *)&self->velocity.z = 0;
                *(uint32_t *)&self->acceleration = 0;
                *(uint32_t *)&self->acceleration.z = 0;
                self->rotation.heading = jump->jumpHeading;
                self->animation = 22;
                self->spawn.settings.spawnSetting4 = 0;
                self->phase++;
                data->statusData.status |= GALGALFUMMI_ON_FLOOR;
                Galgalfummi_SpawnFloorExplosion(self);
                StartCameraShakeAt(4096, 512, 256, 4096, &self->position.coordinates);
            }
            break;
        case 4:
            if (*(signed char *)&self->animationStatus & ANIMATION_FINISHED) {
                self->velocity.z = 80;
                self->animation = 28;
                self->spawn.settings.spawnSetting4 = 0;
                self->phase++;
            }
            break;
        case 5:
            if (*(signed char *)&self->animationStatus & ANIMATION_FINISHED) {
                self->animation = 29;
                self->spawn.settings.spawnSetting4 = 0;
                self->phase++;
                data->statusData.status |= GALGALFUMMI_BODY_EXPOSED;
            }
            break;
        case 6:
            if (*(signed char *)&self->animationStatus & ANIMATION_FINISHED) {
                self->velocity.z = 0;
                self->animation = 26;
                self->spawn.settings.spawnSetting4 = 0;
                self->phase++;
                data->timer = 8;
            }
            break;
        case 7:
            if (*(signed char *)&self->animationStatus & ANIMATION_FINISHED)
                --data->timer;
            if (data->timer == 0) {
                self->velocity.z = -208;
                self->animation = 27;
                self->spawn.settings.spawnSetting4 = 0;
                self->phase++;
                data->statusData.status &= ~GALGALFUMMI_BODY_EXPOSED;
            }
            break;
        case 8:
            if (*(signed char *)&self->animationStatus & ANIMATION_FINISHED) {
                landing = &g_galgalfummiJumpSpots[(signed char)jump->nextSpot];
                self->position.components.x.value = landing->x.value;
                self->position.components.y.value = landing->y.value;
                self->position.components.z.value = landing->z.value;
                self->velocity.z = 0;
                self->animation = 0;
                self->spawn.settings.spawnSetting4 = 0;
                self->step = 0;
                self->phase = 0;
                data->timer = 30;
                jump->spot = jump->nextSpot;
                data->statusData.status = (data->statusData.status | GALGALFUMMI_JUST_LANDED) & ~GALGALFUMMI_HURT;
                if (self->statsRow != 0 && (data->statusData.status & GALGALFUMMI_DEFEATED)) {
                    self->step = 10;
                    self->phase = 0;
                }
            }
            break;
    }
}

/* 0x800F4628 */
void Galgalfummi_TakeDamage(Actor *self)
{
    uint32_t damage = 0;
    int died;
    GalgalfummiData *data = GALGALFUMMI_DATA(self);
    if ((**(uint32_t **)&data->hitData & 0x40000) != 0) {
        damage = **(uint32_t **)&data->hitData & 0xfff;
        self->tint = ENTITY_TINT_FLASH;
    }
    if (damage != 0) {
        died = AddEntityLife(self, -damage);
        if (died != 0) {
            data->statusData.status |= GALGALFUMMI_DEFEATED;
        }
    }
}

/* 0x800F4698 */
void Galgalfummi_CheckDamage(Actor *self)
{
    uint32_t hit;
    uint32_t damage = 0;
    int died;
    GalgalfummiData *data = GALGALFUMMI_DATA(self);
    hit = **(uint32_t **)&data->hitData | (*(uint32_t **)&data->hitData)[2];
    if ((hit & HIT_KNOCKDOWN) != 0) {
        data->statusData.status |= GALGALFUMMI_HURT;
        damage = hit & 0xfff;
        self->tint = ENTITY_TINT_FLASH;
    }
    if (damage != 0) {
        died = AddEntityLife(self, -damage);
        if (died != 0) {
            data->statusData.status |= GALGALFUMMI_DEFEATED;
        }
    }
}
