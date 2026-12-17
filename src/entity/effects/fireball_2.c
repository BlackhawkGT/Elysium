#include "fireball.h"
#include "struct_copies.h"
#include "callbacks_entity.h"
#include "drache_ships.h"
#include "effects_small.h"
#include "entity.h"
#include "fixed_point.h"
#include "flag_names.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "hit_record.h"
#include "menu_data.h"
#include "minimap_runtime_state.h"
#include "player_position_words.h"
#include "player_views.h"
#include "random.h"
#include "scalar_types.h"
#include "scene_data.h"
#include "scene_entity_functions.h"
#include "scene_objects.h"
#include "sera.h"
#include "stage_data.h"
#include "weapon_functions.h"
#include "world_functions.h"
#include "sound_names.h"
#include "entity_allocators.h"

/* 0x800F07AC */
void Fireball_Burst(SceneObject *self)
{
    SceneObject *shard;
    int i;
    uint16_t spawnAt[3];

    switch (self->variant) {
        case 0:
        case 4:
            spawnAt[0] = self->position.components.x.parts.units;
            spawnAt[1] = self->position.components.y.parts.units;
            spawnAt[2] = self->position.components.z.parts.units;
            Fireball_SpawnBurstSprite(spawnAt);
            break;
        case 1:
            PlaySoundAt(SOUND_LARGE_EXPLOSION, &self->position.coordinates);
            for (i = 0; i < 8; i++) {
                shard = CreateStageObject();
                if (shard != 0) {
                    shard->flags = 1;
                    shard->type = 1;
                    shard->variant = 2;
                    shard->spawnFlags |= 2;
                    shard->position.components.x.value = self->position.components.x.value;
                    shard->position.components.y.value = self->position.components.y.value;
                    shard->position.components.z.value = self->position.components.z.value;
                }
                NEXT_RANDOM2();
                spawnAt[0] = ((g_randomSeed & 0x1f) - 15) * 32 + self->position.components.x.parts.units;
                spawnAt[1] = self->position.components.y.parts.units;
                NEXT_RANDOM2();
                spawnAt[2] = ((g_randomSeed & 0x1f) - 15) * 32 + self->position.components.z.parts.units;
                Fireball_SpawnBurstSprite(spawnAt);
            }
            break;
        case 3:
            spawnAt[0] = self->position.components.x.parts.units;
            spawnAt[1] = self->position.components.y.parts.units;
            spawnAt[2] = self->position.components.z.parts.units;
            Fireball_SpawnBurstSprite(spawnAt);
            for (i = 0; i < 16; i++) {
                shard = CreateStageObject();
                if (shard != 0) {
                    shard->flags = 1;
                    shard->type = 1;
                    shard->variant = 4;
                    shard->spawnFlags |= 2;
                    shard->position.components.x.value = self->position.components.x.value;
                    shard->position.components.y.value = self->position.components.y.value;
                    shard->position.components.z.value = self->position.components.z.value;
                    COPY_FACING(shard->rotation, self->rotation);
                }
            }
            break;
    }
    RemoveObject(self);
}

/* 0x800F063C */
void Fireball_FallWithRandomDrift(SceneObject *self)
{
    ShotHitData *data = (ShotHitData *)&self->data;
    uint32_t mapHits;
    int bounced;
    ShortVector position;
    /* Dead code - this stack space is never used. */
    uint8_t unused[16];

    if (self->step == 0) {
        self->step = 1;
        self->spawn.settings.spawnSetting = 0;
        self->velocity.x = 0;
        self->velocity.y = 1024;
        self->velocity.z = -((NEXT_RANDOM2() & 0xf) << 7);
        self->rotation.heading += ((NEXT_RANDOM2() & 0xf) - 7) * 64;
    }
    MoveEntityLocal((EntityBody *)self, self->velocity.x, self->velocity.y, self->velocity.z);
    mapHits = MoveEntityWithMapCollision((EntityBody *)self);
    bounced = ReflectAnglesOnCollision(&self->rotation, mapHits);
    if (bounced != 0) {
        ENTITY_START_STATE(self, 2);
        return;
    }
    if ((data->hit.flags & HIT_TOUCH) != 0) {
        ENTITY_START_STATE(self, 2);
        return;
    }
    position.x = self->position.components.x.parts.units;
    position.y = self->position.components.y.parts.units;
    position.z = self->position.components.z.parts.units;
    AddHitSphere(&position.x, &data->hit, (uint32_t)self->index << 24 | (HIT_RECORD_CONTACT_POINT | 0xc00008),
                 (HIT_BODY | 1));
    data->hit.flags = 0;
    data->hit.x = self->position.components.x.parts.units;
    data->hit.z = self->position.components.z.parts.units;
    AddFireballSprite(&position.x, 0x2e0000ff, 32, 0);
}

/* 0x800F02F0 */
void Fireball_ScatterEmber(SceneObject *self)
{
    ShotHitData *data = SHOT_HIT_DATA(self);
    PaddedShortVector position;
    /* Dead code - this stack space is never used. */
    uint8_t unused[16];

    if (self->step == 0) {
        self->step = 1;
        self->velocity.x = 0;
        self->acceleration.y = 32;
        self->velocity.y = -((NEXT_RANDOM2() & 7) + 32) * 16;
        self->velocity.z = -(NEXT_RANDOM2() & 0xf) * 16;
        self->rotation.heading = (NEXT_RANDOM2() & 0xf) << 8;
        self->spawn.settings.spawnSetting = NEXT_RANDOM2() & 0x1f;
        self->spawn.settings.spawnSetting2 = 0;
    }
    position.x = self->position.components.x.parts.units;
    position.y = self->position.components.y.parts.units;
    position.z = self->position.components.z.parts.units;
    AddFireballSprite(&position.x, 0x2e40c0ff, (signed char)self->spawn.settings.spawnSetting + 24, 1);
    MoveEntityLocal((EntityBody *)self, self->velocity.x, self->velocity.y, self->velocity.z);
    self->velocity.y += self->acceleration.y;
    if (ReflectAnglesOnCollision(&self->rotation, MoveEntityWithMapCollision((EntityBody *)self)) != 0) {
        ENTITY_START_STATE(self, 2);
        return;
    }
    data->hit.flags = 0;
    data->hit.x = self->position.components.x.parts.units;
    data->hit.z = self->position.components.z.parts.units;
    AddFireballSprite(&position.x, 0x2e4040ff, (signed char)self->spawn.settings.spawnSetting + 48, 1);
}
