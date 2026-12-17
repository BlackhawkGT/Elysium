#include "callbacks_entity.h"
#include "cannon_fish_snowlbit.h"
#include "effects_small.h"
#include "entity.h"
#include "entity_stats.h"
#include "fixed_point.h"
#include "flag_names.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "menu_data.h"
#include "player_position_words.h"
#include "player_views.h"
#include "random.h"
#include "reaverbot_functions.h"
#include "scalar_types.h"
#include "snowlbit_hopping.h"
#include "snowlbit_status.h"
#include "snowlbit_steps.h"
#include "wrapped_weapon_updates.h"
#include "sound_names.h"

/* 0x800EEF34 */
int Snowlbit_TakeDamage(Actor *self)
{
    uint32_t hit;
    uint32_t damage;
    uint8_t status;
    SnowlbitData *data = (SnowlbitData *)&self->data;
    hit = SNOWLBIT_DATA(self)->hit.flags;
    if ((hit & (HIT_FROM_PLAYER | HIT_KNOCKDOWN | HIT_ATTACK)) != 0) {
        self->tint = ENTITY_TINT_FLASH;
        damage = hit & HIT_DAMAGE;
        if (AddEntityLife(self, -(int)damage) != 0) {
            status = data->status;
            if ((status & SNOWLBIT_BEATEN) == 0) {
                self->step = (status & SNOWLBIT_HOPPING) == 0 ? 8 : 9;
                self->phase = 0;
                data->status |= SNOWLBIT_BEATEN;
                return -1;
            }
        } else {
            if (damage >= g_entityStats[self->type][self->statsRow].stunDamage) {
                if ((data->status & SNOWLBIT_HOPPING) != 0) {
                    self->step = 7;
                    goto clearPhase;
                }
                goto stagger;
            }
            PlaySoundAt(SOUND_ENEMY_HIT, &self->position.coordinates);
        }
    }
    if ((data->status & SNOWLBIT_HEAVY_HITS_HURT) == 0 || (hit & HIT_STRENGTH_RESULT) == 0 || (hit & 0x4000000) == 0) {
        goto done;
    }
    if (AddEntityLife(self, -(int)(hit & HIT_DAMAGE)) == 0) {
        goto stagger;
    }
    if ((data->status & SNOWLBIT_HOPPING) != 0) {
        return 0;
    }
    if ((data->status & SNOWLBIT_BEATEN) != 0) {
        return 0;
    }
    self->step = 8;
    self->phase = 0;
    data->status |= SNOWLBIT_BEATEN;
    goto done;
stagger:
    self->step = 6;
clearPhase:
    self->phase = 0;
done:
    return 0;
}

/* 0x800EDD70 */
void Snowlbit_HopTowardPlayer(Actor *self)
{
    int turnAngle;
    int16_t turnStep;
    SnowlbitData *data = SNOWLBIT_DATA(self);
    switch (self->phase) {
        case 0:
            if (data->playerDistance < 1024) {
                if (IsOffScreenAndFar(&self->position.coordinates, 0) != 0) {
                    self->step = 5;
                    self->phase = 0;
                    return;
                }
                NEXT_RANDOM2();
                if ((g_randomSeed & 3) == 0) {
                    self->step = 5;
                } else {
                    self->step = 2;
                }
                self->phase = 0;
                return;
            }
            if (data->playerDistance > 3072) {
                self->step = 4;
                self->phase = 0;
                return;
            }
            self->velocity.z = -376;
            turnAngle = ShortestAngleDelta12(self->rotation.heading,
                                             GetHeadingTo(&g_player.position.coordinates, &self->position.coordinates));
            if ((signed char)data->turnSign > 0) {
                turnAngle += 256;
            } else {
                turnAngle -= 256;
            }
            turnStep = turnAngle >> 1;
            data->turnStep = turnStep;
            self->rotation.heading += turnStep;
            self->phase = 1;
            self->subPhase = 0;
            return;
        case 1:
            self->rotation.heading += data->turnStep;
            self->animation = 1;
            PlaySoundAt(SOUND_SNOWLBIT_HOP, &self->position.coordinates);
            self->acceleration.y = 128;
            self->velocity.y = -960;
            data->status |= SNOWLBIT_HOPPING;
            data->turnSign = ~data->turnSign;
            data->timer = 3;
            self->phase = 2;
            self->subPhase = 0;
            return;
        case 2:
            if (--data->timer == 0) {
                MoveEntityLocal((struct EntityBody *)self, 0, self->velocity.y, self->velocity.z);
                self->velocity.y += self->acceleration.y;
                self->phase = 3;
                return;
            }
            break;
        case 3:
            if ((data->contact & SNOWLBIT_CONTACT_ABOVE_FLOOR) == 0) {
                self->phase = 0;
                data->status &= ~SNOWLBIT_HOPPING;
                return;
            }
            if (self->subPhase == 0 && self->velocity.y > 0) {
                self->animation = 2;
                self->phase = 4;
            }
            MoveEntityLocal((struct EntityBody *)self, 0, self->velocity.y, self->velocity.z);
            self->velocity.y += self->acceleration.y;
            return;
        case 4:
            if ((data->contact & SNOWLBIT_CONTACT_ABOVE_FLOOR) == 0) {
                self->phase = 5;
                self->animation = 13;
                self->velocity.z = -256;
                data->status &= ~SNOWLBIT_HOPPING;
                return;
            }
            MoveEntityLocal((struct EntityBody *)self, 0, self->velocity.y, self->velocity.z);
            self->velocity.y += self->acceleration.y;
            return;
        case 5:
            if (((signed char)self->animationStatus & ANIMATION_FINISHED) != 0) {
                self->phase = 0;
                return;
            }
            MoveEntityLocal((struct EntityBody *)self, 0, 0, self->velocity.z);
            break;
    }
}

/* 0x800EEDE8 */
void Snowlbit_SetHitSpheres(Actor *self)
{
    EntityStats *stats;
    uint16_t size;
    int16_t touchDamage;
    uint32_t hitClass;
    uint32_t hitKind;
    uint32_t immuneClasses;
    uint32_t extraFlags;
    uint8_t strength;
    SnowlbitData *data;
    ShortVector hitCenter;
    data = (SnowlbitData *)&self->data;
    data->hit.x = self->previousPosition.x.parts.units;
    data->hit.z = self->previousPosition.z.parts.units;
    data->hit.flags = 0;
    stats = g_entityStats[self->type] + self->statsRow;
    hitCenter.x = self->position.components.x.parts.units;
    hitCenter.y = self->position.components.y.parts.units - 100;
    hitCenter.z = self->position.components.z.parts.units;
    switch (data->hitShape) {
        case 0:
            touchDamage = stats->contactDamage;
            size = 48;
            hitClass = HIT_CLASS_ENEMY;
            hitKind = HIT_KNOCKDOWN | HIT_BODY;
            immuneClasses = 0x80000000;
            extraFlags = HIT_COMPARE_STRENGTH;
            strength = stats->hitStrength;
            break;
        case 1:
            size = 48;
            hitClass = 0x200000;
            hitKind = HIT_KNOCKDOWN | HIT_BODY;
            immuneClasses = 0x80000000;
            touchDamage = stats->contactDamage;
            extraFlags = 0x80000;
            strength = 0;
            break;
        case 2:
            touchDamage = stats->contactDamage;
            size = 256;
            hitClass = HIT_CLASS_ENEMY;
            hitKind = HIT_KNOCKDOWN | HIT_BODY;
            immuneClasses = 0x80000000;
            extraFlags = 0;
            strength = stats->hitStrength;
            break;
        case 3:
            size = 48;
            hitClass = HIT_CLASS_ENEMY;
            hitKind = HIT_TOUCH;
            immuneClasses = 0xff000000;
            touchDamage = 0;
            extraFlags = 0;
            strength = stats->hitStrength;
            break;
        default:
            return;
    }
    AddHitSphere(&hitCenter.x, &data->hit,
                 (uint32_t)self->index << 24 | hitClass | extraFlags | (uint32_t)strength << 9 | (uint32_t)(size >> 2),
                 touchDamage | (immuneClasses | hitKind));
}