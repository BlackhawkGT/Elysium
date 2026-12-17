#include "boss_functions.h"
#include "collision_shape.h"
#include "effects_small.h"
#include "entity.h"
#include "entity_stats.h"
#include "entity_views.h"
#include "event_scene.h"
#include "fixed_point.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "jagd_krabbe.h"
#include "jagd_krabbe_tables.h"
#include "player_views.h"
#include "scalar_types.h"
#include "world_functions.h"
#include "zimmerman_glyde_gun.h"
#include "entity_animation_functions.h"
#include "entity_model_parts.h"

typedef struct JagdKrabbePartGroup {
    EntityMatrix matrix;
    JagdKrabbeExtra extra;
} JagdKrabbePartGroup;

#define JAGD_KRABBE_LIFE_GAUGE_COLOR 0x009040a0u

/* 0x800EB340 */
void JagdKrabbe_Init(Actor *self)
{
    uint8_t *partGroup;
    JagdKrabbeExtra *extraData;
    JagdKrabbeData *data;
    EntityStats *stats;
    short startLife;
    short *life;
    CollisionShape *collisionShape;
    if (AttachEntityModelDefault(self) == 0) {
        RemoveActor(self);
        return;
    }
    self->flags |= ENTITY_DRAWN_OFF_SCREEN;
    ZeroWordRange(&self->velocity, &self->entityCollision);
    *(uint32_t *)&self->airborne = 0;
    self->groundEntity = 0;
    self->tint = 0;
    self->spawn.spawnSettings = 0x101010;
    partGroup = GetModelPartGroup(self, 3);
    data = JAGD_KRABBE_DATA(self);
    *(uint8_t **)&data->battleData.battle.extra = partGroup + 0x20;
    extraData = (JagdKrabbeExtra *)(partGroup + 0x20);
    ZeroWordRange(&data->battleData.battle.status, &self->data.words[7]);
    ZeroWordRange(extraData, &extraData->unusedTail[8]);
    self->collisionShape = &extraData->collisionBox;
    self->collisionShape->minZ = -256;
    ((JagdKrabbePartGroup *)partGroup)->extra.collisionBox.minX = -256;
    collisionShape = self->collisionShape;
    collisionShape->maxZ = 256;
    collisionShape->maxX = 256;
    self->collisionShape->minY = -512;
    self->collisionShape->maxY = 0;
    stats = g_entityStats[self->type];
    data->battleData.battle.stats = stats;
    startLife = (uint16_t)data->battleData.battle.stats->life << 5;
    life = &self->life;
    life[1] = startLife;
    life[0] = startLife;
    data->battleData.battle.timer = 30;
    data->battleData.battle.status |= JAGD_KRABBE_ON_FLOOR;
    extraData->leftClawLife = (uint16_t)data->battleData.battle.stats->stunDamage << 5;
    extraData->rightClawLife = (uint16_t)data->battleData.battle.stats->hitRadiusData.hitRadius << 5;
    extraData->lastAttack = -1;
    extraData->tauntTimer = 300;
    ShowTopLifeGauge((struct EntityBody *)self, 0, 5, JAGD_KRABBE_LIFE_GAUGE_COLOR);
    self->animation = 6;
    self->spawn.settings.spawnSetting4 = 0;
    SetPrimaryAnimationFrameAndUpdate(self, self->animation, 0);
    self->state = 1;
    self->step = 0;
}
