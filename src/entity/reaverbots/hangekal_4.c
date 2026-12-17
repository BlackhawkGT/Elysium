#include "frame_counter.h"
#include "angles.h"
#include "callbacks_entity.h"
#include "drache_ships.h"
#include "effects_small.h"
#include "entity.h"
#include "entity_stats.h"
#include "event_scene.h"
#include "fixed_point.h"
#include "flag_names.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "hangekal.h"
#include "hangekal_callbacks.h"
#include "map_collision_ahead.h"
#include "menu_data.h"
#include "minimap_runtime_state.h"
#include "models_misc.h"
#include "player.h"
#include "player_position_words.h"
#include "player_record.h"
#include "player_struct.h"
#include "player_views.h"
#include "random.h"
#include "reaverbot_functions.h"
#include "scalar_types.h"
#include "scene_objects.h"
#include "scene_spawn_helpers.h"
#include "sera.h"
#include "shop_menu.h"
#include "stage_data.h"
#include "stage_spawn_record_views.h"
#include "state_tables.h"
#include "struct_copies.h"
#include "weapon_functions.h"
#include "world_functions.h"
#include "world_units.h"
#include "wrapped_weapon_updates.h"
#include "sound_names.h"
#include "entity_allocators.h"

/* 0x800F2CC0 */
void Hangekal_Variant1_RunAway(Actor *self, HangekalData *data)
{
    int targetHeading;
    int turnLeft;
    int openDirections;
    Unit *effect;
    switch (self->phase) {
        case 0:
            self->velocity.y = 0;
            self->velocity.z = -960;
            self->acceleration.z = -40;
            self->animation = 1;
            g_randomSeed = ((g_randomSeed * 2 + (g_randomSeed >> 31) + 1) ^ RANDOM_SEED_XOR);
            data->timer = g_hangekalVariant1RunTimes[g_randomSeed & 0xf];
            if (self->subPhase) {
                self->phase = 2;
            } else {
                self->phase = 1;
            }
            self->subPhase = 0;
            break;
        case 1:
            targetHeading = GetHeadingTo(&g_player.position.coordinates, &self->position.coordinates) + ANGLE_180;
            data->randomTurn = (g_randomSeed = ((g_randomSeed * 2 + (g_randomSeed >> 31) + 1) ^ RANDOM_SEED_XOR)) & 7;
            if ((data->randomTurn & 6) == 0) {
                data->targetHeading = targetHeading;
            } else if (data->randomTurn & 1) {
                data->targetHeading = targetHeading - ANGLE_45;
            } else {
                data->targetHeading = targetHeading + ANGLE_45;
            }
            self->phase = 4;
            break;
        case 2:
            data->randomTurn = (g_randomSeed = ((g_randomSeed * 2 + (g_randomSeed >> 31) + 1) ^ RANDOM_SEED_XOR)) & 7;
            if ((data->randomTurn & 6) == 0) {
                data->targetHeading = self->rotation.heading;
            } else if (data->randomTurn & 1) {
                data->targetHeading = self->rotation.heading - ANGLE_45;
            } else {
                data->targetHeading = self->rotation.heading + ANGLE_45;
            }
            self->phase = 4;
            self->subPhase = 1;
            break;
        case 4:
            turnLeft = TurnEntityTowardNoSnap((struct EntityBody *)self, data->targetHeading, 32);
            if (turnLeft < 0) {
                turnLeft = -turnLeft;
            }
            if (turnLeft < 32) {
                self->velocity.z = -640;
                self->phase = 7;
            }
            break;
        case 5:
            turnLeft = TurnEntityTowardNoSnap((struct EntityBody *)self, data->targetHeading, 128);
            if (turnLeft < 0) {
                turnLeft = -turnLeft;
            }
            if (turnLeft < 128) {
                self->velocity.z = -640;
                self->phase = 7;
            }
            break;
        case 7:
            if ((self->mapCollision & COLLISION_WALL) != 0) {
                targetHeading = GetHeadingTo(&g_player.position.coordinates, &self->position.coordinates) + ANGLE_180;
                g_randomSeed = ((g_randomSeed * 2 + (g_randomSeed >> 31) + 1) ^ RANDOM_SEED_XOR);
                data->randomTurn = 1 << (g_randomSeed & 3);
                self->phase = 4;
                openDirections = 0;
                if ((TestMoveAhead(self, self->rotation.heading + ANGLE_45, 48) & COLLISION_WALL) == 0) {
                    openDirections = 1;
                }
                if ((TestMoveAhead(self, self->rotation.heading, 48) & COLLISION_WALL) == 0) {
                    openDirections |= 2;
                }
                if ((TestMoveAhead(self, self->rotation.heading - ANGLE_45, 48) & COLLISION_WALL) == 0) {
                    openDirections |= 4;
                }
                if (openDirections != 0) {
                    if (openDirections == 5) {
                        self->rotation.heading += ANGLE_180;
                        self->velocity.y = -578;
                        self->velocity.z = -1184;
                        self->airborne = 1;
                        data->targetHeading = self->rotation.heading;
                        self->animation = 4;
                        self->state = 1;
                        self->step = openDirections;
                        self->phase = 1;
                    } else if (openDirections & 1) {
                        targetHeading = self->rotation.heading + 768;
                    } else if (openDirections & 4) {
                        targetHeading = self->rotation.heading - 768;
                    }
                } else {
                    targetHeading = self->rotation.heading + ((data->randomTurn & 4) ? 1792 : -1792);
                    self->velocity.z = -80;
                    self->phase = 5;
                    data->timer = 1;
                }
                data->targetHeading = targetHeading & ANGLE_MASK;
            } else {
                if (data->timer-- == 0) {
                    g_randomSeed = ((g_randomSeed * 2 + (g_randomSeed >> 31) + 1) ^ RANDOM_SEED_XOR);
                    data->timer = g_hangekalVariant1RunTimes[g_randomSeed & 0xf];
                    self->phase = 2;
                }
                if (self->subPhase != 0 &&
                    GetDistanceXZ(&self->position.coordinates, &g_player.position.coordinates) > 3072) {
                    self->phase = 10;
                }
            }
            break;
        case 10:
            self->velocity.z -= self->acceleration.z;
            if (self->velocity.z >= -64) {
                self->velocity.z = -64;
                data->targetHeading =
                    (g_randomSeed = ((g_randomSeed * 2 + (g_randomSeed >> 31) + 1) ^ RANDOM_SEED_XOR)) & ANGLE_MASK;
                self->phase++;
            }
            break;
        case 11:
            turnLeft = TurnEntityTowardNoSnap((struct EntityBody *)self, data->targetHeading, 128);
            if (turnLeft < 0) {
                turnLeft = -turnLeft;
            }
            if (turnLeft < 128) {
                self->step = 0;
                self->phase = 0;
            }
            break;
    }
    if ((g_frameCounter & 0xf) == 0) {
        g_randomSeed = ((g_randomSeed * 2 + (g_randomSeed >> 31) + 1) ^ RANDOM_SEED_XOR);
        if (g_randomSeed & 1) {
            PlaySoundAt(SOUND_HANGEKAL_RUN, &self->position.coordinates);
        }
    }
    switch (self->phase) {
        case 1:
        case 2:
        case 4:
        case 10:
            if (g_frameCounter & 1) {
                effect = CreateCommonUnit();
                if (effect != 0) {
                    effect->flags = 1;
                    effect->type = 0;
                    effect->variant = 3;
                    effect->spawnFlags |= 5;
                    effect->position.x = self->position.components.x.parts.units;
                    effect->position.y = self->position.components.y.parts.units;
                    effect->position.z = self->position.components.z.parts.units;
                    effect->spawn.values.spawnValue = 0x40;
                }
            }
            break;
    }
    self->rotation.heading &= ANGLE_MASK;
    data->targetHeading &= ANGLE_MASK;
    MoveEntityLocal((struct EntityBody *)self, 0, self->velocity.y, self->velocity.z);
}

/* 0x80103894 */
signed char g_hangekalVariant1RunTimes[16] = {
    30, 15, 30, 45, 30, 15, 30, 45, 15, 30, 45, 30, 15, 30, 45, 30,
};
