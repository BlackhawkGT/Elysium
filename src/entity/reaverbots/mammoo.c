#include "angles.h"
#include "audio_functions.h"
#include "audio_state.h"
#include "callbacks_entity.h"
#include "collision_functions.h"
#include "common_model_work_views.h"
#include "common_unit_work.h"
#include "drache_ships.h"
#include "effects_small.h"
#include "entity.h"
#include "entity_allocators.h"
#include "entity_animation_functions.h"
#include "entity_stats.h"
#include "entity_views.h"
#include "event_scene.h"
#include "fixed_point.h"
#include "flag_names.h"
#include "frame_counter.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "geetz_wingtip_trail_work.h"
#include "hit_record.h"
#include "libgte.h"
#include "main_flow_functions.h"
#include "main_tables.h"
#include "mammoo.h"
#include "mammoo_charger_states.h"
#include "mammoo_combat.h"
#include "mammoo_effects.h"
#include "mammoo_hit_spheres.h"
#include "mammoo_pits_flags.h"
#include "mammoo_pits_states.h"
#include "mammoo_pits_steps.h"
#include "mammoo_state_tables.h"
#include "mammoo_updates.h"
#include "mammoo_variant4_steps.h"
#include "map_piece.h"
#include "map_piece_views.h"
#include "menu_data.h"
#include "minimap_runtime_state.h"
#include "model_state_views.h"
#include "models_misc.h"
#include "player.h"
#include "player_position_words.h"
#include "player_record.h"
#include "player_struct.h"
#include "player_views.h"
#include "position_math_functions.h"
#include "random.h"
#include "reaverbot_functions.h"
#include "save_data.h"
#include "save_state_views.h"
#include "scalar_types.h"
#include "scene_spawn_helpers.h"
#include "sera.h"
#include "shop_menu.h"
#include "small_actors.h"
#include "ps1_libc.h"
#include "ps1_libgte.h"
#include "sound_names.h"
#include "stage_data.h"
#include "stage_spawn_record_views.h"
#include "state_tables.h"
#include "struct_copies.h"
#include "weapon_functions.h"
#include "work_point.h"
#include "world_functions.h"
#include "world_map_work_view.h"
#include "world_units.h"
#include "wrapped_weapon_updates.h"
#include "zimmerman_variant1_steps.h"

/* 0x800FCD60 */
uint16_t g_mammooWakeDistances[2] = {
    1536,
    2560,
};

CollisionShape g_mammooCollisionShape = { -200, 200, -352, 0, -200, 200 };

/* 0x800EEBE8 */
void UpdateMammoo(Actor *self)
{
    MammooData *data = MAMMOO_DATA(self);
    self->previousAnimation = self->animation;
    self->previousPosition = self->position.coordinates;
    SAVE_PREVIOUS_FACING(self);
    self->wasAirborne = self->airborne;
    self->wasOnEntity = self->onEntity;
    self->tint = ENTITY_TINT_NORMAL;
    g_mammooVariantStates[self->subtype][self->state](self);
    if (data->work.charger.hitCount < 0) {
        data->work.charger.hitCount++;
    }
}

/* 0x800EEF78 */
void Mammoo_CalincaRuinsPits_RecoilFromWall(Actor *self)
{
    uint8_t currentPhase;
    int footing;
    MammooData *data = MAMMOO_DATA(self);
    MoveEntityLocal((struct EntityBody *)self, 0, 0, (int)self->velocity.z);
    footing = Mammoo_CalincaRuinsPits_StickToFloor(self, 2);
    currentPhase = self->phase;
    switch (currentPhase) {
        case 0:
            data->work.pits.status &= ~(MAMMOO_CHARGING | MAMMOO_HIT);
            self->phase++;
            PlaySoundAt(SOUND_MAMMOO_WALL_CRASH, &self->position.coordinates);
            break;
        case 1:
            if (((signed char)self->animationStatus & ANIMATION_FINISHED) != 0) {
                data->work.pits.timer = 0;
                self->velocity.z = 0;
                self->animation = 0;
                self->phase++;
            }
            break;
        case 2:
            if (++data->work.pits.timer >= 30) {
                Mammoo_CalincaRuinsPits_ChooseHeadingOrLeap(self);
            }
            break;
    }
    if (footing == 1) {
        self->velocity.y = 0;
        self->acceleration.y = 96;
        self->animation = 15;
        self->step = 4;
        ENTITY_RESET_PHASE(self);
    }
}

/* 0x800EF9F4 */
void Mammoo_CalincaRuinsPits_Die(Actor *self)
{
    uint8_t currentPhase;
    Model *explosion;
    MammooData *data = (MammooData *)&self->data;
    if ((g_frameCounter & 1) != 0) {
        self->tint = ENTITY_TINT_FLASH;
    }
    currentPhase = self->phase;
    switch (currentPhase) {
        case 0:
            explosion = CreateCommonModel();
            if (explosion != 0) {
                explosion->flags = 1;
                explosion->type = 8;
                explosion->variant = 0;
                explosion->spawnFlags |= 2;
                explosion->position.components.x.parts.units = self->position.components.x.parts.units;
                explosion->position.components.y.parts.units = self->position.components.y.parts.units - 256;
                explosion->position.components.z.parts.units = self->position.components.z.parts.units;
                explosion->spawn.values.spawnValue = 0x80;
                explosion->spawn.values.spawnValue2 = 0x3f;
            }
            self->phase++;
            break;
        case 1:
            if (((signed char)self->animationStatus & ANIMATION_FINISHED) != 0) {
                data->work.home.y = 0;
                self->animation = 13;
                self->phase++;
                data->work.pits.status |= MAMMOO_IGNORES_HITS;
                return;
            }
            break;
        case 2:
            if (++data->work.home.y == 30) {
                explosion = CreateCommonModel();
                if (explosion != 0) {
                    explosion->flags = 1;
                    explosion->type = 7;
                    explosion->variant = 0;
                    explosion->spawnFlags |= 2;
                    explosion->position.components.x.parts.units = self->position.components.x.parts.units;
                    explosion->position.components.y.parts.units = self->position.components.y.parts.units - 256;
                    explosion->position.components.z.parts.units = self->position.components.z.parts.units;
                    explosion->spawn.values.spawnValue = 0xc0;
                    explosion->spawn.values.spawnValue2 = 0;
                }
                ENTITY_START_STATE(self, 2);
                DropPickups(&self->position.coordinates, (uint32_t)g_entityStats[self->type][self->subtype].dropTable);
                return;
            }
            break;
    }
}

/* 0x800EFBDC */
void Mammoo_CalincaRuinsPits_RecoilThenTurnAway(Actor *self)
{
    uint8_t currentPhase;
    int footing;
    MammooData *data = MAMMOO_DATA(self);
    MoveEntityLocal((struct EntityBody *)self, 0, 0, (int)self->velocity.z);
    footing = Mammoo_CalincaRuinsPits_StickToFloor(self, 2);
    currentPhase = self->phase;
    switch (currentPhase) {
        case 0:
            data->work.pits.status &= ~(MAMMOO_CHARGING | MAMMOO_HIT);
            self->phase++;
            PlaySoundAt(SOUND_MAMMOO_WALL_CRASH, &self->position.coordinates);
            break;
        case 1:
            if (((signed char)self->animationStatus & ANIMATION_FINISHED) != 0) {
                data->work.pits.timer = 0;
                self->velocity.z = 0;
                self->animation = 0;
                self->phase++;
            }
            break;
        case 2:
            if (++data->work.pits.timer >= 30) {
                self->turnSpeed = 112;
                self->velocity.z = -960;
                self->step = 9;
                ENTITY_RESET_PHASE(self);
            }
            break;
    }
    if (footing == 1) {
        self->velocity.y = 0;
        self->acceleration.y = 96;
        self->animation = 15;
        self->step = 4;
        ENTITY_RESET_PHASE(self);
    }
}

/* 0x800F12A8 */
void Mammoo_Variant4_RunHome(Actor *self)
{
    int distance;
    MammooData *data = MAMMOO_DATA(self);
    switch (self->phase) {
        case 0:
            g_workPoint.parts.x = self->position.components.x.parts.units;
            g_workPoint.parts.y = self->position.components.y.parts.units;
            g_workPoint.parts.z = self->position.components.z.parts.units;
            distance = GetDistanceXZShort(&g_workPoint.parts.x, &data->work.home.x);
            data->work.charger.timer = (short)((distance << 4) / -(int)self->velocity.z) + 1;
            self->phase++;
            break;
        case 1:
            data->work.charger.timer--;
            if (data->work.charger.timer == 0) {
                FIObjectPlaced(self); /* frame interpolation */
                self->position.components.x.value = (int)data->work.home.x << 16;
                self->position.components.y.value = (int)data->work.home.y << 16;
                self->position.components.z.value = (int)data->work.home.z << 16;
                self->step = 6;
                ENTITY_RESET_PHASE(self);
                return;
            }
            MoveEntityLocal((struct EntityBody *)self, 0, 0, (int)self->velocity.z);
            break;
    }
}

/* 0x800F0748 */
void Mammoo_Variant1_RunStep(Actor *self)
{
    uint8_t count;
    int damageResult;
    MammooData *data = MAMMOO_DATA(self);
    if ((data->work.charger.status & MAMMOO_IGNORES_HITS) == 0) {
        damageResult = Mammoo_ApplyDamage(self);
        if (damageResult == -1) {
            self->step = 1;
            ENTITY_RESET_PHASE(self);
            self->animation = 10;
            self->velocity.z = 0;
            count = data->work.charger.hitSphereStep;
            data->work.charger.timer = 0;
            data->work.charger.hitSphereStep = count + 1;
        }
    }
    g_mammooVariant1Steps[self->step](self);
    if ((data->work.charger.status & MAMMOO_IGNORES_HITS) == 0) {
        SetMammooHitSphere(self, (uint32_t)data->work.charger.hitSphereStep);
    }
    if (self->animation == self->previousAnimation) {
        StepPrimaryAnimation(self);
    } else {
        SetPrimaryAnimationFrameAndUpdate(self, (uint32_t)self->animation, 0);
    }
    if ((self->flags & ENTITY_VISIBLE) != 0) {
        AddShadow((struct EntityBody *)self, 192, 256, 0);
    }
    if (((self->animation == 1) || (self->animation == 2)) &&
        ((self->animationFrame == 3 || (self->animationFrame == 9)))) {
        PlaySoundAt(SOUND_MAMMOO_STEP, &self->position.coordinates);
    }
}

/* 0x800F0A44 */
void AccelerateAndMoveForward(Actor *self)
{
    self->velocity.y += self->acceleration.y;
    if (8192 < self->velocity.y) {
        self->velocity.y = 8192;
    }
    MoveEntityLocal((struct EntityBody *)self, 0, (int)self->velocity.y, (int)self->velocity.z);
}

/* 0x800F4C6C */
void Mammoo_Variant3_RunStep(Actor *self)
{
    uint32_t groundPitch;
    uint32_t groundRoll;
    int angleDiff;
    g_mammooVariant3Steps[self->step](self);
    groundPitch = Mammoo_Variant3_GetGroundPitch(self, 1);
    groundRoll = Mammoo_Variant3_GetGroundRoll(self, 1);
    angleDiff = ShortestAngleDelta12((int)self->rotation.pitch, groundPitch);
    if (angleDiff + 16U > 32) {
        if (angleDiff < 0) {
            self->rotation.pitch -= 16;
        } else {
            self->rotation.pitch += 16;
        }
    } else {
        self->rotation.pitch = (short)groundPitch;
    }
    angleDiff = ShortestAngleDelta12((int)self->rotation.roll, groundRoll);
    if (angleDiff + 16U > 32) {
        if (angleDiff < 0) {
            self->rotation.roll -= 16;
        } else {
            self->rotation.roll += 16;
        }
    } else {
        self->rotation.roll = (short)groundRoll;
    }
    self->rotation.pitch = (short)groundPitch;
    self->rotation.roll = (short)groundRoll;
    if (self->animation == self->previousAnimation) {
        StepPrimaryAnimation(self);
        return;
    }
    SetPrimaryAnimationFrameAndUpdate(self, (uint32_t)self->animation, 0);
}

/* 0x800EFBC8 */
void Mammoo_Variant4_Init(Actor *self)
{
    MammooData *data;
    uint8_t modelVariant;
    uint16_t life;
    data = (MammooData *)&self->data;
    modelVariant = self->statsRow == 6 ? 3 : 0;
    if (AttachEntityModelVariant(self, &modelVariant) == 0) {
        RemoveActor(self);
        return;
    }
    self->previousAnimation = 0;
    self->flags |= ENTITY_VISIBLE;
    self->animation = 0;
    life = g_entityStats[self->type][self->statsRow].life;
    self->maxLife = life;
    self->life = life;
    *(uint32_t *)&self->acceleration.z = 0;
    *(uint32_t *)&self->acceleration = 0;
    self->rotation.roll = 0;
    self->rotation.pitch = 0;
    self->velocity.x = 0;
    self->velocity.y = 0;
    self->velocity.z = -960;
    self->pitchSpeed = 0;
    self->turnSpeed = 112;
    self->collisionShape = &g_mammooCollisionShape;
    self->entityCollision = 0;
    self->groundEntity = 0;
    ZeroWordRange(&self->data, &self->data.words[7]);
    data->work.home.x = self->position.components.x.parts.units;
    data->work.home.y = self->position.components.y.parts.units;
    data->work.home.z = self->position.components.z.parts.units;
    data->work.home.heading = self->rotation.heading;
    SetPrimaryAnimationFrameAndUpdate(self, self->animation, 0);
    ENTITY_START_STATE(self, 1);
}

/* 0x800F0154 */
void Mammoo_Variant4_CryThenRunHome(Actor *self)
{
    switch (self->phase) {
        case 0:
            self->animation = 14;
            PlaySoundAt(SOUND_MAMMOO_CHARGE, &self->position.coordinates);
            self->phase++;
            break;
        case 1:
            if (((signed char)self->animationStatus & ANIMATION_FINISHED) != 0) {
                self->animation = 1;
                self->step = 5;
                ENTITY_RESET_PHASE(self);
                return;
            }
            break;
    }
}

/* 0x800F4DF8 */
void Mammoo_Variant3_WakeAndCry(Actor *self)
{
    switch (self->phase) {
        case 0:
            if (((signed char)self->animationStatus & ANIMATION_FINISHED) != 0) {
                self->animation = 14;
                PlaySoundPanned(SOUND_RUSH_MAMMOO_CHARGE, 0, 0);
                self->phase++;
            }
            break;
        case 1:
            if (((signed char)self->animationStatus & ANIMATION_FINISHED) != 0) {
                self->animation = 7;
                self->phase++;
                break;
            }
            break;
        case 2:
            if (((signed char)self->animationStatus & ANIMATION_FINISHED) != 0) {
                self->animation = 0;
                self->step = 2;
                ENTITY_RESET_PHASE(self);
                break;
            }
            break;
    }
    RushMammoo_StickToFloor(self, 2);
}

/* 0x800EDBDC */
void Mammoo_Variant0_Init(Actor *self)
{
    int setting;
    uint32_t result;
    int life;
    MammooData *data = MAMMOO_DATA(self);
    result = AttachEntityModelDefault(self);
    if (result == 0) {
        RemoveActor(self);
        return;
    }
    self->animation = 0;
    self->previousAnimation = ANIMATION_NONE;
    life = (uint16_t)g_entityStats[self->type][self->statsRow].life;
    self->rotation.roll = 0;
    self->rotation.pitch = 0;
    *(uint32_t *)&self->velocity.z = 0;
    *(uint32_t *)&self->velocity = 0;
    self->pitchSpeed = 0;
    self->turnSpeed = 112;
    self->collisionShape = &g_mammooCollisionShape;
    self->entityCollision = 0;
    self->groundEntity = 0;
    self->maxLife = life;
    self->life = life;
    ZeroWordRange(data, &self->data.words[7]);
    SetPrimaryAnimationFrameAndUpdate(self, (uint32_t)self->animation, 0);
    setting = (signed char)self->spawn.settings.spawnSetting;
    ENTITY_START_STATE(self, 1);
    if (setting == 2) {
        result = GetEntityFloorHeight(self);
        self->position.components.y.value = (uint32_t)result << 16;
        MarkEntityCell((uint32_t)self->index, 1);
        self->animation = 0;
        self->flags |= ENTITY_VISIBLE;
        self->step = 2;
        return;
    }
    data->work.charger.status = 2;
    self->flags &= ~ENTITY_VISIBLE;
}

/* 0x800EF2E0 */
void Mammoo_CalincaRuinsPits_StayInPit(Actor *self)
{
    MammooData *data = MAMMOO_DATA(self);
    switch (self->phase) {
        case 0:
            self->phase++;
            data->work.pits.status = data->work.pits.status & ~(MAMMOO_CHARGING | MAMMOO_HIT) | MAMMOO_IGNORES_HITS;
            self->animation = 16;
            break;
        case 1:
            if (((signed char)self->animationStatus & ANIMATION_FINISHED) != 0) {
                self->phase++;
                break;
            }
            break;
        case 2:
            self->tint = 0x7f18;
            break;
    }
    QueueCollisionProbe(self, 1, 0, 0);
}

/* 0x800F4AD0 */
void UpdateMammoo_Variant3(Actor *self)
{
    self->previousAnimation = self->animation;
    self->previousPosition = self->position.coordinates;
    SAVE_PREVIOUS_FACING(self);
    self->tint = ENTITY_TINT_NORMAL;
    self->wasAirborne = self->airborne;
    self->wasOnEntity = self->onEntity;
    g_mammooVariant3States[self->state](self);
    if ((self->flags & ENTITY_VISIBLE) != 0) {
        AddShadow((struct EntityBody *)self, 768, 256, 0);
    }
}

/* 0x800F4B94 */
void Mammoo_Variant3_Init(Actor *self)
{
    int life;
    EntityStats *stats;
    uint8_t modelVariant;
    modelVariant = 1;
    if (AttachEntityModelVariant(self, &modelVariant) == 0) {
        RemoveActor(self);
        return;
    }
    self->flags |= ENTITY_VISIBLE;
    self->previousAnimation = 0;
    self->animation = 0;
    stats = g_entityStats[self->type];
    life = (uint16_t)stats[1].life << 2;
    self->rotation.roll = 0;
    self->rotation.pitch = 0;
    *(uint32_t *)&self->velocity.z = 0;
    *(uint32_t *)&self->velocity = 0;
    self->acceleration.y = 96;
    self->pitchSpeed = 0;
    self->turnSpeed = 0;
    self->collisionShape = &g_mammooVariant3CollisionShape;
    self->entityCollision = 0;
    self->groundEntity = 0;
    self->maxLife = life;
    self->life = life;
    ZeroWordRange(&self->data, &self->data.words[7]);
    SetPrimaryAnimationFrameAndUpdate(self, (uint32_t)self->animation, 0);
    ENTITY_START_STATE(self, 1);
}

/* 0x800EF55C */
void Mammoo_Variant1_Init(Actor *self)
{
    MammooData *data = MAMMOO_DATA(self);
    uint16_t life;
    int attached;
    attached = AttachEntityModelDefault(self);
    if (attached == 0) {
        RemoveActor(self);
        return;
    }
    self->scale.z = 768;
    self->scale.y = 768;
    self->scale.x = 768;
    self->animation = 1;
    self->previousAnimation = ANIMATION_NONE;
    self->flags &= ~ENTITY_VISIBLE;
    life = (uint16_t)g_entityStats[self->type][self->statsRow].life;

    *(uint32_t *)&self->acceleration.z = 0;
    *(uint32_t *)&self->acceleration = 0;
    self->rotation.roll = 0;
    self->rotation.pitch = 0;
    self->velocity.x = -960;
    self->velocity.y = 0;
    self->velocity.z = -1600;
    self->pitchSpeed = 0;
    self->turnSpeed = 112;
    self->collisionShape = 0;
    self->entityCollision = 0;
    self->groundEntity = 0;
    self->maxLife = life;
    self->life = life;
    ZeroWordRange(data, &self->data.words[7]);
    data->work.charger.status = 2;
    FIObjectPlaced(self); /* frame interpolation */
    self->position.components.x.value = 0x34d50000;
    self->position.components.y.value = -0x3330000;
    self->position.components.z.value = 0x2d50000;
    self->rotation.heading = ANGLE_90;
    self->rotation.roll = ANGLE_45;
    ENTITY_START_STATE(self, 1);
}

/* 0x800EF0B4 */
void Mammoo_CalincaRuinsPits_Fall(Actor *self)
{
    MammooData *data = MAMMOO_DATA(self);
    AccelerateAndMoveForward(self);
    Mammoo_CalincaRuinsPits_StickToFloor(self, 2);
    if (self->airborne == 0) {
        if (-128 <= self->position.components.y.parts.units) {
            self->velocity.y = 0;
            self->acceleration.y = 0;
            self->step = 11;
            ENTITY_RESET_PHASE(self);
            PlaySoundAt(SOUND_MAMMOO_LAND, &self->position.coordinates);
            return;
        }
        if ((data->work.pits.status & MAMMOO_CHARGING) != 0) {
            self->turnSpeed = 112;
            self->velocity.z = 0;
            self->step = 2;
            ENTITY_RESET_PHASE(self);
            return;
        }
        self->turnSpeed = 64;
        self->velocity.z = -512;
        self->animation = 1;
        self->step = 1;
        ENTITY_RESET_PHASE(self);
    }
}

/* 0x800EDD0C */
void Mammoo_Variant0_RunStep(Actor *self)
{
    uint8_t count;
    int damageResult;
    MammooData *data = MAMMOO_DATA(self);
    if ((data->work.charger.status & MAMMOO_IGNORES_HITS) == 0) {
        damageResult = Mammoo_ApplyDamage(self);
        if (damageResult == -1) {
            self->step = 9;
            ENTITY_RESET_PHASE(self);
            self->animation = 10;
            self->velocity.z = 0;
            count = data->work.charger.hitSphereStep;
            data->work.charger.timer = 0;
            data->work.charger.hitSphereStep = count + 1;
        } else if ((data->work.charger.status & (MAMMOO_AIRBORNE | MAMMOO_STAGGER_HIT)) == MAMMOO_STAGGER_HIT) {
            self->step = 8;
            self->velocity.z = 0;
            self->animation = 12;
        }
    }
    g_mammooVariant0Steps[self->step](self);
    if ((data->work.charger.status & MAMMOO_IGNORES_HITS) == 0) {
        SetMammooHitSphere(self, (uint32_t)data->work.charger.hitSphereStep);
    }
    if (self->animation == self->previousAnimation) {
        StepPrimaryAnimation(self);
    } else {
        SetPrimaryAnimationFrameAndUpdate(self, (uint32_t)self->animation, 0);
    }
    if ((self->flags & ENTITY_VISIBLE) != 0) {
        AddShadow((struct EntityBody *)self, 192, 256, 0);
    }
    if (((self->animation == 1) || (self->animation == 2)) &&
        ((self->animationFrame == 3 || (self->animationFrame == 9)))) {
        PlaySoundAt(SOUND_MAMMOO_STEP, &self->position.coordinates);
    }
}

/* 0x800EE1D0 */
void Mammoo_Variant0_PauseThenChooseMove(Actor *self)
{
    MammooData *data = MAMMOO_DATA(self);
    uint32_t blocked;
    int footing;
    int playerDistance;
    data->work.charger.status &= ~MAMMOO_CHARGING;
    switch (self->phase) {
        case 0:
            self->animation = 6;
            self->phase++;
            break;
        case 1:
            if (((signed char)self->animationStatus & ANIMATION_FINISHED) != 0) {
                self->animation = 13;
                self->phase++;
            }
            break;
        case 2:
            if (((signed char)self->animationStatus & ANIMATION_FINISHED) != 0) {
                self->animation = 7;
                self->phase++;
            }
            break;
        case 3:
            if (((signed char)self->animationStatus & ANIMATION_FINISHED) != 0) {
                playerDistance = GetDistanceXZ(&self->position.coordinates, &g_player.position.coordinates);
                if ((uint32_t)playerDistance <= 2560) {
                    self->turnSpeed = 112;
                    self->velocity.z = 0;
                    self->step = 4;
                } else {
                    self->turnSpeed = 64;
                    self->velocity.z = -512;
                    self->animation = 2;
                    self->step = 3;
                }
                ENTITY_RESET_PHASE(self);
            }
    }
    if ((data->work.charger.status & MAMMOO_HIT) != 0) {
        self->turnSpeed = 112;
        self->velocity.z = 0;
        self->step = 4;
        ENTITY_RESET_PHASE(self);
    }
    blocked = FindEntityInNearbyCells((EntityBody *)self, &data->work.charger.nearbyLink, 1);
    if (blocked != 0) {
        self->turnSpeed = 112;
        self->velocity.z = 0;
        self->step = 12;
        ENTITY_RESET_PHASE(self);
    }
    footing = Mammoo_Variant0_StickToFloor(self, 2);
    if (footing != 0) {
        self->velocity.y = 0;
        self->acceleration.y = 96;
        self->animation = 2;
        self->step = 6;
        ENTITY_RESET_PHASE(self);
    }
}

/* 0x800EF878 */
void Mammoo_CalincaRuinsPits_LungeWhenHit(Actor *self)
{
    MammooData *data = MAMMOO_DATA(self);
    int footing;
    switch (self->phase) {
        case 0:
            self->phase = 1;
            self->animation = 14;
            if (data->lastDamage == 32) {
                self->velocity.z = -800;
            } else {
                self->velocity.z = -800;
            }
            self->acceleration.z = 100;
            break;
        case 1:
            MoveEntityLocal((struct EntityBody *)self, 0, 0, (int)self->velocity.z);
            self->velocity.z += self->acceleration.z;
            if (self->velocity.z >= 0) {
                self->velocity.z = 0;
                self->animation = 0;
                self->phase++;
                data->work.home.y = 3;
            }
            break;
        case 2:
            if (--data->work.home.y == 0) {
                data->hitCooldown = 15;
                Mammoo_CalincaRuinsPits_ChooseHeadingOrLeap(self);
            }
            break;
    }
    footing = Mammoo_CalincaRuinsPits_StickToFloor(self, 2);
    if (footing == 2) {
        self->velocity.z = 256;
        self->animation = 8;
        self->step = 3;
        ENTITY_RESET_PHASE(self);
        StartCameraShakeAt(24576, 1280, 0, 1536, &self->position.coordinates);
        return;
    }
    if (footing == 1) {
        self->velocity.y = 0;
        self->acceleration.y = 96;
        self->animation = 15;
        self->step = 4;
        ENTITY_RESET_PHASE(self);
    }
}

/* 0x800F49EC */
int Mammoo_GetFloorHeightAt(Actor *self, EntityPosition *point)
{
    EntityPosition spot = {0}; /* original stack */
    short x;
    short z;
    MapCellData *cell;
    z = point->z.parts.units;
    x = point->x.parts.units;
    cell = (MapCellData *)(g_mapCells + (g_mapCellCountX * ((z + 0x8100 >> 9) - g_mapCellMinZ) +
                                         ((x + 0x8100 >> 9) - g_mapCellMinX)));
    if ((cell->lowHalf.piece & 0xc000) == 0x8000) {
        return (short)-(cell->cornerHeights.heights[0] << 4);
    }
    spot.x.parts.units = x;
    spot.y.parts.units = point->y.parts.units;
    spot.z.parts.units = point->z.parts.units;
    return (short)FindFloorHeightAt(&spot, 0,
                                    self->position.components.y.parts.units - self->previousPosition.y.parts.units, 2);
}

/* 0x800F5028 */
uint32_t Mammoo_Variant3_GetGroundPitch(Actor *self, int searchFloor)
{
    int dist;
    FloorSpot backFloor;
    FloorSpot frontFloor;
    EntityPosition spot;
    int sine;
    int cosine;
    uint32_t slope;
    int dx;
    int dz;
    sine = rsin(self->rotation.heading);
    cosine = rcos(self->rotation.heading);
    spot.x.value = self->position.components.x.value + (sine * -0xff << 4);
    spot.y.value = self->position.components.y.value;
    spot.z.value = self->position.components.z.value + (cosine * -0xff << 4);
    backFloor.y = Mammoo_GetFloorHeightAt(self, &spot);
    backFloor.x = spot.x.value >> 16;
    backFloor.z = spot.z.value >> 16;
    /* The second sample looks the other way. */
    sine = -sine;
    cosine = -cosine;
    spot.x.value = self->position.components.x.value + (sine * -0xff << 4);
    spot.y.value = self->position.components.y.value;
    spot.z.value = self->position.components.z.value + (cosine * -0xff << 4);
    frontFloor.y = Mammoo_GetFloorHeightAt(self, &spot);
    frontFloor.x = spot.x.value >> 16;
    frontFloor.z = spot.z.value >> 16;
    if (self->airborne != 0) {
        if ((uint32_t)(backFloor.y - self->position.components.y.parts.units + 255) > 255)
            backFloor.y = self->position.components.y.parts.units;
        if ((uint32_t)(frontFloor.y - self->position.components.y.parts.units + 255) > 255)
            frontFloor.y = self->position.components.y.parts.units;
    } else {
        if ((uint32_t)(backFloor.y - self->position.components.y.parts.units + 255) > 510)
            backFloor.y = self->position.components.y.parts.units;
        if ((uint32_t)(frontFloor.y - self->position.components.y.parts.units + 255) > 510)
            frontFloor.y = self->position.components.y.parts.units;
    }
    slope = 0;
    dx = backFloor.x - frontFloor.x;
    dz = backFloor.z - frontFloor.z;
    dist = SquareRoot0(dx * dx + dz * dz);
    dx = backFloor.y;
    dz = frontFloor.y;
    if (dx > dz)
        slope = ratan2(dx - dz, dist);
    if (dx < dz)
        slope = -ratan2(dz - dx, dist);
    slope &= 0xffff;
    /* needsFloorHeight is never set here, so it holds whatever was on the stack. */
    if (backFloor.needsFloorHeight)
        slope |= 0x80000000;
    return slope;
}

/* 0x800F526C */
uint32_t Mammoo_Variant3_GetGroundRoll(Actor *self, int searchFloor)
{
    int dist;
    FloorSpot backFloor;
    FloorSpot frontFloor;
    EntityPosition spot;
    int sine;
    int cosine;
    uint32_t slope;
    int dx;
    int dz;
    slope = self->rotation.heading + ANGLE_270;
    sine = rsin(slope);
    cosine = rcos(slope);
    spot.x.value = self->position.components.x.value + (sine * -0xff << 4);
    spot.y.value = self->position.components.y.value;
    spot.z.value = self->position.components.z.value + (cosine * -0xff << 4);
    backFloor.y = Mammoo_GetFloorHeightAt(self, &spot);
    backFloor.x = spot.x.value >> 16;
    backFloor.z = spot.z.value >> 16;
    /* The second sample looks the other way. */
    sine = -sine;
    cosine = -cosine;
    spot.x.value = self->position.components.x.value + (sine * -0xff << 4);
    spot.y.value = self->position.components.y.value;
    spot.z.value = self->position.components.z.value + (cosine * -0xff << 4);
    frontFloor.y = Mammoo_GetFloorHeightAt(self, &spot);
    frontFloor.x = spot.x.value >> 16;
    frontFloor.z = spot.z.value >> 16;
    if (self->airborne != 0) {
        if ((uint32_t)(backFloor.y - self->position.components.y.parts.units + 255) > 255)
            backFloor.y = self->position.components.y.parts.units;
        if ((uint32_t)(frontFloor.y - self->position.components.y.parts.units + 255) > 255)
            frontFloor.y = self->position.components.y.parts.units;
    } else {
        if ((uint32_t)(backFloor.y - self->position.components.y.parts.units + 255) > 510)
            backFloor.y = self->position.components.y.parts.units;
        if ((uint32_t)(frontFloor.y - self->position.components.y.parts.units + 255) > 510)
            frontFloor.y = self->position.components.y.parts.units;
    }
    slope = 0;
    dx = backFloor.x - frontFloor.x;
    dz = backFloor.z - frontFloor.z;
    dist = SquareRoot0(dx * dx + dz * dz);
    dx = backFloor.y;
    dz = frontFloor.y;
    if (dx > dz)
        slope = ratan2(dx - dz, dist);
    if (dx < dz)
        slope = -ratan2(dz - dx, dist);
    slope &= 0xffff;
    /* needsFloorHeight is never set here, so both hold whatever was on the stack. */
    if (backFloor.needsFloorHeight | frontFloor.needsFloorHeight)
        slope |= 0x80000000;
    return slope;
}

/* 0x800EF17C */
void Mammoo_CalincaRuinsPits_FillPit(Actor *self)
{
    MammooData *data = MAMMOO_DATA(self);
    short x;
    short z;
    switch (self->phase) {
        case 0:
            x = self->position.components.x.parts.units;
            z = self->position.components.z.parts.units;
            if (x > 0 && z < 0) {
                if (IsGameFlagSet(FLAG_CALINCA_RUINS_MAMMOO_IN_PIT_3) != 0) {
                    self->step = 7;
                    ENTITY_RESET_PHASE(self);
                    self->animation = 12;
                    self->velocity.z = 0;
                    data->work.home.y = 0;
                    data->work.pits.counter++;
                    return;
                }
                SetGameFlag(FLAG_CALINCA_RUINS_MAMMOO_IN_PIT_3);
            } else if (x > 0 && z > 0) {
                if (IsGameFlagSet(FLAG_CALINCA_RUINS_MAMMOO_IN_PIT_2) != 0) {
                    self->step = 7;
                    ENTITY_RESET_PHASE(self);
                    self->animation = 12;
                    self->velocity.z = 0;
                    data->work.home.y = 0;
                    data->work.pits.counter++;
                    return;
                }
                SetGameFlag(FLAG_CALINCA_RUINS_MAMMOO_IN_PIT_2);
            } else {
                if (IsGameFlagSet(FLAG_CALINCA_RUINS_MAMMOO_IN_PIT_1) != 0) {
                    self->step = 7;
                    ENTITY_RESET_PHASE(self);
                    self->animation = 12;
                    self->velocity.z = 0;
                    data->work.home.y = 0;
                    data->work.pits.counter++;
                    return;
                }
                SetGameFlag(FLAG_CALINCA_RUINS_MAMMOO_IN_PIT_1);
            }
            self->phase++;
            data->work.pits.status = data->work.pits.status & ~(MAMMOO_CHARGING | MAMMOO_HIT) | MAMMOO_IGNORES_HITS;
            self->animation = 16;
            break;
        case 1:
            if (((signed char)self->animationStatus & ANIMATION_FINISHED) != 0) {
                self->phase = 2;
            }
            break;
        case 2:
            self->tint = 0x7f18;
            break;
    }
    QueueCollisionProbe(self, 1, 0, 0);
}

/* 0x800F0A98 */
void Mammoo_JumpWhenPlayerNear(Actor *self)
{
    int playerDistance;
    playerDistance = GetDistanceXZ(&self->position.coordinates, &g_player.position.coordinates);
    if ((uint32_t)playerDistance <= 2560) {
        self->turnSpeed = 112;
        self->velocity.z = -960;
        self->animation = 0;
        self->step = 4;
        ENTITY_RESET_PHASE(self);
        return;
    }
    self->animation = 0;
    self->velocity.z = -512;
    self->step = 2;
    ENTITY_RESET_PHASE(self);
}

/* 0x800F04B0 */
void Mammoo_CalincaRuinsPits_ChooseHeadingOrLeap(Actor *self)
{
    int positionHeading;
    uint32_t centerHeading;
    int playerDistance;
    positionHeading = Mammoo_PickHeadingByPosition(self);
    if (positionHeading < 0) {
        centerHeading = GetMammooHeadingToCenter(self);
        if ((int)centerHeading < 0) {
            playerDistance = GetDistanceXZ(&self->position.coordinates, &g_player.position.coordinates);
            if ((uint32_t)playerDistance <= 2560) {
                self->turnSpeed = 112;
                self->velocity.z = -960;
                self->animation = 0;
                self->step = 2;
                ENTITY_RESET_PHASE(self);
                return;
            }
        }
    }
    self->velocity.z = -512;
    self->animation = 0;
    self->step = 0;
    ENTITY_RESET_PHASE(self);
}

/* 0x800F4ED8 */
void Mammoo_Variant3_StandStill(Actor *self)
{
    RushMammoo_StickToFloor(self, 2);
}

/* 0x800EEC98 */
void Mammoo_Variant0_Stagger(Actor *self)
{
    if (((signed char)self->animationStatus & ANIMATION_FINISHED) != 0) {
        Mammoo_JumpWhenPlayerNear(self);
    }
}

/* 0x800F4DBC */
void Mammoo_Variant3_WaitUntilWoken(Actor *self)
{
    if ((signed char)self->spawn.settings.spawnSetting != 0) {
        self->animation = 6;
        self->step = 1;
    }
    RushMammoo_StickToFloor(self, 2);
}

/* 0x800EDE80 */
void Mammoo_Variant0_WaitForPlayer(Actor *self)
{
    int playerDistance;
    playerDistance = GetDistanceXZ(&self->position.coordinates, &g_player.position.coordinates);
    if ((uint32_t)playerDistance <= g_mammooWakeDistances[(signed char)self->spawn.settings.spawnSetting]) {
        self->step = 1;
    }
}

/* 0x800EEA4C */
void Mammoo_Variant0_FallToFloor(Actor *self)
{
    MammooData *data = MAMMOO_DATA(self);
    AccelerateAndMoveForward(self);
    Mammoo_Variant0_StickToFloor(self, 2);
    if ((signed char)self->airborne == 0) {
        data->work.charger.status &= ~MAMMOO_HIT;
        self->velocity.y = 0;
        Mammoo_JumpWhenPlayerNear(self);
    }
}

/* 0x800EECCC */
void Mammoo_Die(Actor *self)
{
    uint8_t currentPhase;
    Model *explosion;
    MammooData *data = (MammooData *)&self->data;
    if ((g_frameCounter & 1) != 0) {
        self->tint = ENTITY_TINT_FLASH;
    }
    currentPhase = self->phase;
    switch (currentPhase) {
        case 0:
            explosion = CreateCommonModel();
            if (explosion != 0) {
                explosion->flags = 1;
                explosion->type = 8;
                explosion->variant = 0;
                explosion->spawnFlags |= 2;
                explosion->position.components.x.parts.units = self->position.components.x.parts.units;
                explosion->position.components.y.parts.units = self->position.components.y.parts.units - 256;
                explosion->position.components.z.parts.units = self->position.components.z.parts.units;
                explosion->spawn.values.spawnValue = 0x80;
                explosion->spawn.values.spawnValue2 = 0x3f;
            }
            self->phase++;
            break;
        case 1:
            if (((signed char)self->animationStatus & ANIMATION_FINISHED) != 0) {
                data->work.charger.timer = 0;
                self->animation = 11;
                self->phase++;
                data->work.charger.status |= MAMMOO_IGNORES_HITS;
                return;
            }
            break;
        case 2:
            if (++data->work.charger.timer == 30) {
                explosion = CreateCommonModel();
                if (explosion != 0) {
                    explosion->flags = 1;
                    explosion->type = 7;
                    explosion->variant = 0;
                    explosion->spawnFlags |= 2;
                    explosion->position.components.x.parts.units = self->position.components.x.parts.units;
                    explosion->position.components.y.parts.units = self->position.components.y.parts.units - 256;
                    explosion->position.components.z.parts.units = self->position.components.z.parts.units;
                    explosion->spawn.values.spawnValue = 0xc0;
                    explosion->spawn.values.spawnValue2 = 0;
                }
                ENTITY_START_STATE(self, 2);
                if (self->subtype != 1) {
                    DropPickups(&self->position.coordinates,
                                (uint32_t)g_entityStats[self->type][self->statsRow].dropTable);
                    return;
                }
            }
            break;
    }
}

/* 0x800EDEDC */
void Mammoo_Variant0_BurstOutOfGround(Actor *self)
{
    int oldFlags;
    int floorHeight;
    short debrisIndex;
    int playerHeading;
    uint32_t seed;
    MammooData *data = (MammooData *)&self->data;
    if (self->phase <= 3) {
        Mammoo_SpawnDustAround(self);
    }
    switch (self->phase) {
        case 0:
            MarkEntityCell((uint32_t)self->index, 1);
            data->work.charger.timer = 0;
            self->phase++;
            return;
        case 1:
            data->work.charger.timer++;
            if (data->work.charger.timer == 5) {
                self->phase++;
                return;
            }
            break;
        case 2:
            SetMapPieceState(g_mapCells[((uint32_t)g_mapCellCountX *
                                             ((int)(short)((self->position.components.z.parts.units >> 9) + 64) -
                                              (uint32_t)g_mapCellMinZ) +
                                         ((int)(short)((self->position.components.x.parts.units >> 9) + 64) -
                                          (uint32_t)g_mapCellMinX))]
                                 .attribute,
                             1);
            floorHeight = GetEntityFloorHeight(self);
            self->position.components.y.value = floorHeight << 16;
            playerHeading = GetHeadingTo(&g_player.position.coordinates, &self->position.coordinates);
            self->rotation.heading = (short)playerHeading;
            data->work.charger.goalHeading = (short)playerHeading;
            self->flags |= ENTITY_VISIBLE;
            self->animation = 9;
            self->phase++;
            oldFlags = data->work.charger.status;
            data->work.charger.timer = 0;
            data->work.charger.status = oldFlags & ~MAMMOO_IGNORES_HITS;
            debrisIndex = 0;
            do {
                seed = NEXT_RANDOM2();
                Mammoo_SpawnDebrisChunk(self, (debrisIndex << 10) + (seed & 0xff), 1);
                debrisIndex++;
            } while (debrisIndex < 4);
            seed = NEXT_RANDOM2();
            Mammoo_SpawnDebrisChunk(self, seed & 0xfff, 0);
            seed = NEXT_RANDOM2();
            Mammoo_SpawnDebrisChunk(self, seed & 0xfff, 0);
            PlaySoundAt(0x174, &self->position.coordinates);
            return;
        case 3:
            data->work.charger.timer++;
            if (data->work.charger.timer != 30) {
                return;
            }
            data->work.charger.timer = 0;
            self->phase++;
            return;
        case 4:
            data->work.charger.timer++;
            if (data->work.charger.timer == 15) {
                self->animation = 7;
                self->phase++;
                return;
            }
            break;
        case 5:
            if (((signed char)self->animationStatus & ANIMATION_FINISHED) != 0) {
                Mammoo_JumpWhenPlayerNear(self);
            }
    }
}

/* 0x800EE8EC */
void Mammoo_Variant0_RecoilFromWall(Actor *self)
{
    char currentPhase;
    int footing;
    int debrisIndex;
    MammooData *data = MAMMOO_DATA(self);
    MoveEntityLocal((struct EntityBody *)self, 0, 0, (int)self->velocity.z);
    footing = Mammoo_Variant0_StickToFloor(self, 2);
    currentPhase = self->phase;
    switch ((uint8_t)currentPhase) {
        case 0:
            data->work.charger.status &= ~(MAMMOO_CHARGING | MAMMOO_HIT);
            if ((signed char)self->spawn.settings.spawnSetting != 2) {
                debrisIndex = 0;
                do {
                    SpawnScatteredDebris(self);
                    debrisIndex++;
                } while (debrisIndex < 4);
            }
            PlaySoundAt(SOUND_MAMMOO_WALL_CRASH, &self->position.coordinates);
            self->phase++;
            break;
        case 1:
            if (((signed char)self->animationStatus & ANIMATION_FINISHED) == 0) {
                break;
            }
            data->work.charger.timer = 0;
            self->velocity.z = 0;
            self->animation = 0;
            self->phase++;
            break;
        case 2:
            if (++data->work.charger.timer >= 30) {
                Mammoo_JumpWhenPlayerNear(self);
            }
            break;
    }
    if (footing == 1) {
        self->velocity.y = 0;
        self->acceleration.y = 96;
        self->animation = 2;
        self->step = 6;
        ENTITY_RESET_PHASE(self);
    }
}

/* 0x800EEEC0 */
void Mammoo_Variant0_RecoilThenTurnAway(Actor *self)
{
    char currentPhase;
    int footing;
    int debrisIndex;
    MammooData *data = MAMMOO_DATA(self);
    MoveEntityLocal((struct EntityBody *)self, 0, 0, (int)self->velocity.z);
    footing = Mammoo_Variant0_StickToFloor(self, 2);
    currentPhase = self->phase;
    switch ((uint8_t)currentPhase) {
        case 0:
            data->work.charger.status &= ~(MAMMOO_CHARGING | MAMMOO_HIT);
            if ((signed char)self->spawn.settings.spawnSetting != 2) {
                debrisIndex = 0;
                do {
                    SpawnScatteredDebris(self);
                    debrisIndex++;
                } while (debrisIndex < 4);
            }
            PlaySoundAt(SOUND_MAMMOO_WALL_CRASH, &self->position.coordinates);
            self->phase++;
            break;
        case 1:
            if (((signed char)self->animationStatus & ANIMATION_FINISHED) == 0) {
                break;
            }
            data->work.charger.timer = 0;
            self->velocity.z = 0;
            self->animation = 0;
            self->phase++;
            break;
        case 2:
            if (++data->work.charger.timer >= 30) {
                self->turnSpeed = 112;
                self->velocity.z = -960;
                self->step = 11;
                ENTITY_RESET_PHASE(self);
            }
            break;
    }
    if (footing == 1) {
        self->velocity.y = 0;
        self->acceleration.y = 96;
        self->animation = 2;
        self->step = 6;
        ENTITY_RESET_PHASE(self);
    }
}

/* 0x800EFE60 */
void Mammoo_Variant4_WaitAtHome(Actor *self)
{
    MammooData *data = MAMMOO_DATA(self);
    switch (self->phase) {
        case 0:
            data->work.charger.timer = 0;
            self->animation = 0;
            self->phase++;
            break;
        case 1:
            if (++data->work.charger.timer >= 32) {
                self->step = 1;
                ENTITY_RESET_PHASE(self);
                return;
            }
            break;
    }
}

/* 0x800EFED0 */
void Mammoo_Variant4_StartRun(Actor *self)
{
    switch (self->phase) {
        case 0:
            self->animation = 6;
            self->phase++;
            break;
        case 1:
            if (((signed char)self->animationStatus & ANIMATION_FINISHED) != 0) {
                self->animation = 1;
                self->step = 2;
                ENTITY_RESET_PHASE(self);
                return;
            }
            break;
    }
}

/* 0x800F082C */
void Mammoo_SpawnDustAt(void *self, ResidualVector *position)
{
    Unit *dust;
    dust = CreateCommonUnit();
    if (dust != 0) {
        dust->flags = 1;
        dust->type = 0;
        dust->spawnFlags |= 5;
        dust->variant = 3;
        /* This also copies the point's fourth halfword into the effect. */
        *(ResidualVector *)&dust->position = *position;
        dust->spawn.values.spawnValue = (NEXT_RANDOM2() & 0x1f) + 0x100;
    }
}

/* 0x800F0414 */
uint32_t Mammoo_CheckHitDirection(Actor *self)
{
    uint8_t flags;
    int angleDiff;
    uint32_t damage;
    MammooData *data = MAMMOO_DATA(self);
    flags = data->work.pits.status & ~MAMMOO_STAGGER_HIT;
    data->work.pits.status = flags;
    damage = data->hit.flags & HIT_DAMAGE;
    if (((data->hit.flags & (HIT_FROM_PLAYER | HIT_KNOCKDOWN | HIT_ATTACK)) != 0) && (damage != 0)) {
        data->work.pits.status = flags | MAMMOO_HIT;
        if (data->hitCooldown != 0) {
            angleDiff = ShortestAngleDelta12((int)self->rotation.heading, (int)data->work.charger.goalHeading);
            if (angleDiff + 256U < ANGLE_45) {
                data->lastDamage = (short)damage;
                return 2;
            }
        }
        return 1;
    }
    return 0;
}

/* 0x800EE3D4 */
void UpdateMammoo_CalincaRuinsPits_Variant5(Actor *self)
{
    MammooData *data = MAMMOO_DATA(self);
    self->previousAnimation = self->animation;
    self->previousPosition = self->position.coordinates;
    SAVE_PREVIOUS_FACING(self);
    self->wasAirborne = self->airborne;
    self->wasOnEntity = self->onEntity;
    self->tint = ENTITY_TINT_NORMAL;
    g_mammooPitsStates[self->state](self);
    if ((signed char)data->work.pits.hitCount < 0) {
        data->work.pits.hitCount++;
    }
}

/* 0x800EF7C8 */
void Mammoo_Variant1_SlideInAndRunOff(Actor *self)
{
    Unit *dust;
    MammooData *data = (MammooData *)&self->data;
    int fade;
    uint32_t random;
    switch (self->phase) {
        case 0:
            self->flags |= ENTITY_VISIBLE;
            data->work.charger.status &= ~MAMMOO_IGNORES_HITS;
            self->animation = 20;
            self->previousAnimation = ANIMATION_NONE;
            PlaySoundAt(SOUND_MAMMOO_SKID, &self->position.coordinates);
            self->phase++;
        case 1:
            dust = CreateCommonUnit();
            if (dust != 0) {
                dust->flags = 1;
                dust->type = 0;
                dust->spawnFlags |= 5;
                dust->variant = 3;
                dust->position.x = (NEXT_RANDOM2() & 0xff) + self->position.components.x.parts.units - 128;
                dust->position.y = self->position.components.y.parts.units - 32;
                dust->position.z = self->position.components.z.parts.units - 128;
                dust->spawn.values.spawnValue = ((g_randomSeed >> 8) & 0x1f) + 0x80;
            }
            self->velocity.x += self->acceleration.x;
            MoveEntityLocal((struct EntityBody *)self, self->velocity.x, 0, 0);
            Mammoo_Variant0_StickToFloor(self, 0x10);
            if (self->position.components.z.value >= 0x9000000) {
                self->position.components.z.value = 0x9000000;
                self->phase++;
            }
            break;
        case 2:
            self->rotation.roll -= 128;
            if (self->rotation.roll <= 0) {
                *(int *)&self->rotation.roll = 0;
                self->animation = 21;
                self->phase++;
            }
            break;
        case 3:
            random = NEXT_RANDOM2();
            g_workPoint.parts = MakeHeadingVectorXZ(random & 0xfff, ((random >> 12) & 0x1f) + 256);
            g_workPoint.parts.x += self->position.components.x.parts.units;
            g_workPoint.parts.y = self->position.components.y.parts.units - 32;
            g_workPoint.parts.z += self->position.components.z.parts.units;
            Mammoo_SpawnDustAt(self, &g_workPoint.parts);
            if ((signed char)self->animationStatus & ANIMATION_FINISHED) {
                self->animation = 1;
                self->phase++;
            }
            break;
        case 4:
            if ((g_frameCounter & 1) == 0) {
                g_workPoint.parts.x += self->position.components.x.parts.units - 256;
                g_workPoint.parts.y = self->position.components.y.parts.units - 32;
                g_workPoint.parts.z +=
                    ((g_randomSeed >> 17) & 0xff) + self->position.components.z.parts.units + (uint16_t)-128;
                Mammoo_SpawnDustAt(self, &g_workPoint.parts);
            }
            MoveEntityLocal((struct EntityBody *)self, 0, 0, self->velocity.z);
            Mammoo_Variant0_StickToFloor(self, 0x10);
            if (self->airborne & 1) {
                data->work.charger.timer = 0;
                data->work.charger.status |= MAMMOO_IGNORES_HITS;
                self->velocity.y = 0;
                self->acceleration.y = 192;
                self->phase++;
            }
            break;
        case 5:
            self->velocity.y += self->acceleration.y;
            MoveEntityLocal((struct EntityBody *)self, 0, self->velocity.y, self->velocity.z);
            data->work.charger.timer++;
            if (data->work.charger.timer >= 16) {
                self->airborne = 0;
                ENTITY_START_STATE(self, 2);
                self->flags &= ~ENTITY_VISIBLE;
            }
            if (data->work.charger.timer >= 8) {
                fade = 32 - (data->work.charger.timer << 1);
                self->tint = fade | (fade << 5) | (fade << 10);
            }
            break;
    }
}

/* 0x800F0910 */
uint32_t GetMammooHeadingToCenter(Actor *self)
{
    int posZ;
    uint32_t heading;
    uint32_t randomVariation;
    uint32_t biasedHeading;
    EntityPosition center;
    int posX;
    heading = 0xffffffff;
    posX = self->position.components.x.parts.units;
    posZ = self->position.components.z.parts.units;
    if (((posX < -768 || 768 < posX) && 768 < posZ) || (768 < posX && posZ < -768)) {
        center.z.value = 0;
        center.y.value = 0;
        center.x.value = 0;
        heading = GetHeadingTo(&center, &self->position.coordinates);
        randomVariation = rand();
        biasedHeading = heading - ANGLE_45;
        heading = biasedHeading + (randomVariation & 0xff);
        heading &= ANGLE_MASK;
    }
    return heading;
}

/* 0x800EE484 */
void Mammoo_CalincaRuinsPits_Init(Actor *self)
{
    uint32_t result;
    int life;

    g_mammooPitsModelVariant = 2;
    result = AttachEntityModelVariant(self, &g_mammooPitsModelVariant);
    if (result == 0) {
        RemoveActor(self);
        return;
    }
    self->animation = 0;
    self->previousAnimation = ANIMATION_NONE;
    life = g_entityStats[self->type][self->subtype].life;
    self->rotation.roll = 0;
    self->rotation.pitch = 0;
    *(uint32_t *)&self->velocity.z = 0;
    *(uint32_t *)&self->velocity = 0;
    self->pitchSpeed = 0;
    self->turnSpeed = 112;
    self->collisionShape = &g_mammooPitsCollisionShape;
    self->entityCollision = 0;
    self->groundEntity = 0;
    self->maxLife = life << 2;
    self->life = life << 2;
    ZeroWordRange(self->data.bytes, &self->data.words[7]);
    switch (self->variant) {
        case 0:
            ENTITY_START_STATE(self, 1);
            self->animation = 0;
            break;
        case 1:
            ENTITY_START_STATE(self, 0xe01);
            self->animation = 12;
            g_mammooPitsStartSpotIndex = (signed char)self->spawn.settings.spawnSetting3 * 3;
            self->position.components.x.parts.units = g_mammooPitsStartSpots[g_mammooPitsStartSpotIndex++];
            self->position.components.z.parts.units = g_mammooPitsStartSpots[g_mammooPitsStartSpotIndex++];
            self->rotation.heading = g_mammooPitsStartSpots[g_mammooPitsStartSpotIndex];
            break;
    }
    result = GetEntityFloorHeight((EntityBody *)self);
    self->position.components.y.value = result << 16;
    MarkEntityCell(self->index, 1);
    self->flags |= ENTITY_VISIBLE;
}

/* 0x800F058C */
int Mammoo_PickClosestTarget(Actor *self, int halfAngle, int maxDistance)
{
    EntityPosition *position;
    int result;
    int i;
    int playerDistance;
    EntityPosition pitCenter;
    MammooData *data = MAMMOO_DATA(self);
    EntityPosition *playerPosition;

    i = 0;
    playerPosition = (EntityPosition *)&g_playerPosX;
    pitCenter.y.value = self->position.components.y.value;
    position = &self->position.coordinates;
    /* Only the whole units of the pit coordinates are set; the fractions keep whatever was on the stack. */
    for (; i < 3; i++) {
        pitCenter.x.parts.units = g_mammooPitsX[i];
        pitCenter.z.parts.units = g_mammooPitsZ[i];
        result = ShortestAngleDelta12(self->rotation.heading, GetHeadingTo(playerPosition, position));
        playerDistance = 0x7fffffff;
        if (data->canPickTarget != 0 && (uint32_t)(result + 64) <= 128 &&
            playerPosition->y.parts.units <= self->position.components.y.parts.units) {
            playerDistance = GetDistanceXZ(position, playerPosition);
        }
        result = ShortestAngleDelta12(self->rotation.heading, GetHeadingTo(&pitCenter, position));
        if ((uint32_t)(result + halfAngle) <= (uint32_t)(halfAngle * 2)) {
            result = GetDistanceXZ(position, &pitCenter);
            if (maxDistance > playerDistance) {
                if (result < 1152) {
                    return 1;
                }
            } else if (result < maxDistance) {
                return 1;
            }
        }
    }
    return 0;
}

/* 0x800EE608 */
void Mammoo_CalincaRuinsPits_RunStep(Actor *self)
{
    uint32_t hitDirection;
    MammooData *data = MAMMOO_DATA(self);
    if ((data->work.pits.status & MAMMOO_IGNORES_HITS) == 0) {
        hitDirection = Mammoo_CheckHitDirection(self);
        if (hitDirection == 0xffffffff) {
            self->step = 7;
            ENTITY_RESET_PHASE(self);
            self->animation = 12;
            self->velocity.z = 0;
            data->work.pits.timer = 0;
            data->work.pits.counter++;
        } else if ((hitDirection == 2) && ((data->work.pits.status & MAMMOO_AIRBORNE) == 0)) {
            self->step = 13;
            ENTITY_RESET_PHASE(self);
        } else if ((data->work.pits.status & (MAMMOO_AIRBORNE | MAMMOO_STAGGER_HIT)) == MAMMOO_STAGGER_HIT) {
            self->step = 6;
            self->velocity.z = 0;
            self->animation = 11;
        }
    }
    g_mammooPitsSteps[self->step](self);
    if ((data->work.pits.status & MAMMOO_IGNORES_HITS) == 0) {
        Mammoo_SetHitSphere(self, data->work.pits.counter);
    }
    if (self->animation == self->previousAnimation) {
        StepPrimaryAnimation(self);
    } else {
        SetPrimaryAnimationFrameAndUpdate(self, self->animation, 0);
    }
    if (self->flags & ENTITY_VISIBLE) {
        AddShadow((EntityBody *)self, 192, 256, 0);
    }
    if (((self->animation == 3) || (self->animation == 1)) &&
        ((self->animationFrame == 3) || (self->animationFrame == 9))) {
        PlaySoundAt(SOUND_MAMMOO_STEP, &self->position.coordinates);
    }
}

/* 0x800EE7B0 */
void Mammoo_CalincaRuinsPits_PauseThenChooseMove(Actor *self)
{
    uint8_t moveFlags;
    uint32_t value;
    int result;
    uint32_t playerHeading;
    uint32_t playerDistance;
    MammooData *data = (MammooData *)&self->data;
    data->work.pits.status &= ~MAMMOO_CHARGING;
    moveFlags = data->work.pits.status;
    switch (self->phase) {
        case 0:
            data->work.pits.status = moveFlags & ~MAMMOO_HEADING_CHOSEN;
            result = Mammoo_PickHeadingByPosition(self);
            if ((0 <= result) || (value = GetMammooHeadingToCenter(self), 0 <= (int)value)) {
                data->work.pits.status |= MAMMOO_HEADING_CHOSEN;
            }
            self->animation = 4;
            self->phase++;
            data->canPickTarget = 1;
            break;
        case 1:
            self->phase = 2;
            break;
        case 2:
            if (((signed char)self->animationStatus & ANIMATION_FINISHED) == 0)
                break;
            self->animation = 5;
            self->phase++;
            break;
        case 3:
            if (((signed char)self->animationStatus & ANIMATION_FINISHED) == 0)
                break;
            if ((moveFlags & MAMMOO_HEADING_CHOSEN) != 0) {
                self->step = 15;
            } else {
                if (self->step == 12) {
                    playerHeading = GetHeadingTo(&g_player.position.coordinates, &self->position.coordinates);
                    result = ShortestAngleDelta12((int)self->rotation.heading, (int)playerHeading);
                    if (result + 1024U > 2048)
                        goto walkForward;
                }
                playerDistance = GetDistanceXZ(&self->position.coordinates, &g_player.position.coordinates);
                if ((uint32_t)playerDistance <= 2560) {
                    self->turnSpeed = 112;
                    self->velocity.z = 0;
                    self->step = 2;
                    ENTITY_RESET_PHASE(self);
                    break;
                }
            walkForward:
                self->turnSpeed = 64;
                self->velocity.z = -512;
                self->animation = 1;
                self->step = 1;
            }
            ENTITY_RESET_PHASE(self);
    }
    if ((data->work.pits.status & MAMMOO_HEADING_CHOSEN) == 0) {
        if (self->step != 12) {
            Mammoo_CalincaRuinsPits_PickWaypointHeading(self, 384);
        }
        value = FindEntityInNearbyCells((EntityBody *)self, &data->work.pits.nearbyLink, 1);
        if (value != 0) {
            self->turnSpeed = 112;
            self->velocity.z = 0;
            self->step = 10;
            ENTITY_RESET_PHASE(self);
        }
    }
    result = Mammoo_CalincaRuinsPits_StickToFloor(self, 2);
    if (result == 1) {
        self->velocity.y = 0;
        self->acceleration.y = 96;
        self->animation = 15;
        self->step = 4;
        ENTITY_RESET_PHASE(self);
    }
}

/* 0x800F0DD0 */
void Mammoo_Variant4_RunStep(Actor *self)
{
    uint8_t defeatCount;
    int result;
    MammooData *data = MAMMOO_DATA(self);
    if ((data->work.charger.status & MAMMOO_IGNORES_HITS) == 0) {
        result = Mammoo_ApplyDamage(self);
        if (result == -1) {
            self->step = 7;
            ENTITY_RESET_PHASE(self);
            self->animation = 10;
            self->velocity.z = 0;
            defeatCount = data->work.charger.hitSphereStep;
            data->work.charger.timer = 0;
            data->work.charger.hitSphereStep = defeatCount + 1;
        }
    }
    g_mammooVariant4Steps[self->step](self);
    result = GetEntityFloorHeight((EntityBody *)self);
    self->position.components.y.value = result << 16;
    if ((data->work.charger.status & MAMMOO_IGNORES_HITS) == 0) {
        SetMammooHitSphere(self, (uint32_t)data->work.charger.hitSphereStep);
    }
    if (self->animation == self->previousAnimation) {
        StepPrimaryAnimation(self);
    } else {
        SetPrimaryAnimationFrameAndUpdate(self, (uint32_t)self->animation, 0);
    }
    if ((self->flags & ENTITY_VISIBLE) != 0) {
        AddShadow((struct EntityBody *)self, 192, 256, 0);
    }
    if (((self->animation == 1) || (self->animation == 2)) &&
        ((self->animationFrame == 3 || (self->animationFrame == 9)))) {
        PlaySoundAt(SOUND_MAMMOO_STEP, &self->position.coordinates);
    }
}

/* 0x800F0510 */
void SetMammooHitSphere(Actor *self, int defeated)
{
    MammooData *data;
    uint32_t hitKind;
    uint32_t highByte;
    uint32_t attack;
    data = (MammooData *)&self->data;
    data->hit.x = self->previousPosition.x.parts.units;
    data->hit.z = self->previousPosition.z.parts.units;
    data->hit.flags = 0;
    if (defeated == 0) {
        hitKind = HIT_KNOCKDOWN | HIT_BODY;
        attack = g_entityStats[self->type][self->statsRow].contactDamage;
        highByte = 0;
    } else {
        hitKind = HIT_TOUCH;
        attack = 0;
        highByte = 0xff000000;
    }
    if (self->subtype == 1) {
        g_workPoint.parts.x = self->position.components.x.parts.units;
        g_workPoint.parts.y = self->position.components.y.parts.units - 160;
        g_workPoint.parts.z = self->position.components.z.parts.units;
        AddHitSphere(&g_workPoint.parts, &data->hit, self->index << 24 | HIT_CLASS_ENEMY | 0x58,
                     highByte | hitKind | attack);
        return;
    }
    g_workPoint.parts.x = self->position.components.x.parts.units;
    g_workPoint.parts.y = self->position.components.y.parts.units - 160;
    g_workPoint.parts.z = self->position.components.z.parts.units;
    AddHitSphere(&g_workPoint.parts, &data->hit, self->index << 24 | HIT_CLASS_ENEMY | 0x40,
                 highByte | hitKind | attack);
}

/* 0x800EE9E8 */
void Mammoo_CalincaRuinsPits_TurnAndWander(Actor *self)
{
    MammooData *data = MAMMOO_DATA(self);
    int currentPhase;
    int turnAmount;
    int heading;
    int floorResult;
    uint32_t entity;
    currentPhase = self->phase;
    switch (currentPhase) {
        case 0:
            self->animation = 9;
            turnAmount = (NEXT_RANDOM2() & 0x3ff) + 512;
            heading = data->work.pits.goalHeading;
            turnAmount = (turnAmount & 1) == 0 ? heading - turnAmount : heading + turnAmount;
            data->work.pits.goalHeading = turnAmount & ANGLE_MASK;
            self->phase++;
            break;
        case 1:
            Mammoo_CalincaRuinsPits_PickWaypointHeading(self, 384);
            if ((uint32_t)(TurnEntityToward((struct EntityBody *)self, (int)data->work.pits.goalHeading,
                                            (int)self->turnSpeed) +
                           self->turnSpeed) >= (uint32_t)(self->turnSpeed * 2)) {
                break;
            }
            data->work.home.y = 0;
            self->velocity.z = -512;
            self->animation = 1;
            self->phase++;
            break;
        case 2:
            MoveEntityLocal((struct EntityBody *)self, 0, 0, (int)self->velocity.z);
            if (Mammoo_PickClosestTarget(self, 384, 1792) != 0 || ++data->work.home.y == 60 ||
                (data->work.pits.status & MAMMOO_HIT) != 0) {
                self->animation = 6;
                self->step = 5;
                ENTITY_RESET_PHASE(self);
            }
            break;
    }
    floorResult = Mammoo_CalincaRuinsPits_StickToFloor(self, 2);
    entity = FindEntityInNearbyCells((EntityBody *)self, &data->work.pits.nearbyLink, 1);
    if (entity != 0) {
        self->turnSpeed = 112;
        self->velocity.z = 0;
        self->step = 10;
        ENTITY_RESET_PHASE(self);
    }
    if (floorResult == 2) {
        self->velocity.z = 256;
        self->animation = 8;
        self->step = 3;
        ENTITY_RESET_PHASE(self);
        StartCameraShakeAt(24576, 1280, 0, 1536, &self->position.coordinates);
        return;
    }
    if (floorResult == 1) {
        self->velocity.y = 0;
        self->acceleration.y = 96;
        self->animation = 15;
        self->step = 4;
        ENTITY_RESET_PHASE(self);
    }
}

/* 0x800F0400 */
int Mammoo_Variant0_StickToFloor(Actor *self, int collisionGroups)
{
    MammooData *data = MAMMOO_DATA(self);
    int floorHeight;
    int collision;
    if ((signed char)self->airborne == 0) {
        floorHeight = FindFloorHeightAt(&self->position.coordinates, self->collisionShape,
                                        self->position.components.y.parts.units - self->previousPosition.y.parts.units,
                                        collisionGroups);
        if ((uint32_t)(floorHeight - self->position.components.y.parts.units + 60) <= 120) {
            self->position.components.y.value = floorHeight << 16;
        } else if (self->position.components.y.parts.units > floorHeight) {
            if (ResolveEntityMapCollision((struct EntityBody *)self, collisionGroups) < 0) {
                self->position.coordinates = self->previousPosition;
            }
            return 2;
        } else {
            self->airborne = 1;
            data->work.charger.status |= MAMMOO_AIRBORNE;
            return 1;
        }
    } else {
        /* No collision groups are passed, so the callee gets what the register still holds. A negative result does not
           restore the previous position here. */
        collision = ResolveEntityMapCollision((struct EntityBody *)self, collisionGroups); /* PS1 wrap */
        if ((collision & COLLISION_FLOOR) != 0) {
            self->airborne = 0;
            data->work.charger.status &= ~MAMMOO_AIRBORNE;
        }
        return 2;
    }
    return 0;
}

/* 0x800F0710 */
uint32_t Mammoo_CalincaRuinsPits_PickWaypointHeading(Actor *self, int arcHalfWidth)
{
    MammooData *data;
    EntityPosition *selfPosition;
    EntityPosition waypoint;
    uint32_t arcWidth;
    int result;
    int i;

    result = Mammoo_PickHeadingByPosition(self);
    if (result < 0) {
        if ((int)GetMammooHeadingToCenter(self) >= 0)
            return 0;
        data = MAMMOO_DATA(self);
        i = 0;
        selfPosition = &self->position.coordinates;
        arcWidth = arcHalfWidth * 2;
        waypoint.y.value = self->position.components.y.value;
        for (; i < 3; i++) {
            waypoint.x.parts.units = g_mammooPitsX[i];
            waypoint.z.parts.units = g_mammooPitsZ[i];
            if ((data->work.pits.status & MAMMOO_HIT) != 0) {
                if (GetDistanceXZ(selfPosition, &waypoint) >= 2304U) {
                    if ((uint32_t)(ShortestAngleDelta12(self->rotation.heading, GetHeadingTo(&waypoint, selfPosition)) +
                                   arcHalfWidth) > arcWidth) {
                        if ((uint32_t)(ShortestAngleDelta12(
                                           self->rotation.heading,
                                           GetHeadingTo(&g_playerEntity.position.coordinates, selfPosition)) +
                                       arcHalfWidth) > arcWidth) {
                            self->turnSpeed = 112;
                            self->velocity.z = 0;
                            self->step = 2;
                            ENTITY_RESET_PHASE(self);
                            return 1;
                        }
                    }
                }
                data->work.pits.status &= ~MAMMOO_HIT;
            }
        }
    }
    return 0;
}

/* 0x800F0888 */
int Mammoo_PickHeadingByPosition(Actor *self)
{
    int x;
    int z;
    x = self->position.components.x.parts.units;
    z = self->position.components.z.parts.units;
    if (x > 1792) {
        if (x < 2304) {
            if ((unsigned)(z + 1792) > 3584) {
                return ANGLE_90;
            }
        } else {
            if (z > 1792) {
                return 0;
            }
            if (z < -1792) {
                return ANGLE_180;
            }
        }
    } else if (x < -1792) {
        if (x < -2304) {
            if (z > 1792) {
                return 0;
            }
        } else if (z > 1792) {
            return ANGLE_270;
        }
    }
    return -1;
}

/* 0x800F036C */
void Mammoo_SetHitSphere(Actor *self, uint32_t counter)
{
    MammooData *data;
    uint32_t hitKind;
    data = (MammooData *)&self->data;
    data->hit.x = self->previousPosition.x.parts.units;
    data->hit.z = self->previousPosition.z.parts.units;
    data->hit.flags = 0;
    hitKind = g_entityStats[self->type][self->subtype].contactDamage | (HIT_KNOCKDOWN | HIT_ARMOR);
    g_workPoint.parts.x = self->position.components.x.parts.units;
    g_workPoint.parts.y = self->position.components.y.parts.units - 160;
    g_workPoint.parts.z = self->position.components.z.parts.units;
    AddHitSphere(&g_workPoint.parts.x, &data->hit,
                 (uint32_t)self->index << 24 | (HIT_RECORD_ATTACKER_DIRECTION | HIT_CLASS_ENEMY | 0x40), hitKind);
}

/* 0x800F025C */
int Mammoo_CalincaRuinsPits_StickToFloor(Actor *self, int collisionGroups)
{
    MammooData *data = MAMMOO_DATA(self);
    int floorHeight;
    int collision;
    if ((signed char)self->airborne == 0) {
        floorHeight = FindFloorHeightAt(&self->position.coordinates, self->collisionShape,
                                        self->position.components.y.parts.units - self->previousPosition.y.parts.units,
                                        collisionGroups);
        if ((uint32_t)(floorHeight - self->position.components.y.parts.units + 60) <= 120) {
            self->position.components.y.value = floorHeight << 16;
        } else if (self->position.components.y.parts.units > floorHeight) {
            if (ResolveEntityMapCollision((struct EntityBody *)self, collisionGroups) < 0) {
                self->position.coordinates = self->previousPosition;
            }
            return 2;
        } else {
            self->airborne = 1;
            data->work.pits.status |= MAMMOO_AIRBORNE;
            return 1;
        }
    } else {
        /* No collision groups are passed, so the callee gets what the register still holds. A negative result does not
           restore the previous position here. */
        collision = ResolveEntityMapCollision((struct EntityBody *)self, collisionGroups); /* PS1 wrap */
        if ((collision & COLLISION_FLOOR) != 0) {
            self->airborne = 0;
            data->work.pits.status &= ~MAMMOO_AIRBORNE;
        }
        return 2;
    }
    return 0;
}

/* 0x800F0B00 */
void Mammoo_SpawnDebrisChunk(Actor *self, uint16_t angle, uint8_t big)
{
    Model *debris;
    int size;

    NEXT_RANDOM2();
    g_workPoint.parts = MakeHeadingVectorXZ(g_randomSeed & 0xfff, ((g_randomSeed >> 12) & 0x1f) + 256);
    debris = CreateStageModel();
    if (debris != 0) {
        debris->flags = 1;
        debris->type = 0x20;
        debris->spawnFlags |= 2;
        debris->variant = (g_randomSeed >> 17) & 1;
        debris->position.components.x.value = (self->position.components.x.parts.units + g_workPoint.parts.x) << 16;
        debris->position.components.z.value = (self->position.components.z.parts.units + g_workPoint.parts.z) << 16;
        debris->velocity.y = -2048 - ((g_randomSeed >> 18) & 0x3ff);
        debris->velocity.z = -256 - (NEXT_RANDOM2() & 0x1ff);
        if (big) {
            size = ((g_randomSeed >> 9) & 0x7ff) + 4096;
            debris->scale.z = size;
            debris->scale.y = size;
            debris->scale.x = size;
        } else {
            size = ((g_randomSeed >> 9) & 0x1ff) + 1024;
            debris->scale.z = size;
            debris->scale.y = size;
            debris->scale.x = size;
        }
        NEXT_RANDOM2();
        debris->position.components.y.value =
            (self->position.components.y.parts.units - (g_randomSeed & 0x3f) - (debris->scale.x >> 6)) << 16;
        debris->acceleration.y = 192;
        debris->rotation.heading = angle & ANGLE_MASK;
    }
}

/* 0x800F05F8 */
uint32_t Mammoo_ApplyDamage(Actor *self)
{
    uint8_t status;
    signed char hitCount;
    int died;
    int damage;
    MammooData *data = (MammooData *)&self->data;
    uint16_t *tint = (uint16_t *)&self->tint;
    status = data->work.charger.status & ~MAMMOO_STAGGER_HIT;
    data->work.charger.status = status;
    damage = data->hit.flags & HIT_DAMAGE;
    if (((data->hit.flags & (HIT_FROM_PLAYER | HIT_KNOCKDOWN | HIT_ATTACK)) != 0) && (damage != 0)) {
        data->work.charger.status = status | MAMMOO_HIT;
        *tint = ENTITY_TINT_FLASH;
        PlaySoundAt(SOUND_ENEMY_HIT, &self->position.coordinates);
        died = AddEntityLife(self, -damage);
        if (died != 0) {
            return 0xffffffff;
        }
        if (0 <= data->work.charger.hitCount) {
            hitCount = data->work.charger.hitCount + 1;
            data->work.charger.hitCount = hitCount;
            if ((32 <= damage) || (hitCount >= 8)) {
                data->work.charger.hitCount = -16;
                data->work.charger.status |= MAMMOO_STAGGER_HIT;
            }
        }
        return 1;
    }
    return 0;
}

/* 0x800EF27C */
void Mammoo_Variant0_MoveAroundNeighbor(Actor *self)
{
    int currentPhase;
    int choice;
    int strayed;
    EntityBody *entity;
    int result;
    MammooData *data = MAMMOO_DATA(self);
    entity = (EntityBody *)GetEntityFromLink((uint32_t)data->work.charger.nearbyLink);
    currentPhase = self->phase;
    choice = data->work.charger.nearbyLink;
    strayed = 0;
    switch ((uint8_t)currentPhase) {
        case 0:
            data->work.charger.timer = 120;
            ChooseRelativeMoveDirection(self, &data->work.charger.nearbyLink);
            if ((data->work.charger.status & MAMMOO_CHARGING) != 0) {
                self->animation = 9;
                self->turnSpeed = 112;
            } else {
                self->animation = 8;
                self->turnSpeed = 64;
            }
            if ((choice & RELATIVE_MOVE_FLANK) != 0) {
                result = GetFlankHeading(self, entity, &data->work.charger.nearbyLink, 512);
                data->work.charger.goalHeading = (short)result;
            } else {
                data->work.charger.goalHeading = self->rotation.heading;
            }
            self->phase++;
            break;
        case 1:
            result =
                TurnEntityToward((struct EntityBody *)self, (int)data->work.charger.goalHeading, (int)self->turnSpeed);
            if (result != 0) {
                break;
            }
            if ((data->work.charger.status & MAMMOO_CHARGING) != 0) {
                self->velocity.z = -960;
                self->animation = 1;
            } else {
                self->velocity.z = -512;
                self->animation = 2;
            }
            self->phase++;
            break;
        case 2:
            MoveEntityLocal((struct EntityBody *)self, 0, 0, (int)self->velocity.z);
            break;
    }
    if ((((signed char)entity->flags == 0) ||
         (2048 <
          ((int)entity->position.components.x.parts.units - (int)self->position.components.x.parts.units) + 1024U)) ||
        (2048 <
         ((int)entity->position.components.z.parts.units - (int)self->position.components.z.parts.units) + 1024U)) {
        strayed = 1;
    }
    data->work.charger.timer--;
    if (data->work.charger.timer == 0) {
        strayed = 1;
    }
    if (strayed) {
        if ((choice & 8) != 0) {
            self->velocity.z = -160;
            self->animation = 3;
            self->step = 7;
            ENTITY_RESET_PHASE(self);
        } else {
            Mammoo_JumpWhenPlayerNear(self);
        }
    }
    result = Mammoo_Variant0_StickToFloor(self, 2);
    if (result == 2) {
        self->velocity.z = 256;
        self->animation = 5;
        ENTITY_RESET_PHASE(self);
        result = CheckOutsideViewOrRange((struct EntityBody *)self, (struct EntityBody *)&g_player, 384, 2560);
        if (result == 1) {
            self->step = 5;
        } else {
            self->step = 10;
        }
        StartCameraShakeAt(24576, 1280, 0, 1536, &self->position.coordinates);
        return;
    }
    if (result == 1) {
        self->acceleration.y = 96;
        self->velocity.y = 0;
        self->animation = 2;
        self->step = 6;
        ENTITY_RESET_PHASE(self);
    }
}

/* 0x800F0318 */
void Mammoo_Variant4_TurnBackHome(Actor *self)
{
    MammooData *data = MAMMOO_DATA(self);
    short turnRate;
    int turnLeft;
    switch (self->phase) {
        case 0:
            self->animation = 9;
            self->phase++;
            break;
        case 1:
            turnLeft = TurnEntityToward((struct EntityBody *)self, (int)data->work.home.heading, (int)self->turnSpeed);
            turnRate = self->turnSpeed;
            if ((uint32_t)(turnLeft + turnRate) < (uint32_t)(turnRate * 2)) {
                self->animation = 7;
                self->phase++;
                return;
            }
            break;
        case 2:
            if (((signed char)self->animationStatus & ANIMATION_FINISHED) != 0) {
                self->step = 0;
                ENTITY_RESET_PHASE(self);
                return;
            }
            break;
    }
}

/* 0x800EF844 */
void Mammoo_CalincaRuinsPits_Stagger(Actor *self)
{
    if (((signed char)self->animationStatus & ANIMATION_FINISHED) != 0) {
        Mammoo_CalincaRuinsPits_ChooseHeadingOrLeap(self);
    }
}

/* 0x800EF38C */
void Mammoo_CalincaRuinsPits_WalkOutOfCorner(Actor *self)
{
    int turnLeft;
    uint32_t centerHeading;
    int centerTurnLeft;
    int result;
    MammooData *data = (MammooData *)&self->data;
    switch (self->phase) {
        case 0:
            result = Mammoo_PickHeadingByPosition(self);
            if (result < 0) {
                self->phase = 3;
            } else {
                self->animation = 9;
                self->turnSpeed = 64;
                data->work.pits.goalHeading = (short)result;
                self->phase++;
            }
            break;
        case 1:
            turnLeft =
                TurnEntityToward((struct EntityBody *)self, (int)data->work.pits.goalHeading, (int)self->turnSpeed);
            if (turnLeft == 0) {
                self->velocity.z = -512;
                self->animation = 1;
                self->phase++;
            }
            break;
        case 2:
            MoveEntityLocal((struct EntityBody *)self, 0, 0, (int)self->velocity.z);
            result = Mammoo_PickHeadingByPosition(self);
            if (result < 0) {
                self->phase++;
            }
            break;
        case 3:
            centerHeading = GetMammooHeadingToCenter(self);
            if (0 <= (int)centerHeading) {
                self->phase++;
                data->work.pits.goalHeading = (short)centerHeading;
                self->animation = 9;
                self->turnSpeed = 64;
                break;
            }
            self->animation = 6;
            self->step = 5;
            ENTITY_RESET_PHASE(self);
            break;
        case 4:
            centerTurnLeft =
                TurnEntityToward((struct EntityBody *)self, (int)data->work.pits.goalHeading, (int)self->turnSpeed);
            if (centerTurnLeft == 0) {
                self->velocity.z = -512;
                self->animation = 1;
                self->phase++;
                result = rand();
                data->work.home.y = ((uint16_t)result & 0x1f) + 30;
            }
            break;
        case 5:
            MoveEntityLocal((struct EntityBody *)self, 0, 0, (int)self->velocity.z);
            data->work.home.y--;
            if (data->work.home.y != 0)
                break;
            self->animation = 6;
            self->step = 5;
            ENTITY_RESET_PHASE(self);
    }
    result = Mammoo_CalincaRuinsPits_StickToFloor(self, 2);
    if (result == 2) {
        self->velocity.z = 256;
        self->animation = 8;
        self->step = 3;
        ENTITY_RESET_PHASE(self);
        StartCameraShakeAt(24576, 1280, 0, 1536, &self->position.coordinates);
    } else if (result == 1) {
        self->velocity.y = 0;
        self->acceleration.y = 96;
        self->animation = 15;
        self->step = 4;
        ENTITY_RESET_PHASE(self);
    }
}

/* 0x800EF5CC */
void Mammoo_CalincaRuinsPits_SkidToStop(Actor *self)
{
    uint32_t waypointHeading;
    int turnLeft;
    int speed;
    int floorResult;
    MammooData *data = (MammooData *)&self->data;
    switch (self->phase) {
        case 0:
            self->acceleration.z = 24;
            self->phase++;
            data->work.pits.status &= ~(MAMMOO_CHARGING | MAMMOO_HIT);
            PlaySoundAt(SOUND_MAMMOO_SKID, &self->position.coordinates);
        case 1:
            speed = self->velocity.z;
            speed += self->acceleration.z;
            if (0 <= speed) {
                speed = 0;
                self->animation = 7;
                self->phase++;
            }
            self->velocity.z = (short)speed;
            MoveEntityLocal((struct EntityBody *)self, 0, 0, speed);
            break;
        case 2:
            if (((signed char)self->animationStatus & ANIMATION_FINISHED) == 0)
                break;
            if (Mammoo_PickClosestTarget(self, 384, 768) == 0) {
                if ((data->work.pits.status & MAMMOO_LEAP_NEXT) != 0) {
                    data->work.pits.status &= ~MAMMOO_LEAP_NEXT;
                    Mammoo_CalincaRuinsPits_ChooseHeadingOrLeap(self);
                } else {
                    data->work.home.y = 0;
                    self->animation = 0;
                    self->phase++;
                }
                Mammoo_CalincaRuinsPits_PickWaypointHeading(self, 384);
                break;
            }
            self->phase = 4;
            self->animation = 0;
            data->work.home.y = 50;
            break;
        case 3:
            if ((data->work.pits.status & MAMMOO_HIT) != 0) {
                waypointHeading = Mammoo_CalincaRuinsPits_PickWaypointHeading(self, 384);
                if (waypointHeading != 0)
                    break;
                self->phase = 4;
                self->animation = 0;
                data->work.home.y = 50;
            } else {
                data->work.home.y++;
                if (30 <= data->work.home.y) {
                    Mammoo_CalincaRuinsPits_ChooseHeadingOrLeap(self);
                }
            }
            break;
        case 4:
            self->phase++;
        case 5:
            turnLeft =
                TurnEntityToward((struct EntityBody *)self, (int)data->work.pits.goalHeading, (int)self->turnSpeed);
            if (turnLeft == 0) {
                self->velocity.z = -512;
                self->animation = 0;
                self->step = 12;
                ENTITY_RESET_PHASE(self);
            }
        default:
            break;
    }
    floorResult = Mammoo_CalincaRuinsPits_StickToFloor(self, 2);
    if (floorResult == 2) {
        self->velocity.z = 256;
        self->animation = 8;
        self->step = 3;
        ENTITY_RESET_PHASE(self);
        StartCameraShakeAt(24576, 1280, 0, 1536, &self->position.coordinates);
    } else if (floorResult == 1) {
        self->velocity.y = 0;
        self->acceleration.y = 96;
        self->animation = 15;
        self->step = 4;
        ENTITY_RESET_PHASE(self);
    }
}

/* 0x800EEC28 */
void Mammoo_CalincaRuinsPits_ChargeAtPlayer(Actor *self)
{
    short headingToPlayer;
    int floorResult;
    MammooData *data = (MammooData *)&self->data;
    switch (self->phase) {
        case 0:
            self->animation = 4;
            data->work.pits.status |= MAMMOO_CHARGING;
            self->phase++;
            break;
        case 1:
            if (((signed char)self->animationStatus & ANIMATION_FINISHED) != 0) {
                headingToPlayer = GetHeadingTo(&g_player.position.coordinates, &self->position.coordinates);
                data->work.pits.goalHeading = headingToPlayer;
                if ((uint16_t)(headingToPlayer - self->rotation.heading) + 64 < 128) {
                    self->velocity.z = -960;
                    self->animation = 2;
                    PlaySoundAt(SOUND_MAMMOO_CHARGE, &self->position.coordinates);
                    self->phase += 2;
                } else {
                    TurnEntityToward((struct EntityBody *)self, headingToPlayer, self->turnSpeed);
                    self->animation = 10;
                    self->phase++;
                }
            }
            break;
        case 2:
            data->work.pits.goalHeading = GetHeadingTo(&g_player.position.coordinates, &self->position.coordinates);
            if ((uint32_t)(TurnEntityToward((struct EntityBody *)self, data->work.pits.goalHeading, self->turnSpeed) +
                           self->turnSpeed) < (uint32_t)(self->turnSpeed * 2)) {
                self->velocity.z = -960;
                self->animation = 2;
                PlaySoundAt(SOUND_MAMMOO_CHARGE, &self->position.coordinates);
                self->phase++;
            }
            break;
        case 3:
            if (((signed char)self->animationStatus & ANIMATION_FINISHED) != 0) {
                self->animation = 3;
                self->phase++;
            }
            break;
        case 4:
            MoveEntityLocal((struct EntityBody *)self, 0, 0, self->velocity.z);
            if (Mammoo_PickClosestTarget(self, 384, 1792) == 0) {
                if (CheckOutsideViewOrRange((struct EntityBody *)self, (struct EntityBody *)&g_player, 384, 2560) ==
                    1) {
                    data->work.home.y = 0;
                    self->phase++;
                }
                break;
            }
            self->animation = 6;
            self->step = 5;
            ENTITY_RESET_PHASE(self);
            break;
        case 5:
            MoveEntityLocal((struct EntityBody *)self, 0, 0, self->velocity.z);
            if (Mammoo_PickClosestTarget(self, 384, 1792) == 0 && ++data->work.home.y != 30) {
                break;
            }
            self->animation = 6;
            self->step = 5;
            ENTITY_RESET_PHASE(self);
            break;
    }
    floorResult = Mammoo_CalincaRuinsPits_StickToFloor(self, 2);
    if (FindEntityInNearbyCells((EntityBody *)self, &data->work.pits.nearbyLink, 1) != 0) {
        self->turnSpeed = 112;
        self->velocity.z = 0;
        self->step = 10;
        ENTITY_RESET_PHASE(self);
    }
    if (floorResult == 2) {
        self->velocity.z = 256;
        self->animation = 8;
        ENTITY_RESET_PHASE(self);
        if (CheckOutsideViewOrRange((struct EntityBody *)self, (struct EntityBody *)&g_player, 384, 2560) == 1) {
            self->step = 3;
        } else {
            self->step = 8;
        }
        StartCameraShakeAt(24576, 1280, 0, 1536, &self->position.coordinates);
        return;
    }
    if (floorResult == 1) {
        self->velocity.y = 0;
        self->acceleration.y = 96;
        self->animation = 15;
        self->step = 4;
        ENTITY_RESET_PHASE(self);
    }
}

/* 0x800EE390 */
void Mammoo_Variant0_TurnAndWander(Actor *self)
{
    int floorResult;
    int turnAmount;
    int goalHeading;
    MammooData *data = (MammooData *)&self->data;
    switch (self->phase) {
        case 0:
            self->animation = 8;
            turnAmount = (NEXT_RANDOM2() & 0x3ff) + 512;
            goalHeading = data->work.charger.goalHeading;
            turnAmount = (turnAmount & 1) == 0 ? goalHeading - turnAmount : goalHeading + turnAmount;
            data->work.charger.goalHeading = turnAmount & ANGLE_MASK;
            self->phase++;
            break;
        case 1:
            if ((data->work.charger.status & MAMMOO_HIT) != 0) {
                self->turnSpeed = 112;
                self->velocity.z = 0;
                self->step = 4;
                ENTITY_RESET_PHASE(self);
            }
            if ((uint32_t)(TurnEntityToward((struct EntityBody *)self, data->work.charger.goalHeading,
                                            self->turnSpeed) +
                           self->turnSpeed) < (uint32_t)(self->turnSpeed * 2)) {
                data->work.charger.timer = 0;
                self->velocity.z = -512;
                self->animation = 2;
                self->phase++;
            }
            break;
        case 2:
            MoveEntityLocal((struct EntityBody *)self, 0, 0, self->velocity.z);
            if (++data->work.charger.timer == 60 || (data->work.charger.status & MAMMOO_HIT) != 0) {
                self->velocity.z = -160;
                self->animation = 3;
                self->step = 7;
                ENTITY_RESET_PHASE(self);
            }
            break;
    }
    floorResult = Mammoo_Variant0_StickToFloor(self, 2);
    if (FindEntityInNearbyCells((EntityBody *)self, &data->work.pits.goalHeading, 1) != 0) {
        self->turnSpeed = 112;
        self->velocity.z = 0;
        self->step = 12;
        ENTITY_RESET_PHASE(self);
    }
    if (floorResult == 2) {
        self->velocity.z = 256;
        self->animation = 5;
        self->step = 5;
        ENTITY_RESET_PHASE(self);
        StartCameraShakeAt(24576, 1280, 0, 1536, &self->position.coordinates);
        return;
    }
    if (floorResult == 1) {
        self->velocity.y = 0;
        self->acceleration.y = 96;
        self->animation = 2;
        self->step = 6;
        ENTITY_RESET_PHASE(self);
    }
}

/* 0x800EE5C8 */
void Mammoo_Variant0_ChargeAtPlayer(Actor *self)
{
    short headingToPlayer;
    int floorResult;
    MammooData *data = (MammooData *)&self->data;
    switch (self->phase) {
        case 0:
            self->animation = 6;
            data->work.charger.status |= MAMMOO_CHARGING;
            self->phase++;
            break;
        case 1:
            if (((signed char)self->animationStatus & ANIMATION_FINISHED) != 0) {
                headingToPlayer = GetHeadingTo(&g_player.position.coordinates, &self->position.coordinates);
                data->work.charger.goalHeading = headingToPlayer;
                if ((uint16_t)(headingToPlayer - self->rotation.heading) + 64 < 128) {
                    self->velocity.z = -960;
                    self->animation = 14;
                    PlaySoundAt(SOUND_MAMMOO_CHARGE, &self->position.coordinates);
                    self->phase += 2;
                } else {
                    TurnEntityToward((struct EntityBody *)self, headingToPlayer, self->turnSpeed);
                    self->animation = 9;
                    self->phase++;
                }
            }
            break;
        case 2:
            data->work.charger.goalHeading = GetHeadingTo(&g_player.position.coordinates, &self->position.coordinates);
            if ((uint32_t)(TurnEntityToward((struct EntityBody *)self, data->work.charger.goalHeading,
                                            self->turnSpeed) +
                           self->turnSpeed) < (uint32_t)(self->turnSpeed * 2)) {
                self->velocity.z = -960;
                self->animation = 14;
                PlaySoundAt(SOUND_MAMMOO_CHARGE, &self->position.coordinates);
                self->phase++;
            }
            break;
        case 3:
            if (((signed char)self->animationStatus & ANIMATION_FINISHED) != 0) {
                self->animation = 1;
                self->phase++;
            }
            break;
        case 4:
            MoveEntityLocal((struct EntityBody *)self, 0, 0, self->velocity.z);
            if (CheckOutsideViewOrRange((struct EntityBody *)self, (struct EntityBody *)&g_player, 384, 2560) == 1) {
                data->work.charger.timer = 0;
                self->phase++;
            }
            break;
        case 5:
            MoveEntityLocal((struct EntityBody *)self, 0, 0, self->velocity.z);
            if (++data->work.charger.timer == 30) {
                self->velocity.z = -160;
                self->animation = 3;
                self->step = 7;
                ENTITY_RESET_PHASE(self);
            }
            break;
    }
    floorResult = Mammoo_Variant0_StickToFloor(self, 2);
    if (FindEntityInNearbyCells((EntityBody *)self, &data->work.pits.goalHeading, 1) != 0) {
        self->turnSpeed = 112;
        self->velocity.z = 0;
        self->step = 12;
        ENTITY_RESET_PHASE(self);
    }
    if (floorResult == 2) {
        self->velocity.z = 256;
        self->animation = 5;
        ENTITY_RESET_PHASE(self);
        if (CheckOutsideViewOrRange((struct EntityBody *)self, (struct EntityBody *)&g_player, 384, 2560) == 1) {
            self->step = 5;
        } else {
            self->step = 10;
        }
        StartCameraShakeAt(24576, 1280, 0, 1536, &self->position.coordinates);
        return;
    }
    if (floorResult == 1) {
        self->velocity.y = 0;
        self->acceleration.y = 96;
        self->animation = 2;
        self->step = 6;
        ENTITY_RESET_PHASE(self);
    }
}

/* 0x800EF034 */
void Mammoo_Variant0_TurnAroundAndRun(Actor *self)
{
    int turnLeft;
    int result;
    int turnAmount;
    int heading;
    int16_t goalHeading;
    MammooData *data = MAMMOO_DATA(self);
    switch (self->phase) {
        case 0:
            self->animation = 6;
            self->phase++;
            break;
        case 1:
            if (((signed char)self->animationStatus & ANIMATION_FINISHED) != 0) {
                self->animation = 9;
                turnAmount = (NEXT_RANDOM2() & 0xff) + 896;
                heading = self->rotation.heading;
                if (((g_randomSeed >> 8) & 1) == 0) {
                    goalHeading = heading - turnAmount;
                } else {
                    goalHeading = heading + turnAmount;
                }
                data->work.charger.goalHeading = goalHeading & ANGLE_MASK;
                self->phase++;
            }
            break;
        case 2:
            turnLeft = TurnEntityToward((struct EntityBody *)self, data->work.charger.goalHeading, self->turnSpeed);
            if ((uint32_t)(turnLeft + self->turnSpeed) < (uint32_t)(self->turnSpeed * 2)) {
                data->work.charger.timer = 0;
                self->animation = 1;
                self->velocity.z = -960;
                self->phase++;
            }
            break;
        case 3:
            MoveEntityLocal((struct EntityBody *)self, 0, 0, (int)self->velocity.z);
            data->work.charger.timer++;
            if (data->work.charger.timer == 20) {
                data->work.charger.status |= MAMMOO_LEAP_NEXT;
                self->velocity.z = -160;
                self->animation = 3;
                self->step = 7;
                ENTITY_RESET_PHASE(self);
            }
    }
    result = Mammoo_Variant0_StickToFloor(self, 2);
    if (result == 2) {
        self->velocity.z = 256;
        self->animation = 5;
        ENTITY_RESET_PHASE(self);
        result = CheckOutsideViewOrRange((struct EntityBody *)self, (struct EntityBody *)&g_player, 384, 2560);
        if (result == 1) {
            self->step = 5;
        } else {
            self->step = 10;
        }
        StartCameraShakeAt(24576, 1280, 0, 1536, &self->position.coordinates);
    } else if (result == 1) {
        self->velocity.y = 0;
        self->acceleration.y = 96;
        self->animation = 2;
        self->step = 6;
        ENTITY_RESET_PHASE(self);
    }
}

/* 0x800EFD2C */
void Mammoo_CalincaRuinsPits_TurnAroundAndRun(Actor *self)
{
    short turnRate;
    int turnLeft;
    int result;
    int turnAmount;
    MammooData *data = (MammooData *)&self->data;
    switch (self->phase) {
        case 0:
            self->animation = 4;
            self->phase++;
            break;
        case 1:
            if (((signed char)self->animationStatus & ANIMATION_FINISHED) != 0) {
                self->animation = 10;
                NEXT_RANDOM2();
                turnAmount = (g_randomSeed & 0xff) + 896;
                data->work.pits.goalHeading =
                    self->rotation.heading + (((g_randomSeed >> 8) & 1) ? turnAmount : -turnAmount) & ANGLE_MASK;
                self->phase++;
            }
            break;
        case 2:
            turnLeft =
                TurnEntityToward((struct EntityBody *)self, (int)data->work.pits.goalHeading, (int)self->turnSpeed);
            turnRate = self->turnSpeed;
            if ((uint32_t)(turnLeft + turnRate) < (uint32_t)(turnRate * 2)) {
                data->work.home.y = 0;
                self->animation = 3;
                self->velocity.z = -960;
                self->phase++;
            }
            break;
        case 3:
            MoveEntityLocal((struct EntityBody *)self, 0, 0, (int)self->velocity.z);
            data->work.home.y++;
            if (data->work.home.y == 20) {
                data->work.pits.status |= MAMMOO_LEAP_NEXT;
                self->animation = 6;
                self->step = 5;
                ENTITY_RESET_PHASE(self);
            }
    }
    result = Mammoo_CalincaRuinsPits_StickToFloor(self, 2);
    if (result == 2) {
        self->velocity.z = 256;
        self->animation = 8;
        ENTITY_RESET_PHASE(self);
        result = CheckOutsideViewOrRange((struct EntityBody *)self, (struct EntityBody *)&g_player, 384, 2560);
        if (result == 1) {
            self->step = 3;
        } else {
            self->step = 8;
        }
        StartCameraShakeAt(24576, 1280, 0, 1536, &self->position.coordinates);
    } else if (result == 1) {
        self->velocity.y = 0;
        self->acceleration.y = 96;
        self->animation = 15;
        self->step = 4;
        ENTITY_RESET_PHASE(self);
    }
}

/* 0x800F071C */
void Mammoo_SpawnDustAround(Actor *self)
{
    Unit *effect;
    ResidualVector *point;
    NEXT_RANDOM2();
    point = &g_workPoint.parts;
    *point = MakeHeadingVectorXZ(g_randomSeed & 0xfff, (g_randomSeed >> 12 & 0x1f) + 256);
    effect = CreateCommonUnit();
    if (effect != 0) {
        effect->flags = 1;
        effect->type = 0;
        effect->spawnFlags |= 5;
        effect->variant = 3;
        effect->position.x = self->position.components.x.parts.units + point->x;
        effect->position.y = self->position.components.y.parts.units - (uint16_t)(g_randomSeed >> 17 & 0xff);
        effect->position.z = self->position.components.z.parts.units + point->z;
        effect->spawn.values.spawnValue = (g_randomSeed >> 25 & 0x1f) + 0x180;
    }
}

/* 0x800EEAB0 */
void Mammoo_Variant0_SlowToStop(Actor *self)
{
    uint8_t currentPhase;
    int floorResult;
    MammooData *data = (MammooData *)&self->data;
    currentPhase = self->phase;
    switch (currentPhase) {
        case 0:
            data->work.charger.status &= ~(MAMMOO_CHARGING | MAMMOO_HIT);
            MoveEntityLocal((struct EntityBody *)self, 0, 0, (int)self->velocity.z);
            if (((signed char)self->animationStatus & ANIMATION_FINISHED) != 0) {
                self->animation = 4;
                self->velocity.z = 0;
                self->phase++;
            }
            break;
        case 1:
            if (((signed char)self->animationStatus & ANIMATION_FINISHED) == 0) {
                break;
            }
            if ((data->work.charger.status & MAMMOO_LEAP_NEXT) != 0) {
                data->work.charger.status &= ~MAMMOO_LEAP_NEXT;
                Mammoo_JumpWhenPlayerNear(self);
            } else {
                data->work.charger.timer = 0;
                self->animation = 0;
                self->phase++;
            }
            if ((data->work.charger.status & MAMMOO_HIT) != 0) {
                self->turnSpeed = 112;
                self->velocity.z = 0;
                self->step = 4;
                ENTITY_RESET_PHASE(self);
            }
            break;
        case 2:
            if ((data->work.charger.status & MAMMOO_HIT) != 0) {
                self->turnSpeed = 112;
                self->velocity.z = 0;
                self->step = 4;
                ENTITY_RESET_PHASE(self);
            } else {
                data->work.charger.timer++;
                if (30 <= data->work.charger.timer) {
                    Mammoo_JumpWhenPlayerNear(self);
                }
            }
            break;
    }
    floorResult = Mammoo_Variant0_StickToFloor(self, 2);
    if (floorResult == 2) {
        self->velocity.z = 256;
        self->animation = 5;
        self->step = 5;
        ENTITY_RESET_PHASE(self);
        StartCameraShakeAt(24576, 1280, 0, 1536, &self->position.coordinates);
    } else if (floorResult == 1) {
        self->velocity.y = 0;
        self->acceleration.y = 96;
        self->animation = 2;
        self->step = 6;
        ENTITY_RESET_PHASE(self);
    }
}

/* 0x800EFF30 */
void Mammoo_Variant4_RunOut(Actor *self)
{
    MammooData *data = MAMMOO_DATA(self);

    switch (self->phase) {
        case 0:
            data->work.charger.timer = ((uint16_t)self->spawn.values.spawnValue << 4) / -self->velocity.z + 1;
            self->phase++;
            break;
        case 1:
            if (--data->work.charger.timer == 0) {
                LongVector vector;
                LongVector *moveVector;
                vector = BuildScaledAngleVector(data->work.home.heading, (uint16_t)self->spawn.values.spawnValue << 4);
                moveVector = &g_workVector;
                *moveVector = vector;
                self->position.components.x.value = (data->work.home.x << 16) + moveVector->x;
                self->position.components.z.value = (data->work.home.z << 16) + moveVector->z;
                self->step = 3;
                ENTITY_RESET_PHASE(self);
            } else {
                MoveEntityLocal((struct EntityBody *)self, 0, 0, self->velocity.z);
            }
            break;
    }
}

/* 0x800EFF68 */
void Mammoo_CalincaRuinsPits_MoveAroundLinkedEntity(Actor *self)
{
    MammooData *data = MAMMOO_DATA(self);
    uint32_t choice;
    int strayed;
    EntityBody *entity;
    int floorResult;
    entity = (EntityBody *)GetEntityFromLink(data->work.pits.nearbyLink);
    choice = data->work.pits.nearbyLink;
    strayed = 0;
    switch (self->phase) {
        case 0:
            data->work.home.y = 120;
            ChooseRelativeMoveDirection(self, &data->work.pits.nearbyLink);
            if ((data->work.pits.status & MAMMOO_CHARGING) != 0) {
                self->animation = 10;
                self->turnSpeed = 112;
            } else {
                self->animation = 9;
                self->turnSpeed = 64;
            }
            if ((choice & RELATIVE_MOVE_FLANK) != 0) {
                data->work.pits.goalHeading = (short)GetFlankHeading(self, entity, &data->work.pits.nearbyLink, 512);
            } else {
                data->work.pits.goalHeading = self->rotation.heading;
            }
            self->phase++;
            break;
        case 1:
            if (TurnEntityToward((struct EntityBody *)self, data->work.pits.goalHeading, self->turnSpeed) != 0) {
                break;
            }
            if ((data->work.pits.status & MAMMOO_CHARGING) != 0) {
                self->velocity.z = -960;
                self->animation = 3;
            } else {
                self->velocity.z = -512;
                self->animation = 1;
            }
            self->phase++;
            break;
        case 2:
            MoveEntityLocal((struct EntityBody *)self, 0, 0, self->velocity.z);
            if (Mammoo_PickClosestTarget(self, 384, 1792) != 0) {
                goto hit;
            }
            break;
    }
    if ((signed char)entity->flags == 0 ||
        (uint32_t)(entity->position.components.x.parts.units - self->position.components.x.parts.units + 1024) > 2048 ||
        (uint32_t)(entity->position.components.z.parts.units - self->position.components.z.parts.units + 1024) > 2048) {
        strayed = 1;
    }
    data->work.home.y--;
    if (data->work.home.y == 0) {
        strayed = 1;
    }
    if (strayed) {
        if ((choice & 8) != 0) {
        hit:
            self->animation = 6;
            self->step = 5;
            ENTITY_RESET_PHASE(self);
        } else {
            Mammoo_CalincaRuinsPits_ChooseHeadingOrLeap(self);
        }
    }
    floorResult = Mammoo_CalincaRuinsPits_StickToFloor(self, 2);
    if (floorResult == 2) {
        self->velocity.z = 256;
        self->animation = 8;
        ENTITY_RESET_PHASE(self);
        if (CheckOutsideViewOrRange((struct EntityBody *)self, (struct EntityBody *)&g_player, 384, 2560) == 1) {
            self->step = 3;
        } else {
            self->step = 8;
        }
        StartCameraShakeAt(24576, 1280, 0, 1536, &self->position.coordinates);
        return;
    }
    if (floorResult == 1) {
        self->acceleration.y = 96;
        self->velocity.y = 0;
        self->animation = 15;
        self->step = 4;
        ENTITY_RESET_PHASE(self);
    }
}

/* 0x800F03E0 */
void Mammoo_RemoveActorState(Actor *self)
{
    RemoveActor(self);
}

/* 0x800F4EF8 */
void Mammoo_Variant3_RemoveActor(Actor *self)
{
    RemoveActor(self);
}

/* 0x800F0078 */
void Mammoo_Variant4_TurnTowardHome(Actor *self)
{
    EntityPosition destination;
    MammooData *data = MAMMOO_DATA(self);
    switch (self->phase) {
        case 0:
            destination.x.value = data->work.home.x << 16;
            destination.y.value = data->work.home.y << 16;
            destination.z.value = data->work.home.z << 16;
            data->work.charger.goalHeading = (short)GetHeadingTo(&destination, &self->position.coordinates);
            self->animation = 9;
            self->phase++;
            break;
        case 1:
            if ((uint32_t)(TurnEntityToward((struct EntityBody *)self, data->work.charger.goalHeading,
                                            self->turnSpeed) +
                           self->turnSpeed) < (uint32_t)(self->turnSpeed * 2)) {
                self->animation = 1;
                self->step = 5;
                ENTITY_RESET_PHASE(self);
                return;
            }
            break;
    }
}

/* 0x800F08CC */
void Mammoo_ChooseMovementPhase(Actor *self, int16_t phase)
{
    int16_t turnSpeed;
    MammooData *data = MAMMOO_DATA(self);

    if (phase != 0)
        self->phase = phase;
    else
        self->phase = NEXT_RANDOM2() % 3 + 1;

    switch (self->phase) {
        case 1:
            data->work.charger.timer = (NEXT_RANDOM2() & 0x1f) + 80;
            self->animation = 2;
            self->velocity.z = -512;
            return;
        case 2:
            data->work.charger.timer = (NEXT_RANDOM2() & 0x1f) + 40;
            turnSpeed = 24;
            if ((g_randomSeed >> 5) & 1)
                turnSpeed = -24;
            self->turnSpeed = turnSpeed;
            self->animation = 8;
            return;
        case 3:
            data->work.charger.timer = (NEXT_RANDOM2() & 0x3f) + 100;
            self->animation = 0;
            return;
    }
}
