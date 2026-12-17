#include "angles.h"
#include "game_globals.h"
#include "player.h"
#include "entity.h"
#include "rimblemenji.h"
#include "flag_names.h"
#include "game_functions.h"
#include "entity_allocators.h"

/* 0x800F73B8 */
void Rimblemenji_ApplyHitDamage(Actor *self)
{
    uint32_t hit;
    int died;
    int damage;
    RimblemenjiData *data = RIMBLEMENJI_DATA(self);
    hit = **(uint32_t **)&data->extra;
    damage = 0;
    if ((hit & HIT_FROM_PLAYER) != 0) {
        if ((data->statusData.status & (RIMBLEMENJI_STARTLED | RIMBLEMENJI_FLEEING)) == 0) {
            data->statusData.status |= RIMBLEMENJI_STARTLED;
        }
        self->tint = ENTITY_TINT_FLASH;
        damage = hit & HIT_DAMAGE;
        data->statusData.status |= RIMBLEMENJI_HIT;
    }
    if (damage != 0) {
        died = AddEntityLife(self, -damage);
        if (died != 0) {
            data->statusData.status |= RIMBLEMENJI_DEAD;
        }
    }
}

/* 0x800F7A84 */
void Rimblemenji_ThrowAtPlayer(Actor *self)
{
    SceneObject *projectile;
    RimblemenjiExtra *src;
    RimblemenjiData *data = RIMBLEMENJI_DATA(self);
    int headingChange;
    EntityPosition target;
    src = data->extra;
    projectile = CreateStageObject();
    if (projectile == 0) {
        return;
    }
    projectile->flags = 7;
    projectile->type = 0x1d;
    projectile->variant = 0;
    projectile->spawnFlags |= 2;
    projectile->spawn.values.spawnValue = 0x40;
    projectile->spawn.values.spawnValue2 = 4;
    projectile->position.components.x.value = self->position.components.x.value;
    projectile->position.components.y.value = self->position.components.y.value - (src->bodyHeight << 17);
    projectile->position.components.z.value = self->position.components.z.value;
    target.x.value = g_player.position.components.x.value;
    target.y.value = g_player.position.components.y.value - 0x400000;
    target.z.value = g_player.position.components.z.value;
    headingChange = data->playerHeadingData.heading.playerHeading - src->lastPlayerHeading;
    if (headingChange < -ANGLE_180) {
        headingChange += ANGLE_360;
    }
    if (headingChange >= ANGLE_180) {
        headingChange -= ANGLE_360;
    }
    if (headingChange > 0) {
        if ((data->statusData.status & RIMBLEMENJI_PLAYER_HEADING_ROSE) != 0) {
            if (data->frameCountData.frameCount < 10) {
                data->frameCountData.frameCount++;
            }
        } else {
            data->frameCountData.frameCount = 0;
        }
        data->statusData.status =
            (data->statusData.status | RIMBLEMENJI_PLAYER_HEADING_ROSE) & ~RIMBLEMENJI_PLAYER_HEADING_FELL;
    } else if (headingChange < 0) {
        if ((data->statusData.status & RIMBLEMENJI_PLAYER_HEADING_FELL) != 0) {
            if (data->frameCountData.frameCount > -10) {
                data->frameCountData.frameCount--;
            }
        } else {
            data->frameCountData.frameCount = 0;
        }
        data->statusData.status =
            data->statusData.status & ~RIMBLEMENJI_PLAYER_HEADING_ROSE | RIMBLEMENJI_PLAYER_HEADING_FELL;
    } else {
        data->frameCountData.frameCount = 0;
        data->statusData.status &= ~(RIMBLEMENJI_PLAYER_HEADING_ROSE | RIMBLEMENJI_PLAYER_HEADING_FELL);
    }
    projectile->rotation.pitch = 0;
    projectile->rotation.heading =
        (uint16_t)data->frameCountData.frameCount * 32 + data->playerHeadingData.heading.playerHeading;
    projectile->rotation.roll = 0;
    projectile->acceleration.y = 32;
    projectile->velocity.z = 1024;
    projectile->velocity.y =
        CalcArcSpeedY(&projectile->position.coordinates, &target, 1024, projectile->acceleration.y, 2560);
}
