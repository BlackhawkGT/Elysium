#include "frame_counter.h"
#include "bal_kacche.h"
#include "callbacks_entity.h"
#include "effects_small.h"
#include "entity.h"
#include "entity_stats.h"
#include "fixed_point.h"
#include "flag_names.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "long_vector_views.h"
#include "menu_data.h"
#include "minimap_runtime_state.h"
#include "model_part_transform_views.h"
#include "player_position_words.h"
#include "player_views.h"
#include "random.h"
#include "reaverbot_functions.h"
#include "scalar_types.h"
#include "scene_objects.h"
#include "scene_spawn_helpers.h"
#include "struct_copies.h"
#include "weapon_functions.h"
#include "world_functions.h"
#include "wrapped_weapon_updates.h"
#include "zimmerman_variant1_steps.h"
#include "bal_kacche_defense_actions.h"
#include "bal_kacche_saul_kada_states.h"
#include "player_struct.h"
#include "state_tables.h"
#include "units.h"
#include "sound_names.h"
#include "entity_allocators.h"

/* 0x800F3C20 */
void BalKacche_SaulKada_FlyUntilImpact(Actor *self)
{
    uint32_t collision;
    BalKaccheSaulKadaData *data = BAL_KACCHE_SAUL_KADA_DATA(self);
    self->velocity.y += self->acceleration.y;
    MoveEntityLocal((struct EntityBody *)self, 0, (int)self->velocity.y, (int)self->velocity.z);
    if ((((data->hits[0].flags & HIT_BODY) == 0) && ((data->hits[1].flags & HIT_BODY) == 0)) &&
        (collision = MoveEntityWithMapCollision((struct EntityBody *)self), (collision & 5) == 0)) {
        return;
    }
    self->step = 2;
    self->phase = 0;
    *(volatile uint8_t *)(&self->animation) = 0xc;
    data->extra.timer = 45;
    data->status |= BAL_KACCHE_DYING;
}

/* 0x800F3B38 */
void BalKacche_SaulKada_HoldWhileLifted(Actor *self)
{
    uint32_t result;
    LongVectorHalves throwVelocity;
    BalKaccheSaulKadaData *data = BAL_KACCHE_SAUL_KADA_DATA(self);
    Player *player = &g_player;
    PlaceLiftedEntity((struct EntityBody *)self, 0, 0, 0);
    result = GetLiftedEntityRelease(self);
    if (result != 0) {
        if (result == 1) {
            BuildOrientationFromVector(&throwVelocity.vector, 0, -640, -1024);
            self->velocity.x = 0;
            self->velocity.y = throwVelocity.halves.y.low;
            self->velocity.z = throwVelocity.halves.z.low;
        } else {
            self->velocity.x = 0;
            self->velocity.y = 0;
            self->velocity.z = 0;
        }
        self->acceleration.y = 64;
        self->rotation.heading = player->rotation.heading;
        self->rotation.roll = 0;
        self->rotation.pitch = 0;
        self->airborne = 0;
        SetEntityPrevPositionToPlayer((struct EntityBody *)self);
        self->phase++;
        data->status |= 2;
        BalKacche_SaulKada_FlyUntilImpact(self);
    }
}

/* 0x800F38D4 */
void BalKacche_SaulKada_TurnIntoFlyingForm(Actor *self)
{
    Actor *spawnedActor;
    Unit *spawnedUnit;
    ShortVector partPoint;
    ShortVector center;
    uint32_t random;
    BalKaccheSaulKadaData *data = BAL_KACCHE_SAUL_KADA_DATA(self);
    if (self->phase == 0) {
        if (data->extra.timer != 0) {
            data->extra.timer--;
        } else {
            self->state = 2;
            PlaySoundAt(SOUND_BAL_KACCHE_TRANSFORM, &self->position.coordinates);
            spawnedActor = CreateActor();
            if (spawnedActor != 0) {
                spawnedActor->flags = 1;
                spawnedActor->type = 0x67;
                spawnedActor->subtype = 1;
                spawnedActor->variant = 1;
                spawnedActor->statsRow = self->statsRow;
                spawnedActor->spawnFlags |= 2;
                spawnedActor->position = self->position;
                COPY_FACING(spawnedActor->rotation, self->rotation);
                spawnedActor->spawn.settings.spawnSetting4 = 1;
            }
        }
        if (((uint16_t)data->extra.timer & 3) == 0) {
            spawnedUnit = CreateCommonUnit();
            if (spawnedUnit != 0) {
                spawnedUnit->flags = 1;
                spawnedUnit->type = 0;
                spawnedUnit->subtype = 0;
                spawnedUnit->variant = 0;
                spawnedUnit->engineFlags |= ENGINE_KEEP_ON_AREA_CHANGE;
                partPoint.x = 0;
                partPoint.y = 0;
                partPoint.z = 0;
                TransformPointByModelPart(self, 0, &partPoint, &center);
                random = NEXT_RANDOM2();
                spawnedUnit->position.x = (short)(((random & 0x7f) - 64) * 384 >> 8) + center.x;
                random = NEXT_RANDOM2();
                spawnedUnit->position.y = (short)(((random & 0x7f) - 64) * 384 >> 8) + center.y;
                random = NEXT_RANDOM2();
                spawnedUnit->position.z = (short)(((random & 0x7f) - 64) * 384 >> 8) + center.z;
                random = NEXT_RANDOM2();
                spawnedUnit->spawn.settings.spawnSetting = (random & 0x7f) + 0x40;
            }
        }
    }
}

/* 0x800F3224 */
void BalKacche_SaulKada_RunStep(Actor *self)
{
    /* Dead code - this stack space is never used. */
    uint8_t unused[8];
    BalKaccheSaulKadaData *data = BAL_KACCHE_SAUL_KADA_DATA(self);
    uint32_t hit;
    if (data->slowTimer != 0 && (g_frameCounter & 1) != 0) {
        data->slowTimer--;
    }
    if (((data->hits[0].flags & HIT_FROM_PLAYER) != 0 || (data->hits[1].flags & HIT_FROM_PLAYER) != 0) &&
        (data->status & BAL_KACCHE_DYING) == 0) {
        self->tint = ENTITY_TINT_FLASH;
        PlaySoundAt(SOUND_ENEMY_HIT, &self->position.coordinates);
        if ((data->hits[0].flags & HIT_FROM_PLAYER) != 0) {
            hit = data->hits[0].flags;
        } else {
            hit = data->hits[1].flags;
        }
        if ((data->status & BAL_KACCHE_SAUL_KADA_HANGING) == 0) {
            if (AddEntityLife(self, -(int)(hit & HIT_DAMAGE)) != 0) {
                self->step = 2;
                self->phase = 0;
                self->animation = 12;
                data->status |= BAL_KACCHE_DYING;
                data->extra.timer = 45;
            }
        } else {
            data->status |= BAL_KACCHE_SAUL_KADA_DROP;
        }
    } else if ((data->status & BAL_KACCHE_LIFTED) == 0 && TryPlayerLiftEntity(self, 0) != 0) {
        data->status |= BAL_KACCHE_LIFTED;
        self->step = 3;
        self->phase = 0;
        self->animation = 11;
    }
    g_balKaccheSaulKadaSteps[self->step](self);
}

/* 0x800F100C */
void BalKacche_SaulKada_CircleAndShoot(Actor *self)
{
    EntityStats *stats;
    SceneObject *shot;
    short oldHeading;
    short heading;
    PaddedShortVector partPoint;
    PaddedShortVector muzzle;
    stats = g_entityStats[self->type] + self->variant * 2 + self->statsRow;
    switch (self->phase) {
        case 0:
            self->animation = 0;
            self->phase++;
            break;
        case 1:
            self->rotation.heading -= 16;
            MoveEntityLocal((struct EntityBody *)self, 0, 0, -34);
            if (GetDistanceXZ(&self->position.coordinates, &g_player.position.coordinates) < 1024) {
                self->phase++;
                if ((signed char)IsInFacingArc((struct EntityBody *)self, &g_player.position.coordinates, 64) != 0) {
                    self->animation = 8;
                    break;
                }
                oldHeading = self->rotation.heading;
                heading = GetHeadingTo(&g_player.position.coordinates, &self->position.coordinates);
                TurnEntityToward((struct EntityBody *)self, heading, 64);
                if (oldHeading - self->rotation.heading >= 0) {
                    self->animation = 4;
                } else {
                    self->animation = 2;
                }
                self->phase++;
            }
            break;
        case 2:
            if ((signed char)self->animationStatus < 0) {
                if (self->animation == 2) {
                    self->animation = 3;
                } else {
                    self->animation = 5;
                }
                self->phase++;
            }
            break;
        case 3:
            if (GetDistanceXZ(&self->position.coordinates, &g_player.position.coordinates) < 1536) {
                if ((signed char)IsInFacingArc((struct EntityBody *)self, &g_player.position.coordinates, 64) != 0) {
                    self->animation = 8;
                    self->phase++;
                } else {
                    heading = GetHeadingTo(&g_player.position.coordinates, &self->position.coordinates);
                    TurnEntityToward((struct EntityBody *)self, heading, 64);
                }
            }
            break;
        case 4:
            heading = GetHeadingTo(&g_player.position.coordinates, &self->position.coordinates);
            TurnEntityToward((struct EntityBody *)self, heading, 64);
            if ((signed char)self->animationStatus < 0) {
                self->animation = 10;
                self->phase++;
            } else {
                MoveEntityLocal((struct EntityBody *)self, 0, 0, -35);
            }
            break;
        case 5:
            if (GetDistanceXZ(&self->position.coordinates, &g_player.position.coordinates) < 1536) {
                heading = GetHeadingTo(&g_player.position.coordinates, &self->position.coordinates);
                TurnEntityToward((struct EntityBody *)self, heading, 64);
                if ((signed char)self->animationStatus < 0) {
                    shot = CreateStageObject();
                    if (shot != 0) {
                        shot->flags = 1;
                        shot->spawnFlags |= 2;
                        shot->type = 5;
                        shot->variant = 0;
                        partPoint.x = 0;
                        partPoint.y = 0;
                        partPoint.z = -128;
                        TransformPointByModelPart(self, 0, &partPoint, &muzzle);
                        shot->position.components.x.parts.units = muzzle.x;
                        shot->position.components.y.parts.units = muzzle.y;
                        shot->position.components.z.parts.units = muzzle.z;
                        shot->rotation.pitch = self->rotation.pitch;
                        shot->rotation.heading = self->rotation.heading;
                        shot->rotation.roll = self->rotation.roll;
                        *(uint16_t *)&shot->spawn.values.spawnValue = stats->attackDamage;
                        shot->spawn.settings.spawnSetting3 = (g_frameCounter & 2) >> 1;
                        shot->spawn.settings.spawnSetting4 = 0x18;
                        shot->velocity.z = -640;
                        shot->sizeGrowthData.sizeGrowth = 16;
                        shot->moveHeading = 48;
                    }
                }
            } else {
                self->animation = 9;
                self->phase++;
            }
            break;
        case 6:
            if ((signed char)self->animationStatus < 0) {
                self->animation = 0;
                self->phase = 1;
            } else {
                MoveEntityLocal((struct EntityBody *)self, 0, 0, -192);
            }
            break;
    }
    BalKacche_SaulKada_MoveWithCollision(self);
}

extern ActorFunc g_balKaccheSaulKadaCarriedPhases[];

/* 0x800F3AFC */
void BalKacche_SaulKada_Carried(Actor *self)
{
    g_balKaccheSaulKadaCarriedPhases[self->phase](self);
}
