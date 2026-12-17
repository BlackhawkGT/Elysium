#include "blitzkrieg.h"
#include "collision_shape.h"
#include "entity.h"
#include "fixed_point.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "machines_small.h"
#include "player.h"
#include "scalar_types.h"
#include "blitzkrieg_calls.h"
#include "blitzkrieg_player_areas.h"
#include "unit_spatial_views.h"
#include "random.h"
#include "handler_tables.h"
#include "player_struct.h"
#include "entity_helpers.h"
#include "entity_allocators.h"
#include "entity_animation_functions.h"
#include "entity_model_parts.h"
#include "world_functions.h"

/* 0x800EF82C */
void Blitzkrieg_Init(Actor *self)
{
    short life;
    int attached;
    BlitzkriegData *data;
    Model *spawnedModel;
    SmallEntity *spawnedSmallEntity;
    attached = AttachEntityModelDefault(self);
    if (attached == 0) {
        RemoveActor(self);
        return;
    }
    self->flags |= ENTITY_VISIBLE;
    self->previousAnimation = 0;
    self->animation = 0;
    life = (uint16_t)g_entityStats[self->type][self->statsRow].life << 4;
    self->maxLife = life;
    self->life = life;
    self->rotation.roll = 0;
    self->rotation.pitch = 0;
    *(uint32_t *)&self->velocity.z = 0;
    *(uint32_t *)&self->velocity = 0;
    self->pitchSpeed = 0;
    self->turnSpeed = 48;
    self->collisionShape = &g_blitzkriegCollisionShape;
    self->entityCollision = 0;
    self->groundEntity = 0;
    data = &((BlitzkriegPartGroup *)GetModelPartGroup(self, 4))->data;
    BLITZKRIEG_ACTOR_DATA(self)->shared = data;
    g_blitzkriegData = data;
    ZeroWordRange(data, &data->unusedTail[19]);
    g_blitzkriegData->statusData.status = 4;
    g_blitzkriegData->extra.timer = 60;
    SetPrimaryAnimationFrameAndUpdate(self, self->animation, 0);
    ShowTopLifeGauge((struct EntityBody *)self, 0, 4, 0xffffff);
    spawnedSmallEntity = CreateSmallEntity();
    if (spawnedSmallEntity != 0) {
        spawnedSmallEntity->flags = 1;
        spawnedSmallEntity->type = 0x27;
        spawnedSmallEntity->subtype = 0;
        spawnedSmallEntity->variant = 0;
        spawnedSmallEntity->statsRow = 0;
        spawnedSmallEntity->spawnFlags = 8;
    }
    spawnedModel = CreateStageModel();
    if (spawnedModel != 0) {
        spawnedModel->flags = 1;
        spawnedModel->type = 0x50;
        spawnedModel->subtype = 0;
        spawnedModel->variant = 0;
        spawnedModel->statsRow = 0;
        spawnedModel->spawnFlags = 10;
        spawnedModel->spawn.owner = (EntityBody *)self;
    }
    ENTITY_START_STATE(self, 1);
}

extern ActorFunc g_blitzkriegSurfaceSteps[7];

/* 0x800EF9B8 */
void Blitzkrieg_RunSurfaceSteps(Actor *self)
{
    int result;
    int damage;
    uint32_t status;
    int distanceXZ;
    uint32_t heading;
    distanceXZ = GetDistanceXZ(&self->position.coordinates, &g_player.position.coordinates);
    g_blitzkriegData->playerDistance = distanceXZ;
    heading = GetHeadingTo(&g_player.position.coordinates, &self->position.coordinates);
    g_blitzkriegData->headingToPlayer = (short)heading;
    result = GetEntityFloorHeight((EntityBody *)&g_player);
    if (result < 0)
        g_blitzkriegData->statusData.status |= BLITZKRIEG_PLAYER_OFF_FLOOR;
    else
        g_blitzkriegData->statusData.status &= ~BLITZKRIEG_PLAYER_OFF_FLOOR;
    damage = Blitzkrieg_TakeDamage(self);
    if (damage == -1) {
        g_blitzkriegData->statusData.status |= BLITZKRIEG_HIT_SHAPES_OFF | BLITZKRIEG_DEFEATED;
        self->spawn.settings.spawnSetting3 = 2;
        self->step = 6;
        ENTITY_RESET_PHASE(self);
    } else {
        status = g_blitzkriegData->statusData.status;
        if ((status & BLITZKRIEG_STAGGER_HIT) != 0) {
            g_blitzkriegData->statusData.status = status | BLITZKRIEG_HIT;
            self->step = 5;
            ENTITY_RESET_PHASE(self);
        } else if (damage == 1) {
            g_blitzkriegData->statusData.status = status | BLITZKRIEG_HIT;
        }
    }
    g_blitzkriegSurfaceSteps[self->step](self);
    if ((g_blitzkriegData->statusData.status & BLITZKRIEG_HIT_SHAPES_OFF) == 0) {
        AddBlitzkriegHitShapes(self, g_blitzkriegData->motionKind);
    } else {
        g_blitzkriegData->mainHit.flags = 0;
        g_blitzkriegData->chainHits[0].flags = 0;
        g_blitzkriegData->chainHits[1].flags = 0;
        g_blitzkriegData->chainHits[2].flags = 0;
    }
    if (self->animation == self->previousAnimation) {
        StepPrimaryAnimation(self);
        return;
    }
    SetPrimaryAnimationFrameAndUpdate(self, self->animation, 0);
}

/* 0x800F35A8 */
char Blitzkrieg_FindPlayerArea(void)
{
    int i;
    for (i = 0; i < 4; i++) {
        if (IsInCellArea(&g_player.position.coordinates, &g_blitzkriegPlayerAreas[i]) != 0) {
            break;
        }
    }
    return (char)i;
}

/* 0x800F40E4 */
void Blitzkrieg_SpawnSmokePuffType7(const void *unusedArg, uint32_t *position)
{
    Unit *unit;
    unit = CreateCommonUnit();
    if (unit != 0) {
        unit->flags = 1;
        unit->type = 0;
        unit->spawnFlags |= 5;
        unit->variant = 7;
        UNIT_SPATIAL_DATA(unit)->motion.position = *(const ResidualVector *)position;
        unit->spawn.values.spawnValue = (NEXT_RANDOM2() & 0x1f) + 96;
    }
}

CellArea g_blitzkriegPlayerAreas[4] = {
    /* 0 */ { -7, -6, 3, 3 },
    /* 1 */ { -7, 2, 3, 3 },
    /* 2 */ { 2, -6, 3, 3 },
    /* 3 */ { 2, 2, 3, 3 },
};

/* 0x80100D34 */
CollisionShape g_blitzkriegCollisionShape = { -255, 255, -512, 0, -255, 255 };
