#include "frame_counter.h"
#include "angles.h"
#include "callbacks.h"
#include "callbacks_entity.h"
#include "common_unit_work.h"
#include "drache_ships.h"
#include "entity.h"
#include "entity_stats.h"
#include "event_scene.h"
#include "fixed_point.h"
#include "flag_names.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "geetz_wingtip_trail_work.h"
#include "map_piece.h"
#include "menu_data.h"
#include "model_state_views.h"
#include "models_misc.h"
#include "object_functions.h"
#include "player.h"
#include "player_hit_views.h"
#include "player_position_words.h"
#include "player_views.h"
#include "random.h"
#include "render_data.h"
#include "save_state_views.h"
#include "scalar_types.h"
#include "scene_data.h"
#include "scene_entity_functions.h"
#include "sera.h"
#include "stage_data.h"
#include "state_tables.h"
#include "struct_copies.h"
#include "weapon_functions.h"
#include "world_functions.h"
#include "entity_state_dispatch.h"
#include "entity_pool_updates.h"
#include "sound_names.h"

/* 0x800F6DD0 */
void Stalactite_ShakeWhenHit(Model *self)
{
    StalactiteData *data = STALACTITE_DATA(self);
    if (data->timer == 0) {
        if ((short)self->maxLife > self->life) {
            self->life++;
        }
        data->timer = 60;
    } else {
        data->timer--;
    }
    if ((data->flags & 1) == 0) {
        return;
    }
    switch (self->phase) {
        case 0:
            self->phase++;
            self->subPhase = 3;
            self->velocity.y = 0;
            self->acceleration.y = 192;
            self->velocity.x = 0;
            data->shakesLeft = 89;
            self->position.components.x.value = -0x4000000;
            self->position.components.y.value = -0x1000000;
            self->position.components.z.value = -0x6000000;
        case 1:
            self->rotation.heading = (uint16_t)g_cameraState.rotation.angles.yaw + ANGLE_180;
            MoveEntityLocal((struct EntityBody *)self, self->velocity.x, 0, 0);
            self->rotation.heading = data->heading;
            if (self->subPhase < 5) {
                self->velocity.x = 32;
                self->subPhase++;
                data->shakesLeft--;
            } else {
                if (self->subPhase < 9) {
                    self->velocity.x = -32;
                    self->subPhase++;
                    data->shakesLeft--;
                    if (self->subPhase > 8) {
                        self->subPhase = 1;
                    }
                }
            }
            if ((signed char)data->shakesLeft == 0) {
                self->phase = 0;
                data->flags &= ~1;
            }
            break;
    }
}

/* 0x800EF31C */
void Stalactite_BounceThenShatter(Model *self)
{
    if (*(signed char *)&self->spawn.settings.spawnSetting != 0) {
        if ((g_frameCounter & 3) == 0) {
            self->flags &= ~ENTITY_VISIBLE;
        } else {
            self->flags |= ENTITY_VISIBLE;
        }
    }
    if (self->phase == 0) {
        MoveEntityLocal((struct EntityBody *)self, self->velocity.x, self->velocity.y, self->velocity.z);
        if (self->velocity.y < 1536) {
            self->velocity.y += self->acceleration.y;
        }
        if (self->position.components.y.parts.units >= 0) {
            if (*(signed char *)&self->spawn.settings.spawnSetting != 0) {
                self->phase = 1;
                self->spawn.settings.spawnSetting2--;
                self->velocity.y = -(self->velocity.y / 2);
                return;
            }
            self->state = 2;
            SpawnFourStalactitePieces(self);
            PlaySoundAt(SOUND_STALACTITE_SHATTER, &self->position.coordinates);
            return;
        }
    } else {
        MoveEntityLocal((struct EntityBody *)self, self->velocity.x, self->velocity.y, self->velocity.z);
        if (self->velocity.y < 1536) {
            self->velocity.y += self->acceleration.y;
        }
        if (self->position.components.y.parts.units >= 0) {
            if (*(signed char *)&self->spawn.settings.spawnSetting2 == 0) {
                self->state = 2;
                return;
            }
            self->phase = 0;
        }
    }
}

/* 0x800F6AC0 */
void Stalactite_Init(Model *self)
{
    int type;
    EntityStats *stats;
    int life;
    int attached;
    StalactiteData *data = STALACTITE_DATA(self);
    attached = AttachEntityModelVariant(self, &self->variant);
    if (attached == 0) {
        RemoveModel(self);
        return;
    }
    type = self->type;
    self->flags |= ENTITY_VISIBLE;
    self->airborne = 0;
    self->onEntity = 0;
    self->mapCollision = 0;
    self->entityCollision = 0;
    stats = VariantStatsOf(type);
    life = stats->life << 1;
    self->maxLife = life;
    self->life = life;
    data->damageTaken = 0;
    data->timer = 60;
    data->hit.flags = 0;
    data->heading = self->rotation.heading;
    self->state++;
}

/* 0x800EF058 */
void Stalactite_Variant1_Init(Model *self)
{
    int type;
    uint32_t randomX, randomY, randomZ;
    int life;
    uint32_t result;
    StalactiteData *data = STALACTITE_DATA(self);
    result = AttachEntityModelVariant(self, &self->variant);
    if (result == 0) {
        RemoveModel(self);
        return;
    }
    self->flags |= ENTITY_VISIBLE;
    type = self->type;
    self->airborne = 0;
    self->onEntity = 0;
    self->collisionShape = &g_stalactiteCollisionShape;
    self->entityCollision = 0;
    life = g_entityVariantStats[type][self->subtype].life;
    self->maxLife = life;
    self->life = life;
    if (*(signed char *)&self->spawn.settings.spawnSetting != 0) {
        randomX = NEXT_RANDOM2();
        self->scale.x = (randomX & 0x1ff) + 1793;
        randomY = NEXT_RANDOM2();
        self->scale.y = (randomY & 0x1ff) + 1793;
        randomZ = NEXT_RANDOM2();
        self->scale.z = (randomZ & 0x1ff) + 1793;
        if (*(signed char *)&self->spawn.settings.spawnSetting == 1) {
            self->spawn.settings.spawnSetting2 = 3;
        } else {
            self->spawn.settings.spawnSetting2 = 2;
        }
    }
    self->phase = 0;
    self->subPhase = 3;
    if (*(signed char *)&self->spawn.settings.spawnSetting != 2) {
        self->velocity.y = 0;
    }
    self->acceleration.y = 192;
    *(uint8_t *)&data->timer = 89;
    data->hit.flags = 0;
    self->state++;
}

/* 0x800EBC08 in DAT/ST09T.BIN */
void RemoveModelState(Model *self)
{
    RemoveModel(self);
}

/* 0x800D49B8 */
void FlipUpDoor_Remove(Model *self)
{
    RemoveModel(self);
}

/* 0x800D25F4 */
void SlidingDoubleDoorFixedWidth_Remove(Model *self)
{
    RemoveModel(self);
}

/* 0x800D21B0 */
void SlidingDoubleDoor_Remove(Model *self)
{
    RemoveModel(self);
}

/* 0x800D1C58 */
void DoubleSwingingDoor_Remove(Model *self)
{
    RemoveModel(self);
}

/* 0x800D184C */
void SwingingDoor_Remove(Model *self)
{
    RemoveModel(self);
}

/* 0x800ED810 */
void AfterForbiddenIslandProps_Remove(Model *self)
{
    RemoveModel(self);
}

/* 0x800EEDF0 */
void BonneDrache_SulphurBottomSpinner_Remove(Model *self)
{
    RemoveModel(self);
}

/* 0x800F6DB8 */
void DebrisChunk_Remove(Model *self)
{
    RemoveModel(self);
}

/* 0x800F7380 */
void DebrisChunk_Remove2(Model *self)
{
    RemoveModel(self);
}

/* 0x800F7F18 */
void SaulKadaRuinsKey_Remove(Model *self)
{
    RemoveModel(self);
}

/* 0x800F7AE0 */
void SaulKadaRuinsKey_Remove2(Model *self)
{
    RemoveModel(self);
}

/* 0x800F6F6C */
void Stalactite_ShakeAndFall(Model *self)
{
    StalactiteData *data = STALACTITE_DATA(self);
    switch (self->phase) {
        case 0:
            self->subPhase = 3;
            self->phase = 1;
            self->velocity.y = 0;
            self->acceleration.y = 192;
            self->velocity.x = 0;
            data->shakesLeft = 89;
        case 1:
            MoveEntityLocal((struct EntityBody *)self, self->velocity.x, 0, 0);
            if (self->subPhase < 5) {
                self->velocity.x = 32;
                self->subPhase++;
                data->shakesLeft--;
            } else {
                if (self->subPhase < 9) {
                    self->velocity.x = -32;
                    self->subPhase++;
                    data->shakesLeft--;
                    if (self->subPhase > 8) {
                        self->subPhase = 1;
                    }
                }
            }
            if ((signed char)data->shakesLeft == 0) {
                self->phase++;
            }
            break;
        case 2:
            if (self->position.components.y.parts.units >= 0) {
                return;
            }
            MoveEntityLocal((struct EntityBody *)self, 0, self->velocity.y, 0);
            self->velocity.y += self->acceleration.y;
            break;
    }
}

/* 0x800EEF48 */
void UpdateStalactite_Variant1(Model *self)
{
    EntityPosition saved;
    short shadowSize;
    self->previousPosition = self->position.coordinates;
    SAVE_PREVIOUS_FACING(self);
    self->wasAirborne = self->airborne;
    self->wasOnEntity = self->onEntity;
    g_stalactiteVariant1States[self->state](self);
    if ((signed char)self->spawn.settings.spawnSetting == 0 && (self->flags & ENTITY_VISIBLE) != 0) {
        saved.y.parts.units = self->position.components.y.parts.units;
        shadowSize = (self->position.components.y.parts.units & 0xfff) / 32 + 16;
        self->position.components.y.parts.units = GetEntityFloorHeight((EntityBody *)self) - 256;
        AddShadow((struct EntityBody *)self, shadowSize, 192, 0);
        self->position.components.y.parts.units = saved.y.parts.units;
    }
}

extern void (*g_stalactiteStates[])(Model *self);

/* 0x800F6A3C */
void UpdateStalactite(Model *self)
{
    self->previousPosition = self->position.coordinates;
    SAVE_PREVIOUS_FACING(self);
    self->wasAirborne = self->airborne;
    self->wasOnEntity = self->onEntity;
    g_stalactiteStates[self->state](self);
}
