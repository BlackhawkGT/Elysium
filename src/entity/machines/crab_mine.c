#include "crab_mine.h"
#include "entity_stats.h"
#include "game_functions.h"
#include "game_globals.h"
#include "random.h"
#include "struct_copies.h"
#include "flag_names.h"
#include "player.h"
#include "entity.h"
#include "player_struct.h"
#include "sound_names.h"
#include "entity_allocators.h"

/* 0x800E71BC */
void UpdateCrabMine(Model *self)
{
    CrabMineData *data = CRAB_MINE_DATA(self);
    EntityStats *stats = g_entityVariantStats[self->type];
    PaddedShortVector center;
    self->previousPosition = self->position.coordinates;
    SAVE_PREVIOUS_FACING(self);
    self->wasAirborne = self->airborne;
    self->wasOnEntity = self->onEntity;
    self->tint = ENTITY_TINT_NORMAL;
    g_crabMineStates[self->state](self);
    if (self->flags & ENTITY_ACTIVE) {
        center.x = self->position.coordinates.x.parts.units;
        center.y = self->position.coordinates.y.parts.units;
        center.z = self->position.coordinates.z.parts.units;
        data->motion.contact.flags = 0;
        data->motion.contact.x = self->previousPosition.x.parts.units;
        data->motion.contact.z = self->previousPosition.z.parts.units;
        AddHitSphere(&center.x, &data->motion.contact, ((unsigned)self->index << 24) | 0x400010,
                     stats->contactDamage | HIT_BODY | HIT_KNOCKDOWN);
        AddShadow((struct EntityBody *)self, 64, 256, 0);
    }
}

/* 0x800E72F8 */
void CrabMine_Init(Model *self)
{
    CrabMineData *data = CRAB_MINE_DATA(self);
    EntityStats *stats;
    unsigned life;
    if (!AttachEntityModelDefault(self)) {
        RemoveModel(self);
        return;
    }
    stats = VariantStatsOf(self->type);
    life = stats->life;
    self->life = (uint16_t)life;
    self->maxLife = (uint16_t)life;
    *(uint32_t *)&self->velocity = 0;
    *(uint32_t *)&self->velocity.z = 0;
    self->rotation.roll = 0;
    self->rotation.pitch = 0;
    self->collisionShape = &g_crabMineCollisionShape;
    self->extraCollisionShapes = 0;
    self->extraCollisionShapeCount = 0;
    self->airborne = 0;
    self->onEntity = 0;
    self->groundEntity = 0;
    self->touchedEntity = 0;
    self->position.coordinates.y.parts.units = GetEntityFloorHeight((EntityBody *)self) - 64;
    ZeroWordRange(data, &self->data.words[3]);
    data->timerData.timer = (signed char)self->spawn.settings.spawnSetting * 1024;
    data->swayFrame = (uint8_t)(NEXT_RANDOM2() % 12);
    ENTITY_START_STATE(self, 1);
}

/* 0x800E7660 */
void CrabMine_Explode(Model *self)
{
    EntityStats *stats = g_entityVariantStats[self->type];
    Model *smoke = CreateCommonModel();
    if (smoke) {
        smoke->flags = 1;
        smoke->type = 7;
        smoke->variant = 0;
        smoke->spawnFlags |= 2;
        smoke->position.coordinates.x.value = self->position.coordinates.x.value;
        smoke->position.coordinates.y.value = self->position.coordinates.y.value;
        smoke->position.coordinates.z.value = self->position.coordinates.z.value;
        smoke->spawn.values.spawnValue = 0x100;
        smoke->spawn.values.spawnValue2 = stats->contactDamage;
    }
    RemoveModel(self);
}

/* 0x800EF998 */
CollisionShape g_crabMineCollisionShape = { -32, 32, -32, 32, -32, 32 };

/* 0x800E7418 */
void CrabMine_FollowPlayer(Model *self)
{
    uint32_t hit;
    int gap;
    int damage;
    /* Dead code - this stack space is never used. */
    uint8_t unused[8];
    CrabMineData *data = CRAB_MINE_DATA(self);
    Player *player = &g_player;
    self->velocity.z = 0;
    self->velocity.x = 0;
    hit = data->motion.contact.flags;
    if (hit & HIT_TOUCH) {
        CrabMine_Explode(self);
        return;
    }
    damage = hit & HIT_DAMAGE;
    if (damage != 0 || (hit & HIT_FROM_PLAYER) != 0) {
        self->tint = ENTITY_TINT_FLASH;
        PlaySoundAt((hit & HIT_HEAVY) != 0 ? SOUND_ENEMY_HIT_HARD : SOUND_ENEMY_HIT, &self->position.coordinates);
        damage = -damage;
        if (AddEntityLife(self, damage) != 0) {
            CrabMine_Explode(self);
            return;
        }
    }
    if (GetDistanceXZ(&self->position.coordinates, &player->position.coordinates) < 512) {
        if ((self->rotation.heading & 0x800) == 0) {
            gap = self->position.components.x.parts.units - player->position.components.x.parts.units;
            if ((uint32_t)(gap * 16 + 640) <= 1280) {
                self->position.components.x.value = player->position.components.x.value;
            } else {
                self->velocity.x = (gap < 0) ? 640 : -640;
            }
        } else {
            gap = self->position.components.z.parts.units - player->position.components.z.parts.units;
            if ((uint32_t)(gap * 16 + 640) <= 1280) {
                self->position.components.z.value = player->position.components.z.value;
            } else {
                self->velocity.z = (gap < 0) ? 640 : -640;
            }
        }
        MovePositionAtHeading(&self->position.coordinates, self->rotation.heading, self->velocity.x, 0,
                              self->velocity.z);
    }
    if ((self->velocity.x | self->velocity.z) == 0) {
        self->rotation.roll = g_crabMineIdleSway[data->swayFrame++];
    } else {
        self->rotation.roll = g_crabMineMovingSway[data->swayFrame++];
    }
    data->swayFrame = data->swayFrame % 12;
    if (TestEntityMapCollision((EntityBody *)self) < 0) {
        MoveEntityWithMapCollision((EntityBody *)self);
    }
}
