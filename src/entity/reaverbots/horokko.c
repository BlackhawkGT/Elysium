#include "horokko_attack.h"
#include "entity_stats.h"
#include "game_globals.h"
#include "player_struct.h"
#include "player_views.h"
#include "random.h"
#include "entity.h"
#include "flag_names.h"
#include "game_functions.h"
#include "golbesh_horokko.h"
#include "reaverbot_functions.h"
#include "entity_allocators.h"

/* 0x800EB064 */
void Horokko_AttackPlayer(Actor *self)
{
    SceneObject *shot;
    Unit *flash;
    uint32_t heading;
    HorokkoData *data = HOROKKO_DATA(self);
    Player *player = &PLAYER_DATA(&g_player)->player;
    EntityPosition playerPosition;
    switch (self->phase) {
        case 0:
            data->status = 0;
            self->animation = 3;
            NEXT_RANDOM2();
            data->waitTimer = g_horokkoWaitTimes[g_randomSeed & 0xf];
            self->phase++;
            break;
        case 1:
            heading = GetHeadingTo(&player->position.coordinates, &self->position.coordinates);
            TurnEntityToward((struct EntityBody *)self, (uint32_t)heading, 32);
            RaiseAreaSignal((int)data->areaSignal, 1);
            if (self->animationFrame == 11) {
                playerPosition.x.value = player->position.components.x.value;
                playerPosition.y.value = player->position.components.y.value - 0x640000;
                playerPosition.z.value = player->position.components.z.value;
                shot = CreateStageObject();
                if (shot != 0) {
                    shot->flags = 1;
                    shot->type = 7;
                    shot->variant = 1;
                    shot->position.components.x.value = self->position.components.x.value;
                    shot->position.components.y.value = self->position.components.y.value - 0x400000;
                    shot->position.components.z.value = self->position.components.z.value;
                    shot->rotation.pitch = 0;
                    shot->rotation.heading = self->rotation.heading;
                    shot->rotation.roll = 0;
                    shot->moveHeading = 32;
                    shot->velocity.x = 0;
                    shot->velocity.y = -256;
                    shot->velocity.z = -512;
                    shot->acceleration.y = 32;
                    shot->spawn.values.spawnValue = (uint16_t)g_entityStats[self->type][self->statsRow].shotDamage;
                    shot->spawn.values.spawnValue2 = 0xffff;
                }
                flash = CreateCommonUnit();
                if (flash != 0) {
                    flash->flags = 3;
                    flash->type = 0;
                    flash->variant = 3;
                    flash->spawnFlags |= 2;
                    flash->position.x = shot->position.components.x.parts.units;
                    flash->position.y = shot->position.components.y.parts.units;
                    flash->position.z = shot->position.components.z.parts.units;
                    flash->spawn.values.spawnValue = 0xc0;
                }
                self->phase++;
                return;
            }
            break;
        case 2:
            if (((signed char)self->animationStatus & ANIMATION_FINISHED) != 0) {
                self->step = 0;
                ENTITY_RESET_PHASE(self);
                return;
            }
            break;
    }
}
