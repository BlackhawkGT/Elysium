#include "entity.h"
#include "flag_names.h"
#include "game_functions.h"
#include "miitan_callbacks.h"
#include "models_misc.h"
#include "sound_names.h"

/* 0x800F4884 */
int Miitan_TakeDamage(Model *self)
{
    int died;
    uint32_t damage;
    MiitanData *data = MIITAN_DATA(self);
    damage = data->hit.flags & HIT_DAMAGE;
    if ((damage != 0) && ((data->hit.flags & (HIT_FROM_PLAYER | HIT_BODY)) != 0)) {
        self->tint = ENTITY_TINT_FLASH;
        data->flags |= MIITAN_WAS_HIT;
        PlaySoundAt(SOUND_ENEMY_HIT, &self->position.coordinates);
        died = AddEntityLife(self, -damage);
        if (died != 0) {
            return 2;
        }
        return 1;
    }
    return 0;
}

/* 0x800F42AC */
void Miitan_ReturnToHoverHeight(Model *self)
{
    short floorHeight;
    int playerNear;
    MiitanData *data = MIITAN_DATA(self);
    self->velocity.z = 0;
    switch (self->phase) {
        case 0:
            data->flags &= ~MIITAN_WAS_HIT;
            self->phase++;
            Miitan_RemoveLinkedUnits(self);
            floorHeight = GetEntityFloorHeight(self);
            self->travelHeadingData.targetHeight = floorHeight - 384;
        case 1:
            if (data->baseHeight <= self->travelHeadingData.targetHeight) {
                self->velocity.y = 0;
                self->phase++;
            } else {
                self->velocity.y = 48;
            }
            break;
        case 2:
            self->step = 0;
            self->phase = 0;
            break;
    }
    if ((data->flags & MIITAN_WAS_HIT) != 0) {
        self->step = 1;
        self->phase = 0;
    }
    playerNear = Miitan_IsPlayerNear(self);
    if (playerNear != 0) {
        self->step = 2;
        self->phase = 0;
        data->extra.timer = 0;
        Miitan_SpawnChildUnits(self);
    }
}
