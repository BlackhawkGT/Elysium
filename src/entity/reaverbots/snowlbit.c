#include "angles.h"
#include "callbacks_entity.h"
#include "cannon_fish_snowlbit.h"
#include "drache_ships.h"
#include "effects_small.h"
#include "entity.h"
#include "entity_allocators.h"
#include "entity_animation_functions.h"
#include "entity_stats.h"
#include "fixed_point.h"
#include "flag_names.h"
#include "frame_counter.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "life_and_energy.h"
#include "menu_data.h"
#include "minimap_runtime_state.h"
#include "model_state_views.h"
#include "player.h"
#include "player_position_words.h"
#include "player_record.h"
#include "player_struct.h"
#include "player_views.h"
#include "random.h"
#include "reaverbot_functions.h"
#include "render_data.h"
#include "scalar_types.h"
#include "scene_objects.h"
#include "scene_spawn_helpers.h"
#include "sera.h"
#include "shop_menu.h"
#include "snowlbit_hopping.h"
#include "snowlbit_status.h"
#include "snowlbit_steps.h"
#include "sound_names.h"
#include "stage_data.h"
#include "state_tables.h"
#include "struct_copies.h"
#include "units.h"
#include "weapon_functions.h"
#include "weapon_shot_states.h"
#include "world_functions.h"
#include "world_units.h"
#include "wrapped_weapon_updates.h"
int Snowlbit_TakeDamage(Actor *self);


void Snowlbit_SpawnSmokePuffRandomly(Actor *self);

/* 0x800EF3B0 */
void SpawnSmokePuffAtEntity(Actor *self)
{
    Unit *effect;
    effect = CreateCommonUnit();
    if (effect != 0) {
        effect->flags = 1;
        effect->type = 0;
        effect->variant = 3;
        effect->spawnFlags |= 5;
        effect->position.x = self->position.components.x.parts.units;
        effect->position.y = self->position.components.y.parts.units;
        effect->position.z = self->position.components.z.parts.units;
        effect->spawn.values.spawnValue = (NEXT_RANDOM2() & 0xf) + 0xa0;
    }
}

/* 0x800EF448 */
void SpawnExplosionClusterAtEntity(Actor *self)
{
    Model *explosion;
    explosion = CreateCommonModel();
    if (explosion != 0) {
        explosion->flags = 1;
        explosion->type = 8;
        explosion->spawnFlags |= 2;
        explosion->variant = 0;
        explosion->position.components.x.parts.units = self->position.components.x.parts.units;
        explosion->position.components.y.parts.units = self->position.components.y.parts.units - 96;
        explosion->position.components.z.parts.units = self->position.components.z.parts.units;
        explosion->spawn.values.spawnValue = 0x30;
        explosion->spawn.values.spawnValue2 = 0x3c;
    }
}

/* 0x800EDA38 */
void Snowlbit_Init(Actor *self)
{
    int oldEngineFlags;
    uint32_t result;
    int life;
    int playerDistance;
    SnowlbitData *data = (SnowlbitData *)&self->data;
    Player *player = &g_player;
    result = AttachEntityModelDefault(self);
    if (result == 0) {
        RemoveActor(self);
        return;
    }
    self->flags &= ~ENTITY_VISIBLE;
    self->animation = 3;
    self->previousAnimation = ANIMATION_NONE;
    life = (uint16_t)g_entityStats[self->type][self->statsRow].life;
    oldEngineFlags = self->engineFlags;
    self->maxLife = life;
    self->life = life;
    *(uint32_t *)&self->velocity = 0;
    *(uint32_t *)&self->velocity.z = 0;
    self->rotation.roll = 0;
    self->rotation.pitch = 0;
    self->engineFlags = oldEngineFlags | ENGINE_KEEP_ON_AREA_CHANGE;
    self->collisionShape = &g_snowlbitCollisionShape;
    self->extraCollisionShapes = g_snowlbitExtraCollisionShapes;
    self->extraCollisionShapeCount = 2;
    self->airborne = 0;
    self->onEntity = 0;
    self->groundEntity = 0;
    self->entityCollision = 0;
    ZeroWordRange(data, &self->data.words[7]);
    data->status = (data->status | 0x34) & 0x3c;
    playerDistance = GetDistanceXZ(&self->position.coordinates, &player->position.coordinates);
    data->playerDistance = playerDistance;
    data->hitShape = 0xff;
    data->turnSign = 1;
    data->hopCount = 0;
    self->state = 1;
}

/* 0x800EE3EC */
void Snowlbit_JumpOutOfHands(Actor *self)
{
    int release;
    SnowlbitData *data = SNOWLBIT_DATA(self);
    switch ((uint8_t)self->subPhase) {
        case 0:
            self->velocity.x = 0;
            self->velocity.y = -128;
            self->velocity.z = 128;
            self->acceleration.y = 64;
            self->rotation.roll = 0;
            self->rotation.pitch = 0;
            self->airborne = 0;
            self->subPhase++;
            data->hitShape = 2;
            PlaceLiftedEntity((struct EntityBody *)self, 0, 0, 0);
            break;
        case 1:
            release = GetLiftedEntityRelease(self);
            if (release == 2) {
                self->subPhase++;
                return;
            }
            break;
        case 2:
            MoveEntityLocal((struct EntityBody *)self, 0, (int)self->velocity.y, (int)self->velocity.z);
            self->velocity.y += self->acceleration.y;
            Snowlbit_MoveWithCollision(self);
            if ((data->contact & SNOWLBIT_CONTACT_ABOVE_FLOOR) == 0) {
                self->step = 4;
                self->phase = 0;
                self->subPhase = 0;
                data->status = (data->status | 0x30) & 0xbf;
                return;
            }
            break;
    }
}

/* 0x800EE034 */
void Snowlbit_TurnAndFire(Actor *self)
{
    signed char timer;
    SnowlbitData *data = SNOWLBIT_DATA(self);
    int headingDelta;
    uint32_t playerHeading;
    if (self->phase < 2) {
        playerHeading = GetHeadingTo(&g_player.position.coordinates, &self->position.coordinates);
        headingDelta = ShortestAngleDelta12((int)self->rotation.heading, (int)playerHeading);
        self->rotation.heading = self->rotation.heading + (short)headingDelta;
    }
    switch (self->phase) {
        case 0:
            Snowlbit_ShootAtPlayer(self);
            data->timer = 20;
            self->animation = 4;
            PlaySoundAt(SOUND_SNOWLBIT_FIRE, &self->position.coordinates);
            self->phase = 1;
            return;
        case 1:
            timer = data->timer - 1;
            data->timer = timer;
            if (timer == 0) {
                self->animation = 5;
                self->phase = 2;
                data->timer = 1;
                return;
            }
            break;
        case 2:
            timer = data->timer - 1;
            data->timer = timer;
            if (timer == 0) {
                PlaySoundAt(0x165, &self->position.coordinates);
                self->phase = 3;
                data->timer = 0;
                return;
            }
            break;
        case 3:
            if (((signed char)self->animationStatus & ANIMATION_FINISHED) != 0) {
                self->animation = 6;
                self->phase = 4;
                return;
            }
            break;
        case 4:
            if (((signed char)self->animationStatus & ANIMATION_FINISHED) != 0) {
                self->animation = 0;
                self->phase = 5;
                data->timer = 20;
                return;
            }
            break;
        case 5:
            timer = data->timer - 1;
            data->timer = timer;
            if (timer == 0) {
                self->step = 1;
                self->phase = 0;
                data->timer = 0;
            }
    }
}

/* 0x800ED8D8 */
void UpdateSnowlbit(Actor *self)
{
    SnowlbitData *data;
    Player *player;
    self->previousAnimation = self->animation;
    self->previousPosition = self->position.coordinates;
    SAVE_PREVIOUS_FACING(self);
    self->wasAirborne = self->airborne;
    self->wasOnEntity = self->onEntity;
    self->tint = ENTITY_TINT_NORMAL;
    data = SNOWLBIT_DATA(self);
    player = &g_player;
    g_snowlbitStates[self->state](self);
    if ((self->flags & ENTITY_ACTIVE) != 0) {
        if (self->animation == self->previousAnimation) {
            if ((data->status & SNOWLBIT_ABOVE_SNOW) != 0) {
                StepPrimaryAnimation(self);
            }
        } else {
            SetPrimaryAnimationFrameAndUpdate(self, self->animation, 0);
        }
        Snowlbit_SetHitSpheres(self);
        data->playerDistance = GetDistanceXZ(&self->position.coordinates, &player->position.coordinates);
        if ((self->flags & ENTITY_VISIBLE) != 0 && (data->status & SNOWLBIT_LIFTED) == 0) {
            AddShadow((struct EntityBody *)self, 128, 192, 0);
        }
    }
}

/* 0x800EE210 */
void Snowlbit_Held(Actor *self)
{
    signed char timer;
    uint32_t release;
    LongVector throwVelocity;
    SnowlbitData *data = SNOWLBIT_DATA(self);
    Player *player = &g_player;
    PlaceLiftedEntity((struct EntityBody *)self, 0, 0, 0);
    if (self->subPhase == 0) {
        timer = data->timer - 1;
        data->timer = timer;
        if (timer == 0) {
            self->animation = 10;
            self->subPhase++;
            data->timer = 20;
        }
    } else {
        timer = data->timer - 1;
        data->timer = timer;
        if (timer == 0) {
            self->phase = 2;
            self->subPhase = 0;
            return;
        }
    }
    release = GetLiftedEntityRelease(self);
    if (release != 0) {
        BuildOrientationFromVector(&throwVelocity, 0, -256, -1024);
        self->velocity.x = 0;
        self->velocity.y = (short)throwVelocity.y;
        self->velocity.z = (short)throwVelocity.z;
        self->acceleration.y = 64;
        self->rotation.heading = player->rotation.heading;
        self->rotation.roll = 0;
        self->rotation.pitch = 0;
        self->airborne = 0;
        SetEntityPrevPositionToPlayer((struct EntityBody *)self);
        self->phase = 1;
        data->hitShape = 1;
        Snowlbit_FlyAfterThrow(self);
    }
}

/* 0x800EF4C8 */
uint8_t *Snowlbit_ShootAtPlayer(Actor *self)
{
    SceneObject *shot;
    int pitch;
    uint8_t spawnFlags;
    EntityRotation rotation;
    LongVector muzzleOffset;
    EntityPosition aimPoint;
    rotation.pitch = self->rotation.pitch;
    rotation.heading = self->rotation.heading;
    rotation.roll = self->rotation.roll;
    muzzleOffset = RotateVectorYXZ(&rotation, 0, -4096, -1536);
    aimPoint = g_player.position.coordinates;
    aimPoint.y.parts.units -= 90;
    shot = CreateStageObject();
    if (shot != 0) {
        spawnFlags = shot->spawnFlags;
        shot->flags = 1;
        shot->type = 0xc;
        shot->variant = 0;
        shot->spawnFlags = spawnFlags | 2;
        shot->position.components.x.value = self->position.components.x.value + muzzleOffset.x;
        shot->position.components.y.value = self->position.components.y.value + muzzleOffset.y + WORLD_UNITS(128);
        shot->position.components.z.value = self->position.components.z.value + muzzleOffset.z;
        pitch = ANGLE_180 - GetPitchTo(&aimPoint, &shot->position.coordinates);
        shot->rotation.pitch = ShortestAngleDelta12(self->rotation.pitch, pitch);
        shot->rotation.heading = self->rotation.heading;
        shot->rotation.roll = 0;
        shot->velocity.x = 0;
        shot->velocity.y = 0;
        shot->velocity.z = -2048;
        shot->spawn.values.spawnValue = g_entityStats[self->type]->attackDamage;
        SNOWLBIT_SHOT_DATA(shot)->parent = (EntityBody *)self;
    }
    return (uint8_t *)shot;
}

/* 0x800EE52C */
void Snowlbit_Stagger(Actor *self)
{
    SnowlbitData *data = SNOWLBIT_DATA(self);
    switch (self->phase) {
        case 0:
            self->animation = 5;
            PlaySoundAt(SOUND_ENEMY_HIT_HARD, &self->position.coordinates);
            self->velocity.y = -480;
            self->velocity.z = 256;
            self->acceleration.y = 64;
            self->phase++;
            data->status &= 0xcf;
            self->tint = ENTITY_TINT_FLASH;
            data->hitShape = 3;
            return;
        case 1:
            MoveEntityLocal((struct EntityBody *)self, 0, (int)self->velocity.y, (int)self->velocity.z);
            self->velocity.y += self->acceleration.y;
            if (((signed char)self->animationStatus & ANIMATION_FINISHED) != 0) {
                self->phase++;
                return;
            }
            break;
        case 2:
            MoveEntityLocal((struct EntityBody *)self, 0, (int)self->velocity.y, (int)self->velocity.z);
            self->velocity.y += self->acceleration.y;
            if ((data->contact & SNOWLBIT_CONTACT_ABOVE_FLOOR) == 0) {
                self->animation = 6;
                self->phase++;
                return;
            }
            break;
        case 3:
            if (((signed char)self->animationStatus & ANIMATION_FINISHED) != 0) {
                self->step = 4;
                self->phase = 0;
                self->subPhase = 0;
                data->status = (data->status | 0x30) & 0xbf;
            }
    }
}

/* 0x800EF0C0 */
uint32_t Snowlbit_MoveWithCollision(Actor *self)
{
    uint32_t collisionTest;
    int value;
    uint32_t collision;
    SnowlbitData *data = SNOWLBIT_DATA(self);
    collision = 0;
    data->contact = 0;
    collisionTest = TestEntityMapCollision(self);
    if ((collisionTest & COLLISION_OFF_MAP) != 0) {
        data->contact |= 8;
    }
    if ((int)collisionTest < 0) {
        collision = MoveEntityWithMapCollision((struct EntityBody *)self);
        if ((int)collision < 0) {
            self->position.coordinates = self->previousPosition;
        }
        if ((collision & COLLISION_WALL) != 0) {
            data->contact = 1;
        }
        if ((data->status & SNOWLBIT_BOUNCES) != 0) {
            value = ReflectAnglesOnCollision(&self->rotation, collision);
            if (value != 0) {
                data->contact |= 2;
            }
        }
    }
    value = GetEntityFloorHeight(self);
    if (self->airborne == 0) {
        if (value - self->position.components.y.parts.units > 16) {
            data->contact |= SNOWLBIT_CONTACT_ABOVE_FLOOR;
            return 1;
        }
        self->position.components.y.parts.units = (short)value;
        return 0;
    }
    if ((data->status & SNOWLBIT_BOUNCES) == 0 && (collision & (COLLISION_FLOOR | COLLISION_CEILING)) != 0) {
        self->airborne = 0;
        self->position.components.y.parts.units = (short)value;
        data->contact |= 2;
    }
    return 0;
}

/* 0x800EE33C */
void Snowlbit_FlyAfterThrow(Actor *self)
{
    SnowlbitData *data = SNOWLBIT_DATA(self);
    self->velocity.y += self->acceleration.y;
    MoveEntityLocal((struct EntityBody *)self, 0, (int)self->velocity.y, (int)self->velocity.z);
    if ((data->hit.flags & HIT_BODY) != 0) {
        self->step = 9;
        *(volatile uint8_t *)&self->phase = 0;
        data->status |= SNOWLBIT_BEATEN;
        return;
    }
    Snowlbit_MoveWithCollision(self);
    if ((data->contact & SNOWLBIT_CONTACT_ABOVE_FLOOR) == 0) {
        self->step = 5;
        *(volatile uint8_t *)&self->phase = 0;
        data->hitShape = 0;
        data->status = (data->status | 0x30) & 0xbf;
    }
}

/* 0x800EDB68 */
void Snowlbit_Fight(Actor *self)
{
    uint32_t lifted;
    SnowlbitData *data = SNOWLBIT_DATA(self);
    if ((data->status & SNOWLBIT_HEAVY_HITS_HURT) != 0) {
        Snowlbit_TakeDamage(self);
    }
    g_snowlbitFightSteps[self->step](self);
    if ((*(uint32_t *)&data->status & (SNOWLBIT_BEATEN | SNOWLBIT_LIFTED)) == 0) {
        lifted = TryPlayerLiftEntity(self, 0);
        if (lifted != 0) {
            self->step = 3;
            self->phase = 0;
            self->subPhase = 0;
            *(volatile uint8_t *)&self->animation = 9;
            data->timer = 120;
            data->hitShape = 0xff;
            data->status = data->status & 0xcf | 0x40;
        }
        Snowlbit_MoveWithCollision(self);
    }
}

/* 0x800EDC38 */
void Snowlbit_RiseFromSnow(Actor *self)
{
    uint8_t phase;
    SnowlbitData *data = SNOWLBIT_DATA(self);
    phase = self->phase;
    switch (phase) {
        case 0:
            if (data->playerDistance <= 3072) {
                self->phase = 1;
                data->timer = 30;
            }
            break;
        case 1:
            if ((g_frameCounter & 4) != 0) {
                Snowlbit_SpawnSmokePuffRandomly(self);
            }
            if (--data->timer == 0) {
                self->flags |= ENTITY_VISIBLE;
                data->status |= 0x31;
                data->hitShape = 0;
                PlaySoundAt(SOUND_SNOWLBIT_HOP, &self->position.coordinates);
                PlaySoundAt(SOUND_RISE_FROM_GROUND, &self->position.coordinates);
                self->phase = 2;
                return;
            }
            break;
        case 2:
            if (((signed char)self->animationStatus & ANIMATION_FINISHED) != 0) {
                self->step = 1;
                self->phase = 0;
                data->timer = 0;
                data->status &= ~SNOWLBIT_HOPPING;
                return;
            }
            break;
    }
}

/* 0x800EE7B4 */
void Snowlbit_SinkIntoSnow(Actor *self)
{
    uint8_t status;
    SnowlbitData *data = SNOWLBIT_DATA(self);
    switch (self->phase) {
        case 0:
            data->status &= 0xcf;
            self->animation = 12;
            self->phase = 1;
            data->hitShape = 3;
            data->timer = 30;
            break;
        case 1:
            if ((g_frameCounter & 4) != 0) {
                Snowlbit_SpawnSmokePuffRandomly(self);
            }
            if (--data->timer == 0) {
                self->step = 0;
                self->phase = 0;
                self->animation = 3;
                self->flags &= ~ENTITY_VISIBLE;
                status = data->status;
                data->hitShape = 0xff;
                data->timer = 0;
                data->status = status & ~SNOWLBIT_ABOVE_SNOW;
                PlaySoundAt(SOUND_SINK_INTO_GROUND, &self->position.coordinates);
                return;
            }
            break;
    }
}

/* 0x800EE8AC */
void Snowlbit_HopAway(Actor *self)
{
    SnowlbitData *data = SNOWLBIT_DATA(self);
    int headingDelta;
    if ((data->contact & 1) != 0) {
        data->status |= SNOWLBIT_HOP_HIT_WALL;
    }
    switch (self->phase) {
        case 0:
            if (++data->hopCount > 2) {
                self->phase = 5;
                data->hopCount = 0;
            } else {
                headingDelta = ShortestAngleDelta12(
                    self->rotation.heading, GetHeadingTo(&g_player.position.coordinates, &self->position.coordinates));
                headingDelta += ANGLE_180;
                self->rotation.heading += headingDelta;
                self->velocity.z = -376;
                self->animation = 1;
                PlaySoundAt(SOUND_SNOWLBIT_HOP, &self->position.coordinates);
                self->acceleration.y = 128;
                self->velocity.y = -960;
                data->timer = 3;
                self->phase = 1;
                self->subPhase = 0;
                data->status |= SNOWLBIT_HOPPING;
            }
            break;
        case 1:
            if (--data->timer == 0) {
                MoveEntityLocal((struct EntityBody *)self, 0, self->velocity.y, self->velocity.z);
                self->velocity.y += self->acceleration.y;
                self->phase = 2;
            }
            break;
        case 2:
            if ((data->contact & SNOWLBIT_CONTACT_ABOVE_FLOOR) == 0) {
                self->phase = 0;
                data->status &= ~SNOWLBIT_HOPPING;
                break;
            }
            if (self->subPhase == 0 && self->velocity.y > 0) {
                self->animation = 2;
                self->phase = 3;
            }
            MoveEntityLocal((struct EntityBody *)self, 0, self->velocity.y, self->velocity.z);
            self->velocity.y += self->acceleration.y;
            break;
        case 3:
            if ((data->contact & SNOWLBIT_CONTACT_ABOVE_FLOOR) == 0) {
                self->phase = 4;
                self->animation = 13;
                self->velocity.z = -256;
                data->status &= ~SNOWLBIT_HOPPING;
                break;
            }
            MoveEntityLocal((struct EntityBody *)self, 0, self->velocity.y, self->velocity.z);
            self->velocity.y += self->acceleration.y;
            break;
        case 4:
            if (((signed char)self->animationStatus & ANIMATION_FINISHED) != 0) {
                if ((data->status & SNOWLBIT_HOP_HIT_WALL) != 0) {
                    data->status &= ~SNOWLBIT_HOP_HIT_WALL;
                    self->phase = 5;
                } else {
                    self->phase = 0;
                }
            } else {
                MoveEntityLocal((struct EntityBody *)self, 0, 0, self->velocity.z);
            }
            break;
        case 5:
            headingDelta = ShortestAngleDelta12(
                self->rotation.heading, GetHeadingTo(&g_player.position.coordinates, &self->position.coordinates));
            data->turnStep = (short)(headingDelta >> 4);
            data->timer = 16;
            self->animation = 14;
            self->phase = 6;
            break;
        case 6:
            if (--data->timer == 0) {
                self->step = 1;
                self->phase = 0;
            } else {
                self->rotation.heading += data->turnStep;
            }
            break;
    }
}

/* 0x800EE6B4 */
void Snowlbit_StaggerMidHop(Actor *self)
{
    SnowlbitData *data = SNOWLBIT_DATA(self);
    switch (self->phase) {
        case 0:
            self->animation = 6;
            PlaySoundAt(SOUND_ENEMY_HIT_HARD, &self->position.coordinates);
            self->velocity.y = -480;
            self->velocity.z = 256;
            self->acceleration.y = 64;
            data->status &= 0xcf;
            self->tint = ENTITY_TINT_FLASH;
            self->phase++;
            data->hitShape = 3;
            break;
        case 1:
            MoveEntityLocal((struct EntityBody *)self, 0, (int)self->velocity.y, (int)self->velocity.z);
            self->velocity.y += self->acceleration.y;
            if ((data->contact & SNOWLBIT_CONTACT_ABOVE_FLOOR) == 0) {
                self->step = 4;
                self->phase = 0;
                self->subPhase = 0;
                data->status |= 0x30;
                data->status &= ~SNOWLBIT_HOPPING;
                return;
            }
            break;
    }
}

/* 0x800EEBA8 */
void Snowlbit_CollapseAndDropPickups(Actor *self)
{
    signed char timer;
    SnowlbitData *data = SNOWLBIT_DATA(self);
    switch (self->phase) {
        case 0:
            CountEnemyDefeat();
            SpawnExplosionClusterAtEntity(self);
            self->animation = 7;
            data->hitShape = 3;
            self->phase = 1;
            break;
        case 1:
            if (((signed char)self->animationStatus & ANIMATION_FINISHED) != 0) {
                self->animation = 8;
                self->phase = 2;
                data->timer = 30;
                return;
            }
            break;
        case 2:
            timer = --data->timer;
            if (timer == 15) {
                data->hitShape = 0xff;
                return;
            }
            if (timer <= 0) {
                DropPickups(&self->position.coordinates, (uint32_t)g_entityStats[self->type][self->statsRow].dropTable);
                self->state = 2;
                self->step = 0;
                self->phase = 0;
                data->timer = 0;
                return;
            }
            break;
    }
}

/* 0x800EECE4 */
void Snowlbit_ExplodeAndDropPickups(Actor *self)
{
    SnowlbitData *data = SNOWLBIT_DATA(self);
    switch (self->phase) {
        case 0:
            CountEnemyDefeat();
            self->flags &= ~ENTITY_VISIBLE;
            SpawnExplosionClusterAtEntity(self);
            DropPickups(&self->position.coordinates, (uint32_t)g_entityStats[self->type][self->statsRow].dropTable);
            data->timer = 15;
            self->phase++;
            data->hitShape = 3;
            break;
        case 1:
            if (--data->timer == 0) {
                self->state = 2;
                self->step = 0;
                self->phase = 0;
                return;
            }
            break;
    }
}

/* 0x800EF2B0 */
void Snowlbit_SpawnSmokePuffRandomly(Actor *self)
{
    Unit *effect;
    effect = CreateCommonUnit();
    if (effect != 0) {
        effect->flags = 1;
        effect->type = 0;
        effect->spawnFlags |= 5;
        effect->variant = 3;
        effect->position.x = self->position.components.x.parts.units - ((NEXT_RANDOM2() & 0xff) - 128);
        effect->position.y = self->position.components.y.parts.units - (NEXT_RANDOM2() & 0x3f);
        effect->position.z = self->position.components.z.parts.units - ((NEXT_RANDOM2() & 0xff) - 128);
        effect->spawn.values.spawnValue = (NEXT_RANDOM2() & 0xf) + 0xc0;
    }
}

/* 0x800F9E78 */
CollisionShape g_snowlbitCollisionShape = { -64, 64, -160, 0, -64, 64 };

extern ActorFunc g_snowlbitCarriedPhases[];

/* 0x800EE1D4 */
void Snowlbit_RunCarriedPhases(Actor *self)
{
    g_snowlbitCarriedPhases[(uint32_t)self->phase](self);
}

/* 0x800EEF34 */
int Snowlbit_TakeDamage(Actor *self)
{
    uint32_t hit;
    uint32_t damage;
    uint8_t status;
    SnowlbitData *data = (SnowlbitData *)&self->data;
    hit = SNOWLBIT_DATA(self)->hit.flags;
    if ((hit & (HIT_FROM_PLAYER | HIT_KNOCKDOWN | HIT_ATTACK)) != 0) {
        self->tint = ENTITY_TINT_FLASH;
        damage = hit & HIT_DAMAGE;
        if (AddEntityLife(self, -(int)damage) != 0) {
            status = data->status;
            if ((status & SNOWLBIT_BEATEN) == 0) {
                self->step = (status & SNOWLBIT_HOPPING) == 0 ? 8 : 9;
                self->phase = 0;
                data->status |= SNOWLBIT_BEATEN;
                return -1;
            }
        } else {
            if (damage >= g_entityStats[self->type][self->statsRow].stunDamage) {
                if ((data->status & SNOWLBIT_HOPPING) != 0) {
                    self->step = 7;
                    goto clearPhase;
                }
                goto stagger;
            }
            PlaySoundAt(SOUND_ENEMY_HIT, &self->position.coordinates);
        }
    }
    if ((data->status & SNOWLBIT_HEAVY_HITS_HURT) == 0 || (hit & HIT_STRENGTH_RESULT) == 0 || (hit & 0x4000000) == 0) {
        goto done;
    }
    if (AddEntityLife(self, -(int)(hit & HIT_DAMAGE)) == 0) {
        goto stagger;
    }
    if ((data->status & SNOWLBIT_HOPPING) != 0) {
        return 0;
    }
    if ((data->status & SNOWLBIT_BEATEN) != 0) {
        return 0;
    }
    self->step = 8;
    self->phase = 0;
    data->status |= SNOWLBIT_BEATEN;
    goto done;
stagger:
    self->step = 6;
clearPhase:
    self->phase = 0;
done:
    return 0;
}

/* 0x800EDD70 */
void Snowlbit_HopTowardPlayer(Actor *self)
{
    int turnAngle;
    int16_t turnStep;
    SnowlbitData *data = SNOWLBIT_DATA(self);
    switch (self->phase) {
        case 0:
            if (data->playerDistance < 1024) {
                if (IsOffScreenAndFar(&self->position.coordinates, 0) != 0) {
                    self->step = 5;
                    self->phase = 0;
                    return;
                }
                NEXT_RANDOM2();
                if ((g_randomSeed & 3) == 0) {
                    self->step = 5;
                } else {
                    self->step = 2;
                }
                self->phase = 0;
                return;
            }
            if (data->playerDistance > 3072) {
                self->step = 4;
                self->phase = 0;
                return;
            }
            self->velocity.z = -376;
            turnAngle = ShortestAngleDelta12(self->rotation.heading,
                                             GetHeadingTo(&g_player.position.coordinates, &self->position.coordinates));
            if ((signed char)data->turnSign > 0) {
                turnAngle += 256;
            } else {
                turnAngle -= 256;
            }
            turnStep = turnAngle >> 1;
            data->turnStep = turnStep;
            self->rotation.heading += turnStep;
            self->phase = 1;
            self->subPhase = 0;
            return;
        case 1:
            self->rotation.heading += data->turnStep;
            self->animation = 1;
            PlaySoundAt(SOUND_SNOWLBIT_HOP, &self->position.coordinates);
            self->acceleration.y = 128;
            self->velocity.y = -960;
            data->status |= SNOWLBIT_HOPPING;
            data->turnSign = ~data->turnSign;
            data->timer = 3;
            self->phase = 2;
            self->subPhase = 0;
            return;
        case 2:
            if (--data->timer == 0) {
                MoveEntityLocal((struct EntityBody *)self, 0, self->velocity.y, self->velocity.z);
                self->velocity.y += self->acceleration.y;
                self->phase = 3;
                return;
            }
            break;
        case 3:
            if ((data->contact & SNOWLBIT_CONTACT_ABOVE_FLOOR) == 0) {
                self->phase = 0;
                data->status &= ~SNOWLBIT_HOPPING;
                return;
            }
            if (self->subPhase == 0 && self->velocity.y > 0) {
                self->animation = 2;
                self->phase = 4;
            }
            MoveEntityLocal((struct EntityBody *)self, 0, self->velocity.y, self->velocity.z);
            self->velocity.y += self->acceleration.y;
            return;
        case 4:
            if ((data->contact & SNOWLBIT_CONTACT_ABOVE_FLOOR) == 0) {
                self->phase = 5;
                self->animation = 13;
                self->velocity.z = -256;
                data->status &= ~SNOWLBIT_HOPPING;
                return;
            }
            MoveEntityLocal((struct EntityBody *)self, 0, self->velocity.y, self->velocity.z);
            self->velocity.y += self->acceleration.y;
            return;
        case 5:
            if (((signed char)self->animationStatus & ANIMATION_FINISHED) != 0) {
                self->phase = 0;
                return;
            }
            MoveEntityLocal((struct EntityBody *)self, 0, 0, self->velocity.z);
            break;
    }
}

/* 0x800EEDE8 */
void Snowlbit_SetHitSpheres(Actor *self)
{
    EntityStats *stats;
    uint16_t size;
    int16_t touchDamage;
    uint32_t hitClass;
    uint32_t hitKind;
    uint32_t immuneClasses;
    uint32_t extraFlags;
    uint8_t strength;
    SnowlbitData *data;
    ShortVector hitCenter;
    data = (SnowlbitData *)&self->data;
    data->hit.x = self->previousPosition.x.parts.units;
    data->hit.z = self->previousPosition.z.parts.units;
    data->hit.flags = 0;
    stats = g_entityStats[self->type] + self->statsRow;
    hitCenter.x = self->position.components.x.parts.units;
    hitCenter.y = self->position.components.y.parts.units - 100;
    hitCenter.z = self->position.components.z.parts.units;
    switch (data->hitShape) {
        case 0:
            touchDamage = stats->contactDamage;
            size = 48;
            hitClass = HIT_CLASS_ENEMY;
            hitKind = HIT_KNOCKDOWN | HIT_BODY;
            immuneClasses = 0x80000000;
            extraFlags = HIT_COMPARE_STRENGTH;
            strength = stats->hitStrength;
            break;
        case 1:
            size = 48;
            hitClass = 0x200000;
            hitKind = HIT_KNOCKDOWN | HIT_BODY;
            immuneClasses = 0x80000000;
            touchDamage = stats->contactDamage;
            extraFlags = 0x80000;
            strength = 0;
            break;
        case 2:
            touchDamage = stats->contactDamage;
            size = 256;
            hitClass = HIT_CLASS_ENEMY;
            hitKind = HIT_KNOCKDOWN | HIT_BODY;
            immuneClasses = 0x80000000;
            extraFlags = 0;
            strength = stats->hitStrength;
            break;
        case 3:
            size = 48;
            hitClass = HIT_CLASS_ENEMY;
            hitKind = HIT_TOUCH;
            immuneClasses = 0xff000000;
            touchDamage = 0;
            extraFlags = 0;
            strength = stats->hitStrength;
            break;
        default:
            return;
    }
    AddHitSphere(&hitCenter.x, &data->hit,
                 (uint32_t)self->index << 24 | hitClass | extraFlags | (uint32_t)strength << 9 | (uint32_t)(size >> 2),
                 touchDamage | (immuneClasses | hitKind));
}
