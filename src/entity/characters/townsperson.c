#include "actor_animation_status.h"
#include "actor_part_flags.h"
#include "angles.h"
#include "boss_functions.h"
#include "cached_player_position.h"
#include "callbacks_entity.h"
#include "character_functions.h"
#include "collision_shape.h"
#include "common_unit_work.h"
#include "dialogue_event.h"
#include "drache_ships.h"
#include "drill_bon.h"
#include "effects_small.h"
#include "entity.h"
#include "entity_animation_functions.h"
#include "entity_dispatch.h"
#include "entity_helpers.h"
#include "entity_model_parts.h"
#include "entity_sight_checks.h"
#include "entity_stats.h"
#include "entity_views.h"
#include "event_scene.h"
#include "event_scene_views.h"
#include "fixed_point.h"
#include "flag_names.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "game_records.h"
#include "geetz_wingtip_trail_work.h"
#include "golbesh_horokko.h"
#include "hit_record.h"
#include "jagd_krabbe.h"
#include "jakko.h"
#include "machine_functions.h"
#include "main_flow_functions.h"
#include "main_memory_card.h"
#include "main_memory_card_io.h"
#include "main_resource_bits.h"
#include "main_resource_sound_dispatch.h"
#include "menu_data.h"
#include "menus.h"
#include "message_ids.h"
#include "minimap_runtime_state.h"
#include "model_variant_data.h"
#include "models_misc.h"
#include "player.h"
#include "player_position_words.h"
#include "player_record.h"
#include "player_struct.h"
#include "player_views.h"
#include "pose.h"
#include "random.h"
#include "reaverbot_functions.h"
#include "roll_scene.h"
#include "scalar_types.h"
#include "scene_data.h"
#include "scene_entity_functions.h"
#include "sera.h"
#include "sine_cosine_table.h"
#include "ps1_libgte.h"
#include "sound_names.h"
#include "stage_data.h"
#include "state_tables.h"
#include "struct_copies.h"
#include "tanks.h"
#include "townsperson.h"
#include "townsperson_callbacks.h"
#include "townsperson_city_scene.h"
#include "townsperson_collision.h"
#include "townsperson_data.h"
#include "townsperson_elysium.h"
#include "townsperson_floor_bounce.h"
#include "townsperson_kimotoma_states.h"
#include "townsperson_pokte.h"
#include "townsperson_pokte_route_calls.h"
#include "townsperson_route_callbacks.h"
#include "townsperson_save_menu.h"
#include "townsperson_talker_states.h"
#include "townsperson_yosyonke_a_update.h"
#include "townsperson_yosyonke_walk.h"
#include "walk_routes.h"
#include "weapon_functions.h"
#include "world_functions.h"
#include "wrapped_weapon_updates.h"

/* 0x800E7944 */
void UpdateTownsperson_Pokte(Actor *self)
{
    TownspersonData *data = TOWNSPERSON_DATA(self);
    uint32_t status;
    uint32_t collision;
    uint16_t entityFloorHeight;
    short hitCenter[4];
    self->previousAnimation = self->animation;
    self->previousPosition = self->position.coordinates;
    SAVE_PREVIOUS_FACING(self);
    status = self->entityCollision;
    self->wasAirborne = self->airborne;
    self->wasOnEntity = self->onEntity;
    if (((status & COLLISION_WALL) != 0) || (self->touchedEntity != 0)) {
        data->contact |= 0x21;
    }
    g_townspersonPokteStates[self->state](self);
    if ((self->flags & ENTITY_ACTIVE) != 0) {
        data->contact = 0;
        if ((self->statsRow & 0x40) == 0) {
            collision = TestEntityMapCollision((EntityBody *)self);
            if ((collision & COLLISION_OFF_MAP) != 0) {
                data->contact |= TOWNSPERSON_CONTACT_OFF_MAP;
            }
            if ((int)collision < 0) {
                status = MoveEntityWithMapCollision((EntityBody *)self);
                self->mapCollision = status;
                if ((int)status < 0) {
                    self->position.coordinates = self->previousPosition;
                }
                if ((status & COLLISION_WALL) != 0) {
                    data->contact |= TOWNSPERSON_CONTACT_WALL;
                }
            }
        }
        if ((self->statsRow & 0x80) == 0) {
            entityFloorHeight = GetEntityFloorHeight((EntityBody *)self);
            self->position.coordinates.y.parts.units = entityFloorHeight;
        }
        AnimateTownsperson(self);
        data->hit.flags = 0;
        data->hit.x = self->previousPosition.x.parts.units;
        data->hit.z = self->previousPosition.z.parts.units;
        hitCenter[0] = self->position.coordinates.x.parts.units;
        hitCenter[1] = self->position.coordinates.y.parts.units - g_pokteTownspersonMotions[self->variant].height;
        hitCenter[2] = self->position.coordinates.z.parts.units;
        AddHitSphere(hitCenter, &data->hit, (uint32_t)self->index << 24 | 0x400010, HIT_NO_DANGER_WARNING);
        if ((self->statsRow & 0x80) == 0) {
            AddShadow((EntityBody *)self, 48, 352, 0);
            status = data->behavior;
            if ((status & TOWNSPERSON_CHECK_COLLISION) != 0) {
                QueueCollisionProbe(self, 0, -1, 0);
            } else {
                self->touchedEntity = 0;
            }
            if ((status & TOWNSPERSON_SOLID_BODY) != 0) {
                QueueCollisionBody(self);
                return;
            }
            self->entityCollision = 0;
        }
    }
}

/* 0x800E7BCC */
void Townsperson_Pokte_Init(Actor *self)
{
    uint32_t aliveActors;
    Actor *actor;
    TownspersonData *data = TOWNSPERSON_DATA(self);
    ENTITY_START_STATE(self, 1);
    if (AttachEntityModelVariant(self, &self->variant) == 0) {
        RemoveActor(self);
        return;
    }
    self->previousAnimation = ANIMATION_NONE;
    self->animation = 0;
    ACTOR_DATA(self)->velocity.xy = 0;
    ACTOR_DATA(self)->velocity.tail.zAndTypeWork = 0;
    self->airborne = 0;
    self->onEntity = 0;
    self->entityCollision = 0;
    self->touchedEntity = 0;
    self->collisionShape = &g_townspersonPokteCollisionShape;
    if ((signed char)self->spawn.settings.spawnSetting4 != -1) {
        if ((self->spawn.settings.spawnSetting2 & 8) == 0) {
            self->extraCollisionShapes = g_townspersonPokteExtraCollisionShapes;
        } else {
            self->extraCollisionShapes = g_townspersonPokteLargeExtraCollisionShapes;
        }
        self->extraCollisionShapeCount = 1;
    } else {
        self->extraCollisionShapes = 0;
        self->extraCollisionShapeCount = 0;
    }
    ZeroWordRange(&self->data, &self->data.words[7]);
    if ((signed char)self->spawn.settings.spawnSetting != (signed char)self->spawn.settings.spawnSetting3) {
        actor = g_actors;
        /* The shift is unsigned, so the loop checks all 32 actors. */
        for (aliveActors = g_actorLiveMask; aliveActors != 0; aliveActors <<= 1) {
            if ((int32_t)aliveActors < 0 && actor->type == 0 &&
                (signed char)actor->spawn.settings.spawnSetting == (signed char)self->spawn.settings.spawnSetting3) {
                data->lookTarget = actor->index;
                break;
            }
            actor++;
        }
    }
    ENTITY_START_STATE(self, 1);
    self->scale.x = (uint16_t)(uint8_t)(self->statsRow & 0x3f) * 8 + 256;
    self->scale.y = (uint16_t)(uint8_t)(self->statsRow & 0x3f) * 8 + 256;
    self->scale.z = (uint16_t)(uint8_t)(self->statsRow & 0x3f) * 8 + 256;
    Townsperson_ChooseInitialState(self);
}

/* 0x800F1990 */
void UpdateTownsperson_ElysiumVariant1(Actor *self)
{
    self->previousPosition = self->position.coordinates;
    SAVE_PREVIOUS_FACING(self);
    self->previousAnimation = self->animation;
    g_townspersonElysiumVariant1Kinds[self->variant](self);
}

/* 0x800EC828 */
void Townsperson_YosyonkeAVariant2_FallToFloor(Actor *self)
{
    TownspersonYosyonkeAData *data = TOWNSPERSON_YOSYONKE_A_DATA(self);
    switch (self->phase) {
        case 0:
            data->behavior = 0x4d;
            self->phase = 1;
            self->acceleration.y = 64;
            ResetScale(self);
        case 1:
            if (MoveAndBounceOffFloor(self, (int)self->rotation.heading) != 0) {
                self->airborne = 0;
                self->velocity.y = 0;
                self->step = 0;
                ENTITY_RESET_PHASE(self);
            }
    }
}

/* 0x800E8620 */
void Townsperson_NinoHangar_Init(Actor *self)
{
    ENTITY_START_STATE(self, 1);
    if (AttachEntityModelVariant(self, &self->variant) == 0) {
        RemoveActor(self);
        return;
    }
    self->previousAnimation = ANIMATION_NONE;
    self->animation = 0;
    ACTOR_DATA(self)->velocity.xy = 0;
    ACTOR_DATA(self)->velocity.tail.zAndTypeWork = 0;
    self->airborne = 0;
    self->onEntity = 0;
    self->entityCollision = 0;
    self->touchedEntity = 0;
    self->collisionShape = &g_townspersonNinoHangarCollisionShape;
    self->extraCollisionShapes = g_townspersonNinoHangarExtraCollisionShapes;
    self->extraCollisionShapeCount = 1;
    ZeroWordRange(&self->data, &self->data.words[7]);
    ENTITY_START_STATE(self, 1);
    self->step = 1;
}

/* 0x800E7C48 */
void KimotomaHostage_Init(Actor *self)
{
    if (AttachEntityModelVariant(self, &self->variant) == 0) {
        RemoveActor(self);
        return;
    }
    self->animation = 0;
    self->previousAnimation = ANIMATION_NONE;
    self->maxLife = 1;
    self->life = 1;
    ACTOR_DATA(self)->velocity.xy = 0;
    ACTOR_DATA(self)->velocity.tail.zAndTypeWork = 0;
    self->collisionShape = &g_kimotomaHostageCollisionShape;
    self->extraCollisionShapes = 0;
    self->extraCollisionShapeCount = 0;
    self->airborne = 0;
    self->onEntity = 0;
    ZeroWordRange(&self->data, &self->data.words[7]);
    ENTITY_START_STATE(self, 1);
}

/* 0x800EAD68 */
void Townsperson_KitoCutsceneVariant11(Actor *self, EventScene *scene)
{
    TownspersonHeadLookData *data = TOWNSPERSON_HEAD_LOOK_DATA(self);
    switch (self->state) {
        case 0:
            if (AttachEntityModelVariant(self, &self->variant) == 0) {
                RemoveActor(self);
            } else {
                self->collisionShape = &g_townspersonKitoCollisionShape;
                ZeroWordRange(&self->data, &self->data.words[7]);
                ENTITY_START_STATE(self, 1);
                self->animation = 0;
                self->previousAnimation = ANIMATION_NONE;
                data->animationFlags |= TOWNSPERSON_HOLD_ANIMATION;
                Townsperson_ResetPartFlags(self);
                self->headTurnData.headTurn = 0;
                self->headPitchData.headPitch = 0;
            }
            return;
        case 1:
            if ((self->step == 0) && IsGameFlagSet(0x591) != 0) {
                self->animation = 3;
                self->previousAnimation = ANIMATION_NONE;
                data->animationFlags &= ~TOWNSPERSON_HOLD_ANIMATION;
                ClearGameFlag(0x591);
            }
            if (scene->cue == 1) {
                ENTITY_START_STATE(self, 2);
                return;
            }
            break;
        case 2:
            if ((self->step == 0) && IsGameFlagSet(0x591) != 0) {
                self->animation = 3;
                self->previousAnimation = ANIMATION_NONE;
                data->animationFlags &= ~TOWNSPERSON_HOLD_ANIMATION;
                ClearGameFlag(0x591);
            }
            if (scene->cue == 2) {
                ENTITY_START_STATE(self, 3);
                return;
            }
            break;
        case 3:
            if ((self->step == 0) && IsGameFlagSet(0x591) != 0) {
                self->animation = 3;
                self->previousAnimation = ANIMATION_NONE;
                data->animationFlags &= ~TOWNSPERSON_HOLD_ANIMATION;
                ClearGameFlag(0x591);
            }
            if (scene->cue == 3) {
                ENTITY_START_STATE(self, 4);
                return;
            }
            break;
        case 4:
            if ((self->step == 0) && IsGameFlagSet(0x591) != 0) {
                self->animation = 3;
                self->previousAnimation = ANIMATION_NONE;
                data->animationFlags &= ~TOWNSPERSON_HOLD_ANIMATION;
                ClearGameFlag(0x591);
            }
            if (scene->cue == 4) {
                ENTITY_START_STATE(self, 5);
                return;
            }
            break;
        case 5:
            if ((self->step == 0) && IsGameFlagSet(0x591) != 0) {
                self->animation = 3;
                self->previousAnimation = ANIMATION_NONE;
                data->animationFlags &= ~TOWNSPERSON_HOLD_ANIMATION;
                ClearGameFlag(0x591);
            }
    }
}

/* 0x800EAFDC */
void Townsperson_KitoCutsceneVariant12(Actor *self, EventScene *scene)
{
    TownspersonHeadLookData *data = TOWNSPERSON_HEAD_LOOK_DATA(self);
    switch (self->state) {
        case 0:
            if (AttachEntityModelVariant(self, &self->variant) == 0) {
                RemoveActor(self);
            } else {
                self->collisionShape = &g_townspersonKitoCollisionShape;
                ZeroWordRange(&self->data, &self->data.words[7]);
                ENTITY_START_STATE(self, 1);
                self->animation = 0;
                self->previousAnimation = ANIMATION_NONE;
                data->animationFlags |= TOWNSPERSON_HOLD_ANIMATION;
                Townsperson_ResetPartFlags(self);
                self->headTurnData.headTurn = 0;
                self->headPitchData.headPitch = 0;
            }
            return;
        case 1:
            if ((self->step == 0) && IsGameFlagSet(0x592) != 0) {
                self->animation = 3;
                self->previousAnimation = ANIMATION_NONE;
                data->animationFlags &= ~TOWNSPERSON_HOLD_ANIMATION;
                ClearGameFlag(0x592);
            }
            if (scene->cue == 1) {
                ENTITY_START_STATE(self, 2);
                return;
            }
            break;
        case 2:
            if ((self->step == 0) && IsGameFlagSet(0x592) != 0) {
                self->animation = 3;
                self->previousAnimation = ANIMATION_NONE;
                data->animationFlags &= ~TOWNSPERSON_HOLD_ANIMATION;
                ClearGameFlag(0x592);
            }
            if (scene->cue == 2) {
                ENTITY_START_STATE(self, 3);
                return;
            }
            break;
        case 3:
            if ((self->step == 0) && IsGameFlagSet(0x592) != 0) {
                self->animation = 3;
                self->previousAnimation = ANIMATION_NONE;
                data->animationFlags &= ~TOWNSPERSON_HOLD_ANIMATION;
                ClearGameFlag(0x592);
            }
            if (scene->cue == 3) {
                ENTITY_START_STATE(self, 4);
                return;
            }
            break;
        case 4:
            if ((self->step == 0) && IsGameFlagSet(0x592) != 0) {
                self->animation = 3;
                self->previousAnimation = ANIMATION_NONE;
                data->animationFlags &= ~TOWNSPERSON_HOLD_ANIMATION;
                ClearGameFlag(0x592);
            }
            if (scene->cue == 4) {
                ENTITY_START_STATE(self, 5);
                return;
            }
            break;
        case 5:
            if ((self->step == 0) && IsGameFlagSet(0x592) != 0) {
                self->animation = 3;
                self->previousAnimation = ANIMATION_NONE;
                data->animationFlags &= ~TOWNSPERSON_HOLD_ANIMATION;
                ClearGameFlag(0x592);
            }
    }
}

/* 0x800EAF34 */
void Townsperson_YosyonkeCity_RollRunsAhead(Actor *self, EventScene *scene)
{
    TownspersonSceneWalkerData *data;
    data = TOWNSPERSON_SCENE_WALKER_DATA(self);
    switch (self->state) {
        case 0:
            if (AttachEntityModelVariant(self, &self->variant) == 0) {
                RemoveActor(self);
                return;
            }
            self->collisionShape = &g_townspersonYosyonkeCityCollisionShape;
            ZeroWordRange(data, &self->data.words[7]);
            ENTITY_START_STATE(self, 1);
            self->animation = 2;
            self->previousAnimation = ANIMATION_NONE;
            data->animationFlags |= TOWNSPERSON_HOLD_ANIMATION;
            break;
        case 1:
            switch (self->phase) {
                case 0:
                    self->animation = 2;
                    data->animationFlags &= ~TOWNSPERSON_HOLD_ANIMATION;
                    self->phase = 1;
                case 1:
                    MoveEntityLocal((EntityBody *)self, 0, 0, -512);
                    if (scene->cueTime == 10) {
                        self->phase = 2;
                    }
                    break;
                case 2:
                    TurnEntityToward((EntityBody *)self, 2816, 32);
                    MoveEntityLocal((EntityBody *)self, 0, 0, -512);
                    if (scene->cueTime == 33) {
                        self->phase = 3;
                    }
                    break;
                case 3:
                    TurnEntityToward((EntityBody *)self, 3968, 32);
                    MoveEntityLocal((EntityBody *)self, 0, 0, -512);
            }
            if (scene->cue == 1) {
                ENTITY_START_STATE(self, 2);
                return;
            }
            break;
    }
}

/* 0x800E8B60 */
void Townsperson_KimotomaEVariant1_Init(Actor *self)
{
    uint8_t modelVariant;
    modelVariant = 0x2d;
    if (AttachEntityModelVariant(self, &modelVariant) == 0) {
        RemoveActor(self);
        return;
    }
    self->animation = 0;
    self->previousAnimation = ANIMATION_NONE;
    self->maxLife = 1;
    self->life = 1;
    ACTOR_DATA(self)->velocity.xy = 0;
    ACTOR_DATA(self)->velocity.tail.zAndTypeWork = 0;
    self->collisionShape = &g_townspersonKimotomaECollisionShape;
    self->extraCollisionShapes = 0;
    self->extraCollisionShapeCount = 0;
    self->airborne = 0;
    self->onEntity = 0;
    ZeroWordRange(&self->data, &self->data.words[7]);
    ENTITY_START_STATE(self, 1);
}

/* 0x800E8D18 */
void Townsperson_LeapWithPartner(Actor *self, EventScene *scene)
{
    EntityBody *partner;
    partner = scene->entitiesData.bodies[0];
    switch (self->phase) {
        case 0:
            if (partner->step == 6) {
                self->flags |= ENTITY_VISIBLE;
                self->animation = 5;
                self->position = partner->position;
                self->rotation.heading = 4024;
                self->velocity.y = -400;
                self->position.components.y.parts.units -= 256;
                self->velocity.z = -2048;
                self->rotation.pitch = 256;
                self->phase++;
            }
            break;
        case 1:
            MoveEntityLocal((EntityBody *)self, 0, self->velocity.y, self->velocity.z);
            self->velocity.y += 40;
            break;
    }
}

/* 0x800E8350 */
void Townsperson_TalkingNpc_Init(Actor *self, void *context)
{
    TownspersonTalkerData *data = context;
    if (AttachEntityModelDefault(self) == 0) {
        RemoveActor(self);
        return;
    }
    ZeroWordRange(&self->data, &self->data.words[7]);
    self->collisionShape = &g_townspersonTalkingCollisionShape;
    self->extraCollisionShapes = g_townspersonTalkingExtraCollisionShapes;
    self->extraCollisionShapeCount = 1;
    self->previousAnimation = ANIMATION_NONE;
    self->animation = self->spawn.settings.spawnSetting;
    self->airborne = 0;
    self->onEntity = 0;
    self->maxLife = 1;
    self->life = 1;
    ACTOR_DATA(self)->velocity.xy = 0;
    ACTOR_DATA(self)->velocity.tail.zAndTypeWork = 0;
    *(uint32_t *)&self->pitchSpeed = 0;
    *(uint32_t *)&self->pitchAcceleration = 0;
    self->scale.z = 512;
    self->scale.y = 512;
    self->scale.x = 512;
    data->talking = 0;
    data->unusedStartupByte = 0;
    data->animationFrame = 0;
    data->pose = 0;
    self->flags |= ENTITY_VISIBLE;
    ENTITY_START_STATE(self, 1);
}

/* 0x800EA450 */
void Townsperson_HospitalScene_Roll(Actor *self, EventScene *scene)
{
    TownspersonHeadLookData *data;
    data = TOWNSPERSON_HEAD_LOOK_DATA(self);
    switch (self->state) {
        case 0:
            if (AttachEntityModelVariant(self, &self->variant) == 0) {
                RemoveActor(self);
                return;
            }
            self->collisionShape = &g_townspersonYosyonkeDCollisionShape;
            ZeroWordRange(data, &self->data.words[7]);
            ENTITY_START_STATE(self, 1);
            self->animation = 0;
            self->previousAnimation = ANIMATION_NONE;
            data->animationFlags |= TOWNSPERSON_HOLD_ANIMATION;
            self->headTurnData.headTurn = 0;
            self->headPitchData.headPitch = 0;
            data->lookHeading = 2880;
            data->lookY = 0;
            data->headFollows = 1;
            break;
        case 1:
            switch (self->step) {
                case 0:
                    if (scene->phase == 2) {
                        data->headTurnSpeed = 128;
                        data->lookHeading = 464;
                        data->lookY = 0;
                        self->step++;
                        return;
                    }
                    break;
                case 1:
                    TurnEntityToward((EntityBody *)self, 3840, 96);
                    if (scene->phase == 3) {
                        data->headTurnSpeed = 128;
                        data->lookHeading = 2880;
                        data->lookY = 0;
                        self->step++;
                        return;
                    }
                    break;
                case 2:
                    TurnEntityToward((EntityBody *)self, 2880, 96);
                    if (scene->phase == 5) {
                        data->headTurnSpeed = 128;
                        data->lookHeading = 464;
                        data->lookY = 0;
                        self->step++;
                        return;
                    }
                    break;
                case 3:
                    TurnEntityToward((EntityBody *)self, 3840, 64);
                    if (scene->phase == 6) {
                        data->headTurnSpeed = 128;
                        data->lookHeading = 3840;
                        data->lookY = 0;
                        self->animation = 2;
                        self->step++;
                        data->animationFrame = 6;
                        data->animationFlags &= ~TOWNSPERSON_HOLD_ANIMATION;
                        return;
                    }
                    break;
                case 4:
                    TurnEntityToward((EntityBody *)self, 0, 64);
                    MovePositionAtHeading(&self->position.coordinates, 0, 0, 0, -384);
                    return;
            }
            break;
    }
}

/* 0x800EAE04 */
void Townsperson_JunkShopScene_Shopkeeper(Actor *self, EventScene *scene)
{
    TownspersonHeadLookData *data = TOWNSPERSON_HEAD_LOOK_DATA(self);
    switch (self->state) {
        case 0:
            if (AttachEntityModelVariant(self, &self->variant) == 0) {
                RemoveActor(self);
            } else {
                self->collisionShape = &g_townspersonYosyonkeShopsCollisionShape;
                ZeroWordRange(&self->data, &self->data.words[7]);
                ENTITY_START_STATE(self, 1);
                self->animation = 0;
                self->previousAnimation = ANIMATION_NONE;
                self->headTurnData.headTurn = 0;
                self->headPitchData.headPitch = 0;
                data->animationFlags &= ~TOWNSPERSON_HOLD_ANIMATION;
            }
            return;
        case 1:
            if (scene->cue == 1) {
                ENTITY_START_STATE(self, 2);
                return;
            }
            break;
        case 2:
            if (self->step == 0) {
                FIObjectPlaced(self); /* frame interpolation */
                self->position.components.x.parts.units = -200;
                self->position.components.y.parts.units = 0;
                self->position.components.z.parts.units = -208;
                self->step = 1;
            }
            if (scene->cue == 2) {
                ENTITY_START_STATE(self, 3);
                return;
            }
            break;
        case 3:
            if (scene->cue == 3) {
                ENTITY_START_STATE(self, 4);
                return;
            }
            break;
        case 4:
            if (scene->cue == 4) {
                ENTITY_START_STATE(self, 5);
            }
        case 5:
            return;
    }
}

/* 0x800ED238 */
void Townsperson_JoesLabScene_MariasDaughter(Actor *self, EventScene *scene)
{
    TownspersonHeadLookData *data = TOWNSPERSON_HEAD_LOOK_DATA(self);
    switch (self->state) {
        case 0:
            if (AttachEntityModelVariant(self, &self->variant) == 0) {
                RemoveActor(self);
                return;
            }
            self->collisionShape = &g_townspersonYosyonkeACollisionShape;
            ZeroWordRange(&self->data, &self->data.words[7]);
            ENTITY_START_STATE(self, 1);
            self->animation = 0;
            self->previousAnimation = ANIMATION_NONE;
            data->animationFlags |= TOWNSPERSON_HOLD_ANIMATION;
            self->headTurnData.headTurn = 0;
            self->headPitchData.headPitch = 0;
            data->headTurnSpeed = 64;
            data->lookHeading = 0;
            data->lookY = 512;
            break;
        case 1:
            if (scene->cue == 3) {
                ENTITY_START_STATE(self, 2);
                return;
            }
            break;
        case 2:
            if (scene->cue == 4) {
                ENTITY_START_STATE(self, 3);
                return;
            }
            break;
    }
}

/* 0x800EA980 */
void Townsperson_YosyonkeCondominium_Script0(Actor *self)
{
    TownspersonHeadLookData *data = TOWNSPERSON_HEAD_LOOK_DATA(self);
    if (self->state == 0) {
        if (AttachEntityModelVariant(self, &self->variant) == 0) {
            RemoveActor(self);
            return;
        }
        self->collisionShape = g_townspersonYosyonkeCondominiumCollisionShape;
        ZeroWordRange(data, &self->data.words[7]);
        ENTITY_START_STATE(self, 1);
        self->animation = 8;
        self->previousAnimation = ANIMATION_NONE;
        data->animationFlags |= TOWNSPERSON_HOLD_ANIMATION;
        self->headTurnData.headTurn = 0;
        self->headPitchData.headPitch = 0;
        data->lookHeading = 2880;
        data->lookY = 0;
        data->headFollows = 0;
    }
}

/* 0x800EAA2C */
void Townsperson_YosyonkeCondominium_Script1(Actor *self)
{
    TownspersonHeadLookData *data = TOWNSPERSON_HEAD_LOOK_DATA(self);
    switch (self->state) {
        case 0:
            if (AttachEntityModelVariant(self, &self->variant) == 0) {
                RemoveActor(self);
                return;
            }
            self->collisionShape = g_townspersonYosyonkeCondominiumCollisionShape;
            ZeroWordRange(data, &self->data.words[7]);
            ENTITY_START_STATE(self, 1);
            self->animation = 0;
            self->previousAnimation = ANIMATION_NONE;
            data->animationFlags &= ~TOWNSPERSON_HOLD_ANIMATION;
            self->headTurnData.headTurn = 0;
            self->headPitchData.headPitch = 0;
            data->headTurnSpeed = 64;
            data->lookHeading = ANGLE_270;
            data->lookY = 0;
            data->headFollows = 1;
            break;
        case 1:
            switch (self->step) {
                case 0:
                    if ((signed char)self->spawn.settings.spawnSetting2 == 1) {
                        data->headTurnSpeed = 64;
                        data->lookHeading = self->rotation.heading;
                        data->lookY = 0;
                        self->animation = 1;
                        self->step++;
                        return;
                    }
                    break;
                case 1:
                    MoveEntityLocal((EntityBody *)self, 0, 0, -60);
                    return;
            }
            break;
    }
}

/* 0x800EB40C */
void Townsperson_YosyonkeCityVariant3_Script0(Actor *self, EventScene *scene)
{
    TownspersonHeadLookData *data = TOWNSPERSON_HEAD_LOOK_DATA(self);
    switch (self->state) {
        case 0:
            if (AttachEntityModelVariant(self, &self->variant) == 0) {
                RemoveActor(self);
                return;
            }
            self->collisionShape = &g_townspersonYosyonkeCityVariant3CollisionShape;
            ZeroWordRange(&self->data, &self->data.words[7]);
            ENTITY_START_STATE(self, 1);
            self->animation = 2;
            self->previousAnimation = ANIMATION_NONE;
            data->animationFlags |= TOWNSPERSON_HOLD_ANIMATION;
            break;
        case 1:
            if (self->phase == 0) {
                self->animation = 0;
                self->phase = 1;
            }
            if (scene->cue == 1) {
                ENTITY_START_STATE(self, 2);
            }
            break;
        case 2:
            if (self->phase == 0) {
                self->animation = 3;
                data->animationFlags &= ~TOWNSPERSON_HOLD_ANIMATION;
                self->phase = 1;
            }
            if (scene->cue == 2) {
                ENTITY_START_STATE(self, 3);
            }
            break;
        case 3:
            switch (self->phase) {
                case 0:
                    data->animationFrame = 6;
                    self->animation = 2;
                    data->animationFlags &= ~TOWNSPERSON_HOLD_ANIMATION;
                    self->phase = 1;
                case 1:
                    TurnEntityToward((EntityBody *)self, 1024, 64);
                    MovePositionAtHeading(&self->position.coordinates, 1024, 0, 0, -256);
                    break;
            }
            break;
        case 4:
            switch (self->phase) {
                case 0:
                    data->animationFlags &= ~TOWNSPERSON_HOLD_ANIMATION;
                    self->animation = 2;
                    FIObjectPlaced(self); /* frame interpolation */
                    self->position.components.x.parts.units = 2816;
                    self->position.components.y.parts.units = 0;
                    self->position.components.z.parts.units = -7424;
                    self->rotation.heading = ANGLE_90;
                    self->phase = 1;
                case 1:
                    TurnEntityToward((EntityBody *)self, 896, 64);
                    MoveEntityLocal((EntityBody *)self, 0, 0, -384);
                    if (self->position.components.x.parts.units < 464) {
                        self->phase = 2;
                    }
                    break;
                case 2:
                    TurnEntityToward((EntityBody *)self, 192, 128);
                    MoveEntityLocal((EntityBody *)self, 0, 0, -384);
                    if (self->position.components.z.parts.units < -12288) {
                        RemoveActor(self);
                    }
                    break;
            }
            break;
    }
    if (self->state != 4 && scene->step == 2) {
        ENTITY_START_STATE(self, 4);
    }
}

/* 0x800E7D5C */
void Townsperson_Pokte_RunBehaviorSteps(Actor *self)
{
    int d_;
    int examined;
    TownspersonData *data = TOWNSPERSON_DATA(self);
    if ((data->behavior & TOWNSPERSON_IGNORES_EXAMINE) == 0) {
        examined = IsPlayerExaminingEntity(self);
        if ((examined != 0) && (g_dialogueEvent.active == 0)) {
            if (self->spawn.settings.spawnSetting2 & 0x40)
                d_ = 0x10;
            else
                d_ = 0;
            BeginDialogueWithEntity((EntityBody *)self, d_, 0, self->spawn.settings.spawnSetting4);
            self->step = 2;
            ENTITY_RESET_PHASE(self);
        }
    }
    g_townspersonPokteSteps[self->step](self);
    Townsperson_LookByMode(self);
    if (data->lookHoldTimer != 0) {
        data->lookHoldTimer--;
        data->headTiltData.tilt.goalTurn = 0;
        data->headTiltData.tilt.goalTilt = 0;
    }
    Townsperson_StepHeadTurnTowardGoal(self, data);
    Townsperson_StepHeadTiltTowardGoal(self, data);
}

/* 0x800EAA98 */
void Townsperson_ShuComesHome(Actor *self, EventScene *scene)
{
    TownspersonHeadLookData *data = TOWNSPERSON_HEAD_LOOK_DATA(self);
    switch (self->state) {
        case 0:
            if (AttachEntityModelVariant(self, &self->variant) == 0) {
                RemoveActor(self);
            } else {
                self->collisionShape = &g_townspersonKitoCollisionShape;
                ZeroWordRange(&self->data, &self->data.words[7]);
                ENTITY_START_STATE(self, 1);
                self->animation = 0;
                self->previousAnimation = ANIMATION_NONE;
                data->animationFlags |= TOWNSPERSON_HOLD_ANIMATION;
                self->headTurnData.headTurn = 0;
                self->headPitchData.headPitch = 0;
            }
            return;
        case 1:
            if ((self->step == 0) && (scene->cueTime == 10)) {
                data->headFollows = 1;
                data->headTurnSpeed = 16;
                data->lookHeading = 0;
                data->lookY = -128;
                self->step = 1;
            }
            if (scene->cue == 1) {
                ENTITY_START_STATE(self, 2);
                return;
            }
            break;
        case 2:
            if ((self->step == 0) && IsGameFlagSet(0x593) != 0) {
                self->animation = 3;
                self->previousAnimation = ANIMATION_NONE;
                data->animationFlags &= ~TOWNSPERSON_HOLD_ANIMATION;
                ClearGameFlag(0x593);
            }
            if (scene->cue == 2) {
                ENTITY_START_STATE(self, 3);
                return;
            }
            break;
        case 3:
            if ((self->step == 0) && (scene->cueTime == 20)) {
                data->headTurnSpeed = 32;
                data->lookHeading = 3664;
                data->lookY = -640;
                self->step = 1;
            }
            if (scene->cue == 3) {
                ENTITY_START_STATE(self, 4);
                return;
            }
            break;
        case 4:
            if ((self->step == 0) && IsGameFlagSet(0x593) != 0) {
                self->animation = 3;
                self->previousAnimation = ANIMATION_NONE;
                data->animationFlags &= ~TOWNSPERSON_HOLD_ANIMATION;
                ClearGameFlag(0x593);
            }
            if (scene->cue == 4) {
                ENTITY_START_STATE(self, 5);
                return;
            }
            break;
        case 5:
            switch (self->step) {
                case 0:
                    data->headTurnSpeed = 64;
                    data->lookHeading = 3392;
                    data->lookY = -640;
                    self->step = 1;
                case 1:
                    if (scene->cueTime == 20) {
                        self->step = 2;
                    }
                    break;
                case 2:
                    break;
                default:
                    return;
            }
            TurnEntityToward((EntityBody *)self, 3584, 64);
            if (IsGameFlagSet(0x593) != 0) {
                self->animation = 3;
                self->previousAnimation = ANIMATION_NONE;
                data->animationFlags &= ~TOWNSPERSON_HOLD_ANIMATION;
                ClearGameFlag(0x593);
            }
            return;
    }
}

/* 0x800E9740 */
void Townsperson_YosyonkeVariant1_Init(Actor *self)
{
    TownspersonWandererData *data;
    Player *player;
    EntityStats *stats;
    uint16_t entityFloorHeight;
    PartPosition *sightStart;
    int life;
    data = TOWNSPERSON_WANDERER_DATA(self);
    self->flags |= ENTITY_VISIBLE;
    if (AttachEntityModelVariant(self, &self->variant) == 0) {
        RemoveActor(self);
        return;
    }
    self->rotation.pitch = 0;
    self->rotation.roll = 0;
    ACTOR_DATA(self)->velocity.xy = 0;
    ACTOR_DATA(self)->velocity.tail.zAndTypeWork = 0;
    *(uint32_t *)&self->acceleration = 0;
    *(uint32_t *)&self->acceleration.z = 0;
    ResetScale(self);
    self->animation = 1;
    self->previousAnimation = ANIMATION_NONE;
    self->engineFlags |= ENGINE_ALWAYS_IN_VIEW;
    stats = EntityStatsOf(self->type);
    life = stats->life;
    self->maxLife = (uint16_t)life;
    self->life = (uint16_t)(life << 4);
    self->collisionShape = &g_townspersonYosyonkeCollisionShape;
    self->extraCollisionShapes = g_townspersonYosyonkeExtraCollisionShapes;
    self->extraCollisionShapeCount = 1;
    self->airborne = 0;
    self->onEntity = 0;
    self->entityCollision = 0;
    self->touchedEntity = 0;
    ZeroWordRange(data, &self->data.words[7]);
    data->hit.x = self->position.components.x.parts.units;
    data->hit.z = self->position.components.z.parts.units;
    data->hit.flags = 0;
    data->targetX = self->position.components.x.parts.units;
    data->targetZ = self->position.components.z.parts.units;
    player = &g_player;
    data->playerX = player->position.components.x.parts.units;
    data->playerZ = player->position.components.z.parts.units;
    data->wallCooldown = 0;
    self->headPitchData.headPitch = 0;
    self->headTurnData.headTurn = 0;
    if (g_dialogueEvent.active == 0) {
        ENTITY_START_STATE(self, 1);
    } else {
        ENTITY_START_STATE(self, 0x401);
    }
    entityFloorHeight = GetEntityFloorHeight(self);
    self->position.components.y.parts.units = entityFloorHeight;
    sightStart = GetModelPartPosition(self, 0);
    sightStart->y -= 256;
    StartSightCheckToPlayer(self, 2, sightStart, 0x400040, &data->sight, 8);
}

/* 0x800EA398 */
void Townsperson_KitoCutsceneWalkVariant12(Actor *self, EventScene *scene)
{
    TownspersonTurnerData *data = TOWNSPERSON_TURNER_DATA(self);
    switch (self->state) {
        case 0:
            if (AttachEntityModelVariant(self, &self->variant) == 0) {
                RemoveActor(self);
                return;
            }
            self->collisionShape = &g_townspersonKitoWalkCollisionShape;
            ZeroWordRange(&self->data, &self->data.words[7]);
            ENTITY_START_STATE(self, 1);
            self->animation = 2;
            self->previousAnimation = ANIMATION_NONE;
            data->animationFlags &= ~TOWNSPERSON_HOLD_ANIMATION;
            self->velocity.z = -256;
            AppoAndDah_ResetFace(self);
            return;
        case 1:
            if (self->phase == 0) {
                MoveEntityLocal((EntityBody *)self, 0, 0, self->velocity.z);
                if (scene->cueTime == 60) {
                    self->animation = 0;
                    data->animationFlags |= TOWNSPERSON_HOLD_ANIMATION;
                    self->phase = 1;
                }
            }
            if (scene->cue == 1) {
                ENTITY_START_STATE(self, 2);
            }
            return;
        case 2:
            switch (self->phase) {
                case 0:
                    FIObjectPlaced(self); /* frame interpolation */
                    self->position.components.x.parts.units = 1472;
                    self->position.components.y.parts.units = -640;
                    self->position.components.z.parts.units = 191;
                    self->rotation.heading = 3024;
                    self->phase = 1;
                case 1:
                    if (IsGameFlagSet(0x593) != 0) {
                        self->animation = 3;
                        self->previousAnimation = ANIMATION_NONE;
                        data->animationFlags &= ~TOWNSPERSON_HOLD_ANIMATION;
                        ClearGameFlag(0x593);
                    }
                    break;
            }
            if (scene->cue == 2) {
                ENTITY_START_STATE(self, 3);
            }
            return;
        case 3:
            switch (self->phase) {
                case 0:
                    self->velocity.z = -256;
                    self->animation = 2;
                    data->animationFlags &= ~TOWNSPERSON_HOLD_ANIMATION;
                    self->phase = 1;
                case 1:
                    TurnEntityToward((EntityBody *)self, 1232, 256);
                    MovePositionAtHeading(&self->position.coordinates, 1232, 0, 0, self->velocity.z);
                    break;
            }
            if (scene->cue == 3) {
                ENTITY_START_STATE(self, 4);
            }
            return;
        case 4:
            break;
    }
}

/* 0x800E84C4 */
void UpdateTownsperson_NinoHangar(Actor *self)
{
    uint16_t entityFloorHeight;
    ShortVector hitCenter;
    TownspersonData *data = TOWNSPERSON_DATA(self);
    self->previousAnimation = self->animation;
    self->previousPosition = self->position.coordinates;
    SAVE_PREVIOUS_FACING(self);
    self->wasAirborne = self->airborne;
    self->wasOnEntity = self->onEntity;
    g_townspersonNinoHangarStates[self->state](self);
    data->contact = 0;
    entityFloorHeight = GetEntityFloorHeight(self);
    self->position.components.y.parts.units = entityFloorHeight;
    AnimateTownsperson(self);
    data->hit.flags = 0;
    data->hit.x = self->previousPosition.x.parts.units;
    data->hit.z = self->previousPosition.z.parts.units;
    hitCenter.x = self->position.components.x.parts.units;
    hitCenter.y = self->position.components.y.parts.units - 96;
    hitCenter.z = self->position.components.z.parts.units;
    AddHitSphere(&hitCenter.x, &data->hit, (uint32_t)self->index << 24 | 0x400010, HIT_NO_DANGER_WARNING);
    AddShadow((EntityBody *)self, 48, 352, 0);
    if ((data->behavior & TOWNSPERSON_CHECK_COLLISION) != 0) {
        QueueCollisionProbe(self, 0, -1, 0);
        self->entityCollision = 0;
        return;
    }
    self->touchedEntity = 0;
    self->entityCollision = 0;
}

/* 0x800E903C */
void Townsperson_ChooseInitialState(Actor *self)
{
    if (((signed char)self->spawn.settings.spawnSetting2 & 0x80) == 0) {
        self->step = 0;
        ENTITY_RESET_PHASE(self);
        return;
    }
    self->step = 1;
    ENTITY_RESET_PHASE(self);
}

/* 0x800E92A4 */
void Townsperson_TiltTowardTargetHeight(Actor *self, TownspersonData *data, short *target)
{
    PartPosition *headPosition;
    int heightDifference;
    int tilt;
    headPosition = GetModelPartPosition(self, 1);
    tilt = 0;
    heightDifference = (int)headPosition->y - (int)target[1];
    if (heightDifference > 64) {
        tilt = -192;
    }
    if (heightDifference < -64) {
        tilt = 192;
    }
    data->headTiltData.tilt.goalTilt = (char)(tilt >> 4);
}

/* 0x800E8C74 */
void Townsperson_KimotomaE_AnimateByCueTime(Actor *self, EventScene *scene)
{
    switch (scene->cueTime) {
        case 60:
            self->animation = 1;
            break;
        case 120:
            self->animation = 2;
            break;
        case 220:
            self->animation = 3;
            break;
        case 250:
            self->animation = 4;
    }
    if (scene->cue == 1) {
        self->step = 1;
        ENTITY_RESET_PHASE(self);
    }
}

/* 0x800E8CE8 */
void Townsperson_KimotomaE_HideAndWaitForCue(Actor *self, EventScene *scene)
{
    self->flags &= ~ENTITY_VISIBLE;
    if (scene->cue == 5) {
        self->step = 2;
        ENTITY_RESET_PHASE(self);
    }
}

/* 0x800E7E3C */
void UpdateTownsperson(Actor *self)
{
    HitRecord *hitResult;
    int collisionChecks;
    int entityFloorHeight;
    uint32_t collision;
    ShortVector sphereCenter;
    TownspersonData *data = TOWNSPERSON_DATA(self);
    self->previousAnimation = self->animation;
    self->previousPosition = self->position.coordinates;
    SAVE_PREVIOUS_FACING(self);
    self->wasAirborne = self->airborne;
    self->wasOnEntity = self->onEntity;
    collisionChecks = self->entityCollision;
    if (((collisionChecks & COLLISION_WALL) != 0) || (self->touchedEntity != 0)) {
        data->contact |= 0x21;
    }
    g_townspersonStates[self->state](self);
    if ((self->flags & ENTITY_ACTIVE) != 0) {
        data->contact = 0;
        collision = TestEntityMapCollision((EntityBody *)self);
        if ((collision & COLLISION_OFF_MAP) != 0) {
            data->contact |= TOWNSPERSON_CONTACT_OFF_MAP;
        }
        if ((int)collision < 0) {
            collisionChecks = MoveEntityWithMapCollision((EntityBody *)self);
            self->mapCollision = collisionChecks;
            if (collisionChecks < 0) {
                self->position.coordinates = self->previousPosition;
            }
            if ((collisionChecks & COLLISION_WALL) != 0) {
                data->contact |= TOWNSPERSON_CONTACT_WALL;
            }
        }
        entityFloorHeight = GetEntityFloorHeight((EntityBody *)self);
        self->position.components.y.parts.units = entityFloorHeight;
        AS_ORIGINAL_STACK_WRITER(WRITER_TOWNSPERSON_ANIMATION, AnimateTownsperson(self)); /* original stack */
        hitResult = &data->hit;
        data->hit.flags = 0;
        data->hit.x = self->previousPosition.x.parts.units;
        data->hit.z = self->previousPosition.z.parts.units;
        sphereCenter.x = self->position.components.x.parts.units;
        sphereCenter.y = self->position.components.y.parts.units - g_pokteTownspersonMotions[self->variant].height;
        sphereCenter.z = self->position.components.z.parts.units;
        AddHitSphere(&sphereCenter.x, hitResult, (uint32_t)self->index << 24 | 0x400010, HIT_NO_DANGER_WARNING);
        WriteOriginalStackForShadowFloor(self, 0x1F800368, 0, ORIGINAL_FRAME_POINTER); /* original stack */
        AddShadow((EntityBody *)self, 48, 352, 0);
        collisionChecks = data->behavior;
        if ((collisionChecks & TOWNSPERSON_CHECK_COLLISION) != 0) {
            QueueCollisionProbe(self, 0, -1, 0);
        } else {
            self->touchedEntity = 0;
        }
        if ((collisionChecks & TOWNSPERSON_SOLID_BODY) != 0) {
            QueueCollisionBody(self);
            return;
        }
        self->entityCollision = 0;
    }
}

/* 0x800E808C */
void Townsperson_Init(Actor *self)
{
    int liveActors;
    Actor *actor;
    TownspersonData *data = TOWNSPERSON_DATA(self);
    ENTITY_START_STATE(self, 1);
    if (AttachEntityModelVariant(self, &self->variant) == 0) {
        ORIGINAL_STACK_PAIR(0x1F800368, OriginalActorAddress(self), OriginalActorAddress(self) + 0x14C); /* original stack */
        RemoveActor(self);
        return;
    }
    self->previousAnimation = ANIMATION_NONE;
    self->animation = 0;
    ACTOR_DATA(self)->velocity.xy = 0;
    ACTOR_DATA(self)->velocity.tail.zAndTypeWork = 0;
    self->airborne = 0;
    self->onEntity = 0;
    self->entityCollision = 0;
    self->touchedEntity = 0;
    self->collisionShape = &g_townspersonCollisionShape;
    if ((signed char)self->spawn.settings.spawnSetting4 != -1) {
        if ((self->spawn.settings.spawnSetting2 & 8) == 0) {
            self->extraCollisionShapes = &g_townspersonSmallExtraShape;
        } else {
            self->extraCollisionShapes = &g_townspersonLargeExtraShape;
        }
        self->extraCollisionShapeCount = 1;
    } else {
        self->extraCollisionShapes = 0;
        self->extraCollisionShapeCount = 0;
    }
    ZeroWordRange(&self->data, &self->data.words[7]);
    if ((signed char)self->spawn.settings.spawnSetting != (signed char)self->spawn.settings.spawnSetting3) {
        actor = g_actors;
        for (liveActors = g_actorLiveMask; liveActors != 0; liveActors = (int32_t)((uint32_t)liveActors << 1)) {
            if (liveActors < 0 && actor->type == 0 &&
                (signed char)actor->spawn.settings.spawnSetting == (signed char)self->spawn.settings.spawnSetting3) {
                data->lookTarget = actor->index;
                break;
            }
            actor++;
        }
    }
    /* This model starts with two transparent parts. */
    if (self->variant == 0x32) {
        SetModelPartTransparency(self, 5, 1, 0);
        SetModelPartTransparency(self, 8, 1, 0);
    }
    ENTITY_START_STATE(self, 1);
    Townsperson_ChooseInitialState(self);
}

/* 0x800E84AC */
void SetRouteTarget(Actor *self)
{
    WalkRoutePoint *routePoint;
    TownspersonData *data = TOWNSPERSON_DATA(self);
    data->behavior = TOWNSPERSON_CHECK_COLLISION | TOWNSPERSON_SOLID_BODY;
    routePoint = g_stageWalkRoutes[(signed char)self->spawn.settings.spawnSetting] + (signed char)data->routePoint;
    data->lookX = routePoint->x;
    data->lookZ = routePoint->z;
    PickRandomRouteTurn(self);
    ENTITY_START_PHASE(self, 1);
    WalkToRouteTarget(self);
}

/* 0x800E9140 */
void Townsperson_WaitAfterBump(Actor *self)
{
    EntityBody *partner;
    uint32_t distance;
    TownspersonData *data = TOWNSPERSON_DATA(self);
    partner = data->partner;
    if (self->phase == 0) {
        self->animation = 0;
        if (((signed char)partner->airborne != 0) || (partner->index == 0)) {
            if ((self->spawn.settings.spawnSetting2 & 0x20) == 0) {
                data->lookMode = 1;
            } else {
                data->lookMode = 2;
            }
        }
        data->behavior = 6;
        data->timer = 30;
        ENTITY_START_PHASE(self, 1);
    }
    if (self->touchedEntity != 0) {
        if (IsTouchedEntityPlayer(self) != 0) {
            data->partner = self->touchedEntity;
            ENTITY_RESET_PHASE(self);
        }
    }
    if (data->timer != 0) {
        data->timer--;
    }
    if (data->timer == 0) {
        distance = GetEntityDistance((EntityBody *)self, partner);
        if (384 < distance) {
            data->lookHoldTimer = 0;
            Townsperson_ChooseInitialState(self);
        }
    }
}

/* 0x800E8DEC */
void Townsperson_RemoveIfFlagSet(Actor *self)
{
    if (IsGameFlagSet(0x5a0) != 0) {
        RemoveActor(self);
    }
}

/* 0x800E80DC */
void Townsperson_FixedMessageNpc_HoldConversation(Actor *self, TownspersonTalkerData *data)
{
    switch (self->phase) {
        case 0:
            data->talking |= TOWNSPERSON_TALKING;
            self->spawn.settings.spawnSetting = 0;
            g_dialogueEvent.npcAnimation = -1;
            ENTITY_START_PHASE(self, 1);
        case 1:
            if (IsGameFlagSet(FLAG_SAVE_MENU_REQUESTED) != 0) {
                RunTownspersonSaveMenu(self, data);
            } else {
                if (IsGameFlagSet(FLAG_TOWNSPERSON_MESSAGE_REQUESTED) != 0) {
                    ResetMessageBox(1, 1);
                    OpenMessageBox(1, DIALOGUE_TEXT_TABLE, (uint16_t)self->spawn.settings.spawnSetting3);
                    ClearGameFlag(FLAG_TOWNSPERSON_MESSAGE_REQUESTED);
                }
            }
            if (g_dialogueEvent.npcAnimation != 0xff) {
                self->spawn.settings.spawnSetting = g_dialogueEvent.npcAnimation;
                g_dialogueEvent.npcAnimation = -1;
            } else {
                if ((signed char)self->animationStatus == -1) {
                    self->spawn.settings.spawnSetting = 4;
                }
            }
            if (g_dialogueEvent.active == 0) {
                self->spawn.settings.spawnSetting = 5;
                ENTITY_START_PHASE(self, 2);
            }
            break;
        case 2:
            if (((signed char)self->animationStatus & ANIMATION_FINISHED) == 0) {
                return;
            }
            data->talking &= ~TOWNSPERSON_TALKING;
            self->step = 0;
            self->spawn.settings.spawnSetting = 0;
            ENTITY_RESET_PHASE(self);
            break;
    }
}

/* 0x800E84E8 */
void Townsperson_TalkingNpc_HoldConversation(Actor *self, TownspersonTalkerData *data)
{
    switch (self->phase) {
        case 0:
            data->talking |= TOWNSPERSON_TALKING;
            self->spawn.settings.spawnSetting = 0;
            g_dialogueEvent.npcAnimation = -1;
            ENTITY_START_PHASE(self, 1);
        case 1:
            if (IsGameFlagSet(FLAG_SAVE_MENU_REQUESTED) != 0) {
                RunTownspersonSaveMenu(self, data);
            } else {
                if (IsGameFlagSet(FLAG_TOWNSPERSON_MESSAGE_REQUESTED) != 0) {
                    ResetMessageBox(1, 1);
                    OpenMessageBox(1, g_townspersonCueMessages, MESSAGE_TOWNSPERSON_CUE_START);
                    ClearGameFlag(FLAG_TOWNSPERSON_MESSAGE_REQUESTED);
                }
            }
            if (g_dialogueEvent.npcAnimation != 0xff) {
                self->spawn.settings.spawnSetting = g_dialogueEvent.npcAnimation;
                g_dialogueEvent.npcAnimation = -1;
            } else {
                if ((signed char)self->animationStatus == -1) {
                    self->spawn.settings.spawnSetting = 4;
                }
            }
            if (g_dialogueEvent.active == 0) {
                self->spawn.settings.spawnSetting = 5;
                ENTITY_START_PHASE(self, 2);
            }
            break;
        case 2:
            if (((signed char)self->animationStatus & ANIMATION_FINISHED) == 0) {
                return;
            }
            data->talking &= ~TOWNSPERSON_TALKING;
            self->step = 0;
            self->spawn.settings.spawnSetting = 0;
            ENTITY_RESET_PHASE(self);
            break;
    }
}

void Townsperson_FlutterA_TalkingNpc_HoldConversation(Actor *self, TownspersonTalkerData *data)
{
    switch (self->phase) {
        case 0:
            data->talking |= TOWNSPERSON_TALKING;
            self->spawn.settings.spawnSetting = 0;
            g_dialogueEvent.npcAnimation = -1;
            ENTITY_START_PHASE(self, 1);
        case 1:
            if (IsGameFlagSet(FLAG_SAVE_MENU_REQUESTED) != 0) {
                RunTownspersonSaveMenu_FlutterA(self, data);
            } else {
                if (IsGameFlagSet(FLAG_TOWNSPERSON_MESSAGE_REQUESTED) != 0) {
                    ResetMessageBox(1, 1);
                    OpenMessageBox(1, g_townspersonCueMessages, MESSAGE_TOWNSPERSON_CUE_START);
                    ClearGameFlag(FLAG_TOWNSPERSON_MESSAGE_REQUESTED);
                }
            }
            if (g_dialogueEvent.npcAnimation != 0xff) {
                self->spawn.settings.spawnSetting = g_dialogueEvent.npcAnimation;
                g_dialogueEvent.npcAnimation = -1;
            } else {
                if ((signed char)self->animationStatus == -1) {
                    self->spawn.settings.spawnSetting = 4;
                }
            }
            if (g_dialogueEvent.active == 0) {
                self->spawn.settings.spawnSetting = 5;
                ENTITY_START_PHASE(self, 2);
            }
            break;
        case 2:
            if (((signed char)self->animationStatus & ANIMATION_FINISHED) == 0) {
                return;
            }
            data->talking &= ~TOWNSPERSON_TALKING;
            self->step = 0;
            self->spawn.settings.spawnSetting = 0;
            ENTITY_RESET_PHASE(self);
            break;
    }
}

/* 0x800E801C */
void Townsperson_FixedMessageNpc_RunStep(Actor *self, void *data)
{
    g_fixedMessageNpcSteps[self->step](self, data);
}

/* 0x800E8058 */
void Townsperson_TalkWhenExamined(Actor *self, TownspersonTalkerData *data)
{
    unsigned int dialogueMode;
    if ((data->talking & TOWNSPERSON_TALKING) == 0) {
        if ((IsPlayerExaminingEntity(self) != 0) && (g_dialogueEvent.active == 0)) {
            if (self->spawn.settings.spawnSetting2 & 0x40)
                dialogueMode = 0x12;
            else
                dialogueMode = 2;
            BeginDialogueWithEntity((EntityBody *)self, dialogueMode, 0, self->spawn.settings.spawnSetting4);
            self->step = 1;
            ENTITY_RESET_PHASE(self);
        }
    }
}

/* 0x800E8C0C */
void Townsperson_TurnHeadTowardPoint(Actor *self, TownspersonData *data, short *point)
{
    int turn;
    int heading;
    heading =
        ratan2(self->position.components.x.parts.units - point[0], self->position.components.z.parts.units - point[2]);
    turn = ShortestAngleDelta12(self->rotation.heading, heading);
    if (turn > 768) {
        turn = 768;
    }
    if (turn < -768) {
        turn = -768;
    }
    data->headTiltData.tilt.goalTurn = turn >> 4;
}

/* 0x800E8920 */
void Townsperson_NinoHangar_TalkToPlayer(Actor *self)
{
    short playerPosition[4];
    TownspersonData *data = TOWNSPERSON_DATA(self);
    switch (self->phase) {
        case 0:
            data->behavior = 7;
            self->animation = 0;
            g_dialogueEvent.npcAnimation = 0xff;
            if ((self->spawn.settings.spawnSetting2 & 0x20) == 0) {
                data->lookMode = 1;
            } else {
                data->lookMode = 2;
            }
            data->headTiltData.tilt.goalTilt = 0;
            ENTITY_START_PHASE(self, 1);
        case 1:
            if (g_dialogueEvent.npcAnimation < 0x3f) {
                self->animation = g_dialogueEvent.npcAnimation;
                g_dialogueEvent.npcAnimation = 0xff;
            } else {
                if ((signed char)self->animationStatus == -1) {
                    self->animation = 4;
                }
            }
            GetEntityPositionSnapped(0, playerPosition);
            Townsperson_TurnHeadTowardPoint(self, data, playerPosition);
            if (g_dialogueEvent.active == 0) {
                self->animation = 5;
                ENTITY_START_PHASE(self, 2);
            }
            break;
        case 2:
            if (((signed char)self->animationStatus & ANIMATION_FINISHED) == 0) {
                return;
            }
            data->lookHoldTimer = 60;
            self->step = 3;
            ENTITY_RESET_PHASE(self);
            break;
    }
}

/* 0x800EA770 */
void Townsperson_JunkShopScene_Roll(Actor *self, EventScene *scene)
{
    uint32_t heading;
    EntityPosition walkTarget = {0}; /* original stack */
    TownspersonHeadLookData *data = TOWNSPERSON_HEAD_LOOK_DATA(self);
    switch (self->state) {
        case 0:
            if (AttachEntityModelVariant(self, &self->variant) == 0) {
                RemoveActor(self);
            } else {
                self->collisionShape = &g_townspersonYosyonkeShopsCollisionShape;
                ZeroWordRange(&self->data, &self->data.words[7]);
                ENTITY_START_STATE(self, 1);
                self->animation = 0;
                self->previousAnimation = ANIMATION_NONE;
                data->animationFlags &= ~TOWNSPERSON_HOLD_ANIMATION;
                self->headTurnData.headTurn = 0;
                self->headPitchData.headPitch = 0;
            }
            return;
        case 1:
            if (scene->cue == 1) {
                ENTITY_START_STATE(self, 2);
                return;
            }
            break;
        case 2:
            if (scene->cue == 2) {
                ENTITY_START_STATE(self, 3);
                return;
            }
            break;
        case 3:
            switch (self->phase) {
                case 0:
                    if (scene->cueTime == 30) {
                        data->headTurnSpeed = 64;
                        data->headFollows = 1;
                        data->lookHeading = 3488;
                        self->phase = 1;
                    }
                    break;
                case 1:
                    if (scene->cueTime == 40) {
                        self->phase = 2;
                    }
                    break;
                case 2:
                    if (TurnEntityToward((EntityBody *)self, 256, 64) == 0) {
                        self->phase = 3;
                    }
                    break;
            }
            if (scene->cue == 3) {
                ENTITY_START_STATE(self, 4);
                return;
            }
            break;
        case 4:
            if (scene->cue == 4) {
                ENTITY_START_STATE(self, 5);
                return;
            }
            break;
        case 5:
            walkTarget.x.parts.units = 80;
            walkTarget.y.parts.units = -16;
            walkTarget.z.parts.units = -256;
            heading = GetHeadingTo(&walkTarget, &self->position.coordinates);
            switch (self->phase) {
                case 0:
                    if (scene->cueTime == 40) {
                        self->phase = 1;
                    }
                    break;
                case 1:
                    TurnEntityToward((EntityBody *)self, heading, 64);
                    if (scene->cueTime == 45) {
                        data->headTurnSpeed = 32;
                        data->lookHeading = ANGLE_90;
                        self->animation = 1;
                        self->phase = 2;
                    }
                    break;
                case 2:
                    TurnEntityToward((EntityBody *)self, heading, 64);
                    MovePositionAtHeading(&self->position.coordinates, heading, 0, 0, -64);
                    if (scene->cueTime == 100) {
                        self->phase = 3;
                    }
                    break;
                case 3:
                    TurnEntityToward((EntityBody *)self, 1024, 32);
                    MovePositionAtHeading(&self->position.coordinates, heading, 0, 0, -64);
                    if (scene->cueTime == 110) {
                        self->animation = 0;
                        self->phase = 4;
                    }
                    break;
                case 4:
                    break;
            }
            if (scene->cue == 5) {
                ENTITY_START_STATE(self, 6);
                return;
            }
            break;
        case 6:
            if (scene->cue == 6) {
                ENTITY_START_STATE(self, 7);
                return;
            }
            break;
        case 7:
            if ((self->phase == 0) && (scene->phase == 4)) {
                data->headTurnSpeed = 64;
                data->lookHeading = 1280;
                self->phase = 1;
            }
            if (scene->cue == 7) {
                ENTITY_START_STATE(self, 8);
                return;
            }
            break;
        case 8:
            walkTarget.x.parts.units = 576;
            walkTarget.y.parts.units = -16;
            walkTarget.z.parts.units = -256;
            heading = GetHeadingTo(&walkTarget, &self->position.coordinates);
            switch (self->phase) {
                case 0:
                    data->headTurnSpeed = 128;
                    data->lookHeading = 3840;
                    self->phase = 1;
                case 1:
                    if (scene->cueTime == 2) {
                        self->phase = 2;
                        return;
                    }
                    break;
                case 2:
                    TurnEntityToward((EntityBody *)self, heading, 256);
                    if (scene->cueTime == 8) {
                        data->headTurnSpeed = 128;
                        data->lookHeading = ANGLE_270;
                        data->animationFrame = 6;
                        self->animation = 2;
                        self->phase = 3;
                        return;
                    }
                    break;
                case 3:
                    TurnEntityToward((EntityBody *)self, heading, 128);
                    MovePositionAtHeading(&self->position.coordinates, heading, 0, 0, -384);
                    if (scene->cueTime == 50) {
                        self->phase = 4;
                    }
                    break;
                case 4:
                    break;
            }
    }
}

/* 0x800EA04C */
void Townsperson_YosyonkeVariant1_FallToFloor(Actor *self)
{
    TownspersonWandererData *data = TOWNSPERSON_WANDERER_DATA(self);
    switch (self->phase) {
        case 0:
            data->behavior = 0x4d;
            self->phase = 1;
            self->acceleration.y = 64;
            ResetScale(self);
        case 1:
            if (Tarble_FallAndBounce(self, (int)self->rotation.heading) != 0) {
                self->airborne = 0;
                self->velocity.y = 0;
                self->step = 1;
                ENTITY_RESET_PHASE(self);
            }
    }
}

/* 0x800EA0D4 */
void Townsperson_WalkToPlayerPosition(Actor *self)
{
    int angleDelta;
    EntityPosition playerPosition;
    uint32_t heading;
    TownspersonWandererData *data = TOWNSPERSON_WANDERER_DATA(self);
    switch (self->phase) {
        case 0:
            data->behavior = 0x20;
            self->animation = 1;
            self->velocity.z = -128;
            playerPosition = g_player.position.coordinates;
            heading = GetHeadingTo(&playerPosition, &self->position.coordinates);
            angleDelta = (self->rotation.heading & ANGLE_MASK) - (heading & ANGLE_MASK);
            if (ANGLE_360 < angleDelta + 2048U) {
                angleDelta = (-angleDelta ^ 0xfffU) + 1;
            }
            if (angleDelta > 0) {
                data->turnData.turnStep = 32;
            } else {
                data->turnData.turnStep = -32;
            }
        case 1:
            if (data->wallCooldown == 0) {
                self->step = 3;
                ENTITY_RESET_PHASE(self);
            }
            self->rotation.heading += data->turnData.turnStep;
            MovePositionAtHeading(&self->position.coordinates, (int)self->rotation.heading, 0, 0,
                                  (int)self->velocity.z);
    }
}

/* 0x800E9B2C */
void Townsperson_WalkToTargetPoint(Actor *self)
{
    uint32_t heading;
    int distanceToPlayer;
    int distanceToTarget;
    EntityPosition target;
    TownspersonWandererData *data = TOWNSPERSON_WANDERER_DATA(self);
    READ_ORIGINAL_STACK_FRACTIONS(target, 0x1F800368); /* original stack */
    switch (self->phase) {
        case 0:
            data->behavior = 0;
            self->animation = 1;
            ENTITY_START_PHASE(self, 1);
            self->velocity.z = -128;
        case 1:
            target.x.parts.units = data->targetX;
            target.z.parts.units = data->targetZ;
            heading = GetHeadingTo(&target, &self->position.coordinates);
            TurnEntityToward((EntityBody *)self, heading, 64);
            MovePositionAtHeading(&self->position.coordinates, (int)self->rotation.heading, 0, 0,
                                  (int)self->velocity.z);
            break;
    }
    distanceToPlayer = GetDistanceXZ(&g_player.position.coordinates, &self->position.coordinates);
    if (distanceToPlayer < 256) {
        self->step = 0;
        ENTITY_RESET_PHASE(self);
        return;
    }
    distanceToTarget = GetDistanceXZ(&target, &self->position.coordinates);
    if (distanceToTarget < 128) {
        self->step = 3;
        ENTITY_RESET_PHASE(self);
        return;
    }
    if ((data->wallHits & (TOWNSPERSON_CONTACT_WALL_X | TOWNSPERSON_CONTACT_WALL_Z)) != 0) {
        if ((data->sight & SIGHT_CHECK_BLOCKED) != 0) {
            self->step = 3;
            ENTITY_RESET_PHASE(self);
        }
    } else if (1024 < distanceToPlayer) {
        self->step = 2;
        ENTITY_RESET_PHASE(self);
    }
}

/* 0x800E9C70 */
void Townsperson_RunToTargetPoint(Actor *self)
{
    EntityPosition target;
    int speed;
    uint32_t heading;
    TownspersonWandererData *data = TOWNSPERSON_WANDERER_DATA(self);
    READ_ORIGINAL_STACK_FRACTIONS(target, 0x1F800368); /* original stack */
    switch (self->phase) {
        case 0:
            data->behavior = 0;
            self->animation = 2;
            self->velocity.z = -384;
        case 1:
            speed = g_playerVelocityZ != 0 ? 48 : 96;
            target.x.parts.units = data->targetX;
            target.z.parts.units = data->targetZ;
            heading = GetHeadingTo(&target, &self->position.coordinates);
            TurnEntityToward((EntityBody *)self, heading, speed);
            MovePositionAtHeading(&self->position.coordinates, (int)self->rotation.heading, 0, 0,
                                  (int)self->velocity.z);
            break;
    }
    if (GetDistanceXZ(&g_player.position.coordinates, &self->position.coordinates) < 256) {
        self->step = 0;
        ENTITY_RESET_PHASE(self);
        return;
    }
    if (GetDistanceXZ(&target, &self->position.coordinates) < 128) {
        self->step = 1;
        ENTITY_RESET_PHASE(self);
        return;
    }
    if ((data->wallHits & (TOWNSPERSON_CONTACT_WALL_X | TOWNSPERSON_CONTACT_WALL_Z)) != 0 &&
        (data->sight & SIGHT_CHECK_BLOCKED) != 0) {
        self->step = 3;
        ENTITY_RESET_PHASE(self);
    }
}

/* 0x800EA444 */
uint32_t Townsperson_StoreWallHits(Actor *self)
{
    uint32_t collision;
    TownspersonWandererData *data = TOWNSPERSON_WANDERER_DATA(self);
    collision = self->entityCollision;
    if (collision != 0) {
        if ((collision & ENTITY_CONTACT_Z) != 0) {
            data->wallHits |= TOWNSPERSON_CONTACT_WALL_X;
        }
        if ((collision & ENTITY_CONTACT_X) != 0) {
            data->wallHits |= TOWNSPERSON_CONTACT_WALL_Z;
        }
        if ((collision & (COLLISION_FLOOR | COLLISION_CEILING)) != 0) {
            data->wallHits |= 4;
        }
        if ((data->wallHits & (TOWNSPERSON_CONTACT_WALL_X | TOWNSPERSON_CONTACT_WALL_Z)) != 0) {
            data->sight |= SIGHT_CHECK_BLOCKED;
            if (data->wallCooldown == 0) {
                data->wallCooldown = 64;
                return 1;
            }
        }
    }
    data->wallCooldown--;
    return 0;
}

/* 0x800E98F0 */
void Townsperson_YosyonkeVariant1_RunFollowerSteps(Actor *self)
{
    PartPosition *modelPartPosition;
    TownspersonWandererData *data = TOWNSPERSON_WANDERER_DATA(self);
    if ((Townsperson_StoreWallHits(self) != 0) && ((data->behavior & 8) == 0)) {
        self->step = 6;
        ENTITY_RESET_PHASE(self);
    }
    self->previousAnimation = self->animation;
    self->previousPosition = self->position.coordinates;
    SAVE_PREVIOUS_FACING(self);
    self->wasAirborne = self->airborne;
    self->wasOnEntity = self->onEntity;
    self->tint = ENTITY_TINT_NORMAL;
    g_townspersonYosyonkeVariant1Steps[self->step](self);
    if (Townsperson_Wanderer_MoveWithCollision(self) != 0) {
        self->airborne = 1;
        if ((data->behavior & 8) == 0) {
            self->step = 5;
            ENTITY_RESET_PHASE(self);
        }
    }
    if ((data->behavior & 4) == 0) {
        if ((IsPlayerExaminingEntity(self) != 0) && (g_dialogueEvent.active == 0)) {
            BeginDialogueWithEntity((EntityBody *)self, 0, 0, (signed char)self->spawn.settings.spawnSetting4);
            self->step = 4;
            ENTITY_RESET_PHASE(self);
        }
    }
    if ((data->sight & SIGHT_CHECK_DONE) != 0) {
        if ((data->sight & SIGHT_CHECK_BLOCKED) == 0) {
            data->targetX = data->playerX;
            data->targetZ = data->playerZ;
        }
        data->playerX = g_player.position.coordinates.x.parts.units;
        data->playerZ = g_player.position.coordinates.z.parts.units;
        modelPartPosition = GetModelPartPosition(self, 0);
        modelPartPosition->y -= 64;
        StartSightCheckToPlayer(self, 2, modelPartPosition, 0x400040, &data->sight, 8);
    }
}

/* 0x800E8C40 */
void Townsperson_Pokte_WaitAfterBump(Actor *self)
{
    EntityBody *other;
    uint32_t distanceToOther;
    TownspersonData *data = TOWNSPERSON_DATA(self);

    other = data->partner;
    if (self->phase == 0) {
        self->animation = 0;
        if (((signed char)other->airborne != 0) || (other->index == 0)) {
            if ((self->spawn.settings.spawnSetting2 & 0x20) == 0) {
                data->lookMode = 1;
            } else {
                data->lookMode = 2;
            }
        }
        data->behavior = 6;
        data->timer = 30;
        ENTITY_START_PHASE(self, 1);
    }
    if (self->touchedEntity != 0) {
        if (IsTouchedEntityPlayer(self) != 0) {
            data->partner = self->touchedEntity;
            ENTITY_RESET_PHASE(self);
        }
    }
    if (data->timer != 0) {
        data->timer--;
    }
    if (data->timer == 0) {
        distanceToOther = GetEntityDistance((EntityBody *)self, other);
        if (384 < distanceToOther) {
            data->lookHoldTimer = 0;
            Townsperson_ChooseInitialState(self);
        }
    }
}

/* 0x800E7B30 */
void PickRandomRouteBranch(Actor *self)
{
    uint8_t *routePoint;
    uint8_t previousPoint;
    int nextPoint;
    int branch;
    unsigned linkIndex;
    int branchCount;
    TownspersonData *data = TOWNSPERSON_DATA(self);
    branchCount = 0;
    routePoint = (uint8_t *)&g_stageWalkRoutes[(signed char)self->spawn.settings.spawnSetting][data->routePoint];
    linkIndex = 3;
    do {
        branchCount += ((routePoint[linkIndex] ^ 0x80) >> 7);
    } while (linkIndex-- > 0);
    if (branchCount <= 1) {
        nextPoint = (signed char)*routePoint;
    } else {
        branch = (int)(NEXT_RANDOM2() & 0xffff) % branchCount;
        if ((signed char)routePoint[branch] == data->previousRoutePoint) {
            branch = (branch + 1) % branchCount;
        }
        nextPoint = (signed char)routePoint[branch];
    }
    previousPoint = data->routePoint;
    data->routePoint = (uint8_t)nextPoint;
    data->previousRoutePoint = previousPoint;
}

/* 0x800E8190 */
void UpdateTownsperson_TalkingNpc(Actor *self)
{
    TownspersonTalkerData *data;
    uint16_t entityFloorHeight;
    ShortVector hitCenter;

    data = (TownspersonTalkerData *)&self->data;
    self->previousPosition = self->position.coordinates;
    SAVE_PREVIOUS_FACING(self);
    self->previousAnimation = self->animation;
    data->pose = self->animationPose;
    g_talkingNpcStates[self->state](self, data);
    if ((self->flags & ENTITY_ACTIVE) != 0) {
        if (TestEntityMapCollision(self) != 0) {
            MoveEntityWithMapCollision((EntityBody *)self);
        }
        entityFloorHeight = GetEntityFloorHeight(self);
        self->position.components.y.parts.units = entityFloorHeight;
        if (self->animation != self->spawn.settings.spawnSetting) {
            self->animation = self->spawn.settings.spawnSetting;
        }
        if (self->animation != self->previousAnimation) {
            SetPrimaryAnimationFrameAndUpdate(self, self->animation, data->animationFrame);
        } else {
            if ((self->spawn.settings.spawnSetting2 & 0x80) != 0) {
                ProcessPrimaryAnimationFrame(self);
            } else {
                AdvancePrimaryAnimationFrame(self);
                UpdateAnimationRootTransform(self);
            }
        }
        data->hit.flags = 0;
        data->hit.x = self->previousPosition.x.parts.units;
        data->hit.z = self->previousPosition.z.parts.units;
        hitCenter.x = self->position.components.x.parts.units;
        hitCenter.y = self->position.components.y.parts.units - 48;
        hitCenter.z = self->position.components.z.parts.units;
        AddHitSphere(&hitCenter.x, &data->hit, (uint32_t)self->index << 24 | 0x400010, HIT_NO_DANGER_WARNING);
        AddShadow((EntityBody *)self, 40, 320, 0);
        QueueCollisionProbe(self, 1, -1, 0);
    }
}

void UpdateTownsperson_FlutterA_TalkingNpc(Actor *self)
{
    TownspersonTalkerData *data;
    uint16_t entityFloorHeight;
    ShortVector hitCenter;

    data = (TownspersonTalkerData *)&self->data;
    self->previousPosition = self->position.coordinates;
    SAVE_PREVIOUS_FACING(self);
    self->previousAnimation = self->animation;
    data->pose = self->animationPose;
    g_flutterATalkingNpcStates[self->state](self, data);
    if ((self->flags & ENTITY_ACTIVE) != 0) {
        if (TestEntityMapCollision(self) != 0) {
            MoveEntityWithMapCollision((EntityBody *)self);
        }
        entityFloorHeight = GetEntityFloorHeight(self);
        self->position.components.y.parts.units = entityFloorHeight;
        if (self->animation != self->spawn.settings.spawnSetting) {
            self->animation = self->spawn.settings.spawnSetting;
        }
        if (self->animation != self->previousAnimation) {
            SetPrimaryAnimationFrameAndUpdate(self, self->animation, data->animationFrame);
        } else {
            if ((self->spawn.settings.spawnSetting2 & 0x80) != 0) {
                ProcessPrimaryAnimationFrame(self);
            } else {
                AdvancePrimaryAnimationFrame(self);
                UpdateAnimationRootTransform(self);
            }
        }
        data->hit.flags = 0;
        data->hit.x = self->previousPosition.x.parts.units;
        data->hit.z = self->previousPosition.z.parts.units;
        hitCenter.x = self->position.components.x.parts.units;
        hitCenter.y = self->position.components.y.parts.units - 48;
        hitCenter.z = self->position.components.z.parts.units;
        AddHitSphere(&hitCenter.x, &data->hit, (uint32_t)self->index << 24 | 0x400010, HIT_NO_DANGER_WARNING);
        AddShadow((EntityBody *)self, 40, 320, 0);
        QueueCollisionProbe(self, 1, -1, 0);
    }
}

/* 0x800EB250 */
void Townsperson_ResetPartFlags(Actor *self)
{
    TownspersonHeadLookData *data = TOWNSPERSON_HEAD_LOOK_DATA(self);
    ACTOR_PART_DATA(self->parts[9])->signedFlags.display |= -0x80;
    ACTOR_PART_DATA(self->parts[8])->signedFlags.display |= -0x80;
    ACTOR_PART_DATA(self->parts[1])->signedFlags.display &= 0x7f;
    data->partCycle = 0;
    data->partCycleDelay = 0;
}

/* 0x800EAE14 */
void UpdateTownsperson_YosyonkeCityVariant2(Actor *self)
{
    /* Dead code - this stack space is never used. */
    uint8_t unused[8];
    uint16_t entityFloorHeight;
    TownspersonSceneWalkerData *data = TOWNSPERSON_SCENE_WALKER_DATA(self);
    self->previousPosition = self->position.coordinates;
    SAVE_PREVIOUS_FACING(self);
    self->previousAnimation = self->animation;
    g_townspersonYosyonkeCityScripts[(signed char)self->spawn.settings.spawnSetting](self, &g_eventScene);
    if ((self->flags & ENTITY_ACTIVE) != 0) {
        if ((signed char)self->spawn.settings.spawnSetting4 == 0) {
            entityFloorHeight = GetEntityFloorHeight((EntityBody *)self);
            self->position.coordinates.y.parts.units = entityFloorHeight;
        }
        if ((self->animation != self->previousAnimation) ||
            ((data->animationFlags & TOWNSPERSON_HOLD_ANIMATION) != 0)) {
            SetPrimaryAnimationFrameAndUpdate(self, self->animation, data->animationFrame);
        } else {
            StepPrimaryAnimation(self);
        }
        AddShadow((EntityBody *)self, 48, 352, 0);
    }
}

/* 0x800EC6F8 */
void Townsperson_PlayTalkAnimationUntilFlag(Actor *self)
{
    /* Dead code - this stack space is never used. */
    uint8_t unused[8];
    DialogueEvent *dialogue;
    TownspersonYosyonkeAData *data = TOWNSPERSON_YOSYONKE_A_DATA(self);
    switch (self->phase) {
        case 0:
            data->behavior = 0x26;
            self->animation = 0;
            g_dialogueEvent.npcAnimation = -1;
            ENTITY_START_PHASE(self, 1);
        case 1:
            if (IsGameFlagSet(0x681) != 0) {
                data->behavior = data->behavior & 0xdf | 0x10;
                self->phase = 2;
            }
            break;
        case 2:
            if (IsGameFlagSet(0x682) != 0) {
                data->behavior = data->behavior & 0xef | 0x20;
                self->phase = 3;
            }
            break;
    }
    dialogue = &g_dialogueEvent;
    if (dialogue->npcAnimation != 0xff) {
        self->animation = dialogue->npcAnimation;
        self->previousAnimation = ANIMATION_NONE;
        dialogue->npcAnimation = -1;
    } else {
        if ((signed char)self->animationStatus == -1) {
            self->animation = 0;
        }
    }
    if (g_dialogueEvent.active == 0) {
        self->step = 0;
        ENTITY_RESET_PHASE(self);
    }
}

/* 0x800E87EC */
void Townsperson_NinoHangar_IdleAndLookAtPlayer(Actor *self)
{
    /* Dead code - this stack space is never used. */
    uint8_t unused[8];
    int value;
    int angleToPlayer;
    uint32_t headingToPlayer;
    TownspersonData *data = TOWNSPERSON_DATA(self);
    Player *player = &g_player;
    switch (self->phase) {
        case 0:
            self->animation = 0;
            data->behavior = 6;
            ENTITY_START_PHASE(self, 1);
        case 1:
            data->lookMode = 1;
            value = GetEntityDistance((EntityBody *)self, (EntityBody *)player);
            if (value < 256) {
                headingToPlayer = GetHeadingTo(&player->position.coordinates, &self->position.coordinates);
                value = ShortestAngleDelta12((int)self->rotation.heading, (int)headingToPlayer);
                if (value + 512U < 1024) {
                    ENTITY_START_PHASE(self, 2);
                }
            }
            break;
        case 2:
            data->lookMode = 2;
            value = GetEntityDistance((EntityBody *)self, (EntityBody *)player);
            headingToPlayer = GetHeadingTo(&player->position.coordinates, &self->position.coordinates);
            angleToPlayer = ShortestAngleDelta12((int)self->rotation.heading, (int)headingToPlayer);
            if ((384 < value) || (1280 < angleToPlayer + 640U)) {
                data->lookHoldTimer = 0;
                ENTITY_START_PHASE(self, 1);
            }
            break;
    }
    if (data->lookHoldTimer != 0) {
        data->lookHoldTimer = 60;
    }
}

/* 0x800E8A68 */
void Townsperson_NinoHangar_WatchPlayerAfterTalk(Actor *self)
{
    /* Dead code - this stack space is never used. */
    uint8_t unused[8];
    int distanceToPlayer;
    int angleToPlayer;
    uint32_t headingToPlayer;
    TownspersonData *data = TOWNSPERSON_DATA(self);
    Player *player = &g_player;
    if (self->phase == 0) {
        self->animation = 0;
        data->lookMode = 2;
        data->behavior = TOWNSPERSON_CHECK_COLLISION;
        ENTITY_START_PHASE(self, 1);
    }
    if (data->lookHoldTimer != 0) {
        data->lookHoldTimer = 60;
    }
    distanceToPlayer = GetEntityDistance((EntityBody *)self, (EntityBody *)player);
    headingToPlayer = GetHeadingTo(&player->position.coordinates, &self->position.coordinates);
    angleToPlayer = ShortestAngleDelta12((int)self->rotation.heading, (int)headingToPlayer);
    if ((384 < distanceToPlayer) || (1280 < angleToPlayer + 640U)) {
        data->lookHoldTimer = 0;
        self->step = 1;
        ENTITY_RESET_PHASE(self);
    }
}

/* 0x800E9FB4 */
void UpdateTownsperson_KitoVillageVariant1(Actor *self)
{
    /* Dead code - this stack space is never used. */
    uint8_t unused[8];
    uint16_t entityFloorHeight;
    TownspersonSceneWalkerData *data = TOWNSPERSON_SCENE_WALKER_DATA(self);
    self->previousPosition = self->position.coordinates;
    SAVE_PREVIOUS_FACING(self);
    self->previousAnimation = self->animation;
    switch (self->variant - 0x11) {
        case 0:
            g_kitoCutsceneWalkVariant11Script[0](self, &g_eventScene);
            break;
        case 1:
            g_kitoCutsceneWalkVariant12Script[0](self, &g_eventScene);
            break;
    }
    if ((self->flags & ENTITY_ACTIVE) != 0) {
        if ((signed char)self->spawn.settings.spawnSetting4 == 0) {
            entityFloorHeight = GetEntityFloorHeight((EntityBody *)self);
            self->position.components.y.parts.units = entityFloorHeight;
        }
        if ((self->animation != self->previousAnimation) ||
            ((data->animationFlags & TOWNSPERSON_HOLD_ANIMATION) != 0)) {
            SetPrimaryAnimationFrameAndUpdate(self, self->animation, data->animationFrame);
        } else {
            StepPrimaryAnimation(self);
        }
        AddShadow((EntityBody *)self, 48, 352, 0);
        QueueCollisionProbe(self, 0, -1, 0);
    }
}

/* 0x800E7B6C */
void UpdateKimotomaHostage(Actor *self)
{
    /* Dead code - this stack space is never used. */
    uint8_t unused[32];
    self->previousAnimation = self->animation;
    self->previousPosition = self->position.coordinates;
    SAVE_PREVIOUS_FACING(self);
    self->wasAirborne = self->airborne;
    self->wasOnEntity = self->onEntity;
    g_kimotomaHostageStates[self->state](self);
    if ((self->flags & ENTITY_ACTIVE) != 0) {
        if (self->animation == self->previousAnimation) {
            StepPrimaryAnimation(self);
            return;
        }
        SetPrimaryAnimationFrameAndUpdate(self, self->animation, 0);
    }
}

/* 0x800F23A4 */
ActorSceneFunc g_kitoCutsceneWalkVariant11Script[1] = {
    Townsperson_KitoCutsceneWalkVariant11,
};

/* 0x800F23A8 */
ActorSceneFunc g_kitoCutsceneWalkVariant12Script[1] = {
    Townsperson_KitoCutsceneWalkVariant12,
};

/* 0x800EFDB4 */
CollisionShape g_townspersonYosyonkeShopsCollisionShape = { -32, 32, -192, 0, -32, 32 };

/* 0x800F22C8 */
CollisionShape g_townspersonPokteCollisionShape = { -32, 32, -160, 0, -32, 32 };

/* 0x800F22D4 */
CollisionCylinder g_townspersonPokteExtraCollisionShapes[1] = {
    { 0, 0, 0, 64, -64, 64 },
};

/* 0x800F22E0 */
CollisionCylinder g_townspersonPokteLargeExtraCollisionShapes[1] = {
    { 0, 0, 0, 128, -128, 128 },
};

/* 0x800F2AA4 */
CollisionShape g_townspersonYosyonkeCityVariant3CollisionShape = { -32, 32, -192, 0, -32, 32 };

/* 0x800F2AC4 */
CollisionShape g_townspersonYosyonkeCollisionShape = { -32, 32, -160, 0, -32, 32 };

/* 0x800E96FC */
void AnimateTownsperson(Actor *self)
{
    TownspersonData *data = TOWNSPERSON_DATA(self);
    uint16_t *angles;
    if (self->animation != self->previousAnimation) {
        SetPrimaryAnimationFrame(self, self->animation, 0);
    } else {
        AdvancePrimaryAnimationFrame(self);
    }
    angles = *g_sharedWorkHalves;
    angles[0] += (signed char)data->headTiltData.tilt.headTilt << 4;
    angles[1] += (signed char)data->headTiltData.tilt.headTurn << 4;
    UpdateAnimationRootTransform(self);
}

/* 0x800F1A0C */
void Townsperson_ElysiumVariant1_TurnHeadAndAnimate(Actor *self)
{
    short turn;
    short goal;
    int stepDown;
    int stepUp;
    uint16_t *work;
    int targetTurn;
    TownspersonTurnerData *data = TOWNSPERSON_TURNER_DATA(self);

    if (self->state == 0) {
        if (AttachEntityModelVariant(self, &g_townspersonElysiumModels[self->variant].model) == 0) {
            RemoveActor(self);
            return;
        }
        self->collisionShape = &g_townspersonElysiumCollisionShapes[self->variant];
        ZeroWordRange(data, &self->data.words[7]);
        goal = self->rotation.heading;
        ENTITY_START_STATE(self, 1);
        self->animation = 0;
        self->previousAnimation = ANIMATION_NONE;
        data->scene.elysium.goalHeadTurn = goal;
        data->scene.elysium.unusedCopiedHeading = goal;
        data->scene.elysium.headTurn = goal;
        data->scene.elysium.unusedStartHeading = goal;
    }
    if ((self->flags & ENTITY_ACTIVE) == 0) {
        return;
    }
    if ((signed char)self->spawn.settings.spawnSetting != -1) {
        self->animation = self->spawn.settings.spawnSetting;
        self->previousAnimation = ANIMATION_NONE;
        *(signed char *)&self->spawn.settings.spawnSetting = -1;
    }
    switch ((signed char)self->spawn.settings.spawnSetting2) {
        case 0:
            data->scene.elysium.goalHeadTurn = 0;
            break;
        case 1:
            targetTurn = ShortestAngleDelta12(
                self->rotation.heading,
                ratan2(self->position.components.x.parts.units - g_playerEntity.position.components.x.parts.units,
                       self->position.components.z.parts.units - g_playerEntity.position.components.z.parts.units));
            if (targetTurn > 768) {
                targetTurn = 768;
            }
            if (targetTurn < -768) {
                targetTurn = -768;
            }
            data->scene.elysium.goalHeadTurn = (short)targetTurn;
            break;
        default:
            targetTurn =
                ShortestAngleDelta12(self->rotation.heading, ratan2(self->position.components.x.parts.units + 1024,
                                                                    self->position.components.z.parts.units));
            if (targetTurn > 384) {
                targetTurn = 384;
            }
            if (targetTurn < -384) {
                targetTurn = -384;
            }
            data->scene.elysium.goalHeadTurn = (short)targetTurn;
            break;
    }
    turn = data->scene.elysium.headTurn;
    goal = data->scene.elysium.goalHeadTurn;
    if (turn > goal) {
        if ((signed char)self->spawn.settings.spawnSetting3 == 0 &&
            turn - goal > (stepDown = self->spawn.settings.spawnSetting4)) {
            data->scene.elysium.headTurn = turn - stepDown;
        } else {
            data->scene.elysium.headTurn = data->scene.elysium.goalHeadTurn;
        }
    } else if (turn < goal) {
        if ((signed char)self->spawn.settings.spawnSetting3 == 0 &&
            goal - turn > (stepUp = self->spawn.settings.spawnSetting4)) {
            data->scene.elysium.headTurn = stepUp + turn;
        } else {
            data->scene.elysium.headTurn = data->scene.elysium.goalHeadTurn;
        }
    }
    self->position.components.y.parts.units = GetEntityFloorHeight(self);
    if (self->animation != self->previousAnimation) {
        SetPrimaryAnimationFrame(self, self->animation, 0);
    } else if ((data->animationFlags & 3) != 0) {
        ProcessPrimaryAnimationFrame(self);
    } else {
        AdvancePrimaryAnimationFrame(self);
    }
    work = *g_sharedWorkHalves;
    work[1] += data->scene.elysium.headTurn;
    UpdateAnimationRootTransform(self);
    AddShadow((EntityBody *)self, g_townspersonElysiumModels[self->variant].shadowSize,
              g_townspersonElysiumModels[self->variant].shadowScale, 0);
}

/* 0x800E83CC */
void Townsperson_TalkToPlayer(Actor *self)
{
    /* Dead code - this stack space is never used. */
    uint8_t unused[8];
    TownspersonData *data = TOWNSPERSON_DATA(self);

    switch (self->phase) {
        case 0:
            data->behavior = 7;
            self->animation = 0;
            g_dialogueEvent.npcAnimation = 0xff;
            if ((self->spawn.settings.spawnSetting2 & 0x20) == 0) {
                data->lookMode = 1;
            } else {
                data->lookMode = 2;
            }
            data->headTiltData.tilt.goalTilt = 0;
            ENTITY_START_PHASE(self, 1);
        case 1:
            if (g_dialogueEvent.npcAnimation < 0x3f) {
                self->animation = g_dialogueEvent.npcAnimation;
                g_dialogueEvent.npcAnimation = 0xff;
            } else if (ACTOR_ANIMATION_STATUS(self) == -1) {
                self->animation = 4;
            }
            if (g_dialogueEvent.active == 0) {
                self->animation = 5;
                ENTITY_START_PHASE(self, 2);
            }
            break;
        case 2:
            if ((ACTOR_ANIMATION_STATUS(self) & ANIMATION_FINISHED) == 0) {
                return;
            }
            data->lookHoldTimer = 60;
            self->step = 3;
            ENTITY_RESET_PHASE(self);
            return;
    }
}

/* 0x800E9380 */
int Townsperson_StepHeadTiltTowardGoal(Actor *self, TownspersonData *data)
{
    int step;

    step = ShortestAngleDelta12(data->headTiltData.tilt.headTilt, data->headTiltData.tilt.goalTilt);
    if (step + 2U > 4) {
        if (step > 0) {
            step = 2;
        }
        if (step < 0) {
            step = -2;
        }
    }
    data->headTiltData.tilt.headTilt += step;
    return step;
}

/* 0x800E9F78 */
void Townsperson_PlayTalkAnimation(Actor *self)
{
    /* Dead code - this stack space is never used. */
    uint8_t unused[8];
    TownspersonWandererData *data = TOWNSPERSON_WANDERER_DATA(self);
    DialogueEvent *dialogue;
    switch (self->phase) {
        case 0:
            data->behavior = 0x26;
            self->animation = 0;
            g_dialogueEvent.npcAnimation = -1;
            ENTITY_START_PHASE(self, 1);
        case 1:
            dialogue = &g_dialogueEvent;
            if (dialogue->npcAnimation != 0xff) {
                self->animation = dialogue->npcAnimation;
                self->previousAnimation = ANIMATION_NONE;
                dialogue->npcAnimation = -1;
            } else {
                if ((signed char)self->animationStatus == -1) {
                    self->animation = 0;
                }
            }
            if (g_dialogueEvent.active == 0) {
                self->phase = 2;
            }
            break;
        case 2:
            if (((signed char)self->animationStatus & ANIMATION_FINISHED) == 0) {
                return;
            }
            self->step = 0;
            ENTITY_RESET_PHASE(self);
            break;
    }
}

/* 0x800E8650 */
void Townsperson_SteerAwayFromWalls(Actor *self)
{
    uint32_t collision;
    TownspersonMotion *motion;
    int turnNeeded;
    uint32_t heading;
    EntityPosition goal;
    TownspersonData *data = TOWNSPERSON_DATA(self);
    if (self->subPhase == 0) {
        data->behavior = TOWNSPERSON_CHECK_COLLISION | TOWNSPERSON_SOLID_BODY;
        collision = self->entityCollision;
        if (collision == 0 && self->touchedEntity == 0) {
            collision = self->mapCollision;
            goal.z.value = 0;
            goal.x.value = 0;
            if ((collision & COLLISION_WALL_PLUS_X) != 0) {
                goal.x.value = -0x1000000;
            }
            if ((collision & COLLISION_WALL_MINUS_X) != 0) {
                goal.x.value = 0x1000000;
            }
            if ((collision & COLLISION_WALL_PLUS_Z) != 0) {
                goal.z.value = -0x1000000;
            }
            if ((collision & COLLISION_WALL_MINUS_Z) != 0) {
                goal.z.value = 0x1000000;
            }
        } else {
            data->behavior &= ~TOWNSPERSON_CHECK_COLLISION;
            goal.z.value = g_sinCosPairs[self->rotation.heading & ANGLE_MASK][1] << 12;
            goal.x.value = g_sinCosPairs[self->rotation.heading & ANGLE_MASK][0] << 12;
        }
        goal.x.value += self->position.components.x.value;
        goal.z.value += self->position.components.z.value;
        heading = GetHeadingTo(&goal, &self->position.coordinates);
        turnNeeded = ShortestAngleDelta12(self->rotation.heading, heading);
        motion = &g_pokteTownspersonMotions[self->variant];
        self->turnSpeed = (turnNeeded < 0 ? -motion->turnSpeed : motion->turnSpeed) * 2;
        self->subPhase++;
    }
    MoveEntityLocal((EntityBody *)self, 0, 0, self->velocity.z);
    self->rotation.heading += self->turnSpeed;
    if ((data->contact & TOWNSPERSON_CONTACT_WALL) == 0) {
        ENTITY_START_PHASE(self, 1);
    }
}

/* 0x800E8B44 */
void Townsperson_IdleAndTurnRandomly(Actor *self)
{
    uint16_t turn;
    /* Dead code - this stack space is never used. */
    uint8_t unused[8];
    TownspersonChatData *view = TOWNSPERSON_CHAT_DATA(self);
    switch (self->phase) {
        case 0:
            self->animation = 0;
            view->object.behavior = 6;
            view->object.lookMode = g_townspersonLookModes[NEXT_RANDOM2() & 7];
            view->chat.chatTime = g_townspersonIdleTimes[NEXT_RANDOM2() & 7];
            ENTITY_START_PHASE(self, 1);
        case 1:
            self->phase = 2;
            turn = g_townspersonIdleTurns[NEXT_RANDOM2() & 3];
            view->object.timer = 16;
            view->object.idleTurn = turn;
        case 2:
            self->phase = 3;
            if (view->object.idleTurn < 0) {
                self->animation = 3;
            } else {
                self->animation = 0;
            }
            break;
        case 3:
            if (ACTOR_ANIMATION_STATUS(self) != 0) {
                if (self->animation == 3) {
                    self->animation = 5;
                } else {
                    view->object.idleTurn <<= 1;
                    if (--view->object.timer == 0) {
                        self->phase = 1;
                    } else {
                        self->phase = 2;
                    }
                }
            }
            break;
    }
    if (--view->chat.chatTime == 0) {
        view->object.lookMode = g_townspersonLookModes[NEXT_RANDOM2() & 7];
        view->chat.chatTime = g_townspersonIdleTimes[NEXT_RANDOM2() & 7];
    }
}

/* 0x800E96F8 */
int Townsperson_StepHeadTurnTowardGoal(Actor *self, TownspersonData *data)
{
    int maxStep = 6;
    int step;
    step = ShortestAngleDelta12(data->headTiltData.tilt.headTurn, data->headTiltData.tilt.goalTurn);
    if ((uint32_t)(step + maxStep) > (uint32_t)(maxStep * 2)) {
        if (step > 0) {
            step = maxStep;
        }
        if (step < 0) {
            step = -maxStep;
        }
    }
    data->headTiltData.tilt.headTurn += step;
    return step;
}

/* 0x800E7CD4 */
void KimotomaHostage_FacePlayerAndCallForHelp(Actor *self)
{
    EntityPosition *position;
    EntityPosition *playerPosition;
    KimotomaHostageData *data = KIMOTOMA_HOSTAGE_DATA(self);
    short waitTime;
    int headingToPlayer;
    int distanceToPlayer;
    switch (self->step) {
        case 0:
            self->animation = 3;
            self->step++;
            break;
        case 1:
            if ((ACTOR_ANIMATION_STATUS(self) & ANIMATION_FINISHED) != 0) {
                self->animation = 5;
                self->step++;
            }
            break;
        case 2:
            if ((ACTOR_ANIMATION_STATUS(self) & ANIMATION_FINISHED) == 0)
                break;
            waitTime = g_kimotomaHostageIdleTimes[NEXT_RANDOM2() & 0xf];
            data->idleTime = waitTime;
            if (waitTime != 0) {
                self->animation = 0;
                self->step++;
                break;
            }
            self->step = 0;
            break;
        case 3:
            if (--data->idleTime != 0)
                break;
            self->step = 0;
    }
    position = &self->position.coordinates;
    playerPosition = (EntityPosition *)&g_playerPosX;
    headingToPlayer = GetHeadingTo(playerPosition, position);
    if (headingToPlayer - 512U < 1024) {
        self->rotation.heading = headingToPlayer;
        return;
    }
    if (headingToPlayer < 512) {
        self->rotation.heading = ANGLE_45;
    }
    if (1536 < headingToPlayer) {
        self->rotation.heading = ANGLE_135;
    }
    if (IsGameFlagSet(FLAG_KIMOTOMA_HOSTAGE_FREED) == 0 &&
        IsStageFlagSet(STAGE_FLAG_KIMOTOMA_C_MATRIX_BATTERY_DESTROYED) == 0) {
        switch (data->cryStage) {
            case 0:
                distanceToPlayer = GetDistanceXZ(playerPosition, position);
                if (distanceToPlayer < 1536) {
                    PlaySoundAt(SOUND_KIMOTOMA_HOSTAGE_CALL, position);
                    data->cryTimer = 60;
                    data->cryStage++;
                    data->cryTime = 900;
                }
                break;
            case 1:
                if (--data->cryTimer == 0) {
                    PlaySoundAt(g_kimotomaHostageHelpCries[NEXT_RANDOM2() & 3], position);
                    data->cryTimer = g_kimotomaHostageCryIntervals[NEXT_RANDOM2() & 0xf];
                }
                if (--data->cryTime == 0) {
                    data->cryStage++;
                    return;
                }
                break;
            case 2:
                if (--data->cryTimer == 0) {
                    PlaySoundAt(g_kimotomaHostageLateHelpCries[NEXT_RANDOM2() & 3], position);
                    data->cryTimer = g_kimotomaHostageCryIntervals[NEXT_RANDOM2() & 0xf];
                    return;
                }
                break;
        }
    }
}

extern ActorSceneFunc g_kitoCutsceneVariant11Script[];
extern ActorSceneFunc g_kitoCutsceneVariant12Script[];
extern ActorSceneFunc g_kitoVillageVariant2Script[];

/* 0x800EA730 */
void UpdateTownsperson_KitoVillageVariant2(Actor *self)
{
    /* Dead code - this stack space is never used. */
    uint8_t unused[8];
    short oldHeadAngle;
    short *headAngle;
    short turnSpeed;
    int difference;
    TownspersonHeadLookData *data = TOWNSPERSON_HEAD_LOOK_DATA(self);
    short headPitch;
    short headTurn;
    short pitchSpeed;
    self->previousPosition = self->position.coordinates;
    SAVE_PREVIOUS_FACING(self);
    self->previousAnimation = self->animation;
    switch (self->variant - 0x11) {
        case 0:
            g_kitoCutsceneVariant11Script[0](self, &g_eventScene);
            break;
        case 1:
            g_kitoCutsceneVariant12Script[0](self, &g_eventScene);
            break;
        default:
            g_kitoVillageVariant2Script[0](self, &g_eventScene);
            break;
    }
    if ((self->flags & ENTITY_ACTIVE) != 0) {
        if ((signed char)self->spawn.settings.spawnSetting4 == 0) {
            self->position.components.y.parts.units = GetEntityFloorHeight((EntityBody *)self);
        }
        if ((self->animation != self->previousAnimation) ||
            ((data->animationFlags & TOWNSPERSON_HOLD_ANIMATION) != 0)) {
            SetPrimaryAnimationFrame(self, self->animation, data->animationFrame);
        } else {
            AdvancePrimaryAnimationFrame(self);
        }
        if (data->headFollows == 0) {
            headAngle = &self->headTurnData.headTurn;
            oldHeadAngle = *headAngle;
            if (oldHeadAngle < 0) {
                *headAngle = oldHeadAngle + data->headTurnSpeed;
                if (*headAngle > 0) {
                    *headAngle = 0;
                }
            } else {
                *headAngle = oldHeadAngle - data->headTurnSpeed;
                if (*headAngle < 0) {
                    *headAngle = 0;
                }
            }
            headAngle = &self->headPitchData.headPitch;
            oldHeadAngle = *headAngle;
            if (oldHeadAngle < 0) {
                *headAngle = oldHeadAngle + data->headTurnSpeed;
                if (*headAngle > 0) {
                    *headAngle = 0;
                }
            } else {
                *headAngle = oldHeadAngle - data->headTurnSpeed;
                if (*headAngle < 0) {
                    *headAngle = 0;
                }
            }
        } else {
            headAngle = &self->headTurnData.headTurn;
            headTurn = *headAngle;
            difference = ((self->rotation.heading + headTurn) & ANGLE_MASK) - (data->lookHeading & ANGLE_MASK);
            if (difference + 2048U > 4096) {
                difference = (-difference ^ 0xfffU) + 1;
            }
            turnSpeed = data->headTurnSpeed;
            if (difference < -(turnSpeed >> 1)) {
                *headAngle = headTurn + turnSpeed;
                if (*headAngle > 768) {
                    *headAngle = 768;
                }
            } else if (difference > (turnSpeed >> 1)) {
                *headAngle = headTurn - turnSpeed;
                if (*headAngle < -768) {
                    *headAngle = -768;
                }
            }
            headAngle = &self->headPitchData.headPitch;
            headPitch = *headAngle;
            difference = headPitch + ((self->position.components.y.parts.units - data->lookY) >> 1);
            pitchSpeed = data->headTurnSpeed;
            if (difference < -(pitchSpeed >> 1)) {
                *headAngle = headPitch + pitchSpeed;
                if (*headAngle > ANGLE_45) {
                    *headAngle = ANGLE_45;
                }
            } else if (difference > (pitchSpeed >> 1)) {
                *headAngle = headPitch - pitchSpeed;
                if (*headAngle < -ANGLE_45) {
                    *headAngle = -ANGLE_45;
                }
            }
        }
        g_poseParts[1].pitch += self->headPitchData.headPitch;
        g_poseParts[1].heading += self->headTurnData.headTurn;
        UpdateAnimationRootTransform(self);
        AddShadow((EntityBody *)self, 48, 352, 0);
    }
}

extern ActorSceneFunc g_townspersonYosyonkeCityVariant3Scripts[];

/* 0x800EB0DC */
void UpdateTownsperson_YosyonkeCityVariant3(Actor *self)
{
    /* Dead code - this stack space is never used. */
    uint8_t unused[8];
    short oldHeadAngle;
    short *headAngle;
    short turnSpeed;
    int difference;
    TownspersonHeadLookData *data = TOWNSPERSON_HEAD_LOOK_DATA(self);
    short headPitch;
    short headTurn;
    short pitchSpeed;
    self->previousPosition = self->position.coordinates;
    SAVE_PREVIOUS_FACING(self);
    self->previousAnimation = self->animation;
    g_townspersonYosyonkeCityVariant3Scripts[(signed char)self->spawn.settings.spawnSetting](self, &g_eventScene);
    if ((self->flags & ENTITY_ACTIVE) != 0) {
        if ((signed char)self->spawn.settings.spawnSetting4 == 0) {
            self->position.components.y.parts.units = GetEntityFloorHeight((EntityBody *)self);
        }
        if ((self->animation != self->previousAnimation) ||
            ((data->animationFlags & TOWNSPERSON_HOLD_ANIMATION) != 0)) {
            SetPrimaryAnimationFrame(self, self->animation, data->animationFrame);
        } else {
            AdvancePrimaryAnimationFrame(self);
        }
        if (data->headFollows == 0) {
            headAngle = &self->headTurnData.headTurn;
            oldHeadAngle = *headAngle;
            if (oldHeadAngle < 0) {
                *headAngle = oldHeadAngle + data->headTurnSpeed;
                if (*headAngle > 0) {
                    *headAngle = 0;
                }
            } else {
                *headAngle = oldHeadAngle - data->headTurnSpeed;
                if (*headAngle < 0) {
                    *headAngle = 0;
                }
            }
            headAngle = &self->headPitchData.headPitch;
            oldHeadAngle = *headAngle;
            if (oldHeadAngle < 0) {
                *headAngle = oldHeadAngle + data->headTurnSpeed;
                if (*headAngle > 0) {
                    *headAngle = 0;
                }
            } else {
                *headAngle = oldHeadAngle - data->headTurnSpeed;
                if (*headAngle < 0) {
                    *headAngle = 0;
                }
            }
        } else {
            headAngle = &self->headTurnData.headTurn;
            headTurn = *headAngle;
            difference = ((self->rotation.heading + headTurn) & ANGLE_MASK) - (data->lookHeading & ANGLE_MASK);
            if (difference + 2048U > 4096) {
                difference = (-difference ^ 0xfffU) + 1;
            }
            turnSpeed = data->headTurnSpeed;
            if (difference < -(turnSpeed >> 1)) {
                *headAngle = headTurn + turnSpeed;
                if (*headAngle > 768) {
                    *headAngle = 768;
                }
            } else if (difference > (turnSpeed >> 1)) {
                *headAngle = headTurn - turnSpeed;
                if (*headAngle < -768) {
                    *headAngle = -768;
                }
            }
            headAngle = &self->headPitchData.headPitch;
            headPitch = *headAngle;
            difference = headPitch + ((self->position.components.y.parts.units - data->lookY) >> 1);
            pitchSpeed = data->headTurnSpeed;
            if (difference < -(pitchSpeed >> 1)) {
                *headAngle = headPitch + pitchSpeed;
                if (*headAngle > ANGLE_45) {
                    *headAngle = ANGLE_45;
                }
            } else if (difference > (pitchSpeed >> 1)) {
                *headAngle = headPitch - pitchSpeed;
                if (*headAngle < -ANGLE_45) {
                    *headAngle = -ANGLE_45;
                }
            }
        }
        g_poseParts[1].pitch += self->headPitchData.headPitch;
        g_poseParts[1].heading += self->headTurnData.headTurn;
        UpdateAnimationRootTransform(self);
        AddShadow((EntityBody *)self, 48, 352, 0);
    }
}

/* 0x800E7E78 */
void RunTownspersonSaveMenu(Actor *self, TownspersonTalkerData *data)
{
    MainMemoryCardState *card = &g_memoryCardState;
    LoadGameMenu *menu = (LoadGameMenu *)data->cue;
    menu->cardStatus = g_memoryCardStatus;
    g_saveGameMenuSteps[menu->progress.bytes.step].withCard(menu, card);
}

void RunTownspersonSaveMenu_FlutterA(Actor *self, TownspersonTalkerData *data)
{
    MainMemoryCardState *card = &g_memoryCardState;
    LoadGameMenu *menu = (LoadGameMenu *)data->cue;
    menu->cardStatus = g_memoryCardStatus;
    g_flutterASaveGameMenuSteps[menu->progress.bytes.step].withCard(menu, card);
}

extern ActorFunc g_townspersonKimotomaEStates[];

/* 0x800E8A60 */
void UpdateTownsperson_KimotomaEVariant1(Actor *self)
{
    /* Dead code - this stack space is never used. */
    uint8_t unused[32];
    self->previousAnimation = self->animation;
    self->previousPosition = self->position.coordinates;
    SAVE_PREVIOUS_FACING(self);
    self->wasAirborne = self->airborne;
    self->wasOnEntity = self->onEntity;
    g_townspersonKimotomaEStates[self->state](self);
    if ((self->flags & ENTITY_ACTIVE) != 0) {
        if (self->animation == self->previousAnimation) {
            StepPrimaryAnimation(self);
        } else {
            SetPrimaryAnimationFrameAndUpdate(self, self->animation, 0);
        }
        if ((self->flags & ENTITY_VISIBLE) != 0) {
            AddShadow((EntityBody *)self, 64, 352, 0);
        }
    }
}

extern ActorSceneFunc g_townspersonYosyonkeAScripts[];

/* 0x800ECB88 */
void UpdateTownsperson_YosyonkeAVariant3(Actor *self)
{
    /* Dead code - this stack space is never used. */
    uint8_t unused[8];
    short oldHeadAngle;
    short *headAngle;
    short turnSpeed;
    int difference;
    TownspersonHeadLookData *data = TOWNSPERSON_HEAD_LOOK_DATA(self);
    short headPitch;
    short headTurn;
    short pitchSpeed;
    self->previousPosition = self->position.coordinates;
    SAVE_PREVIOUS_FACING(self);
    self->previousAnimation = self->animation;
    g_townspersonYosyonkeAScripts[(signed char)self->spawn.settings.spawnSetting](self, &g_eventScene);
    if ((self->flags & ENTITY_ACTIVE) != 0) {
        if ((signed char)self->spawn.settings.spawnSetting4 == 0) {
            self->position.components.y.parts.units = GetEntityFloorHeight((EntityBody *)self);
        }
        if ((self->animation != self->previousAnimation) ||
            ((data->animationFlags & TOWNSPERSON_HOLD_ANIMATION) != 0)) {
            SetPrimaryAnimationFrame(self, self->animation, data->animationFrame);
        } else {
            AdvancePrimaryAnimationFrame(self);
        }
        if (data->headFollows == 0) {
            headAngle = &self->headTurnData.headTurn;
            oldHeadAngle = *headAngle;
            if (oldHeadAngle < 0) {
                *headAngle = oldHeadAngle + data->headTurnSpeed;
                if (*headAngle > 0) {
                    *headAngle = 0;
                }
            } else {
                *headAngle = oldHeadAngle - data->headTurnSpeed;
                if (*headAngle < 0) {
                    *headAngle = 0;
                }
            }
            headAngle = &self->headPitchData.headPitch;
            oldHeadAngle = *headAngle;
            if (oldHeadAngle < 0) {
                *headAngle = oldHeadAngle + data->headTurnSpeed;
                if (*headAngle > 0) {
                    *headAngle = 0;
                }
            } else {
                *headAngle = oldHeadAngle - data->headTurnSpeed;
                if (*headAngle < 0) {
                    *headAngle = 0;
                }
            }
        } else {
            headAngle = &self->headTurnData.headTurn;
            headTurn = *headAngle;
            difference = ((self->rotation.heading + headTurn) & ANGLE_MASK) - (data->lookHeading & ANGLE_MASK);
            if (difference + 2048U > 4096) {
                difference = (-difference ^ 0xfffU) + 1;
            }
            turnSpeed = data->headTurnSpeed;
            if (difference < -(turnSpeed >> 1)) {
                *headAngle = headTurn + turnSpeed;
                if (*headAngle > 768) {
                    *headAngle = 768;
                }
            } else if (difference > (turnSpeed >> 1)) {
                *headAngle = headTurn - turnSpeed;
                if (*headAngle < -768) {
                    *headAngle = -768;
                }
            }
            headAngle = &self->headPitchData.headPitch;
            headPitch = *headAngle;
            difference = headPitch + ((self->position.components.y.parts.units - data->lookY) >> 1);
            pitchSpeed = data->headTurnSpeed;
            if (difference < -(pitchSpeed >> 1)) {
                *headAngle = headPitch + pitchSpeed;
                if (*headAngle > ANGLE_45) {
                    *headAngle = ANGLE_45;
                }
            } else if (difference > (pitchSpeed >> 1)) {
                *headAngle = headPitch - pitchSpeed;
                if (*headAngle < -ANGLE_45) {
                    *headAngle = -ANGLE_45;
                }
            }
        }
        g_poseParts[1].pitch += self->headPitchData.headPitch;
        g_poseParts[1].heading += self->headTurnData.headTurn;
        UpdateAnimationRootTransform(self);
        AddShadow((EntityBody *)self, 48, 352, 0);
    }
}

extern ActorSceneFunc g_townspersonYosyonkeBScripts[];

/* 0x800EA440 */
void UpdateTownsperson_YosyonkeBVariant1(Actor *self)
{
    /* Dead code - this stack space is never used. */
    uint8_t unused[8];
    short oldHeadAngle;
    short *headAngle;
    short turnSpeed;
    int difference;
    TownspersonHeadLookData *data = TOWNSPERSON_HEAD_LOOK_DATA(self);
    short headPitch;
    short headTurn;
    short pitchSpeed;
    self->previousPosition = self->position.coordinates;
    SAVE_PREVIOUS_FACING(self);
    self->previousAnimation = self->animation;
    g_townspersonYosyonkeBScripts[(signed char)self->spawn.settings.spawnSetting](self, &g_eventScene);
    if ((self->flags & ENTITY_ACTIVE) != 0) {
        if ((signed char)self->spawn.settings.spawnSetting4 == 0) {
            self->position.components.y.parts.units = GetEntityFloorHeight((EntityBody *)self);
        }
        if ((self->animation != self->previousAnimation) ||
            ((data->animationFlags & TOWNSPERSON_HOLD_ANIMATION) != 0)) {
            SetPrimaryAnimationFrame(self, self->animation, data->animationFrame);
        } else {
            AdvancePrimaryAnimationFrame(self);
        }
        if (data->headFollows == 0) {
            headAngle = &self->headTurnData.headTurn;
            oldHeadAngle = *headAngle;
            if (oldHeadAngle < 0) {
                *headAngle = oldHeadAngle + data->headTurnSpeed;
                if (*headAngle > 0) {
                    *headAngle = 0;
                }
            } else {
                *headAngle = oldHeadAngle - data->headTurnSpeed;
                if (*headAngle < 0) {
                    *headAngle = 0;
                }
            }
            headAngle = &self->headPitchData.headPitch;
            oldHeadAngle = *headAngle;
            if (oldHeadAngle < 0) {
                *headAngle = oldHeadAngle + data->headTurnSpeed;
                if (*headAngle > 0) {
                    *headAngle = 0;
                }
            } else {
                *headAngle = oldHeadAngle - data->headTurnSpeed;
                if (*headAngle < 0) {
                    *headAngle = 0;
                }
            }
        } else {
            headAngle = &self->headTurnData.headTurn;
            headTurn = *headAngle;
            difference = ((self->rotation.heading + headTurn) & ANGLE_MASK) - (data->lookHeading & ANGLE_MASK);
            if (difference + 2048U > 4096) {
                difference = (-difference ^ 0xfffU) + 1;
            }
            turnSpeed = data->headTurnSpeed;
            if (difference < -(turnSpeed >> 1)) {
                *headAngle = headTurn + turnSpeed;
                if (*headAngle > 768) {
                    *headAngle = 768;
                }
            } else if (difference > (turnSpeed >> 1)) {
                *headAngle = headTurn - turnSpeed;
                if (*headAngle < -768) {
                    *headAngle = -768;
                }
            }
            headAngle = &self->headPitchData.headPitch;
            headPitch = *headAngle;
            difference = headPitch + ((self->position.components.y.parts.units - data->lookY) >> 1);
            pitchSpeed = data->headTurnSpeed;
            if (difference < -(pitchSpeed >> 1)) {
                *headAngle = headPitch + pitchSpeed;
                if (*headAngle > ANGLE_45) {
                    *headAngle = ANGLE_45;
                }
            } else if (difference > (pitchSpeed >> 1)) {
                *headAngle = headPitch - pitchSpeed;
                if (*headAngle < -ANGLE_45) {
                    *headAngle = -ANGLE_45;
                }
            }
        }
        g_poseParts[1].pitch += self->headPitchData.headPitch;
        g_poseParts[1].heading += self->headTurnData.headTurn;
        UpdateAnimationRootTransform(self);
        AddShadow((EntityBody *)self, 48, 352, 0);
    }
}

extern Handler g_townspersonYosyonkeCondominiumScripts[];

/* 0x800EA650 */
void UpdateTownsperson_YosyonkeCondominium(Actor *self)
{
    /* Dead code - this stack space is never used. */
    uint8_t unused[8];
    short oldHeadAngle;
    short *headAngle;
    short turnSpeed;
    int difference;
    TownspersonHeadLookData *data = TOWNSPERSON_HEAD_LOOK_DATA(self);
    short headPitch;
    short headTurn;
    short pitchSpeed;
    self->previousPosition = self->position.coordinates;
    SAVE_PREVIOUS_FACING(self);
    self->previousAnimation = self->animation;
    g_townspersonYosyonkeCondominiumScripts[(signed char)self->spawn.settings.spawnSetting](self, &g_eventScene);
    if ((self->flags & ENTITY_ACTIVE) != 0) {
        if ((signed char)self->spawn.settings.spawnSetting4 == 0) {
            self->position.components.y.parts.units = GetEntityFloorHeight((EntityBody *)self);
        }
        if ((self->animation != self->previousAnimation) ||
            ((data->animationFlags & TOWNSPERSON_HOLD_ANIMATION) != 0)) {
            SetPrimaryAnimationFrame(self, self->animation, data->animationFrame);
        } else {
            AdvancePrimaryAnimationFrame(self);
        }
        if (data->headFollows == 0) {
            headAngle = &self->headTurnData.headTurn;
            oldHeadAngle = *headAngle;
            if (oldHeadAngle < 0) {
                *headAngle = oldHeadAngle + data->headTurnSpeed;
                if (*headAngle > 0) {
                    *headAngle = 0;
                }
            } else {
                *headAngle = oldHeadAngle - data->headTurnSpeed;
                if (*headAngle < 0) {
                    *headAngle = 0;
                }
            }
            headAngle = &self->headPitchData.headPitch;
            oldHeadAngle = *headAngle;
            if (oldHeadAngle < 0) {
                *headAngle = oldHeadAngle + data->headTurnSpeed;
                if (*headAngle > 0) {
                    *headAngle = 0;
                }
            } else {
                *headAngle = oldHeadAngle - data->headTurnSpeed;
                if (*headAngle < 0) {
                    *headAngle = 0;
                }
            }
        } else {
            headAngle = &self->headTurnData.headTurn;
            headTurn = *headAngle;
            difference = ((self->rotation.heading + headTurn) & ANGLE_MASK) - (data->lookHeading & ANGLE_MASK);
            if (difference + 2048U > 4096) {
                difference = (-difference ^ 0xfffU) + 1;
            }
            turnSpeed = data->headTurnSpeed;
            if (difference < -(turnSpeed >> 1)) {
                *headAngle = headTurn + turnSpeed;
                if (*headAngle > 768) {
                    *headAngle = 768;
                }
            } else if (difference > (turnSpeed >> 1)) {
                *headAngle = headTurn - turnSpeed;
                if (*headAngle < -768) {
                    *headAngle = -768;
                }
            }
            headAngle = &self->headPitchData.headPitch;
            headPitch = *headAngle;
            difference = headPitch + ((self->position.components.y.parts.units - data->lookY) >> 1);
            pitchSpeed = data->headTurnSpeed;
            if (difference < -(pitchSpeed >> 1)) {
                *headAngle = headPitch + pitchSpeed;
                if (*headAngle > ANGLE_45) {
                    *headAngle = ANGLE_45;
                }
            } else if (difference > (pitchSpeed >> 1)) {
                *headAngle = headPitch - pitchSpeed;
                if (*headAngle < -ANGLE_45) {
                    *headAngle = -ANGLE_45;
                }
            }
        }
        g_poseParts[1].pitch += self->headPitchData.headPitch;
        g_poseParts[1].heading += self->headTurnData.headTurn;
        UpdateAnimationRootTransform(self);
        AddShadow((EntityBody *)self, 48, 352, 0);
    }
}

extern ActorSceneFunc g_townspersonYosyonkeDScripts[];

/* 0x800EA120 */
void UpdateTownsperson_YosyonkeDVariant1(Actor *self)
{
    /* Dead code - this stack space is never used. */
    uint8_t unused[8];
    short oldHeadAngle;
    short *headAngle;
    short turnSpeed;
    int difference;
    TownspersonHeadLookData *data = TOWNSPERSON_HEAD_LOOK_DATA(self);
    short headPitch;
    short headTurn;
    short pitchSpeed;
    self->previousPosition = self->position.coordinates;
    SAVE_PREVIOUS_FACING(self);
    self->previousAnimation = self->animation;
    g_townspersonYosyonkeDScripts[(signed char)self->spawn.settings.spawnSetting](self, &g_eventScene);
    if ((self->flags & ENTITY_ACTIVE) != 0) {
        if ((signed char)self->spawn.settings.spawnSetting4 == 0) {
            self->position.components.y.parts.units = GetEntityFloorHeight((EntityBody *)self);
        }
        if ((self->animation != self->previousAnimation) ||
            ((data->animationFlags & TOWNSPERSON_HOLD_ANIMATION) != 0)) {
            SetPrimaryAnimationFrame(self, self->animation, data->animationFrame);
        } else {
            AdvancePrimaryAnimationFrame(self);
        }
        if (data->headFollows == 0) {
            headAngle = &self->headTurnData.headTurn;
            oldHeadAngle = *headAngle;
            if (oldHeadAngle < 0) {
                *headAngle = oldHeadAngle + data->headTurnSpeed;
                if (*headAngle > 0) {
                    *headAngle = 0;
                }
            } else {
                *headAngle = oldHeadAngle - data->headTurnSpeed;
                if (*headAngle < 0) {
                    *headAngle = 0;
                }
            }
            headAngle = &self->headPitchData.headPitch;
            oldHeadAngle = *headAngle;
            if (oldHeadAngle < 0) {
                *headAngle = oldHeadAngle + data->headTurnSpeed;
                if (*headAngle > 0) {
                    *headAngle = 0;
                }
            } else {
                *headAngle = oldHeadAngle - data->headTurnSpeed;
                if (*headAngle < 0) {
                    *headAngle = 0;
                }
            }
        } else {
            headAngle = &self->headTurnData.headTurn;
            headTurn = *headAngle;
            difference = ((self->rotation.heading + headTurn) & ANGLE_MASK) - (data->lookHeading & ANGLE_MASK);
            if (difference + 2048U > 4096) {
                difference = (-difference ^ 0xfffU) + 1;
            }
            turnSpeed = data->headTurnSpeed;
            if (difference < -(turnSpeed >> 1)) {
                *headAngle = headTurn + turnSpeed;
                if (*headAngle > 768) {
                    *headAngle = 768;
                }
            } else if (difference > (turnSpeed >> 1)) {
                *headAngle = headTurn - turnSpeed;
                if (*headAngle < -768) {
                    *headAngle = -768;
                }
            }
            headAngle = &self->headPitchData.headPitch;
            headPitch = *headAngle;
            difference = headPitch + ((self->position.components.y.parts.units - data->lookY) >> 1);
            pitchSpeed = data->headTurnSpeed;
            if (difference < -(pitchSpeed >> 1)) {
                *headAngle = headPitch + pitchSpeed;
                if (*headAngle > ANGLE_45) {
                    *headAngle = ANGLE_45;
                }
            } else if (difference > (pitchSpeed >> 1)) {
                *headAngle = headPitch - pitchSpeed;
                if (*headAngle < -ANGLE_45) {
                    *headAngle = -ANGLE_45;
                }
            }
        }
        g_poseParts[1].pitch += self->headPitchData.headPitch;
        g_poseParts[1].heading += self->headTurnData.headTurn;
        UpdateAnimationRootTransform(self);
        AddShadow((EntityBody *)self, 48, 352, 0);
    }
}

extern void (*g_talkingNpcSteps[])(Actor *self, TownspersonTalkerData *data);

/* 0x800E8428 */
void Townsperson_TalkingNpc_RunStep(Actor *self, void *track)
{
    ENTITY_HANDLER(self, g_talkingNpcSteps, step)(self, track);
}

void Townsperson_FlutterA_TalkingNpc_RunStep(Actor *self, void *track)
{
    ENTITY_HANDLER(self, g_talkingNpcSteps, step)(self, track);
}

extern ActorDataFunc g_fixedMessageNpcStates[];

/* 0x800E7D84 */
void UpdateTownsperson_FixedMessageNpc(Actor *self)
{
    TownspersonTalkerData *data;
    uint16_t entityFloorHeight;
    ShortVector hitCenter;

    data = (TownspersonTalkerData *)&self->data;
    self->previousPosition = self->position.coordinates;
    SAVE_PREVIOUS_FACING(self);
    self->previousAnimation = self->animation;
    data->pose = self->animationPose;
    g_fixedMessageNpcStates[self->state](self, data);
    if ((self->flags & ENTITY_ACTIVE) != 0) {
        if (TestEntityMapCollision(self) != 0) {
            MoveEntityWithMapCollision((EntityBody *)self);
        }
        entityFloorHeight = GetEntityFloorHeight(self);
        self->position.components.y.parts.units = entityFloorHeight;
        if (self->animation != self->spawn.settings.spawnSetting) {
            self->animation = self->spawn.settings.spawnSetting;
        }
        if (self->animation != self->previousAnimation) {
            SetPrimaryAnimationFrameAndUpdate(self, self->animation, data->animationFrame);
        } else {
            if ((self->spawn.settings.spawnSetting2 & 0x80) != 0) {
                ProcessPrimaryAnimationFrame(self);
            } else {
                AdvancePrimaryAnimationFrame(self);
                UpdateAnimationRootTransform(self);
            }
        }
        data->hit.flags = 0;
        data->hit.x = self->previousPosition.x.parts.units;
        data->hit.z = self->previousPosition.z.parts.units;
        hitCenter.x = self->position.components.x.parts.units;
        hitCenter.y = self->position.components.y.parts.units - 48;
        hitCenter.z = self->position.components.z.parts.units;
        AddHitSphere(&hitCenter.x, &data->hit, (uint32_t)self->index << 24 | 0x400010, HIT_NO_DANGER_WARNING);
        AddShadow((EntityBody *)self, 40, 320, 0);
        QueueCollisionProbe(self, 1, -1, 0);
    }
}

/* 0x800EB288 */
void Townsperson_CyclePartVisibility(Actor *self)
{
    TownspersonHeadLookData *data = TOWNSPERSON_HEAD_LOOK_DATA(self);
    if (data->partCycleDelay != 0) {
        data->partCycleDelay--;
        return;
    }
    data->partCycleDelay = 3;
    switch (data->partCycle & 7) {
        case 0:
            self->parts[1].display |= PART_HIDDEN;
            self->parts[9].display &= ~PART_HIDDEN;
            break;
        case 1:
            self->parts[9].display |= PART_HIDDEN;
            self->parts[8].display &= ~PART_HIDDEN;
            break;
        case 2:
            self->parts[8].display |= PART_HIDDEN;
            self->parts[9].display &= ~PART_HIDDEN;
            break;
        case 3:
            self->parts[9].display |= PART_HIDDEN;
            self->parts[1].display &= ~PART_HIDDEN;
            break;
        case 4:
            self->parts[1].display |= PART_HIDDEN;
            self->parts[8].display &= ~PART_HIDDEN;
            break;
        case 5:
            self->parts[8].display |= PART_HIDDEN;
            self->parts[1].display &= ~PART_HIDDEN;
            break;
        case 6:
            self->parts[1].display |= PART_HIDDEN;
            self->parts[9].display &= ~PART_HIDDEN;
            break;
        case 7:
            self->parts[9].display |= PART_HIDDEN;
            self->parts[1].display &= ~PART_HIDDEN;
            break;
    }
    data->partCycle++;
}

/* 0x800EA114 */
void Townsperson_KitoCutsceneWalkVariant11(Actor *self, EventScene *scene)
{
    TownspersonSceneWalkerData *data = TOWNSPERSON_SCENE_WALKER_DATA(self);
    uint8_t phase;
    int attached;
    switch (self->state) {
        case 0:
            attached = AttachEntityModelVariant(self, &self->variant);
            if (attached == 0) {
                RemoveActor(self);
            } else {
                self->collisionShape = &g_townspersonKitoWalkCollisionShape;
                ZeroWordRange(&self->data, &self->data.words[7]);
                ENTITY_START_STATE(self, 1);
                self->animation = 2;
                self->previousAnimation = ANIMATION_NONE;
                data->animationFlags &= ~TOWNSPERSON_HOLD_ANIMATION;
                self->velocity.z = -256;
                AppoAndDah_ResetFace(self);
            }
            return;
        case 1:
            if (self->phase == 0) {
                MoveEntityLocal((EntityBody *)self, 0, 0, self->velocity.z);
                if (scene->cueTime == 30) {
                    self->animation = 0;
                    data->animationFlags |= TOWNSPERSON_HOLD_ANIMATION;
                    self->phase = 1;
                }
            }
            if (scene->cue == 1) {
                ENTITY_START_STATE(self, 2);
                return;
            }
            break;
        case 2:
            switch (self->phase) {
                case 0:
                    FIObjectPlaced(self); /* frame interpolation */
                    self->position.components.x.parts.units = 1472;
                    self->position.components.y.parts.units = -640;
                    self->position.components.z.parts.units = 256;
                    self->rotation.heading = 3232;
                    self->phase = 1;
                case 1:
                    if (IsGameFlagSet(0x592) != 0) {
                        self->animation = 3;
                        self->previousAnimation = ANIMATION_NONE;
                        data->animationFlags &= ~TOWNSPERSON_HOLD_ANIMATION;
                        ClearGameFlag(0x592);
                    }
            }
            if (scene->cue == 2) {
                ENTITY_START_STATE(self, 3);
                return;
            }
            break;
        case 3:
            phase = self->phase;
            switch (phase) {
                case 0:
                    if (scene->cueTime == 3) {
                        self->phase = 1;
                    }
                    break;
                case 1:
                    self->velocity.z = -384;
                    self->animation = 2;
                    data->animationFlags &= ~TOWNSPERSON_HOLD_ANIMATION;
                    self->phase = 2;
                case 2:
                    TurnEntityToward((EntityBody *)self, 1376, 512);
                    MovePositionAtHeading(&self->position.coordinates, 1376, 0, 0, self->velocity.z);
                    break;
            }
            if (scene->cue == 3) {
                ENTITY_START_STATE(self, 4);
            }
            return;
        case 4:
            return;
    }
}

/* 0x800E8BF4 */
void Townsperson_KimotomaEVariant1_RunVariant(Actor *self)
{
    if (self->variant == 0) {
        Townsperson_KimotomaEVariant1_RunStep(self);
        return;
    }
    Townsperson_RemoveIfFlagSet(self);
}

/* 0x800E94BC */
void UpdateTownsperson_SulphurBottomVariant1(Actor *self)
{
    TownspersonTurnerData *data = TOWNSPERSON_TURNER_DATA(self);
    signed char lookTarget;
    EventScene *scene = &g_eventScene;
    self->previousPosition = self->position.coordinates;
    SAVE_PREVIOUS_FACING(self);
    self->previousAnimation = self->animation;
    if (self->state == 0) {
        if (AttachEntityModelVariant(self, &g_townspersonSulphurBottomModels[self->variant].model) == 0) {
            RemoveActor(self);
            return;
        }
        self->collisionShape = &g_townspersonSulphurBottomCollisionShapes[self->variant];
        ZeroWordRange(data, &self->data.words[7]);
        ENTITY_START_STATE(self, 1);
        self->animation = 0;
        self->previousAnimation = ANIMATION_NONE;
        data->scene.sulphurBottom.goalHeading = self->rotation.heading;
        data->scene.sulphurBottom.turnSpeed = 0;
    }
    if ((self->flags & ENTITY_ACTIVE) != 0) {
        if ((signed char)self->spawn.settings.spawnSetting != -1) {
            self->animation = self->spawn.settings.spawnSetting;
            self->previousAnimation = ANIMATION_NONE;
            *(signed char *)&self->spawn.settings.spawnSetting = -1;
        }
        if ((signed char)self->spawn.settings.spawnSetting2 != 0) {
            data->scene.sulphurBottom.goalHeading =
                (signed char)self->spawn.settings.spawnSetting2 * 4 + self->rotation.heading;
            self->spawn.settings.spawnSetting2 = 0;
        }
        if ((signed char)self->spawn.settings.spawnSetting3 != 0) {
            data->scene.sulphurBottom.turnSpeed = ((signed char)self->spawn.settings.spawnSetting3 * 4) & ANGLE_MASK;
            self->spawn.settings.spawnSetting3 = 0;
        }
        lookTarget = self->spawn.settings.spawnSetting4;
        if (lookTarget != -1) {
            if (lookTarget < 32) {
                data->scene.sulphurBottom.goalHeading = GetHeadingTo(
                    &scene->entitiesData.bodies[lookTarget]->position.coordinates, &self->position.coordinates);
            } else {
                data->scene.sulphurBottom.goalHeading =
                    GetHeadingTo(&g_player.position.coordinates, &self->position.coordinates);
            }
            if (data->scene.sulphurBottom.turnSpeed == 0) {
                data->scene.sulphurBottom.turnSpeed = 64;
            }
        }
        if (data->scene.sulphurBottom.turnSpeed != 0) {
            if (TurnEntityToward((EntityBody *)self, data->scene.sulphurBottom.goalHeading,
                                 data->scene.sulphurBottom.turnSpeed) == 0) {
                data->scene.sulphurBottom.goalHeading = self->rotation.heading;
                data->scene.sulphurBottom.turnSpeed = 0;
            }
        }
        self->position.components.y.parts.units = GetEntityFloorHeight((EntityBody *)self);
        if (self->animation != self->previousAnimation) {
            SetPrimaryAnimationFrameAndUpdate(self, self->animation, 0);
        } else if ((data->animationFlags & 3) != 0) {
            ProcessPrimaryAnimationFrame(self);
            UpdateAnimationRootTransform(self);
        } else {
            StepPrimaryAnimation(self);
        }
        AddShadow((EntityBody *)self, g_townspersonSulphurBottomModels[self->variant].shadowSize,
                  g_townspersonSulphurBottomModels[self->variant].shadowScale, 0);
    }
}

/* 0x800ECB1C */
uint32_t Townsperson_YosyonkeA_SetWallAndFloorHitFlags(Actor *self)
{
    uint32_t pushedSides;
    TownspersonYosyonkeAData *data = TOWNSPERSON_YOSYONKE_A_DATA(self);
    pushedSides = self->entityCollision;
    if (pushedSides != 0) {
        if ((pushedSides & 0x300) != 0) {
            data->contact |= TOWNSPERSON_CONTACT_WALL_X;
        }
        if ((pushedSides & 0xc00) != 0) {
            data->contact |= TOWNSPERSON_CONTACT_WALL_Z;
        }
        if ((pushedSides & 0x3000) != 0) {
            data->contact |= 4;
        }
    }
    return 0;
}

/* 0x800EC960 */
uint32_t Townsperson_YosyonkeA_MoveWithCollision(Actor *self)
{
    int result;
    uint32_t collision;
    TownspersonYosyonkeAData *data = TOWNSPERSON_YOSYONKE_A_DATA(self);
    data->contact = 0;
    result = TestEntityMapCollision((EntityBody *)self);
    if (result < 0) {
        collision = MoveEntityWithMapCollision((EntityBody *)self);
        if ((int)collision < 0) {
            self->position.coordinates = self->previousPosition;
        }
        if ((collision & COLLISION_WALL_X) != 0) {
            data->contact |= TOWNSPERSON_CONTACT_WALL_X;
        }
        if ((collision & COLLISION_WALL_Z) != 0) {
            data->contact |= TOWNSPERSON_CONTACT_WALL_Z;
        }
        if ((data->behavior & 0x40) != 0) {
            result = ReflectAnglesOnCollision(&self->rotation, collision);
            if (result != 0) {
                data->contact |= 4;
            }
        }
    } else {
        collision = FindAreaZone(&self->position.coordinates);
        if (collision != 0) {
            collision = CollideEntityWithAreaZone((EntityBody *)self, collision);
            if ((collision & COLLISION_WALL_X) != 0) {
                data->contact |= TOWNSPERSON_CONTACT_WALL_X;
            }
            if ((collision & COLLISION_WALL_Z) != 0) {
                data->contact |= TOWNSPERSON_CONTACT_WALL_Z;
            }
        }
    }
    QueueCollisionBody(self);
    result = GetEntityFloorHeight((EntityBody *)self);
    if (self->airborne == 0) {
        if (32 < result - self->position.components.y.parts.units) {
            data->contact |= 8;
            return 1;
        }
        self->position.components.y.parts.units = (short)result;
        return 0;
    }
    if (((data->behavior & 0x40) == 0) && ((collision & (COLLISION_FLOOR | COLLISION_CEILING)) != 0)) {
        self->airborne = 0;
        self->position.components.y.parts.units = (short)result;
        data->contact |= 4;
    }
    return 0;
}

/* 0x800EA288 */
uint32_t Townsperson_Wanderer_MoveWithCollision(Actor *self)
{
    int result;
    uint32_t collision;
    TownspersonWandererData *data = TOWNSPERSON_WANDERER_DATA(self);
    data->wallHits = 0;
    result = TestEntityMapCollision((EntityBody *)self);
    if (result < 0) {
        collision = MoveEntityWithMapCollision((EntityBody *)self);
        if ((int)collision < 0) {
            self->position.coordinates = self->previousPosition;
        }
        if ((collision & COLLISION_WALL_X) != 0) {
            data->wallHits |= TOWNSPERSON_CONTACT_WALL_X;
        }
        if ((collision & COLLISION_WALL_Z) != 0) {
            data->wallHits |= TOWNSPERSON_CONTACT_WALL_Z;
        }
        if ((data->behavior & 0x40) != 0) {
            result = ReflectAnglesOnCollision(&self->rotation, collision);
            if (result != 0) {
                data->wallHits |= 4;
            }
        }
    } else {
        collision = FindAreaZone(&self->position.coordinates);
        if (collision != 0) {
            collision = CollideEntityWithAreaZone((EntityBody *)self, collision);
            if ((collision & COLLISION_WALL_X) != 0) {
                data->wallHits |= TOWNSPERSON_CONTACT_WALL_X;
            }
            if ((collision & COLLISION_WALL_Z) != 0) {
                data->wallHits |= TOWNSPERSON_CONTACT_WALL_Z;
            }
        }
    }
    QueueCollisionBody(self);
    result = GetEntityFloorHeight((EntityBody *)self);
    if (self->airborne == 0) {
        if (32 < result - self->position.components.y.parts.units) {
            data->wallHits |= 8;
            return 1;
        }
        self->position.components.y.parts.units = (short)result;
        return 0;
    }
    if (((data->behavior & 0x40) == 0) && ((collision & (COLLISION_FLOOR | COLLISION_CEILING)) != 0)) {
        self->airborne = 0;
        self->position.components.y.parts.units = (short)result;
        data->wallHits |= 4;
    }
    return 0;
}

/* 0x800E9DB0 */
void Townsperson_WanderTowardPlayer(Actor *self)
{
    /* Dead code - this stack space is never used. */
    uint8_t unused[16];
    int angleDelta;
    int heading;
    TownspersonWandererData *data = TOWNSPERSON_WANDERER_DATA(self);
    switch (self->phase) {
        case 0:
            data->behavior = 0x60;
            self->animation = 1;
            self->velocity.z = -128;
            self->phase = 1;
        case 1:
            self->phase = 2;
            data->turnData.timer = 32;
            heading = GetHeadingTo(&g_player.position.coordinates, &self->position.coordinates);
            self->moveHeading = heading;
            angleDelta = (self->rotation.heading & ANGLE_MASK) - ((uint32_t)heading & ANGLE_MASK);
            if (ANGLE_360 < angleDelta + 2048U) {
                angleDelta = (-angleDelta ^ 0xfffU) + 1;
            }
            if (angleDelta < 0) {
                self->moveHeading -= (NEXT_RANDOM2() & 0x3ff);
            } else {
                self->moveHeading += (NEXT_RANDOM2() & 0x3ff);
            }
        case 2:
            data->turnData.timer--;
            if (data->turnData.timer == 0) {
                self->phase = 1;
            }
            break;
    }
    TurnEntityToward((EntityBody *)self, self->moveHeading, 64);
    MovePositionAtHeading(&self->position.coordinates, self->rotation.heading, 0, 0, self->velocity.z);
    if ((data->wallHits & (TOWNSPERSON_CONTACT_WALL_X | TOWNSPERSON_CONTACT_WALL_Z)) != 0) {
        self->moveHeading = self->rotation.heading;
        data->turnData.timer = 32;
    }
    if (((data->sight & SIGHT_CHECK_DONE) != 0) && ((data->sight & SIGHT_CHECK_BLOCKED) == 0)) {
        self->step = 2;
        ENTITY_RESET_PHASE(self);
    }
}

/* 0x800ED930 */
CollisionShape g_townspersonSulphurBottomCollisionShapes[4] = {
    { -32, 32, -160, 0, -32, 32 },
    { -32, 32, -160, 0, -32, 32 },
    { -32, 32, -160, 0, -32, 32 },
    { -32, 32, -160, 0, -32, 32 },
};

/* 0x800ED960 */
ModelShadow g_townspersonSulphurBottomModels[4] = {
    { 10, 48, 352 },
    { 20, 48, 352 },
    { 11, 48, 352 },
    { 21, 48, 352 },
};

extern ActorFunc g_townspersonYosyonkeVariant1States[2];

/* 0x800E93EC */
void UpdateTownsperson_YosyonkeVariant1(Actor *self)
{
    TownspersonWandererData *data;
    int behavior;
    short angle;
    short pitch;
    PartPosition *headPosition;
    int delta;
    EntityStats *stats;

    data = TOWNSPERSON_WANDERER_DATA(self);
    self->spawn.settings.spawnSetting = 0;
    g_townspersonYosyonkeVariant1States[self->state](self);
    if ((self->flags & ENTITY_ACTIVE) == 0) {
        return;
    }
    if (self->animation == self->previousAnimation) {
        AdvancePrimaryAnimationFrame(self);
    } else {
        SetPrimaryAnimationFrame(self, (uint32_t)self->animation, 0);
    }
    if ((data->behavior & 0x20) != 0) {
        angle = self->headTurnData.headTurn;
        if (angle < 0) {
            self->headTurnData.headTurn = angle + 64;
            if ((short)(angle + 64) > 0) {
                self->headTurnData.headTurn = 0;
            }
        } else {
            self->headTurnData.headTurn = angle - 64;
            if ((short)(angle - 64) < 0) {
                self->headTurnData.headTurn = 0;
            }
        }
        angle = self->headPitchData.headPitch;
        if (angle < 0) {
            self->headPitchData.headPitch = angle + 64;
            if ((short)(angle + 64) > 0) {
                self->headPitchData.headPitch = 0;
            }
        } else {
            self->headPitchData.headPitch = angle - 64;
            if ((short)(angle - 64) < 0) {
                self->headPitchData.headPitch = 0;
            }
        }
    } else {
        delta = ratan2(self->position.coordinates.x.value - g_player.position.coordinates.x.value,
                       self->position.coordinates.z.value - g_player.position.coordinates.z.value) &
                ANGLE_MASK;
        delta = ((self->rotation.heading + self->headTurnData.headTurn) & ANGLE_MASK) - delta;
        if ((uint32_t)(delta + 2048) > 4096) {
            delta = (-delta ^ 0xfff) + 1;
        }
        angle = self->headTurnData.headTurn;
        if (delta < -32) {
            self->headTurnData.headTurn = angle + 64;
            if ((short)(angle + 64) > 768) {
                self->headTurnData.headTurn = 768;
            }
        } else if (delta > 32) {
            self->headTurnData.headTurn = angle - 64;
            if ((short)(angle - 64) < -768) {
                self->headTurnData.headTurn = -768;
            }
        }
        delta = self->headPitchData.headPitch +
                ((self->position.coordinates.y.parts.units - g_player.position.coordinates.y.parts.units) >> 1);
        pitch = self->headPitchData.headPitch;
        if (delta < -32) {
            self->headPitchData.headPitch = pitch + 64;
            if ((short)(pitch + 64) > 512) {
                self->headPitchData.headPitch = 512;
            }
        } else if (delta > 32) {
            self->headPitchData.headPitch = pitch - 64;
            if ((short)(pitch - 64) < -512) {
                self->headPitchData.headPitch = -512;
            }
        }
    }
    g_poseParts[1].pitch += self->headPitchData.headPitch;
    g_poseParts[1].heading += self->headTurnData.headTurn;
    UpdateAnimationRootTransform(self);
    behavior = data->behavior;
    stats = g_entityStats[self->type];
    headPosition = GetModelPartPosition(self, 0);
    data->hit.flags = 0;
    data->hit.x = self->previousPosition.x.parts.units;
    data->hit.z = self->previousPosition.z.parts.units;
    if ((behavior & TOWNSPERSON_IGNORES_EXAMINE) == 0) {
        if ((behavior & 0x10) == 0) {
            AddHitSphere(&headPosition->x, &data->hit, (uint32_t)self->index << 24 | 0x408010, HIT_NO_DANGER_WARNING);
        } else {
            AddHitSphere(&headPosition->x, &data->hit, (uint32_t)self->index << 24 | 0x408014,
                         stats->stunDamage | (HIT_NO_DANGER_WARNING | HIT_BODY));
        }
    }
    AddShadow((struct EntityBody *)self, 48, 352, 0);
    QueueCollisionProbe(self, 0, -1, 0);
}

/* 0x800E92C4 */
void PickRandomRouteTurn(Actor *self)
{
    uint32_t junction;
    /* Dead code - this stack space is never used. */
    uint8_t unused[16];
    TownspersonData *data = TOWNSPERSON_DATA(self);
    if (((signed char)self->spawn.settings.spawnSetting2 & 0x80) == 0) {
        junction = self->spawn.settings.spawnSetting2 & 7;
        switch (junction) {
            case 0:
            case 4:
                data->lookMode = 1;
                break;
            case 1:
            case 2:
            case 5:
            case 6:
                data->lookMode = g_routeTurnChoices[junction][NEXT_RANDOM2() & 7];
                break;
        }
    }
}

/* 0x800EC114 */
void UpdateTownsperson_YosyonkeAVariant2(Actor *self)
{
    TownspersonYosyonkeAData *data;
    int behavior;
    uint32_t noLockOn;
    short headAngle;
    short oldHeadAngle;
    PartAngles *headPose;
    short headYaw;
    uint32_t headingToPlayer;
    PartPosition *headPosition;
    int difference;
    data = TOWNSPERSON_YOSYONKE_A_DATA(self);
    self->spawn.settings.spawnSetting = 0;
    g_townspersonYosyonkeAVariant2States[self->state](self);
    if ((self->flags & ENTITY_ACTIVE) == 0) {
        return;
    }
    if (self->animation == self->previousAnimation) {
        AdvancePrimaryAnimationFrame(self);
    } else {
        SetPrimaryAnimationFrame(self, self->animation, 0);
    }
    if ((data->behavior & 0x20) != 0) {
        oldHeadAngle = self->headTurnData.headTurn;
        if (oldHeadAngle < 0) {
            self->headTurnData.headTurn = oldHeadAngle + 64;
            if ((short)(oldHeadAngle + 64) > 0) {
                self->headTurnData.headTurn = 0;
            }
        } else {
            self->headTurnData.headTurn = oldHeadAngle - 64;
            if ((short)(oldHeadAngle - 64) < 0) {
                self->headTurnData.headTurn = 0;
            }
        }
        oldHeadAngle = self->headPitchData.headPitch;
        if (oldHeadAngle < 0) {
            self->headPitchData.headPitch = oldHeadAngle + 64;
            if ((short)(oldHeadAngle + 64) > 0) {
                self->headPitchData.headPitch = 0;
            }
        } else {
            self->headPitchData.headPitch = oldHeadAngle - 64;
            if ((short)(oldHeadAngle - 64) < 0) {
                self->headPitchData.headPitch = 0;
            }
        }
    } else {
        headingToPlayer = ratan2(self->position.components.x.value - g_player.position.components.x.value,
                                 self->position.components.z.value - g_player.position.components.z.value) &
                          ANGLE_MASK;
        if ((data->behavior & 0x10) != 0) {
            headingToPlayer -= 384;
        }
        difference =
            ((self->rotation.heading + self->headTurnData.headTurn) & ANGLE_MASK) - (headingToPlayer & ANGLE_MASK);
        if (difference + 2048U > 4096) {
            difference = (-difference ^ 0xfffU) + 1;
        }
        headYaw = self->headTurnData.headTurn;
        if (difference < -32) {
            self->headTurnData.headTurn = headYaw + 64;
            if (self->headTurnData.headTurn > 768) {
                self->headTurnData.headTurn = 768;
            }
        } else if (difference > 32) {
            self->headTurnData.headTurn = headYaw - 64;
            if (self->headTurnData.headTurn < -768) {
                self->headTurnData.headTurn = -768;
            }
        }
        difference = self->headPitchData.headPitch +
                     ((self->position.components.y.parts.units - g_player.position.components.y.parts.units) >> 1);
        if ((data->behavior & 0x10) != 0) {
            difference -= 192;
        }
        headAngle = self->headPitchData.headPitch;
        if (difference < -16) {
            self->headPitchData.headPitch = headAngle + 32;
            if (self->headPitchData.headPitch > ANGLE_45) {
                self->headPitchData.headPitch = ANGLE_45;
            }
        } else if (difference > 16) {
            self->headPitchData.headPitch = headAngle - 32;
            if (self->headPitchData.headPitch < -ANGLE_45) {
                self->headPitchData.headPitch = -ANGLE_45;
            }
        }
    }
    headPose = &g_pose.parts[1];
    headPose->pitch += self->headPitchData.headPitch;
    headPose->heading += self->headTurnData.headTurn;
    UpdateAnimationRootTransform(self);
    behavior = data->behavior;
    headPosition = GetModelPartPosition(self, 0);
    data->hit.flags = 0;
    data->hit.x = self->previousPosition.x.parts.units;
    data->hit.z = self->previousPosition.z.parts.units;
    if ((behavior & TOWNSPERSON_IGNORES_EXAMINE) == 0) {
        noLockOn = ((behavior & 0x80) != 0) << 19;
        AddHitSphere(&headPosition->x, &data->hit,
                     ((uint32_t)self->index << 24) | ((noLockOn | HIT_CLASS_OBJECT) & 0x00ffffffu) |
                         (HIT_RECORD_ATTACKER_DIRECTION | 0xa),
                     (HIT_NO_DANGER_WARNING | HIT_BODY | HIT_TOUCH));
    }
    AddShadow((EntityBody *)self, 48, 352, 0);
    QueueCollisionProbe(self, 1, -1, 0);
}

/* 0x800E8A70 */
void GetEntityPositionSnapped(uint32_t entityId, short *position)
{
    EntityBody *object;
    int actorIndex;
    object = 0;
    switch (GetEntityPool(entityId)) {
        case 0:
            object = (EntityBody *)&g_player;
            position[1] = g_player.partPositions[1].y >> g_mapScaleShift;
            break;
        case 0x20:
            actorIndex = entityId - ACTOR_FIRST_INDEX;
            object = (EntityBody *)&g_actors[actorIndex];
            position[1] = GetModelPartPosition(object, 1)->y >> g_mapScaleShift;
            break;
    }
    position[0] = object->position.components.x.parts.units;
    position[1] &= ~0x1f;
    position[2] = object->position.components.z.parts.units;
}

/* 0x800E7690 */
void Townsperson_RunBehaviorSteps(Actor *self)
{
    int dialogueMode;
    TownspersonData *data = TOWNSPERSON_DATA(self);
    int result;
    if (((data->behavior & TOWNSPERSON_IGNORES_BUMPS) == 0) && (self->touchedEntity != 0)) {
        result = IsTouchedEntityPlayer(self);
        if (result != 0) {
            data->partner = self->touchedEntity;
            self->step = 4;
            ENTITY_RESET_PHASE(self);
        }
    }
    if ((data->behavior & TOWNSPERSON_IGNORES_EXAMINE) == 0) {
        result = IsPlayerExaminingEntity(self);
        if ((result != 0) && (g_dialogueEvent.active == 0)) {
            if (self->spawn.settings.spawnSetting2 & 0x40)
                dialogueMode = 0x10;
            else
                dialogueMode = 0;
            BeginDialogueWithEntity((EntityBody *)self, dialogueMode, 0, (uint16_t)self->spawn.settings.spawnSetting4);
            self->step = 2;
            ENTITY_RESET_PHASE(self);
        }
    }
    g_townspersonBehaviorSteps[self->step](self);
    Townsperson_LookByMode(self);
    if (data->lookHoldTimer != 0) {
        data->lookHoldTimer--;
        data->headTiltData.tilt.goalTurn = 0;
        data->headTiltData.tilt.goalTilt = 0;
    }
    Townsperson_StepHeadTurnTowardGoal(self, data);
    Townsperson_StepHeadTiltTowardGoal(self, data);
}

extern ActorSceneFunc g_townspersonKimotomaESteps[];

/* 0x800E8C34 */
void Townsperson_KimotomaEVariant1_RunStep(Actor *self)
{
    g_townspersonKimotomaESteps[self->step](self, &g_eventScene);
}

/* 0x800E7894 */
void CheckFacingNearbyTarget(Actor *self, TownspersonData *data)
{
    short selfPosition[4], targetPosition[4];
    int angle;
    GetEntityPositionSnapped(self->index, selfPosition);
    GetEntityPositionSnapped(data->lookTarget, targetPosition);
    if (GetDistanceXZShort(selfPosition, targetPosition) < 512) {
        angle = GetHeadingToShort(targetPosition, selfPosition);
        angle = ShortestAngleDelta12(self->rotation.heading, angle);
        if ((uint32_t)(angle + 256) < ANGLE_45)
            data->lookMode = 5;
    }
}

/* 0x800EC8B0 */
int MoveAndBounceOffFloor(Actor *self, uint32_t heading)
{
    if (TOWNSPERSON_YOSYONKE_A_DATA(self)->contact & 4) {
        self->velocity.y = -self->velocity.y >> 1;
        self->velocity.z >>= 1;
        self->rotation.pitch = 0;
        self->airborne = 1;
        PlaySoundAt(SOUND_BOUNCE_OFF_FLOOR, &self->position.coordinates);
        return 1;
    }
    MovePositionAtHeading(&self->position.coordinates, heading, 0, self->velocity.y, self->velocity.z);
    self->velocity.y += self->acceleration.y;
    return 0;
}

/* 0x800E8B48 */
int IsTouchedEntityPlayer(Actor *self)
{
    return GetEntityPool(self->touchedEntity->index) == 0;
}

/* 0x800E84DC */
void Townsperson_WatchPlayerWhileNear(Actor *self)
{
    TownspersonData *data = TOWNSPERSON_DATA(self);
    Player *player = &g_player;
    int distance, angle;
    /* Dead code - this stack space is never used. */
    uint8_t unused[8];
    if (!self->phase) {
        self->animation = 0;
        if (!(self->spawn.settings.spawnSetting2 & 0x20))
            data->lookMode = 1;
        else
            data->lookMode = 2;
        data->behavior = TOWNSPERSON_CHECK_COLLISION;
        ENTITY_START_PHASE(self, 1);
    }
    if (data->lookHoldTimer)
        data->lookHoldTimer = 60;
    distance = GetEntityDistance((struct EntityBody *)self, (struct EntityBody *)player);
    angle = GetHeadingTo(&player->position.coordinates, &self->position.coordinates);
    angle = ShortestAngleDelta12(self->rotation.heading, angle);
    if (distance > 384 || (uint32_t)(angle + 640) > 1280) {
        data->lookHoldTimer = 0;
        Townsperson_ChooseInitialState(self);
    }
}

/* 0x800E77BC */
void Townsperson_WalkAndLookAround(Actor *self)
{
    /* Dead code - this stack space is never used. */
    uint8_t unused[16];
    EntityBody *player = &g_playerEntity;
    TownspersonData *data = TOWNSPERSON_DATA(self);
    g_townspersonWalkPhases[self->phase](self);
    if (data->lookTarget)
        CheckFacingNearbyTarget(self, data);
    else if (data->lookMode == 5)
        PickRandomRouteTurn(self);
    if (GetEntityDistance((EntityBody *)self, player) < 256) {
        int angle = GetHeadingTo(&player->position.coordinates, &self->position.coordinates);
        angle = ShortestAngleDelta12(self->rotation.heading, angle);
        if ((uint32_t)(angle + ANGLE_45) < ANGLE_90) {
            self->step = 3;
            ENTITY_RESET_PHASE(self);
        }
    }
}

/* 0x800E86C4 */
void Townsperson_DoNothing(Actor *self)
{
}

/* 0x800E86CC */
void Townsperson_DoNothing2(Actor *self)
{
}

/* 0x800E89F0 */
void Townsperson_LookAtPlayerWhenNear(Actor *self)
{
    int distance;
    int angle;
    /* Dead code - this stack space is never used. */
    uint8_t unused[8];
    TownspersonData *data = TOWNSPERSON_DATA(self);
    EntityBody *player = &g_playerEntity;
    switch (self->phase) {
        case 0:
            self->animation = 0;
            data->behavior = 6;
            ENTITY_START_PHASE(self, 1);
        case 1:
            data->lookMode = 1;
            distance = GetEntityDistance((EntityBody *)self, player);
            if (distance < 256) {
                angle = GetHeadingTo(&player->position.coordinates, &self->position.coordinates);
                angle = ShortestAngleDelta12(self->rotation.heading, angle);
                if ((uint32_t)(angle + 512) < 1024) {
                    ENTITY_START_PHASE(self, 2);
                    break;
                }
            }
            if (data->lookTarget) {
                CheckFacingNearbyTarget(self, data);
            }
            break;
        case 2:
            data->lookMode = 2;
            distance = GetEntityDistance((EntityBody *)self, player);
            angle = GetHeadingTo(&player->position.coordinates, &self->position.coordinates);
            angle = ShortestAngleDelta12(self->rotation.heading, angle);
            if (distance > 384 || (uint32_t)(angle + 640) > 1280) {
                data->lookHoldTimer = 0;
                ENTITY_START_PHASE(self, 1);
            }
            break;
    }
    if (data->lookHoldTimer) {
        data->lookHoldTimer = 60;
    }
}

/* 0x800EC6D0 */
void Townsperson_StandIdleOnce(Actor *actor)
{
    TownspersonYosyonkeAData *data = TOWNSPERSON_YOSYONKE_A_DATA(actor);
    if (!actor->phase) {
        data->behavior = 0;
        actor->animation = 0;
        ENTITY_START_PHASE(actor, 1);
    }
}

/* 0x800E9AC8 */
void IdleUntilPlayerMovesAway(Actor *self)
{
    TownspersonWandererData *data = TOWNSPERSON_WANDERER_DATA(self);
    if (self->phase == 0) {
        data->behavior = 0;
        self->animation = 0;
        ENTITY_START_PHASE(self, 1);
    }
    if (GetDistanceXZ(&g_cachedPlayerPosition, &self->position.coordinates) > 512) {
        self->step = 1;
        ENTITY_RESET_PHASE(self);
    }
}
