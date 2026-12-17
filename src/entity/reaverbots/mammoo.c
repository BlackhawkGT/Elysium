#include "frame_counter.h"
#include "ps1_libgte.h"
#include "sound_names.h"
#include "audio_functions.h"
#include "entity_allocators.h"
#include "entity_animation_functions.h"

#include "ps1_libc.h"
#include "angles.h"
#include "audio_state.h"
#include "callbacks_entity.h"
#include "common_model_work_views.h"
#include "common_unit_work.h"
#include "drache_ships.h"
#include "effects_small.h"
#include "entity.h"
#include "entity_stats.h"
#include "entity_views.h"
#include "event_scene.h"
#include "fixed_point.h"
#include "flag_names.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "geetz_wingtip_trail_work.h"
#include "libgte.h"
#include "main_flow_functions.h"
#include "main_tables.h"
#include "mammoo.h"
#include "mammoo_charger_states.h"
#include "mammoo_pits_states.h"
#include "mammoo_actions.h"
#include "mammoo_combat.h"
#include "mammoo_effects.h"
#include "mammoo_state_tables.h"
#include "mammoo_updates.h"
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
#include "scalar_types.h"
#include "scene_spawn_helpers.h"
#include "sera.h"
#include "shop_menu.h"
#include "stage_data.h"
#include "state_tables.h"
#include "struct_copies.h"
#include "weapon_functions.h"
#include "world_functions.h"
#include "world_map_work_view.h"
#include "world_units.h"
#include "wrapped_weapon_updates.h"
#include "zimmerman_variant1_steps.h"
#include "mammoo_hit_spheres.h"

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

/* 0x800FCD60 */
uint16_t g_mammooWakeDistances[2] = {
    1536,
    2560,
};

CollisionShape g_mammooCollisionShape = { -200, 200, -352, 0, -200, 200 };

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
