#include "actor_animation_status.h"
#include "angles.h"
#include "audio_listener.h"
#include "callbacks_entity.h"
#include "common_model_work_views.h"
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
#include "life_and_energy.h"
#include "menu_data.h"
#include "minimap_runtime_state.h"
#include "models_misc.h"
#include "player.h"
#include "player_position_words.h"
#include "player_struct.h"
#include "player_views.h"
#include "random.h"
#include "reaverbot_functions.h"
#include "scalar_types.h"
#include "scene_spawn_helpers.h"
#include "sera.h"
#include "sharukurusu_tarble.h"
#include "shop_menu.h"
#include "stage_data.h"
#include "world_functions.h"
#include "world_units.h"
#include "wrapped_weapon_updates.h"
#include "zimmerman_variant1_steps.h"
#include "sound_names.h"
#include "entity_allocators.h"
#include "entity_model_parts.h"

/* 0x800EF068 */
void Sharukurusu_JumpThenChooseMove(Actor *self)
{
    EntityPosition *selfPosition;
    SharukurusuData *data = (SharukurusuData *)&self->data;
    int playerDistance;
    int headingDelta;
    switch (self->phase) {
        case 0:
            if ((self->animationEvents & 1) != 0) {
                self->velocity.y = -768;
                self->velocity.z = -640;
                data->status |= SHARUKURUSU_AIRBORNE;
                self->phase++;
                PlaySoundAt(SOUND_SHARUKURUSU_JUMP, &self->position.coordinates);
            }
            break;
        case 1:
            MoveEntityLocal((struct EntityBody *)self, 0, self->velocity.y, self->velocity.z);
            self->velocity.y += self->acceleration.y;
            Sharukurusu_MoveWithCollision(self);
            if ((data->signalBits & SHARUKURUSU_CONTACT_WALL) != 0) {
                self->velocity.z = 0;
            }
            if ((data->signalBits & SHARUKURUSU_CONTACT_LANDED) != 0) {
                self->animation = 7;
                data->status &= ~SHARUKURUSU_AIRBORNE;
                self->phase++;
            }
            break;
        case 2:
            if ((signed char)self->animationStatus < 0) {
                selfPosition = &self->position.coordinates;
                playerDistance = GetDistance3D(&g_player.position.coordinates, selfPosition);
                if (playerDistance > 1024) {
                    headingDelta = ShortestAngleDelta12(self->rotation.heading,
                                                        GetHeadingTo(&g_player.position.coordinates, selfPosition));
                    self->spawn.settings.spawnSetting = 2;
                    self->step = 2;
                    self->phase = 0;
                    data->timer = 0;
                    if ((self->flags & ENTITY_VISIBLE) == 0) {
                        data->status |= SHARUKURUSU_FADING_IN;
                    }
                    if (headingDelta >= ANGLE_45) {
                        self->animation = 13;
                        self->step = 3;
                    } else if (headingDelta <= -ANGLE_45) {
                        self->animation = 14;
                        self->step = 3;
                    }
                } else if (playerDistance < 512) {
                    headingDelta = ShortestAngleDelta12(self->rotation.heading,
                                                        GetHeadingTo(&g_player.position.coordinates, selfPosition));
                    self->spawn.settings.spawnSetting = 6;
                    self->step = 6;
                    self->phase = 0;
                    if ((self->flags & ENTITY_VISIBLE) == 0) {
                        data->status |= SHARUKURUSU_FADING_IN;
                    }
                    if (headingDelta >= ANGLE_45) {
                        self->animation = 13;
                        self->step = 3;
                    } else if (headingDelta <= -ANGLE_45) {
                        self->animation = 14;
                        self->step = 3;
                    }
                } else {
                    headingDelta = ShortestAngleDelta12(self->rotation.heading,
                                                        GetHeadingTo(&g_player.position.coordinates, selfPosition));
                    self->spawn.settings.spawnSetting = 1;
                    self->step = 1;
                    self->phase = 0;
                    data->frameCount = 0;
                    if ((self->flags & ENTITY_VISIBLE) == 0) {
                        data->status |= SHARUKURUSU_FADING_IN;
                    }
                    if (headingDelta >= ANGLE_45) {
                        self->animation = 13;
                        self->step = 3;
                    } else if (headingDelta <= -ANGLE_45) {
                        self->animation = 14;
                        self->step = 3;
                    }
                }
            }
            break;
    }
}

/* 0x800EFA48 */
void Sharukurusu_Die(Actor *self)
{
    uint8_t phase;
    EntityStats *stats;
    int moveHeading;
    SharukurusuData *data = (SharukurusuData *)&self->data;
    PartPosition *partPosition;
    Model *explosion;
    stats = g_entityStats[self->type] + self->statsRow;
    phase = self->phase;
    if (phase < 2) {
        moveHeading =
            (phase == 0 ? (uint16_t)self->rotation.heading + ANGLE_180 : (uint16_t)self->rotation.heading) & ANGLE_MASK;
        MovePositionAtHeading(&self->position.coordinates, moveHeading, 0, (int)self->velocity.y,
                              (int)self->velocity.z);
        self->velocity.y += self->acceleration.y;
        Sharukurusu_MoveWithCollision(self);
        if ((data->signalBits & SHARUKURUSU_CONTACT_WALL) != 0) {
            self->velocity.z = 0;
        }
        if ((data->signalBits & SHARUKURUSU_CONTACT_LANDED) != 0) {
            if (self->phase == 0) {
                self->animation = 9;
            } else {
                self->animation = 11;
            }
            self->phase = 2;
            return;
        }
    } else if (phase < 3) {
        if (((signed char)self->animationStatus < 0) && (self->subPhase == 0)) {
            data->timer = 30;
            self->phase++;
            self->subPhase++;
            partPosition = GetModelPartPosition(self, 0);
            explosion = CreateCommonModel();
            if (explosion != 0) {
                explosion->flags = 1;
                explosion->type = 8;
                explosion->variant = 0;
                explosion->spawnFlags |= 2;
                explosion->position.components.x.parts.units = partPosition->x;
                explosion->position.components.y.parts.units = partPosition->y;
                explosion->position.components.z.parts.units = partPosition->z;
                explosion->spawn.values.spawnValue = 0x60;
                explosion->spawn.values.spawnValue2 = 0x3c;
                return;
            }
        }
    } else if (data->timer != 0) {
        if ((data->timer & 1) != 0) {
            self->tint = 0x421f;
        }
        data->timer--;
        if (data->timer < 30) {
            data->status |= SHARUKURUSU_HARMLESS;
            return;
        }
    } else {
        self->state = 2;
        CountEnemyDefeat();
        if (*(uint16_t *)&g_currentStage != 0xb4f) {
            DropPickups(&self->position.coordinates, (uint32_t)stats->dropTable);
        }
    }
}

/* 0x800F003C */
uint8_t Sharukurusu_CheckPlayerBehind(Actor *self)
{
    int heading;
    short playerAngle;
    short selfAngle;
    heading = GetHeadingTo(&self->position.coordinates, &g_playerEntity.position.coordinates);
    playerAngle = (heading - g_playerEntity.rotation.heading + ANGLE_45) & ANGLE_MASK;
    selfAngle = (heading - self->rotation.heading + ANGLE_225) & ANGLE_MASK;
    if (selfAngle <= ANGLE_90 && playerAngle <= ANGLE_90) {
        return 1;
    }
    return 0;
}
