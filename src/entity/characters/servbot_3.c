#include "character_attack_tables.h"
#include "character_functions.h"
#include "entity.h"
#include "flag_names.h"
#include "game_functions.h"
#include "game_globals.h"
#include "player.h"
#include "player_struct.h"
#include "random.h"
#include "scene_entity_functions.h"
#include "servbot.h"
#include "struct_copies.h"
#include "walk_routes.h"
#include "world_units.h"
#include "entity_allocators.h"

/* 0x800EBDF0 */
void Servbot_Thrower_ThrowAtPlayer(Actor *self)
{
    EntityPosition *position;
    ServbotThrowerData *data = SERVBOT_THROWER_DATA(self);
    int heading;
    int distance;
    int target[3];
    ResidualVector shift;
    EntityBody *player = &g_playerEntity;
    switch (self->phase) {
        case 0:
            data->throwsLeft = 3;
            self->phase++;
        case 1:
            self->animation = 12;
            self->previousAnimation = ANIMATION_NONE;
            self->phase++;
            return;
        case 2:
            position = &self->position.coordinates;
            heading = GetHeadingTo(&player->position.coordinates, position);
            TurnEntityToward((EntityBody *)self, heading, 32);
            if (self->rotation.heading > data->homeHeading + 416) {
                self->rotation.heading = data->homeHeading + 416;
            }
            if (self->rotation.heading < data->homeHeading - 416) {
                self->rotation.heading = data->homeHeading - 416;
            }
            if ((signed char)self->animationFrame == 11) {
                PlaySoundAt(g_servbotThrowCries[(signed char)self->spawn.settings.spawnSetting], position);
                if (--data->throwsLeft == 0) {
                    distance = GetDistanceXZ(position, &player->position.coordinates);
                    if (distance < 48) {
                        distance = 48;
                    }
                    shift = MakeHeadingVectorXZ(self->rotation.heading, distance);
                    shift.y = -100;
                } else {
                    shift = MakeHeadingVectorXZ(self->rotation.heading, g_servbotBombMissDistances[NEXT_RANDOM2() & 3]);
                    shift.y = 0;
                }
                {
                    SceneObject *bomb;
                    target[0] = (uint32_t)player->position.components.x.value + ((uint32_t)shift.x << 16);
                    target[1] = (uint32_t)player->position.components.y.value + ((uint32_t)shift.y << 16);
                    target[2] = (uint32_t)player->position.components.z.value + ((uint32_t)shift.z << 16);
                    bomb = CreateStageObject();
                    if (bomb != 0) {
                        bomb->flags = ENTITY_ACTIVE;
                        bomb->type = 7;
                        bomb->variant = 0;
                        bomb->position.components.x.value = self->position.components.x.value;
                        bomb->position.components.y.value = self->position.components.y.value - WORLD_UNITS(64);
                        bomb->position.components.z.value = self->position.components.z.value;
                        bomb->rotation.pitch = 0;
                        bomb->rotation.heading = self->rotation.heading;
                        bomb->rotation.roll = 0;
                        bomb->moveHeading = 48;
                        *(ArcVelocity *)&bomb->velocity =
                            CalcArcVelocityAtAngle((uint8_t *)&bomb->position, target, -128, 64, 1024);
                        bomb->velocity.z = -bomb->velocity.z;
                        bomb->acceleration.y = 64;
                        bomb->spawn.values.spawnValue = g_entityStats[self->type][2].contactDamage;
                        bomb->spawn.values.spawnValue2 = -1;
                    }
                }
                self->phase++;
                return;
            }
            break;
        case 3:
            if ((signed char)self->animationStatus & ANIMATION_FINISHED) {
                self->phase = 1;
                if (data->throwsLeft == 0) {
                    self->animation = 0;
                    data->throwTimer = (NEXT_RANDOM2() & 0xf) + 45;
                    self->phase = 4;
                    return;
                }
            }
            break;
        case 4:
            if (--data->throwTimer == 0) {
                self->phase = 0;
            }
            break;
    }
}

/* 0x800F0D84 */
int16_t g_servbotBombMissDistances[4] = {
    128,
    -128,
    256,
    -256,
};
