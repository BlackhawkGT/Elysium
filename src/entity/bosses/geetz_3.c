#include "frame_counter.h"
#include "johnny_defense_platform_dispatch.h"
#include "wolfon_lunge.h"
#include "geetz_flight_points.h"
#include "geetz_sulphur_states.h"
#include "struct_copies.h"
#include "balfura_geetz_gatz_data.h"
#include "common_unit_work.h"
#include "drache_ships.h"
#include "effects_small.h"
#include "entity.h"
#include "fixed_point.h"
#include "flag_names.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "geetz_calls.h"
#include "geetz_wingtip_trail_work.h"
#include "johnny_defense_platform_data.h"
#include "minimap_runtime_state.h"
#include "model_part_transform_views.h"
#include "player.h"
#include "player_position_words.h"
#include "player_views.h"
#include "random.h"
#include "scalar_types.h"
#include "scene_data.h"
#include "sera.h"
#include "stage_data.h"
#include "state_tables.h"
#include "tanks.h"
#include "weapon_functions.h"
#include "wolfon.h"
#include "world_functions.h"
#include "sound_names.h"
#include "tron_story.h"
#include "entity_allocators.h"
#include "entity_animation_functions.h"

/* 0x800ED650 */
void Geetz_SpawnObjectFromSidePart(Actor *self, int otherWing)
{
    SceneObject *projectile;
    short spread;
    uint32_t seed;
    uint32_t pitchSeed;
    struct {
        PaddedShortVector wingPoint;
        PaddedShortVector wingTip;
    } points;

    projectile = CreateStageObject();
    if (projectile != 0) {
        seed = NEXT_RANDOM2();
        spread = 16 - ((uint16_t)seed & 7);
        if (otherWing == 0) {
            points.wingTip.x = -192;
            points.wingTip.y = 24;
            points.wingTip.z = -192;
            TransformPointByModelPart(self, 4, &points.wingTip, &points.wingPoint);
        } else {
            points.wingTip.x = 192;
            points.wingTip.y = 24;
            points.wingTip.z = -192;
            TransformPointByModelPart(self, 5, &points.wingTip, &points.wingPoint);
            spread = -spread;
        }
        projectile->flags = 1;
        projectile->type = 0x30;
        projectile->variant = 1;
        projectile->spawnFlags |= 2;
        projectile->position.components.x.parts.units = (uint16_t)points.wingPoint.x;
        projectile->position.components.y.parts.units = (uint16_t)points.wingPoint.y;
        projectile->position.components.z.parts.units = (uint16_t)points.wingPoint.z;
        pitchSeed = NEXT_RANDOM2();
        projectile->rotation.pitch = ((uint16_t)(pitchSeed >> 16) & 0xf) + 224;
        projectile->rotation.heading = self->rotation.heading + spread;
        projectile->rotation.roll = 0;
        projectile->velocity.x = 0;
        projectile->velocity.y = 0;
        projectile->velocity.z = 6144;
        projectile->spawn.spawnSettings = 0;
    }
}

/* 0x800ED7D0 */
void Geetz_SpawnWingShot(Actor *self, int otherWing)
{
    SceneObject *projectile;
    short spread;
    uint32_t seed;
    uint32_t pitchSeed;
    ShortVector wingPoint;

    projectile = CreateStageObject();
    if (projectile != 0) {
        seed = NEXT_RANDOM2();
        spread = 16 - ((uint16_t)seed & 7);
        if (otherWing == 0) {
            GetPointAlongModelPart(self, 4, 192, &wingPoint);
        } else {
            GetPointAlongModelPart(self, 5, -192, &wingPoint);
            spread = -spread;
        }
        projectile->flags = 1;
        projectile->type = 0x30;
        projectile->variant = 0;
        projectile->spawnFlags |= 2;
        projectile->position.components.x.parts.units = (uint16_t)wingPoint.x;
        projectile->position.components.y.parts.units = (uint16_t)wingPoint.y;
        projectile->position.components.z.parts.units = (uint16_t)wingPoint.z;
        pitchSeed = NEXT_RANDOM2();
        projectile->rotation.pitch = 8 - ((uint16_t)(pitchSeed >> 16) & 0xf);
        projectile->rotation.heading = self->rotation.heading + spread;
        projectile->rotation.roll = 0;
        projectile->velocity.x = 0;
        projectile->velocity.y = 0;
        projectile->velocity.z = 4096;
        projectile->spawn.spawnSettings = 0;
    }
}

/* 0x800EC99C */
void Geetz_SulphurBottom_Init(Actor *self, EventScene *scene)
{
    GeetzSulphurBottomData *data;
    int attached;
    attached = AttachEntityModelVariant(self, &self->variant);
    if (attached == 0) {
        RemoveActor(self);
        return;
    }
    self->flags |= ENTITY_VISIBLE;
    self->animation = 0;
    self->previousAnimation = ANIMATION_NONE;
    SetPrimaryAnimationFrameAndUpdate(self, self->animation, 0);
    self->velocity.x = 0;
    self->velocity.y = 0;
    self->velocity.z = 0;
    self->position.components.x.parts.units = g_geetzFlightPoints[self->variant][0].x;
    self->position.components.y.parts.units = g_geetzFlightPoints[self->variant][0].y;
    self->position.components.z.parts.units = g_geetzFlightPoints[self->variant][0].z;
    *(FlightRotation *)&self->rotation = g_geetzFlightPoints[self->variant][0].rot;
    self->airborne = 0;
    self->onEntity = 0;
    self->groundEntity = 0;
    self->entityCollision = 0;
    self->collisionShape = 0;
    self->spawn.settings.spawnSetting = 0;

    data = (GeetzSulphurBottomData *)&self->data;
    *(uint32_t *)data = 0;
    data->flightPoint = 0;
    data->animationFlags = 1;
    data->previousPose = 0;
    self->state = 1;
    self->step = 0;
    ENTITY_RESET_PHASE(self);
    Geetz_SulphurBottom_RunVariant(self, scene);
}

/* 0x800EC1D0 */
void Wolfon_ZigzagAndPounce(Actor *self)
{
    EntityPosition *position;
    int moveDone;
    uint32_t headingToPlayer;
    uint32_t arcSpeedY;
    WolfonData *data = WOLFON_DATA(self);
    switch (self->phase) {
        case 0:
            headingToPlayer = GetHeadingTo(&g_player.position.coordinates, &self->position.coordinates);
            self->rotation.heading = (short)headingToPlayer - 288;
            self->velocity.x = 0;
            self->velocity.y = -160;
            self->velocity.z = -1024;
            self->acceleration.y = 256;
            self->phase++;
            data->sequenceStep = 0;
            Wolfon_RunMoveSequence(self, 0);
            return;
        case 1:
            moveDone = Wolfon_RunMoveSequence(self, 0);
            if (moveDone != 0) {
                headingToPlayer = GetHeadingTo(&g_player.position.coordinates, &self->position.coordinates);
                self->rotation.heading = (short)headingToPlayer + 288;
                self->velocity.x = 0;
                self->velocity.y = -160;
                self->velocity.z = -1024;
                self->acceleration.y = 256;
                self->phase++;
                data->sequenceStep = 0;
                return;
            }
            break;
        case 2:
            moveDone = Wolfon_RunMoveSequence(self, 0);
            if (moveDone != 0) {
                position = &self->position.coordinates;
                PlaySoundAt(SOUND_WOLFON_CHARGE, position);
                headingToPlayer = GetHeadingTo(&g_player.position.coordinates, position);
                self->rotation.heading = (short)headingToPlayer;
                self->velocity.x = 0;
                self->velocity.z = -2048;
                self->acceleration.y = 256;
                arcSpeedY = CalcArcSpeedY(position, &g_player.position.coordinates, 2048, 256, 1024);
                self->velocity.y = (uint16_t)arcSpeedY;
                if ((uint16_t)arcSpeedY < 64000) {
                    self->velocity.y = -256;
                }
                self->phase++;
                data->sequenceStep = 0;
                return;
            }
            break;
        case 3:
            moveDone = Wolfon_RunMoveSequence(self, 1);
            if (moveDone != 0) {
                self->animation = 32;
                self->velocity.z = -1024;
                self->phase++;
                data->timer = 30;
                data->sequenceStep = 0;
                return;
            }
            break;
        case 4:
            MovePositionAtHeading(&self->position.coordinates, (int)self->rotation.heading, 0, 0,
                                  (int)self->velocity.z);
            data->timer--;
            if (data->timer == 0) {
                self->step = 2;
                ENTITY_RESET_PHASE(self);
            }
    }
}

/* 0x800EEB14 */
void Johnny_DefensePlatform_RunStep(Actor *self)
{
    int result;
    JohnnyDefensePlatformData *data = JOHNNY_DEFENSE_PLATFORM_DATA(self);
    if (self->entityCollision != 0) {
        Johnny_DefensePlatform_UpdateCollisionFlags(self);
    }
    if ((((signed char)self->wasOnEntity != 0) && ((signed char)self->onEntity == 0)) &&
        ((JOHNNY_DEFENSE_PLATFORM_DATA(self)->status & 8) == 0)) {
        self->step = 7;
        ENTITY_RESET_PHASE(self);
    }
    result = Johnny_DefensePlatform_TakeDamage(self);
    if (result != 0) {
        self->step = 8;
        ENTITY_RESET_PHASE(self);
    }
    g_johnnyDefensePlatformSteps[self->step](self);
    result = Johnny_DefensePlatform_MoveWithCollision(self);
    if ((result != 0) && ((data->status & 8) == 0)) {
        self->step = 7;
        ENTITY_RESET_PHASE(self);
    }
    if ((data->status & JOHNNY_DEFENSE_PLATFORM_CARRYING) == 0) {
        result = TryPlayerLiftEntity(self, 0);
        if (result != 0) {
            ENTITY_START_STATE(self, 2);
        }
    }
    if (((g_frameCounter & 1) != 0) && (data->waitTimer != 0)) {
        data->waitTimer--;
    }
}

/* 0x800F9438 */
GeetzFlightPoint g_geetzFlightPoints[2][6] = {
    {
        { 2432, -2408, 0, 0, { 128, 1024, 256, 0 } },
        { -1536, -2560, 0, 0, { 128, 3072, 0, 0 } },
        { 2528, -1920, 0, 0, { 3840, 1024, 256, 0 } },
        { -1648, -1792, 0, 0, { 3840, 3072, 3072, 0 } },
        { 2432, -2920, 0, 0, { 128, 1024, 256, 0 } },
        { -1568, -2944, 0, 0, { 256, 3072, 0, 0 } },
    },
    {
        { -1696, -1408, 0, 0, { 3968, 3072, 3840, 0 } },
        { 2432, -1344, 0, 0, { 3968, 1024, 0, 0 } },
        { -1648, -3120, 0, 0, { 256, 3072, 1792, 0 } },
        { 2416, -3104, 0, 0, { 256, 1024, 3072, 0 } },
        { -1696, -1920, 0, 0, { 3968, 3072, 3840, 0 } },
        { 2192, -1536, 0, 0, { 3840, 1024, 0, 0 } },
    },
};

/* 0x800EF5D4 */
int TurnAndMoveTowardHeading(Actor *self, int speed, int turnSpeed)
{
    BonneTankData *data = BONNE_TANK_DATA(self);
    int turnLeft;
    if (speed >= 0) {
        if (ApproachHorizontalSpeed((struct EntityBody *)self, speed) != 0) {
            self->velocity.z = -speed;
        }
    }
    turnLeft = TurnEntityToward((struct EntityBody *)self, data->targetHeading, turnSpeed);
    MoveEntityLocal((struct EntityBody *)self, self->velocity.x, self->velocity.y, self->velocity.z);
    if ((uint32_t)(turnLeft + turnSpeed) <= (uint32_t)(turnSpeed * 2)) {
        return -1;
    }
    return 0;
}

extern ActorSceneFunc g_geetzSulphurBottomVariants[];

/* 0x800ECAEC */
void Geetz_SulphurBottom_RunVariant(Actor *self, EventScene *scene)
{
    g_geetzSulphurBottomVariants[self->variant](self, &g_eventScene);
}
