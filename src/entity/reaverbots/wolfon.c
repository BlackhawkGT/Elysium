#include "angles.h"
#include "callbacks_entity.h"
#include "common_unit_work.h"
#include "drache_ships.h"
#include "drill_bon.h"
#include "effects_small.h"
#include "entity.h"
#include "entity_allocators.h"
#include "entity_animation_functions.h"
#include "entity_stats.h"
#include "entity_views.h"
#include "event_scene.h"
#include "fixed_point.h"
#include "flag_names.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "geetz_wingtip_trail_work.h"
#include "jagd_krabbe.h"
#include "life_and_energy.h"
#include "long_vector_views.h"
#include "main_tables.h"
#include "mammoo.h"
#include "menu_data.h"
#include "minimap_runtime_state.h"
#include "model_state_views.h"
#include "models_misc.h"
#include "player.h"
#include "player_position_words.h"
#include "player_record.h"
#include "player_struct.h"
#include "player_views.h"
#include "reaverbot_functions.h"
#include "render_data.h"
#include "scalar_types.h"
#include "scene_data.h"
#include "scene_spawn_helpers.h"
#include "sera.h"
#include "shop_menu.h"
#include "ps1_libc.h"
#include "sound_names.h"
#include "stage_data.h"
#include "state_tables.h"
#include "struct_copies.h"
#include "tanks.h"
#include "townsperson.h"
#include "units.h"
#include "weapon_functions.h"
#include "wolfon.h"
#include "wolfon_lunge.h"
#include "wolfon_sides.h"
#include "wolfon_states.h"
#include "world_functions.h"
#include "wrapped_weapon_updates.h"
#include "zimmerman_variant1_steps.h"

/* 0x800F2E50 */
CollisionShape g_wolfonCollisionShape = { -64, 64, -180, 0, -128, 128 };

/* 0x800FB1FC */
CollisionShape g_wolfonSaulKadaCollisionShape = { -64, 64, -128, 0, -32, 96 };

/* 0x800F2E98 */
CollisionShape g_wolfonSceneCollisionShape = { -32, 32, -64, 0, -64, 64 };

extern ActorFunc g_wolfonStates[3];
extern Handler g_wolfonSceneStates[3];
extern ActorFunc g_wolfonSaulKadaStates[3];

extern ActorFunc g_wolfonCirclePlayerPhases[];

/* 0x800EB820 */
void Wolfon_RunStep(Actor *self)
{
    WolfonData *data = WOLFON_DATA(self);
    if (self->life >= 0 && (data->status & WOLFON_TAKES_HITS) != 0) {
        Wolfon_TakeDamage(self);
    }
    g_wolfonSteps[self->step](self);
    Wolfon_MoveWithCollision(self);
    if ((signed char)self->animationEvents != 0) {
        PlaySoundAt(SOUND_WOLFON_STEP, &self->position.coordinates);
    }
}

/* 0x800EB8B0 */
void Wolfon_WakeWhenPlayerNear(Actor *self)
{
    WolfonData *data = WOLFON_DATA(self);
    switch ((uint8_t)self->phase) {
        case 0:
            if (data->playerDistance <= 4096) {
                self->animation = 0;
                self->phase++;
            }
            break;
        case 1:
            if (((signed char)self->animationStatus & ANIMATION_FINISHED) != 0) {
                self->animation = 4;
                self->phase++;
                return;
            }
            break;
        case 2:
            if (((signed char)self->animationStatus & ANIMATION_FINISHED) != 0) {
                self->step = 1;
                self->animation = 3;
                ENTITY_RESET_PHASE(self);
                return;
            }
            break;
    }
}

/* 0x800EB960 */
void Wolfon_RunTowardPlayer(Actor *self)
{
    WolfonData *data = WOLFON_DATA(self);
    int angleToPlayer;
    uint16_t heading;
    uint32_t playerHeading;
    playerHeading = GetHeadingTo(&g_player.position.coordinates, &self->position.coordinates);
    angleToPlayer = ShortestAngleDelta12((int)(short)self->rotation.heading, (int)playerHeading);
    heading = self->rotation.heading + (short)angleToPlayer & ANGLE_MASK;
    self->rotation.heading = heading;
    self->velocity.z = -1024;
    MovePositionAtHeading(&self->position.coordinates, (int)(short)self->rotation.heading, 0, 0, -1024);
    if (((signed char)self->animationStatus & ANIMATION_FINISHED) != 0) {
        if ((data->wallHit & 1) != 0) {
            self->step = 3;
            self->phase = 0;
            return;
        }
        if (data->playerDistance <= 3072) {
            self->step = 2;
            self->phase = 0;
            self->subPhase = 0;
            return;
        }
        if (data->playerDistance >= 4096) {
            self->step = 7;
            ENTITY_RESET_PHASE(self);
        }
    }
}

/* 0x800EBEEC */
void Wolfon_TurnAwayFromWall(Actor *self)
{
    WolfonData *data = WOLFON_DATA(self);
    if (self->phase == 0) {
        data->timer = 16;
        self->phase++;
    }
    self->rotation.heading += 64;
    data->timer--;
    if (data->timer == 0) {
        self->step = 1;
        self->phase = 0;
    }
}

/* 0x800EBE60 */
void Wolfon_TurnOutOfCircle(Actor *self)
{
    WolfonData *data = WOLFON_DATA(self);
    switch (self->subPhase) {
        case 0:
            if (self->turnSpeed > 0) {
                self->animation = 11;
            } else {
                self->animation = 8;
            }
            self->subPhase++;
            break;
        case 1:
            if (((signed char)self->animationStatus & ANIMATION_FINISHED) != 0) {
                if (data->playerDistance <= 2048) {
                    self->step = 6;
                } else {
                    self->step = 7;
                }
                ENTITY_RESET_PHASE(self);
                return;
            }
            break;
    }
}

/* 0x800EBF50 */
void Wolfon_KnockedBack(Actor *self)
{
    WolfonData *data = (WolfonData *)&self->data;
    switch (self->phase) {
        case 0:
            self->animation = 19;
            PlaySoundAt(SOUND_WOLFON_HURT, &self->position.coordinates);
            data->status &= 0x8f;
            self->phase++;
            data->timer = 2;
            return;
        case 1:
            data->timer--;
            if (data->timer == 0) {
                self->velocity.y = -480;
                self->velocity.z = 256;
                self->acceleration.y = 64;
                self->rotation.heading = data->savedHeading + ANGLE_180;
                self->airborne = 1;
                self->phase++;
                MoveEntityLocal((struct EntityBody *)self, 0, self->velocity.y, self->velocity.z);
                return;
            }
            break;
        case 2:
            MoveEntityLocal((struct EntityBody *)self, 0, (int)self->velocity.y, (int)self->velocity.z);
            self->velocity.y += self->acceleration.y;
            if ((signed char)self->airborne == 0) {
                self->animation = 20;
                PlaySoundAt(SOUND_WOLFON_LAND, &self->position.coordinates);
                self->phase++;
                return;
            }
            break;
        case 3:
            if (((signed char)self->animationStatus & ANIMATION_FINISHED) != 0) {
                self->animation = 21;
                self->phase++;
                return;
            }
            break;
        case 4:
            if (((signed char)self->animationStatus & ANIMATION_FINISHED) != 0) {
                data->status |= 0x70;
                self->step = 1;
                self->animation = 3;
                ENTITY_RESET_PHASE(self);
            }
    }
}

/* 0x800EC104 */
void Wolfon_FallThenCircle(Actor *self)
{
    switch ((uint8_t)self->phase) {
        case 0:
            self->velocity.y = 0;
            self->phase++;
            break;
        case 1:
            self->velocity.y += 64;
            if (self->velocity.y <= 512) {
                break;
            }
            self->phase++;
            break;
        case 2:
            if (self->airborne == 0) {
                self->step = 2;
                self->phase = 0;
                self->subPhase = 2;
            }
            break;
    }
    MovePositionAtHeading(&self->position.coordinates, 0, 0, (int)self->velocity.y, (int)self->velocity.z);
}

/* 0x800EB6DC */
void Wolfon_Init(Actor *self)
{
    int flags;
    uint32_t result;
    int32_t life;
    int playerDistance;
    WolfonData *data = (WolfonData *)&self->data;
    result = AttachEntityModelDefault(self);
    if (result == 0) {
        RemoveActor(self);
        return;
    }
    self->flags |= ENTITY_VISIBLE;
    if ((signed char)self->spawn.settings.spawnSetting == 0) {
        self->animation = 3;
    } else {
        self->animation = 1;
    }
    self->previousAnimation = ANIMATION_NONE;
    life = (uint16_t)g_entityStats[self->type][self->statsRow].life;
    self->maxLife = life;
    self->life = life;
    *(uint32_t *)&self->velocity = 0;
    *(uint32_t *)&self->velocity.z = 0;
    self->rotation.roll = 0;
    self->rotation.pitch = 0;
    self->collisionShape = &g_wolfonCollisionShape;
    self->extraCollisionShapes = 0;
    self->extraCollisionShapeCount = 0;
    self->airborne = 0;
    self->onEntity = 0;
    self->groundEntity = 0;
    self->entityCollision = 0;
    ZeroWordRange(&self->data, &self->data.words[7]);
    data->sequenceStep = 0;
    data->hopCount = 0;
    playerDistance = GetDistanceXZ(&self->position.coordinates, &g_player.position.coordinates);
    flags = data->status;
    data->playerDistance = playerDistance;
    data->defeated = 0;
    data->savedHeading = 0;
    data->status = flags | 0x70;
    ShowTopLifeGauge((struct EntityBody *)self, 1, 1, 0xff);
    self->state = 1;
    if ((signed char)self->spawn.settings.spawnSetting == 0) {
        self->step = 1;
    } else {
        self->step = 0;
    }
    ENTITY_RESET_PHASE(self);
}

/* 0x800EE0E8 */
void Wolfon_SaulKada_Init(Actor *self)
{
    WolfonSaulKadaData *data;
    EntityStats *stats;
    int life;
    uint8_t modelVariant;
    data = (WolfonSaulKadaData *)&self->data;
    modelVariant = 2;
    if (AttachEntityModelVariant(self, &modelVariant) == 0) {
        RemoveActor(self);
        return;
    }
    self->flags |= ENTITY_VISIBLE;
    self->animation = 1;
    self->previousAnimation = ANIMATION_NONE;
    stats = g_entityStats[self->type];
    life = stats[self->statsRow].life;
    self->maxLife = life;
    self->life = life;
    *(uint32_t *)&self->velocity = 0;
    *(uint32_t *)&self->velocity.z = 0;
    self->rotation.roll = 0;
    self->rotation.pitch = 0;
    self->collisionShape = &g_wolfonSaulKadaCollisionShape;
    self->extraCollisionShapes = 0;
    self->extraCollisionShapeCount = 0;
    self->airborne = 0;
    self->onEntity = 0;
    self->groundEntity = 0;
    self->entityCollision = 0;
    ZeroWordRange(data, &self->data.words[7]);
    data->homeX = self->position.components.x.parts.units;
    data->homeZ = self->position.components.z.parts.units;
    data->homeHeading = self->rotation.heading;
    data->guardSide = 0;
    data->savedHeading = 0;
    data->defeated = 0;
    self->spawn.settings.spawnSetting = 0;
    if (self->variant == 0) {
        self->spawn.values.spawnValue2 = 5120;
    } else {
        self->spawn.values.spawnValue2 = 2944;
    }
    data->status |= 6;
    MarkEntityCell(self->index, 0);
    self->state = 1;
    self->step = 0;
    ENTITY_RESET_PHASE(self);
}

/* 0x800EE2CC */
void Wolfon_SaulKada_WakeWhenPlayerNear(Actor *self)
{
    int playerDistance;
    EntityPosition home = {0}; /* original stack */
    WolfonSaulKadaData *data = WOLFON_SAUL_KADA_DATA(self);
    switch (self->phase) {
        case 0:
            home.x.parts.units = data->homeX;
            home.y.parts.units = 0;
            home.z.parts.units = data->homeZ;
            playerDistance = GetDistanceXZ(&home, &g_player.position.coordinates);
            if (playerDistance < (uint16_t)self->spawn.values.spawnValue2) {
                self->animation = 0;
                self->phase++;
            }
            break;
        case 1:
            if (((signed char)self->animationStatus & ANIMATION_FINISHED) != 0) {
                self->step = 3;
                self->animation = 3;
                PlaySoundAt(SOUND_WOLFON_CHARGE, &self->position.coordinates);
                ENTITY_RESET_PHASE(self);
                return;
            }
            break;
    }
}

/* 0x800EE63C */
void Wolfon_SaulKada_RestUntilPlayerNear(Actor *self)
{
    int playerDistance;
    EntityPosition home = {0}; /* original stack */
    WolfonSaulKadaData *data = WOLFON_SAUL_KADA_DATA(self);
    switch ((uint8_t)self->phase) {
        case 0:
            self->animation = 23;
            self->phase++;
            return;
        case 1:
            if (((signed char)self->animationStatus & ANIMATION_FINISHED) != 0) {
                self->animation = 24;
                self->phase++;
                return;
            }
            break;
        case 2:
            home.x.parts.units = data->homeX;
            home.y.parts.units = 0;
            home.z.parts.units = data->homeZ;
            playerDistance = GetDistanceXZ(&home, &g_player.position.coordinates);
            if (playerDistance < (uint16_t)self->spawn.values.spawnValue2) {
                self->animation = 25;
                self->phase++;
                return;
            }
            break;
        case 3:
            if (((signed char)self->animationStatus & ANIMATION_FINISHED) != 0) {
                self->step = 3;
                self->animation = 3;
                PlaySoundAt(SOUND_WOLFON_CHARGE, &self->position.coordinates);
                ENTITY_RESET_PHASE(self);
            }
    }
}

/* 0x800EC3F8 */
void Wolfon_RestUntilPlayerNear(Actor *self)
{
    WolfonData *data = WOLFON_DATA(self);
    switch ((uint8_t)self->phase) {
        case 0:
            self->animation = 23;
            self->velocity.z = 4;
            self->phase++;
            return;
        case 1:
            MovePositionAtHeading(&self->position.coordinates, 0, 0, 0, (int)self->velocity.z);
            if (((signed char)self->animationStatus & ANIMATION_FINISHED) != 0) {
                self->animation = 24;
                self->phase++;
                return;
            }
            break;
        case 2:
            if (data->playerDistance < 4096) {
                self->animation = 25;
                self->phase++;
                return;
            }
            break;
        case 3:
            if (((signed char)self->animationStatus & ANIMATION_FINISHED) != 0) {
                self->step = 1;
                self->animation = 3;
                ENTITY_RESET_PHASE(self);
            }
    }
}

/* 0x800ECD18 */
void Wolfon_Variant1_Init(Actor *self)
{
    WolfonVariant1Data *data = WOLFON_VARIANT_1_DATA(self);
    int modelAttached;
    modelAttached = AttachEntityModelDefault(self);
    if (modelAttached == 0) {
        RemoveActor(self);
        return;
    }
    self->animation = 1;
    self->previousAnimation = ANIMATION_NONE;
    *(uint32_t *)&self->velocity = 0;
    *(uint32_t *)&self->velocity.z = 0;
    self->rotation.roll = 0;
    self->rotation.pitch = 0;
    self->collisionShape = &g_wolfonSceneCollisionShape;
    self->airborne = 0;
    self->onEntity = 0;
    self->groundEntity = 0;
    self->entityCollision = 0;
    self->flags |= ENTITY_VISIBLE;
    data->animating = 1;
    data->castsShadow = 0;
    self->state = 1;
    self->step = 0;
    ENTITY_RESET_PHASE(self);
}

/* 0x800EBDA8 */
void Wolfon_KeepCirclingInRange(Actor *self)
{
    WolfonData *data = WOLFON_DATA(self);
    if (self->subPhase == 0) {
        self->subPhase = 1;
        if (self->turnSpeed > 0) {
            self->turnSpeed = 16;
        } else {
            self->turnSpeed = -16;
        }
    }
    self->rotation.heading += self->turnSpeed;
    self->moveHeading += self->pitchSpeed;
    MovePositionAtHeading(&self->position.coordinates, (int)self->moveHeading, 0, 0, (int)self->velocity.z);
    if (data->playerDistance <= 2048 || data->playerDistance >= 4096) {
        self->phase = 2;
        self->subPhase = 0;
    }
}

/* 0x800ECDB8 */
void Wolfon_Variant1_RunScene(Actor *self, EventScene *scene)
{
    Unit *effect;
    int landed;
    WolfonVariant1Data *data = WOLFON_VARIANT_1_DATA(self);
    Wolfon_Variant1_CheckFloorGap(self);
    switch ((uint8_t)self->step) {
        case 0:
            if (scene->cue == 3 && scene->cueTime == 160) {
                self->animation = 0;
                self->step++;
                return;
            }
            break;
        case 1:
            switch (scene->cueTime) {
                case 190:
                    self->animation = 4;
                    return;
                case 209:
                    data->animating = 0;
                    return;
                case 229:
                    data->animating = 1;
                    return;
                case 260:
                    self->step = 2;
                    self->phase = 0;
                    return;
            }
            break;
        case 2:
            if (scene->cueTime == 270) {
                data->castsShadow = 1;
            }
            if (scene->cueTime == 285 && (effect = CreateCommonUnit()) != 0) {
                effect->flags = 1;
                effect->type = 7;
                effect->spawnFlags |= SPAWN_LATE_UPDATE;
                effect->position.x = 2896;
                effect->position.y = -1152;
                effect->position.z = 10064;
                effect->spawn.values.spawnValue = 0x100;
                effect->spawn.settings.spawnSetting3 = 0x10;
                effect->spawn.settings.spawnSetting4 = 0;
            }
            landed = Wolfon_Variant1_HopBackward(self);
            if (landed != 0) {
                self->animation = 32;
                self->velocity.z = -768;
                self->step++;
                return;
            }
            break;
        case 3:
            MovePositionAtHeading(&self->position.coordinates, (int)self->rotation.heading, 0, 0,
                                  (int)self->velocity.z);
            if ((signed char)self->animationEvents != 0) {
                PlaySoundAt(SOUND_WOLFON_STEP, &self->position.coordinates);
            }
    }
}

/* 0x800EEA14 */
void Wolfon_SaulKada_KnockedBack(Actor *self)
{
    int timer;
    WolfonSaulKadaData *data = (WolfonSaulKadaData *)&self->data;
    switch ((uint8_t)self->phase) {
        case 0:
            self->animation = 19;
            PlaySoundAt(SOUND_WOLFON_HURT, &self->position.coordinates);
            data->status &= 0xf9;
            self->spawn.settings.spawnSetting = 2;
            self->phase++;
            return;
        case 1:
            timer = self->spawn.settings.spawnSetting - 1;
            self->spawn.settings.spawnSetting = timer;
            if ((signed char)timer == 0) {
                self->velocity.y = -480;
                self->velocity.z = 256;
                self->acceleration.y = 64;
                self->rotation.heading = data->savedHeading + ANGLE_180;
                self->airborne = 1;
                self->phase++;
                MoveEntityLocal((struct EntityBody *)self, 0, self->velocity.y, self->velocity.z);
                return;
            }
            break;
        case 2:
            MoveEntityLocal((struct EntityBody *)self, 0, (int)self->velocity.y, (int)self->velocity.z);
            self->velocity.y += self->acceleration.y;
            if (self->airborne == 0) {
                self->animation = 20;
                PlaySoundAt(SOUND_WOLFON_LAND, &self->position.coordinates);
                self->phase++;
                return;
            }
            break;
        case 3:
            if (((signed char)self->animationStatus & ANIMATION_FINISHED) != 0) {
                self->animation = 21;
                self->phase++;
                return;
            }
            break;
        case 4:
            if (((signed char)self->animationStatus & ANIMATION_FINISHED) != 0) {
                data->status |= 6;
                self->animation = 3;
                self->step = 3;
                ENTITY_RESET_PHASE(self);
            }
    }
}

/* 0x800ED07C */
uint32_t Wolfon_Variant1_HopBackward(Actor *self)
{
    WolfonVariant1Data *data = (WolfonVariant1Data *)&self->data;
    switch (data->hopStep) {
        case 0:
            self->animation = 15;
            PlaySoundAt(SOUND_WOLFON_JUMP, &self->position.coordinates);
            self->airborne = 1;
            data->hopStep++;
            self->velocity.x = 0;
            self->velocity.y = -320;
            self->velocity.z = -512;
            self->acceleration.y = 64;
            MovePositionAtHeading(&self->position.coordinates, (int)self->rotation.heading, 0, self->velocity.y,
                                  self->velocity.z);
            break;
        case 1:
            if (self->velocity.y > 0) {
                self->animation = 16;
                data->hopStep++;
            }
            MovePositionAtHeading(&self->position.coordinates, (int)self->rotation.heading, 0, (int)self->velocity.y,
                                  (int)self->velocity.z);
            self->velocity.y += self->acceleration.y;
            break;
        case 2:
            if (self->airborne == 0) {
                self->animation = 17;
                PlaySoundAt(SOUND_WOLFON_HOP_LAND, &self->position.coordinates);
                data->hopStep++;
                break;
            }
            MovePositionAtHeading(&self->position.coordinates, (int)self->rotation.heading, 0, (int)self->velocity.y,
                                  (int)self->velocity.z);
            self->velocity.y += self->acceleration.y;
            break;
        case 3:
            if (((signed char)self->animationStatus & ANIMATION_FINISHED) != 0) {
                return 1;
            }
    }
    return 0;
}

/* 0x800EE8E4 */
void Wolfon_SaulKada_MoveAroundNeighbor(Actor *self)
{
    WolfonSaulKadaData *data = WOLFON_SAUL_KADA_DATA(self);
    int moveFlags;
    int timer;
    EntityBody *other;
    uint32_t flankHeading;
    int reached;
    other = (EntityBody *)GetEntityFromLink(data->link);
    moveFlags = data->link;
    if (self->phase == 0) {
        ChooseRelativeMoveDirection(self, &data->link);
        self->phase = 1;
        self->spawn.settings.spawnSetting = 30;
    }
    if ((moveFlags & RELATIVE_MOVE_FLANK) != 0) {
        flankHeading = GetFlankHeading(self, other, &data->link, 512);
        TurnEntityToward((struct EntityBody *)self, flankHeading, 32);
    }
    if ((moveFlags & RELATIVE_MOVE_SPEED_UP) != 0) {
        reached = ApproachMagnitude(&self->velocity.z, -16, 1088);
        if (reached != 0) {
            self->velocity.z = -1088;
        }
    }
    if ((moveFlags & RELATIVE_MOVE_SLOW_DOWN) != 0) {
        reached = ApproachMagnitude(&self->velocity.z, -16, 768);
        if (reached != 0) {
            self->velocity.z = -768;
        }
    }
    MoveEntityLocal((struct EntityBody *)self, 0, 0, (int)self->velocity.z);
    timer = self->spawn.settings.spawnSetting - 1;
    self->spawn.settings.spawnSetting = timer;
    if (((signed char)timer == 0) || ((signed char)other->flags == 0)) {
        self->spawn.settings.spawnSetting = 0;
        self->step = 3;
        ENTITY_RESET_PHASE(self);
    }
}

/* 0x800EEBB8 */
void Wolfon_SaulKada_Die(Actor *self)
{
    WolfonSaulKadaData *data = WOLFON_SAUL_KADA_DATA(self);
    signed char timer;
    switch (self->phase) {
        case 0:
            CountEnemyDefeat();
            self->flags &= ~ENTITY_VISIBLE;
            SpawnExplosionClusterAtEntity(self);
            DropPickups(&self->position.coordinates, (uint32_t)g_entityStats[self->type][self->statsRow].dropTable);
            data->defeated = 1;
            self->spawn.settings.spawnSetting = 15;
            self->phase++;
            break;
        case 1:
            timer = self->spawn.settings.spawnSetting - 1;
            self->spawn.settings.spawnSetting = timer;
            if (timer == 0) {
                self->state = 2;
                self->step = 0;
                ENTITY_RESET_PHASE(self);
                return;
            }
            break;
    }
}

/* 0x800ECFC8 */
uint32_t Wolfon_Variant1_CheckFloorGap(Actor *self)
{
    int value;
    uint32_t moveResult;
    moveResult = 0;
    value = TestEntityMapCollision(self);
    if ((value < 0) && (moveResult = MoveEntityWithMapCollision((struct EntityBody *)self), (int)moveResult < 0)) {
        self->position.coordinates = self->previousPosition;
    }
    value = GetEntityFloorHeight(self);
    if ((signed char)self->airborne == 0) {
        if (value - self->position.components.y.parts.units > 16) {
            return 1;
        }
    } else {
        if ((moveResult & (COLLISION_FLOOR | COLLISION_CEILING)) == 0) {
            return 0;
        }
        self->airborne = 0;
    }
    self->position.components.y.parts.units = (short)value;
    return 0;
}

/* 0x800EC4F8 */
void Wolfon_Die(Actor *self)
{
    WolfonData *data = WOLFON_DATA(self);
    switch (self->phase) {
        case 0:
            CountEnemyDefeat();
            self->flags &= ~ENTITY_VISIBLE;
            SpawnExplosionClusterAtEntity(self);
            DropPickups(&self->position.coordinates, (uint32_t)g_entityStats[self->type][self->statsRow].dropTable);
            data->defeated = 1;
            data->timer = 15;
            self->phase++;
            break;
        case 1:
            if (--data->timer == 0) {
                self->state = 2;
                self->step = 0;
                ENTITY_RESET_PHASE(self);
                return;
            }
            break;
    }
}

/* 0x800EC914 */
uint32_t Wolfon_MoveWithCollision(Actor *self)
{
    WolfonData *data = WOLFON_DATA(self);
    uint16_t floorHeight;
    int collision;
    uint32_t moveResult;
    moveResult = 0;
    data->wallHit = 0;
    collision = TestEntityMapCollision(self);
    if (collision < 0) {
        moveResult = MoveEntityWithMapCollision((struct EntityBody *)self);
        if ((int)moveResult < 0) {
            self->position.coordinates = self->previousPosition;
        }
        if ((moveResult & COLLISION_WALL) != 0) {
            data->wallHit = 1;
        }
    }
    floorHeight = GetEntityFloorHeight(self);
    if ((signed char)self->airborne != 0) {
        if ((moveResult & (COLLISION_FLOOR | COLLISION_CEILING)) != 0) {
            self->airborne = 0;
            self->position.components.y.parts.units = floorHeight;
        }
    } else {
        self->position.components.y.parts.units = floorHeight;
    }
    return 0;
}

/* 0x800ECA44 */
uint32_t Wolfon_RunMoveSequence(Actor *self, int altAnimation)
{
    uint8_t step;
    WolfonData *data = (WolfonData *)&self->data;
    step = data->sequenceStep;
    switch (step) {
        case 0:
            if (altAnimation == 0) {
                self->animation = 12;
            } else {
                self->animation = 15;
            }
            PlaySoundAt(SOUND_WOLFON_JUMP, &self->position.coordinates);
            self->airborne = 1;
            data->sequenceStep++;
            data->hopCount = 0;
            data->status &= 0xbf;
            MovePositionAtHeading(&self->position.coordinates, (int)self->rotation.heading, 0, (int)self->velocity.y,
                                  (int)self->velocity.z);
            break;
        case 1:
            if (data->hopCount == 0 && self->velocity.y > 0) {
                if (altAnimation == 0) {
                    self->animation = 13;
                } else {
                    self->animation = 16;
                }
                data->hopCount++;
            }
            if ((signed char)self->airborne == 0) {
                if (altAnimation == 0) {
                    self->animation = 14;
                } else {
                    self->animation = 14;
                }
                PlaySoundAt(SOUND_WOLFON_HOP_LAND, &self->position.coordinates);
                data->status |= 0x40;
                data->sequenceStep++;
                break;
            }
            MovePositionAtHeading(&self->position.coordinates, (int)self->rotation.heading, 0, (int)self->velocity.y,
                                  (int)self->velocity.z);
            self->velocity.y += self->acceleration.y;
            break;
        case 2:
            if (((signed char)self->animationStatus & ANIMATION_FINISHED) != 0) {
                return 1;
            }
            break;
    }
    return 0;
}

/* 0x800EE23C */
void Wolfon_SaulKada_RunStep(Actor *self)
{
    WolfonSaulKadaData *data = WOLFON_SAUL_KADA_DATA(self);
    if (self->life >= 0 && (data->status & 2) != 0) {
        Wolfon_ApplyDamage(self);
    }
    g_wolfonSaulKadaSteps[self->step](self);
    Wolfon_MoveOnFloor(self);
    if ((signed char)self->animationEvents != 0) {
        PlaySoundAt(SOUND_WOLFON_STEP, &self->position.coordinates);
    }
}

/* 0x800EEF30 */
uint32_t Wolfon_MoveOnFloor(Actor *self)
{
    WolfonSaulKadaData *data = WOLFON_SAUL_KADA_DATA(self);
    uint16_t floorHeight;
    int collision;
    uint32_t moveResult;
    moveResult = 0;
    data->wallHit = 0;
    collision = TestEntityMapCollision(self);
    if (collision < 0) {
        moveResult = MoveEntityWithMapCollision((struct EntityBody *)self);
        if ((int)moveResult < 0) {
            self->position.coordinates = self->previousPosition;
        }
        if ((moveResult & COLLISION_WALL) != 0) {
            data->wallHit = 1;
        }
    }
    floorHeight = GetEntityFloorHeight(self);
    if ((signed char)self->airborne != 0) {
        if ((moveResult & (COLLISION_FLOOR | COLLISION_CEILING)) != 0) {
            self->airborne = 0;
            self->position.components.y.parts.units = floorHeight;
        }
    } else {
        self->position.components.y.parts.units = floorHeight;
    }
    return 0;
}

/* 0x800EE744 */
void Wolfon_SaulKada_ChasePlayer(Actor *self)
{
    WolfonSaulKadaData *data = WOLFON_SAUL_KADA_DATA(self);
    int value;
    uint32_t blocked;
    int16_t playerHeading;
    value = GetPlayerSideAlongFacing(self);
    if (value != 0) {
        self->step = 1;
        ENTITY_RESET_PHASE(self);
        return;
    }
    playerHeading = GetHeadingTo(&g_player.position.coordinates, &self->position.coordinates);
    value = ShortestAngleDelta12((int)self->rotation.heading, (int)(short)playerHeading);
    if (value >= 32) {
        self->rotation.heading += 32;
    } else {
        if (value <= -32) {
            self->rotation.heading -= 32;
        } else {
            self->rotation.heading += (short)value;
        }
    }
    self->velocity.z = -1024;
    MovePositionAtHeading(&self->position.coordinates, (int)self->rotation.heading, 0, 0, -1024);
    if ((data->wallHit & 1) != 0) {
        data->targetHeading = (short)playerHeading;
        self->step = 4;
        ENTITY_RESET_PHASE(self);
        return;
    }
    blocked = FindEntityInNearbyCells((EntityBody *)self, &data->link, 0);
    if (blocked != 0) {
        self->step = 5;
        ENTITY_RESET_PHASE(self);
    }
}

/* 0x800EE388 */
void Wolfon_SaulKada_ReturnToGuardSpot(Actor *self)
{
    uint8_t side;
    int16_t homeHeading;
    EntityPosition target;
    WolfonSaulKadaData *data = WOLFON_SAUL_KADA_DATA(self);
    switch (self->phase) {
        case 0:
            self->animation = 2;
            self->phase++;
            self->spawn.settings.spawnSetting = 0;
            break;
        case 1:
            if (GetPlayerSideAlongFacing(self) == 0) {
                self->animation = 3;
                self->spawn.settings.spawnSetting = 0;
                self->step = 3;
                ENTITY_RESET_PHASE(self);
                return;
            }
            if ((signed char)++self->spawn.settings.spawnSetting > 90) {
                self->animation = 3;
                self->phase++;
            }
            break;
        case 2:
            if (self->subPhase == 0) {
                data->guardSide = GetPlayerSideAlongFacing(self);
                self->subPhase++;
            }
            /* The fractional halves are left unset. */
            target.x.parts.units = data->homeX;
            target.y.parts.units = 0;
            target.z.parts.units = data->homeZ;
            side = data->guardSide;
            if (side == 2) {
                target.x.parts.units -= self->spawn.values.spawnValue2;
            } else if (side == 3) {
                target.x.parts.units += self->spawn.values.spawnValue2;
            } else if (side == 4) {
                target.z.parts.units -= self->spawn.values.spawnValue2;
            } else if (side == 5) {
                target.z.parts.units += self->spawn.values.spawnValue2;
            }
            {
                EntityPosition *position = &self->position.coordinates;
                self->rotation.heading +=
                    (short)ShortestAngleDelta12(self->rotation.heading, (short)GetHeadingTo(&target, position));
                self->velocity.z = -1024;
                MovePositionAtHeading(position, self->rotation.heading, 0, 0, -1024);
                if (GetDistanceXZ(&target, position) >= 1024) {
                    return;
                }
            }
            if (data->guardSide == 2) {
                data->homeX -= self->spawn.values.spawnValue2;
            } else if (data->guardSide == 3) {
                data->homeX += self->spawn.values.spawnValue2;
            } else if (data->guardSide == 4) {
                data->homeZ -= self->spawn.values.spawnValue2;
            } else if (data->guardSide == 5) {
                data->homeZ += self->spawn.values.spawnValue2;
            }
            if (data->guardSide != 1) {
                data->homeHeading = (data->homeHeading + ANGLE_180) & ANGLE_MASK;
            }
            homeHeading = data->homeHeading;
            self->step = 2;
            ENTITY_RESET_PHASE(self);
            self->rotation.heading = homeHeading;
            break;
    }
}

/* 0x800EB5A4 */
void UpdateWolfon(Actor *self)
{
    WolfonData *data = WOLFON_DATA(self);
    /* Dead code - this stack space is never used. */
    uint8_t unused[8];
    const Player *player = &g_player;
    self->previousAnimation = self->animation;
    self->previousPosition = self->position.coordinates;
    SAVE_PREVIOUS_FACING(self);
    self->tint = ENTITY_TINT_NORMAL;
    self->wasAirborne = self->airborne;
    self->wasOnEntity = self->onEntity;
    g_wolfonStates[self->state](self);
    if ((self->flags & ENTITY_ACTIVE) != 0) {
        if (self->animation == self->previousAnimation) {
            StepPrimaryAnimation(self);
        } else {
            SetPrimaryAnimationFrameAndUpdate(self, self->animation, 0);
        }
        Wolfon_SetHitCapsules(self);
        data->playerDistance = GetDistanceXZ(&self->position.coordinates, &player->position.coordinates);
        if ((self->flags & ENTITY_VISIBLE) != 0) {
            AddShadow((struct EntityBody *)self, 128, 192, 0);
        }
    }
}

/* 0x800ECBE4 */
void UpdateWolfon_Variant1(Actor *self)
{
    /* Dead code - this stack space is never used. */
    uint8_t unused[8];
    WolfonVariant1Data *data = WOLFON_VARIANT_1_DATA(self);
    self->previousAnimation = self->animation;
    self->previousPosition = self->position.coordinates;
    SAVE_PREVIOUS_FACING(self);
    self->tint = ENTITY_TINT_NORMAL;
    self->wasAirborne = self->airborne;
    self->wasOnEntity = self->onEntity;
    g_wolfonSceneStates[self->state](self, &g_eventScene);
    if ((self->flags & ENTITY_ACTIVE) != 0) {
        if (self->animation == self->previousAnimation) {
            if (data->animating != 0) {
                StepPrimaryAnimation(self);
            }
        } else {
            SetPrimaryAnimationFrameAndUpdate(self, (uint32_t)self->animation, 0);
        }
    }
    if ((self->flags & ENTITY_VISIBLE) != 0 && (signed char)data->castsShadow != 0) {
        AddShadow((struct EntityBody *)self, 128, 192, 0);
    }
}

/* 0x800EDFD8 */
void UpdateWolfon_SaulKada(Actor *self)
{
    /* Dead code - this stack space is never used. */
    uint8_t unused[8];
    self->previousAnimation = self->animation;
    self->previousPosition = self->position.coordinates;
    SAVE_PREVIOUS_FACING(self);
    self->tint = ENTITY_TINT_NORMAL;
    self->wasAirborne = self->airborne;
    self->wasOnEntity = self->onEntity;
    g_wolfonSaulKadaStates[self->state](self);
    if ((self->flags & ENTITY_ACTIVE) != 0) {
        if (self->animation == self->previousAnimation) {
            StepPrimaryAnimation(self);
        } else {
            SetPrimaryAnimationFrameAndUpdate(self, (uint32_t)self->animation, 0);
        }
        Wolfon_UpdateHitCapsules(self);
        if ((self->flags & ENTITY_VISIBLE) != 0) {
            AddShadow((struct EntityBody *)self, 128, 192, 0);
        }
    }
}

/* 0x800EE84C */
void Wolfon_SaulKada_TurnTowardPlayer(Actor *self)
{
    WolfonSaulKadaData *data = WOLFON_SAUL_KADA_DATA(self);
    int angleDiff;
    int absAngleDiff;
    angleDiff = ShortestAngleDelta12((int)self->rotation.heading, (int)data->targetHeading);
    absAngleDiff = abs(angleDiff);
    if (absAngleDiff > 32) {
        if (angleDiff >= 32) {
            self->rotation.heading += 32;
        } else {
            self->rotation.heading -= 32;
        }
    } else {
        data->targetHeading = 0;
        self->step = 3;
        ENTITY_RESET_PHASE(self);
    }
}

/* 0x800EF060 */
uint32_t GetPlayerSideAlongFacing(Actor *self)
{
    WolfonSaulKadaData *data = WOLFON_SAUL_KADA_DATA(self);
    Player *player = &g_player;
    int reach;
    int margin;
    if (self->variant == 0) {
        reach = 5632;
        margin = 512;
    } else {
        reach = 3072;
        margin = 512;
    }
    if (data->homeHeading == ANGLE_90) {
        if (player->position.components.x.parts.units < data->homeX - reach) {
            return 1;
        }
        if (player->position.components.x.parts.units > margin + data->homeX) {
            return 2;
        }
    } else if (data->homeHeading == ANGLE_270) {
        if (player->position.components.x.parts.units > reach + data->homeX) {
            return 1;
        }
        if (player->position.components.x.parts.units < data->homeX - margin) {
            return 3;
        }
    } else if (data->homeHeading == 0) {
        if (player->position.components.z.parts.units < data->homeZ - reach) {
            return 1;
        }
        if (player->position.components.z.parts.units > margin + data->homeZ) {
            return 4;
        }
    } else if (data->homeHeading == ANGLE_180) {
        if (player->position.components.z.parts.units > reach + data->homeZ) {
            return 1;
        }
        if (player->position.components.z.parts.units < data->homeZ - margin) {
            return 5;
        }
    }
    return 0;
}

/* 0x800EBA54 */
void Wolfon_RunCirclePhases(Actor *self)
{
    g_wolfonCirclePlayerPhases[(uint32_t)self->phase](self);
}

/* 0x800EBA90 */
void Wolfon_LeapAsideAndCircle(Actor *self)
{
    WolfonData *data = WOLFON_DATA(self);
    switch (self->subPhase) {
        case 0:
            if (ShortestAngleDelta12(self->rotation.heading,
                                     GetHeadingTo(&g_player.position.coordinates, &self->position.coordinates)) > 0) {
                data->leapSide = 0;
                self->rotation.heading -= ANGLE_90;
            } else {
                data->leapSide = 1;
                self->rotation.heading += ANGLE_90;
            }
            self->velocity.x = 0;
            self->velocity.y = -640;
            self->velocity.z = -1024;
            self->acceleration.y = 256;
            self->subPhase++;
            data->sequenceStep = 0;
            return;
        case 1:
            if (Wolfon_RunMoveSequence(self, 0) != 0) {
                ShortestAngleDelta12(self->rotation.heading,
                                     GetHeadingTo(&g_player.position.coordinates, &self->position.coordinates));
                if (data->leapSide != 0) {
                    self->animation = 9;
                } else {
                    self->animation = 6;
                }
                self->velocity.z = -1024;
                self->subPhase++;
                return;
            }
            break;
        case 2:
            MovePositionAtHeading(&self->position.coordinates, self->rotation.heading, 0, 0, self->velocity.z);
            if (data->leapSide != 0) {
                self->rotation.heading -= 32;
            } else {
                self->rotation.heading += 32;
            }
            if (((signed char)self->animationStatus & ANIMATION_FINISHED) != 0) {
                if (data->leapSide != 0) {
                    self->animation = 7;
                } else {
                    self->animation = 10;
                }
                data->timer = 120;
                data->lungeTimer = 300;
                self->subPhase++;
                return;
            }
            break;
        case 3:
            MovePositionAtHeading(&self->position.coordinates, self->rotation.heading, 0, 0, self->velocity.z);
            if (data->leapSide != 0) {
                self->rotation.heading -= 32;
            } else {
                self->rotation.heading += 32;
            }
            if (IsOffScreenAndFar(&self->position.coordinates, 0) == 0) {
                if (data->playerDistance <= 2048) {
                    self->step = 6;
                    ENTITY_RESET_PHASE(self);
                    data->timer = 0;
                    data->lungeTimer = 0;
                }
                data->lungeTimer--;
                if (data->lungeTimer == 0) {
                    self->step = 7;
                    ENTITY_RESET_PHASE(self);
                    data->timer = 0;
                    data->lungeTimer = 0;
                    return;
                }
            } else {
                data->timer--;
                if (data->timer == 0) {
                    self->subPhase++;
                    return;
                }
            }
            break;
        case 4:
            MovePositionAtHeading(&self->position.coordinates, self->rotation.heading, 0, 0, self->velocity.z);
            if (data->leapSide != 0) {
                self->rotation.heading -= 8;
            } else {
                self->rotation.heading += 8;
            }
            if (IsOffScreenAndFar(&self->position.coordinates, 0) == 0) {
                data->timer = 120;
                data->lungeTimer = 300;
                self->subPhase = 3;
            }
    }
}

/* 0x800EEE34 */
int Wolfon_ApplyDamage(Actor *self)
{
    int damage;
    WolfonSaulKadaData *data = WOLFON_SAUL_KADA_DATA(self);
    damage = data->hit.flags & HIT_DAMAGE;
    if ((data->hit.flags & HIT_FROM_PLAYER) != 0) {
        self->tint = ENTITY_TINT_FLASH;
        if (AddEntityLife(self, -damage) != 0) {
            if ((data->status & 1) == 0) {
                self->step = 7;
                ENTITY_RESET_PHASE(self);
                data->status |= 1;
                return -1;
            }
        } else if (damage >= g_entityStats[self->type][self->statsRow].stunDamage) {
            PlaySoundAt(SOUND_ENEMY_HIT_HARD, &self->position.coordinates);
            data->savedHeading = data->hitHeading;
            self->step = 6;
            ENTITY_RESET_PHASE(self);
            return 0;
        } else {
            PlaySoundAt(SOUND_ENEMY_HIT, &self->position.coordinates);
        }
    }
    return 0;
}

/* 0x800EC5FC */
void Wolfon_SetHitCapsules(Actor *self)
{
    /* The last byte of the Wolfon's data turns off contact hits. */
    EntityStats *stats;
    WolfonData *data;
    ResidualVector frontPoint;
    ResidualVector backPoint;
    uint32_t immuneClasses;
    uint32_t extraFlags;
    uint32_t hitKind;
    short attack;
    stats = g_entityStats[self->type] + self->statsRow;
    data = WOLFON_DATA(self);
    data->hit.x = self->previousPosition.x.parts.units;
    data->hit.z = self->previousPosition.z.parts.units;
    data->hit.flags = 0;
    if (data->defeated == 0) {
        hitKind = HIT_KNOCKDOWN | HIT_BODY;
        immuneClasses = 0x80000000;
        attack = stats->contactDamage;
        extraFlags = HIT_COMPARE_STRENGTH;
    } else {
        hitKind = HIT_TOUCH;
        immuneClasses = 0xff000000;
        attack = 0;
        extraFlags = 0;
    }
    frontPoint = MakeHeadingVectorXZ(self->rotation.heading, 64);
    frontPoint.x += self->position.components.x.parts.units;
    frontPoint.y = self->position.components.y.parts.units - 64;
    frontPoint.z += self->position.components.z.parts.units;
    backPoint = MakeHeadingVectorXZ(self->rotation.heading, -64);
    backPoint.x += self->position.components.x.parts.units;
    backPoint.y = self->position.components.y.parts.units - 64;
    backPoint.z += self->position.components.z.parts.units;
    AddHitCapsule(&frontPoint.x, 16, &backPoint.x, 16, &data->hit,
                  (((uint32_t)self->index << 24) | ((extraFlags | HIT_CLASS_ENEMY) & 0x00ffffffu)) |
                      ((((uint32_t)stats->hitStrength << 9) | 0x9000u) & 0x0001ffffu),
                  attack | (immuneClasses | hitKind));
}

/* 0x800EECB8 */
void Wolfon_UpdateHitCapsules(Actor *self)
{
    EntityStats *stats;
    WolfonSaulKadaData *data;
    ResidualVector frontPoint;
    ResidualVector backPoint;
    uint32_t immuneClasses;
    uint32_t hitKind;
    uint32_t extraFlags;
    short attack;
    stats = g_entityStats[self->type] + self->statsRow;
    data = WOLFON_SAUL_KADA_DATA(self);
    data->hit.x = self->previousPosition.x.parts.units;
    data->hit.z = self->previousPosition.z.parts.units;
    data->hit.flags = 0;
    if (data->defeated == 0) {
        hitKind = HIT_KNOCKDOWN | HIT_BODY;
        immuneClasses = 0x80000000;
        attack = stats->contactDamage;
        extraFlags = HIT_COMPARE_STRENGTH;
    } else {
        hitKind = HIT_TOUCH;
        immuneClasses = 0xff000000;
        attack = 0;
        extraFlags = 0;
    }
    frontPoint = MakeHeadingVectorXZ(self->rotation.heading, 64);
    frontPoint.x += self->position.components.x.parts.units;
    frontPoint.y = self->position.components.y.parts.units - 96;
    frontPoint.z += self->position.components.z.parts.units;
    backPoint = MakeHeadingVectorXZ(self->rotation.heading, -64);
    backPoint.x += self->position.components.x.parts.units;
    backPoint.y = self->position.components.y.parts.units - 96;
    backPoint.z += self->position.components.z.parts.units;
    AddHitCapsule(&frontPoint.x, 12, &backPoint.x, 12, &data->hit,
                  ((uint32_t)self->index << 24) | ((extraFlags | HIT_CLASS_ENEMY) & 0x00ffffffu) | 0x9000u,
                  attack | (immuneClasses | hitKind));
}

/* 0x800EC78C */
int Wolfon_TakeDamage(Actor *self)
{
    uint32_t hit;
    uint32_t damage;
    WolfonData *data = WOLFON_DATA(self);
    hit = data->hit.flags;
    if ((hit & (HIT_FROM_PLAYER | HIT_KNOCKDOWN | HIT_ATTACK)) != 0) {
        self->tint = ENTITY_TINT_FLASH;
        damage = hit & HIT_DAMAGE;
        if (AddEntityLife(self, -damage) != 0) {
            if ((data->status & WOLFON_DEFEATED) == 0) {
                self->step = 8;
                ENTITY_RESET_PHASE(self);
                data->status |= WOLFON_DEFEATED;
                return -1;
            }
        } else if (damage >= g_entityStats[self->type][self->statsRow].stunDamage) {
            PlaySoundAt(SOUND_ENEMY_HIT_HARD, &self->position.coordinates);
            data->savedHeading = data->hitHeading;
            self->step = 4;
            ENTITY_RESET_PHASE(self);
            return 0;
        } else {
            PlaySoundAt(SOUND_ENEMY_HIT, &self->position.coordinates);
        }
    }
    if ((data->status & WOLFON_TAKES_HITS) != 0 && (hit & HIT_STRENGTH_RESULT) != 0 && (hit & 0x4000000) != 0) {
        if (AddEntityLife(self, -(hit & HIT_DAMAGE)) != 0) {
            if ((data->status & 4) == 0) {
                if ((data->status & WOLFON_DEFEATED) == 0) {
                    self->step = 8;
                    ENTITY_RESET_PHASE(self);
                    data->status |= WOLFON_DEFEATED;
                }
            }
            return 0;
        }
        self->step = 4;
        ENTITY_RESET_PHASE(self);
    }
    return 0;
}

/* 0x800ECFA8 */
void Wolfon_RemoveActorState(Actor *self)
{
    RemoveActor(self);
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
