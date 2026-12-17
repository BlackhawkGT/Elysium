#include "callbacks_entity.h"
#include "common_unit_work.h"
#include "entity.h"
#include "entity_helpers.h"
#include "entity_stats.h"
#include "event_scene.h"
#include "fixed_point.h"
#include "flag_names.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "geetz_wingtip_trail_work.h"
#include "models_misc.h"
#include "player_record.h"
#include "scalar_types.h"
#include "state_tables.h"
#include "sound_names.h"
#include "entity_allocators.h"
#include "world_functions.h"

/* 0x800F602C */
void Mutti_Init(Model *self)
{
    EntityStats *stats;
    SmallEntity *child;
    int life, index, oldIndex;
    if (!AttachEntityModelDefault(self)) {
        RemoveModel(self);
        return;
    }
    self->flags |= ENTITY_DRAWN_OFF_SCREEN;
    stats = VariantStatsOf(self->type);
    life = (int)stats->life << 4;
    self->maxLife = (uint16_t)life;
    self->life = (uint16_t)life;
    (*(uint32_t *)&self->velocity) = 0;
    (*(uint32_t *)&self->velocity.z) = 0;
    self->rotation.roll = 0;
    self->rotation.pitch = 0;
    self->acceleration.y = -1;
    (*(uint32_t *)&self->pitchSpeed) = 0;
    self->airborne = 0;
    self->onEntity = 0;
    self->collisionShape = &g_muttiCollisionShape;
    self->extraCollisionShapes = 0;
    self->extraCollisionShapeCount = 0;
    ZeroWordRange(&self->data, &self->data.words[3]);
    if (self->variant == 0) {
        index = 1;
        do {
            child = CreateSmallEntity();
            if (child) {
                child->flags = 1;
                child->type = 0xa;
                child->variant = (uint8_t)index;
                child->spawnFlags |= 2;
                child->spawn.settings.spawnSetting = self->index;
            }
            oldIndex = index;
            index--;
        } while (oldIndex != 0);
        ShowTopLifeGauge((struct EntityBody *)self, 2, 3, 0xffa020);
    }
    ENTITY_START_STATE(self, 1);
}

/* 0x800F73E8 */
int Mutti_TakeDamage(Model *self)
{
    MuttiData *data = MUTTI_DATA(self);
    int result;
    int maxLife;
    uint32_t hit;
    int damage;
    Model *smoke;
    result = 0;
    hit = data->hit.flags;
    maxLife = *(short *)&self->maxLife;
    damage = hit & 0xfff;
    if (data->hitCooldown == 0 && damage != 0 && (hit & HIT_FROM_PLAYER) != 0) {
        self->tint = ENTITY_TINT_FLASH;
        if ((hit & HIT_HEAVY) != 0) {
            PlaySoundAt(SOUND_ENEMY_HIT_HARD, &self->position.coordinates);
            data->hitCooldown = 15;
        } else {
            PlaySoundAt(SOUND_ENEMY_HIT, &self->position.coordinates);
        }
        if (AddEntityLife(self, -damage) != 0) {
            result = 1;
        }
        switch (data->mode) {
            case 0:
                if (self->life < maxLife >> 2) {
                    smoke = CreateStageModel();
                    if (smoke != 0) {
                        smoke->flags = 1;
                        smoke->type = 3;
                        smoke->subtype = 0;
                        smoke->variant = 9;
                        smoke->spawnFlags |= 2;
                        smoke->position.coordinates = self->position.coordinates;
                        smoke->spawn.spawnSettings = 0;
                        FLYING_SMOKE_DATA(smoke)->owner = (EntityBody *)self;
                        data->mode = 1;
                        if (result == 0) {
                            result = 2;
                        }
                    }
                }
                break;
            case 1:
                if (self->life < maxLife >> 3) {
                    data->smokeModels[0] = (uint8_t)Mutti_SpawnDamagedShipSmoke(self, g_muttiDamagedShipSmokePoints[0]);
                    data->smokeModels[1] = (uint8_t)Mutti_SpawnDamagedShipSmoke(self, g_muttiDamagedShipSmokePoints[1]);
                    data->mode = 2;
                    if (result == 0) {
                        result = 2;
                    }
                }
                break;
        }
        if (self->life < (int)(g_entityVariantStats[self->type]->stunDamage << 4)) {
            SetGameFlag(0x684);
        }
    }
    return result;
}

CollisionShape g_muttiCollisionShape = { -200, 200, -200, 200, -200, 200 };
