#include "angles.h"
#include "boss_functions.h"
#include "engurbot_glyde_car.h"
#include "entity.h"
#include "entity_stats.h"
#include "flag_names.h"
#include "game_functions.h"
#include "game_globals.h"
#include "player.h"
#include "entity_model_parts.h"
#include "world_functions.h"

/* 0x800F13EC */
void GemeinschaftGlydeCar_CalincaTundra_Init(Actor *self)
{
    GemeinschaftGlydeCarData *data = (GemeinschaftGlydeCarData *)&self->data;
    GemeinschaftGlydeCarVoice *voice = GEMEINSCHAFT_GLYDE_CAR_VOICE(self);
    GemeinschaftGlydeCarParts *partGroup;
    EntityStats *stats;
    int signal;
    signed char i;
    if (AttachEntityModelDefault(self) == 0) {
        RemoveActor(self);
        return;
    }
    g_glydeCarUnusedValueA = 0;
    g_glydeCarUnusedValueB = 0;
    g_glydeCarDebugCounter = 0;
    self->flags |= ENTITY_VISIBLE | ENTITY_DRAWN_OFF_SCREEN;
    self->engineFlags |= ENGINE_KEEP_ON_AREA_CHANGE;
    self->animation = 0;
    self->previousAnimation = ANIMATION_NONE;
    self->collisionShape = 0;
    self->extraCollisionShapes = 0;
    *(uint32_t *)&self->velocity = 0;
    self->extraCollisionShapeCount = 2;
    *(uint32_t *)&self->velocity.z = 0;
    self->rotation.roll = 0;
    self->rotation.pitch = 0;
    self->velocity.y = 0;
    self->acceleration.y = 64;
    self->airborne = 0;
    self->onEntity = 0;
    self->groundEntity = 0;
    self->entityCollision = 0;
    self->state = 1;
    self->step = 0;
    self->phase = 0;
    ReserveModelPartGroups(self, 1);
    partGroup = GetModelPartGroup(self, 2);
    data->parts = partGroup;
    for (i = 0; i < 8; i++) {
        partGroup->hits[i].flags = 0;
    }
    stats = EntityStatsOf(self->type);
    self->maxLife = stats->life << 6;
    for (i = 0; i < 8; i++) {
        partGroup->partLife[i] = (uint16_t) * ((uint8_t *)EntityStatsOf(self->type) + i + 8) << 4;
    }
    self->life = self->maxLife;
    ShowTopLifeGauge((struct EntityBody *)self, 0, 6, 0x2222aa);
    signal = FindAreaSignalForEntity(self, 0);
    data->areaSignal = signal;
    data->statusData.status = 1;
    RaiseAreaSignal(data->areaSignal, 1);
    data->turretHeading = ANGLE_180;
    data->gunHeading = ANGLE_270;
    data->gunAim = ANGLE_270;
    data->gunHeadings[0] = ANGLE_180;
    data->gunHeadings[1] = ANGLE_180;
    data->leftGunPitch = 0;
    data->rightGunPitch = 0;
    partGroup->burstTimer = 0;
    partGroup->burstCount = 0;
    data->hitCooldown = 0;
    data->beam = (Model *)-1;
    data->muzzleGlow = (Unit *)-1;
    voice->hurtCooldown = 0;
    voice->partLossFlags = 0;
    voice->dialogueFlags = 0;
    for (i = 0; i < 5; i++) {
        partGroup->smoke[i] = (Model *)-1;
    }
    for (i = 0; i < 7; i++) {
        partGroup->hitOwners[i] = CreateSmallEntity();
        partGroup->hitOwners[i]->flags = 1;
        partGroup->hitOwners[i]->type = 0;
        partGroup->hitOwners[i]->spawnFlags |= 4;
        partGroup->hitOwners[i]->engineFlags |= ENGINE_KEEP_ON_AREA_CHANGE;
        partGroup->hitOwners[i]->spawn.owner = (EntityBody *)self;
    }
}
