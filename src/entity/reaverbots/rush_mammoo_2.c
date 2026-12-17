#include "frame_counter.h"
#include "common_model_work_views.h"
#include "drache_ships.h"
#include "entity.h"
#include "flag_names.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "mammoo.h"
#include "mammoo_combat.h"
#include "menu_data.h"
#include "model_state_views.h"
#include "player_hit_views.h"
#include "math_macros.h"
#include "random.h"
#include "reaverbot_functions.h"
#include "rush_mammoo_charge.h"
#include "scalar_types.h"
#include "scene_data.h"
#include "shop_menu.h"
#include "stage_data.h"
#include "weapon_functions.h"
#include "world_functions.h"
#include "sound_names.h"
#include "entity_allocators.h"

/* 0x800F33A8 */
void RushMammoo_ExplodeAfterDefeat(Actor *self)
{
    uint32_t random;
    uint16_t x;
    Model *explosion;
    RushMammooData *data = (RushMammooData *)&self->data;
    switch ((uint8_t)self->phase) {
        case 0:
            data->timer = 0;
            self->animation = 10;
            self->phase++;
            break;
        case 1:
            if (((signed char)self->animationStatus & ANIMATION_FINISHED) != 0) {
                self->animation = 11;
                self->phase++;
            }
            break;
        case 2:
            if (++data->timer != 60) {
                break;
            }
            SetGameFlag(FLAG_ICEFIELD_C_RUSH_MAMMOO_DEFEATED);
            self->phase++;
            break;
    }
    if ((g_frameCounter & 3) == 0) {
        explosion = CreateCommonModel();
        if (explosion != 0) {
            explosion->flags = 1;
            explosion->type = 7;
            explosion->variant = 0;
            explosion->spawnFlags |= 2;
            x = self->position.components.x.parts.units;
            random = NEXT_RANDOM2();
            explosion->position.components.x.parts.units = (x + 256) - (random & 0x1ff);
            explosion->position.components.y.parts.units =
                self->position.components.y.parts.units - ((random >> 9) & 0x1ff);
            explosion->position.components.z.parts.units =
                (self->position.components.z.parts.units + 256) - ((random >> 18) & 0x1ff);
            explosion->spawn.values.spawnValue = 0xc0;
            explosion->spawn.values.spawnValue2 = 0;
        }
    }
}

/* 0x800F2F64 */
void RushMammoo_LongCharge(Actor *self)
{
    int footing;
    RushMammooData *data = (RushMammooData *)&self->data;
    switch (self->phase) {
        case 0:
            self->animation = 9;
            self->velocity.z = 0;
            self->turnSpeed = 80;
            data->goalHeading = data->headingToPlayer;
            self->phase++;
            break;
        case 1:
            /* The turning call runs twice. */
            if (ABS(TurnEntityToward((struct EntityBody *)self, (uint32_t)data->goalHeading, (int)self->turnSpeed)) <=
                self->turnSpeed) {
                self->rotation.heading = data->goalHeading;
                data->status &= ~0x10u;
                self->animation = 14;
                PlaySoundAt(SOUND_RUSH_MAMMOO_CHARGE, &self->position.coordinates);
                self->phase++;
            }
            break;
        case 2:
            data->timer = 90;
            self->animation = 28;
            self->velocity.z = -1440;
            self->turnSpeed = 64;
            self->phase++;
            break;
        case 3:
            TurnEntityToward((struct EntityBody *)self, (int)data->headingToPlayer, (int)self->turnSpeed);
            MoveEntityLocal((struct EntityBody *)self, 0, (int)self->velocity.y, (int)self->velocity.z);
            if (data->playerDistanceData.playerDistance < 3072) {
                data->timer = 60;
                self->phase++;
            }
            break;
        case 4:
            MoveEntityLocal((struct EntityBody *)self, 0, (int)self->velocity.y, (int)self->velocity.z);
            data->timer--;
            if ((data->timer == 0) || ((data->status & (RUSH_MAMMOO_PLAYER_AHEAD | RUSH_MAMMOO_PLAYER_BESIDE)) == 0)) {
                data->status &= ~0x30u;
                self->velocity.z = 0;
                self->step = 9;
                ENTITY_RESET_PHASE(self);
            }
    }
    footing = RushMammoo_StickToFloor(self, 2);
    if (footing == 2) {
        self->velocity.z = 0;
        self->step = 7;
        ENTITY_RESET_PHASE(self);
    }
}
