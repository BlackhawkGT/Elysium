#include "birdbot.h"
#include "callbacks_entity.h"
#include "common_unit_work.h"
#include "effects_small.h"
#include "entity.h"
#include "entity_stats.h"
#include "event_scene.h"
#include "fixed_point.h"
#include "flag_names.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "geetz_wingtip_trail_work.h"
#include "jagd_krabbe.h"
#include "life_and_energy.h"
#include "minimap_runtime_state.h"
#include "player_position_words.h"
#include "player_struct.h"
#include "player_views.h"
#include "random.h"
#include "scalar_types.h"
#include "scene_data.h"
#include "state_tables.h"
#include "world_functions.h"
#include "player.h"
#include "collision_shape.h"
#include "birdbot_dock_scene.h"
#include "character_functions.h"
#include "birdbot_roof_steps.h"
#include "spawn_track.h"


/* 0x800E95C8 */
void Birdbot_GetTargetPosition(Actor *self, EntityPosition *target)
{
    target->x.value = 0; /* original stack */
    target->z.value = 0; /* original stack */
    if (BIRDBOT_DATA(self)->heldModelData.damage.partSet == 0) {
        target->x.parts.units = self->headPitchData.targetX;
        target->z.parts.units = self->headTurnData.targetZ;
        return;
    }
    target->x.parts.units = g_player.position.coordinates.x.parts.units;
    target->z.parts.units = g_player.position.coordinates.z.parts.units;
}

/* 0x800EFB98 */
void Birdbot_FlyingShipDockScene_SwapPartsOnCue(Actor *self)
{
    EventScene *scene = &g_eventScene;
    struct BirdbotData *data = BIRDBOT_DATA(self);
    BirdbotPilot_BlinkPartsDuringCue(self, data, 15, 60);
    if (scene->cueTime == 61) {
        Birdbot_ShowSecondBlinkPart(self, data);
    }
}

/* 0x800EB100 */
void Birdbot_NinoRoof_DieAndSpawnPilot(Actor *self)
{
    enum { ACTOR_INDEX_OFFSET = 2 };
    Actor *pilot;
    uint32_t random;
    if (self->step == 0) {
        CountEnemyDefeat();
        pilot = CreateActor();
        if (pilot != 0) {
            pilot->flags = 1;
            pilot->type = 0x2d;
            pilot->subtype = 0;
            pilot->variant = 0;
            pilot->spawn.settings.spawnSetting = 0;
            random = g_randomSeed;
            pilot->position.coordinates = self->position.coordinates;
            random = g_randomSeed = ((random << 1) + (random >> 31) + 1) ^ RANDOM_SEED_XOR;
            pilot->rotation.heading = (random & 0xf) << 8;
            if ((signed char)self->spawn.settings.spawnSetting4 != 0) {
                UntrackSpawn(self);
                TrackCountingSpawn(pilot, (signed char)self->spawn.settings.spawnSetting4);
            }
            if (((BIRDBOT_DATA(self)->moveFlags & 2) != 0) && (BIRDBOT_DATA(self)->heldModelData.heldModel != 0)) {
                BIRDBOT_DATA(self)->heldModelData.heldModel->spawn.settings.spawnSetting = 2;
            }
        }
        /* If allocation fails, this reads the index byte from page zero. */
        if ((uint8_t)self->index >= *(uint8_t *)((uintptr_t)pilot + ACTOR_INDEX_OFFSET)) {
            self->step = 1;
            return;
        }
    }
    RemoveActor(self);
}

extern uint8_t g_birdbotNinoRoofSceneVariant3Models[4];
extern uint8_t g_birdbotNinoRoofSceneVariant3Animations[4];
extern CollisionShape g_birdbotNinoRoofSceneVariant3CollisionShape;
extern int16_t *g_birdbotNinoRoofSceneTurnLists[2];

/* 0x800EBF40 */
void Birdbot_NinoRoofScene_Variant3_Init(Actor *self)
{
    BirdbotData *data = BIRDBOT_DATA(self);
    EntityStats *stats;
    int16_t *turns;
    int life;
    int attached;
    attached = AttachEntityModelVariant(self, g_birdbotNinoRoofSceneVariant3Models + self->variant);
    if (attached == 0) {
        RemoveActor(self);
        return;
    }
    self->flags |= ENTITY_VISIBLE;
    self->animation = g_birdbotNinoRoofSceneVariant3Animations[self->variant];
    self->previousAnimation = ANIMATION_NONE;
    stats = EntityStatsOf(self->type);
    life = stats->life;
    self->maxLife = life;
    self->life = life;
    self->rotation.roll = 0;
    self->rotation.pitch = 0;
    self->collisionShape = &g_birdbotNinoRoofSceneVariant3CollisionShape;
    self->extraCollisionShapes = 0;
    self->extraCollisionShapeCount = 0;
    self->airborne = 0;
    self->onEntity = 0;
    ZeroWordRange(data, &self->data.words[7]);
    switch (self->variant) {
        case 0:
        case 3:
            self->parts[2].display &= ~PART_HIDDEN;
            *(signed char *)&self->parts[6].display |= PART_HIDDEN;
            *(signed char *)&self->parts[7].display |= PART_HIDDEN;
            *(signed char *)&self->parts[8].display |= PART_HIDDEN;
            break;
        case 1:
        case 2:
            *(signed char *)&self->parts[2].display |= PART_HIDDEN;
            *(signed char *)&self->parts[6].display |= PART_HIDDEN;
            self->parts[7].display &= ~PART_HIDDEN;
            *(signed char *)&self->parts[8].display |= PART_HIDDEN;
            break;
    }
    ENTITY_START_STATE(self, 1);
    if (self->variant == 0) {
        turns = g_birdbotNinoRoofSceneTurnLists[(signed char)self->spawn.settings.spawnSetting];
        data->hitData.route.nextTurn = turns;
        data->hitData.route.turns = turns;
    }
    Birdbot_NinoRoofScene_Variant3_Run(self);
}

void Birdbot_Stage1802_NinoRoofScene_Variant3_Init(Actor *self)
{
    BirdbotData *data = BIRDBOT_DATA(self);
    EntityStats *stats;
    int16_t *turns;
    int life;
    int attached;
    attached = AttachEntityModelVariant(self, g_birdbotNinoRoofSceneVariant3Models + self->variant);
    if (attached == 0) {
        RemoveActor(self);
        return;
    }
    self->flags |= ENTITY_VISIBLE;
    self->animation = g_birdbotNinoRoofSceneVariant3Animations[self->variant];
    self->previousAnimation = ANIMATION_NONE;
    stats = EntityStatsOf(self->type);
    life = stats->life;
    self->maxLife = life;
    self->life = life;
    self->rotation.roll = 0;
    self->rotation.pitch = 0;
    self->collisionShape = &g_birdbotNinoRoofSceneVariant3CollisionShape;
    self->extraCollisionShapes = 0;
    self->extraCollisionShapeCount = 0;
    self->airborne = 0;
    self->onEntity = 0;
    ZeroWordRange(data, &self->data.words[7]);
    switch (self->variant) {
        case 0:
        case 3:
            self->parts[2].display &= ~PART_HIDDEN;
            *(signed char *)&self->parts[6].display |= PART_HIDDEN;
            *(signed char *)&self->parts[7].display |= PART_HIDDEN;
            *(signed char *)&self->parts[8].display |= PART_HIDDEN;
            break;
        case 1:
        case 2:
            *(signed char *)&self->parts[2].display |= PART_HIDDEN;
            *(signed char *)&self->parts[6].display |= PART_HIDDEN;
            self->parts[7].display &= ~PART_HIDDEN;
            *(signed char *)&self->parts[8].display |= PART_HIDDEN;
            break;
    }
    ENTITY_START_STATE(self, 1);
    if (self->variant == 0) {
        turns = g_birdbotNinoRoofSceneTurnLists[(signed char)self->spawn.settings.spawnSetting];
        data->hitData.route.nextTurn = turns;
        data->hitData.route.turns = turns;
    }
    Birdbot_Stage1802_NinoRoofScene_Variant3_Run(self);
}
