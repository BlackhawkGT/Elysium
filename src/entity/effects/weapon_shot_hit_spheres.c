#include "weapon_shot_hit_spheres.h"
#include "effects_small.h"
#include "entity.h"
#include "fixed_point.h"
#include "flag_names.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "geetz_wingtip_trail_work.h"
#include "hit_record.h"
#include "mammoo.h"
#include "scalar_types.h"
#include "state_tables.h"
#include "drache_ships.h"
#include "player_position_words.h"
#include "sera.h"
#include "stage_data.h"
#include "world_map_work_view.h"
#include "wrapped_weapon_updates.h"
#include "entity_allocators.h"

/* 0x8010A730 */
void AddEffectHitSphere(Effect *effect, PlayerWeaponData *data)
{
    uint16_t position[4];
    HitRecord *work = &effect->hit;
    position[0] = effect->position.components.x.parts.units;
    position[1] = effect->position.components.y.parts.units;
    position[2] = effect->position.components.z.parts.units;
    AddHitSphere(position, work, ((uint32_t)effect->index << 24) | (HIT_RECORD_CONTACT_POINT | 0x200010),
                 data->attack | HIT_FROM_PLAYER);
    effect->hit.flags = 0;
    effect->hit.x = effect->previousPosition.x.parts.units;
    effect->hit.z = effect->previousPosition.z.parts.units;
}

/* 0x800D0914 */
void MegaBusterShot_AddHitSphere(Effect *self, PlayerWeaponData *data)
{
    uint16_t position[4];
    HitRecord *work = &self->hit;
    int hitClass;
    position[0] = self->position.components.x.parts.units;
    position[1] = self->position.components.y.parts.units;
    position[2] = self->position.components.z.parts.units;
    hitClass = HIT_CLASS_PLAYER_ATTACK | HIT_RECORD_CONTACT_POINT;
    AddHitSphere(position, work, ((uint32_t)self->index << 24) | (((int)(data->level * 8 + 32) >> 2) | hitClass),
                 data->attack | HIT_FROM_PLAYER);
    self->hit.flags = 0;
    self->hit.x = self->previousPosition.x.parts.units;
    self->hit.z = self->previousPosition.z.parts.units;
}

/* 0x8010A778 */
void ReflectorArmShot_AddHitSphere(Effect *self, PlayerWeaponData *data)
{
    uint16_t position[4];
    HitRecord *work = &self->hit;
    int hitClass;
    position[0] = self->position.components.x.parts.units;
    position[1] = self->position.components.y.parts.units;
    position[2] = self->position.components.z.parts.units;
    hitClass = HIT_CLASS_PLAYER_ATTACK | HIT_RECORD_CONTACT_POINT;
    AddHitSphere(position, work, ((uint32_t)self->index << 24) | (((int)(data->level * 8 + 16) >> 2) | hitClass),
                 data->attack | HIT_FROM_PLAYER);
    self->hit.flags = 0;
    self->hit.x = self->previousPosition.x.parts.units;
    self->hit.z = self->previousPosition.z.parts.units;
}

/* 0x8010A7C8 */
void GroundCrawlerShot_AddHitSphere(Effect *self, PlayerWeaponData *data)
{
    uint16_t position[4];
    HitRecord *work = &self->hit;
    position[0] = self->position.components.x.parts.units;
    position[1] = self->position.components.y.parts.units;
    position[2] = self->position.components.z.parts.units;
    AddHitSphere(position, work, ((uint32_t)self->index << 24) | (HIT_RECORD_CONTACT_POINT | 0x200008),
                 data->attack | HIT_FROM_PLAYER);
    self->hit.flags = 0;
    self->hit.x = self->previousPosition.x.parts.units;
    self->hit.z = self->previousPosition.z.parts.units;
}

/* 0x8010A840 */
void GroundCrawlerShot_SpawnExplosion(Effect *source, PlayerWeaponData *data)
{
    Model *explosion;
    explosion = CreateCommonModel();
    if (explosion != 0) {
        explosion->flags = 1;
        explosion->type = 7;
        explosion->variant = 1;
        explosion->spawnFlags |= 1;
        explosion->position = source->position;
        explosion->spawn.values.spawnValue = data->level * 16 + 128;
        explosion->spawn.values.spawnValue2 = (data->level + 2) * 2;
    }
}
