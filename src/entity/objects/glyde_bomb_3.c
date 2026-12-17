#include "callbacks_entity.h"
#include "entity.h"
#include "fixed_point.h"
#include "flag_names.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "models_misc.h"
#include "random.h"
#include "scalar_types.h"
#include "player.h"
#include "struct_copies.h"
#include "player_struct.h"
#include "sound_names.h"
#include "entity_allocators.h"

/* 0x800F72F8 */
void GlydeBomb_Explode(Model *self)
{
    Player *player = &g_player;
    int damage;
    GlydeBombData *data = GLYDE_BOMB_DATA(self);
    Model *explosion;
    ShortVector playerSpot;
    if (self->step == 0) {
        damage = g_entityVariantStats[self->type][self->variant].attackDamage;
        explosion = CreateCommonModel();
        if (explosion != 0) {
            explosion->flags = 1;
            explosion->spawnFlags |= 2;
            explosion->type = 7;
            explosion->variant = 0;
            explosion->position.coordinates = self->position.coordinates;
            explosion->spawn.values.spawnValue = 256;
            explosion->spawn.values.spawnValue2 = damage;
        }
        if ((data->flags & GLYDE_BOMB_CARRIED) != 0) {
            playerSpot.x = player->position.components.x.parts.units;
            playerSpot.y = player->position.components.y.parts.units - 100;
            playerSpot.z = player->position.components.z.parts.units;
            AddHitSphere(&playerSpot.x, &data->hit, (uint32_t)self->index << 24 | (HIT_NO_LOCK_ON | 0x400020),
                         damage | (HIT_NO_DANGER_WARNING | HIT_ATTACK));
        }
        self->step = 1;
        self->flags &= ~ENTITY_VISIBLE;
        return;
    }
    RemoveModel(self);
}

/* 0x800F6EA8 */
void GlydeBomb_BounceToRest(Model *self)
{
    uint32_t hit;
    int damage;
    hit = GLYDE_BOMB_DATA(self)->hit.flags;
    damage = hit & HIT_DAMAGE;
    if ((damage != 0 && (hit & HIT_FROM_PLAYER) != 0 &&
         (self->tint = ENTITY_TINT_FLASH, AddEntityLife(self, -damage) != 0)) ||
        (hit & (HIT_BODY | HIT_TOUCH)) != 0) {
        ENTITY_START_STATE(self, 4);
        GlydeBomb_Explode(self);
        return;
    }
    if (self->phase == 0) {
        GLYDE_BOMB_DATA(self)->flags = 1;
        ENTITY_START_PHASE(self, 1);
    }
    if (MoveAndBounceGlydeBomb(self, self->rotation.heading) != 0) {
        PlaySoundAt(SOUND_GLYDE_BOMB_BOUNCE, &self->position.coordinates);
        if (self->subPhase < 2) {
            NEXT_RANDOM2();
            self->rotation.heading += ((g_randomSeed & 0x31) - 16) * 2;
            MoveEntityLocal((struct EntityBody *)self, 0, self->velocity.y, self->velocity.z);
            self->airborne = 1;
            self->velocity.y += self->acceleration.y;
            self->subPhase++;
        } else {
            self->airborne = 0;
            self->step = 1;
            ENTITY_RESET_PHASE(self);
        }
    }
    self->rotation.pitch += 256;
}
