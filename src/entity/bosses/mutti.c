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
#include "life_and_energy.h"
#include "menu_data.h"
#include "minimap_runtime_state.h"
#include "models_misc.h"
#include "mutti_tables.h"
#include "player.h"
#include "player_position_words.h"
#include "player_views.h"
#include "random.h"
#include "scalar_types.h"
#include "scene_data.h"
#include "sera.h"
#include "shop_menu.h"
#include "stage_data.h"
#include "struct_copies.h"
#include "weapon_functions.h"
#include "world_functions.h"
#include "entity_allocators.h"
#include "main_resource_bits.h"
void StartVibrationFromShortPoint();


/* 0x800F6CA4 */
void Mutti_ExplodeAndCrash(Model *self)
{
    Model *model;
    SmallEntity *spawnedSmallEntity;
    MuttiData *data = (MuttiData *)&self->data;
    unsigned i;
    WorldPoint blastPoint;
    self->spawn.settings.spawnSetting = 1;
    switch (self->step) {
        case 0:
            self->velocity.y = 0;
            self->pitchSpeed = 0;
            self->rotation.roll = 0;
            self->step = 1;
            for (i = 2; i-- > 0;) {
                int childHandle = data->smokeModels[i];
                if (childHandle != 0) {
                    model = &g_models[childHandle - MODEL_FIRST_INDEX];
                    if (model->flags & ENTITY_ACTIVE) {
                        model->spawn.settings.spawnSetting2 = 1;
                    }
                }
            }
            data->fireTimer = 120;
            spawnedSmallEntity = CreateSmallEntity();
            if (spawnedSmallEntity != 0) {
                spawnedSmallEntity->flags = 1;
                spawnedSmallEntity->type = 0x18;
                spawnedSmallEntity->spawnFlags |= 6;
                spawnedSmallEntity->variant = 0x2c;
                spawnedSmallEntity->spawn.values.spawnValue = 0x168;
            }
            CountEnemyDefeat();
        case 1:
            break;
        default:
            return;
    }
    if (!(data->fireTimer & 3)) {
        blastPoint.x =
            self->position.components.x.value + ((uint32_t)(int)g_muttiBlastOffsets[NEXT_RANDOM2() & 0xf] << 16);
        blastPoint.y =
            self->position.components.y.value + ((uint32_t)(int)g_muttiBlastOffsets[NEXT_RANDOM2() & 0xf] << 16);
        blastPoint.z =
            self->position.components.z.value + ((uint32_t)(int)g_muttiBlastOffsets[NEXT_RANDOM2() & 0xf] << 16);
        model = CreateCommonModel();
        if (model != 0) {
            model->flags = 1;
            model->type = 7;
            model->spawnFlags |= 2;
            model->subtype = 0;
            model->variant = 0;
            *(WorldPoint *)&model->position = blastPoint;
            model->spawn.values.spawnValue = 128;
            model->spawn.values.spawnValue2 = 0;
        }
        model = CreateStageModel();
        if (model != 0) {
            model->flags = 1;
            model->type = 3;
            model->variant = 0;
            model->spawnFlags |= 2;
            *(WorldPoint *)&model->position = blastPoint;
            model->spawn.settings.spawnSetting = 0;
            model->spawn.settings.spawnSetting2 = 0;
            model->spawn.values.spawnValue2 = 4;
        }
        model = CreateStageModel();
        if (model != 0) {
            model->flags = 1;
            model->type = 3;
            model->spawnFlags |= 2;
            model->variant = 0;
            *(WorldPoint *)&model->position = *(WorldPoint *)&self->position;
            model->spawn.settings.spawnSetting = 0;
            model->spawn.settings.spawnSetting2 = 0;
            model->spawn.values.spawnValue2 = 4;
        }
    }
    *(short *)&self->pitchSpeed += 4;
    if (*(short *)&self->pitchSpeed > 384) {
        self->pitchSpeed = 384;
    }
    self->rotation.pitch -= *(short *)&self->pitchSpeed >> 4;
    if (self->rotation.pitch < -896) {
        self->rotation.pitch = -896;
    }
    if (self->rotation.pitch < -64) {
        self->velocity.y += 8;
    }
    self->position.components.y.value += (uint32_t)(int)self->velocity.y << 12;
    if (--data->fireTimer == 0) {
        model = CreateCommonModel();
        if (model != 0) {
            model->flags = 1;
            model->spawnFlags |= 2;
            model->type = 7;
            model->subtype = 0;
            model->variant = 0;
            *(WorldPoint *)&model->position = *(WorldPoint *)&self->position;
            model->spawn.values.spawnValue = 640;
            model->spawn.values.spawnValue2 = 0;
        }
        SetStageFlag(STAGE_FLAG_NINO_SHIP_DOCK_MUTTI_WRECK_GONE);
        RemoveModel(self);
    }
}

/* 0x800F5CC8 */
void UpdateMutti(Model *self)
{
    MuttiData *hits;
    ResidualVector spot;
    ResidualVector capsuleEnd;

    self->previousPosition = self->position.coordinates;
    SAVE_PREVIOUS_FACING(self);
    self->tint = ENTITY_TINT_NORMAL;
    self->wasAirborne = self->airborne;
    g_muttiStates[self->state](self);
    self->wasOnEntity = self->onEntity;
    hits = (MuttiData *)&self->data;
    if ((self->flags & ENTITY_ACTIVE) != 0) {
        if (hits->hitCooldown != 0) {
            hits->hitCooldown--;
        }
        hits->hit.flags = 0;
        hits->hit.x = self->previousPosition.x.parts.units;
        hits->hit.z = self->previousPosition.z.parts.units;
        spot = MakeHeadingVectorXZ(self->rotation.heading, 320);
        spot.x += self->position.components.x.parts.units;
        spot.y += self->position.components.y.parts.units;
        spot.z += self->position.components.z.parts.units;
        capsuleEnd = MakeHeadingVectorXZ(self->rotation.heading, -160);
        capsuleEnd.x += self->position.components.x.parts.units;
        capsuleEnd.y += self->position.components.y.parts.units;
        capsuleEnd.z += self->position.components.z.parts.units;
        AddHitCapsule(&spot.x, 64, &capsuleEnd.x, 64, &hits->hit, (uint32_t)self->index << 24 | 0x401000, HIT_BODY);
        spot = MakeHeadingVectorXZ(self->rotation.heading, 576);
        spot.x += self->position.components.x.parts.units;
        spot.y += self->position.components.y.parts.units + 32;
        spot.z += self->position.components.z.parts.units;
        AddHitSphere(&spot.x, &hits->hit, (uint32_t)self->index << 24 | (HIT_NO_LOCK_ON | 0x400030), HIT_BODY);
        spot = MakeHeadingVectorXZ(self->rotation.heading, -640);
        spot.x += self->position.components.x.parts.units;
        spot.y += self->position.components.y.parts.units;
        spot.z += self->position.components.z.parts.units;
        AddHitSphere(&spot.x, &hits->hit, (uint32_t)self->index << 24 | (HIT_NO_LOCK_ON | 0x400030), HIT_BODY);
        if ((hits->flags & MUTTI_RAM_IMPACT) != 0) {
            spot = MakeHeadingVectorXZ(self->rotation.heading, 832);
            spot.x += self->position.components.x.parts.units;
            spot.y += self->position.components.y.parts.units + 128;
            spot.z += self->position.components.z.parts.units;
            AddHitSphere(&spot.x, &hits->hit, (uint32_t)self->index << 24 | (HIT_NO_LOCK_ON | 0x200040),
                         g_entityVariantStats[self->type]->contactDamage | (HIT_HEAVY | HIT_BODY));
            StartCameraShakeAtShortPosition(8192, 768, 256, 7168, &spot.x);
            StartVibrationFromShortPoint(0x201, 0x208b0, 256, 7168, (const signed short *)(&spot));
            hits->flags &= ~MUTTI_RAM_IMPACT;
        }
        QueueCollisionProbe(self, 1, -1, 0);
    }
}
