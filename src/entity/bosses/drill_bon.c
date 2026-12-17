#include "frame_counter.h"
#include "drill_bon_saul_kada_scene_steps.h"
#include "drill_bon_scene_states.h"
#include "boss_master_tables.h"
#include "struct_copies.h"
#include "angles.h"
#include "actor_state_views.h"
#include "boss_functions.h"
#include "callbacks_entity.h"
#include "common_unit_work.h"
#include "drache_ships.h"
#include "drill_bon.h"
#include "drill_bon_work.h"
#include "drill_bon_steps.h"
#include "effects_small.h"
#include "entity.h"
#include "entity_helpers.h"
#include "entity_stats.h"
#include "entity_views.h"
#include "event_scene.h"
#include "event_scene_views.h"
#include "fixed_point.h"
#include "flag_names.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "geetz_wingtip_trail_work.h"
#include "hangekal.h"
#include "hit_record.h"
#include "hover_gustaff.h"
#include "life_and_energy.h"
#include "map_piece.h"
#include "menu_data.h"
#include "minimap_runtime_state.h"
#include "model_part_transform_views.h"
#include "model_state_views.h"
#include "models_misc.h"
#include "models_props.h"
#include "player.h"
#include "player_position_words.h"
#include "player_struct.h"
#include "player_views.h"
#include "random.h"
#include "render_data.h"
#include "save_state_views.h"
#include "save_summary.h"
#include "scalar_types.h"
#include "scene_data.h"
#include "scene_objects.h"
#include "sera.h"
#include "shop_menu.h"
#include "stage_data.h"
#include "state_tables.h"
#include "struct_copies.h"
#include "tanks.h"
#include "townsperson.h"
#include "weapon_functions.h"
#include "world_functions.h"
#include "sound_names.h"
#include "machine_functions.h"
#include "glyde_drache_drops.h"
#include "scene_actors.h"
#include "machines_small.h"
#include "servbot_mole.h"
#include "hover_gustaff_state_calls.h"
#include "reaverbot_functions.h"
#include "units.h"
#include "entity_allocators.h"
#include "entity_animation_functions.h"
#include "drill_bon_roaming.h"
void SpawnSaulKadaRuinsDoorKeyAtHolderPart();


/* 0x800EAE1C */
void DrillBon_SaulKadaRuinsB_Variant1_WaitUntilHelpingTron(Actor *self)
{
    int helpingTron;
    helpingTron = IsGameFlagSet(FLAG_SAUL_KADA_RUINS_B_HELPING_TRON);
    if (helpingTron != 0) {
        self->step = 1;
        self->phase = 0;
    }
}

/* 0x800F0888 */
void DrillBon_Variant1_HoldItem(Actor *self)
{
    ShortVector point;
    ShortVector carryPoint;

    if (DRILL_BON_DATA(self)->hitData.carry.carrying != 0) {
        point.x = 0;
        point.y = 0;
        point.z = -32;
        TransformPointByModelPart(self, 3, &point, &carryPoint);
        DRILL_BON_DATA(self)->hitData.carry.carriedModel->position.components.x.value = (int)carryPoint.x << 16;
        DRILL_BON_DATA(self)->hitData.carry.carriedModel->position.components.y.value = (int)carryPoint.y << 16;
        DRILL_BON_DATA(self)->hitData.carry.carriedModel->position.components.z.value = (int)carryPoint.z << 16;
    }
}

/* 0x800F1050 */
void DrillBon_Variant3_Init(Actor *self)
{
    int attached;
    attached = AttachEntityModelDefault(self);
    if (attached == 0) {
        RemoveActor(self);
        return;
    }
    self->animation = 15;
    self->previousAnimation = ANIMATION_NONE;
    self->flags |= ENTITY_VISIBLE;
    ACTOR_DATA(self)->velocity.xy = 0;
    ACTOR_DATA(self)->velocity.tail.zAndTypeWork = 0;
    self->rotation.roll = 0;
    self->rotation.pitch = 0;
    self->collisionShape = &g_drillBonVariant3CollisionShape;
    self->state = 1;
    self->step = 0;
}

/* 0x800F003C */
void DrillBon_LaunchArm(Actor *self)
{
    EntityPosition target;
    struct {
        PaddedShortVector point;
        PaddedShortVector spawnPoint;
    } points;
    int r;
    DrillBonData *data = DRILL_BON_DATA(self);

    switch (self->phase) {
        case 0: {
            EntityPosition *playerPosition = &g_player.position;
            r = GetHeadingTo(playerPosition, &self->position.coordinates);
            TurnEntityToward((struct EntityBody *)self, r, 96);
            if ((signed char)IsInFacingArc((struct EntityBody *)self, playerPosition, 128)) {
                self->animation = 7;
                self->phase++;
                data->timer = 20;
                return;
            }
            DrillBon_HoverOverFloor(self);
            return;
        }
        case 1:
            if ((signed char)self->animationStatus < 0) {
                if (data->timer != 0) {
                    data->timer--;
                    return;
                }
                self->animation = 8;
                self->phase++;
                return;
            }
            if (self->animationFrame == 12) {
                points.point.x = -24;
                points.point.y = 93;
                points.point.z = -159;
                TransformPointByModelPart(self, 0, &points.point, &points.spawnPoint);
                SpawnDrillBonLaunchedArmWithSound(self, (short *)&points.spawnPoint,
                                                  (struct EntityRotation *)&self->rotation, 1);
                *(signed char *)&self->parts[2].display |= PART_HIDDEN;
                self->moveHeading = 1;
                *(signed char *)&self->parts[3].display |= PART_HIDDEN;
                *(signed char *)&self->parts[4].display |= PART_HIDDEN;
                *(signed char *)&self->parts[5].display |= PART_HIDDEN;
                return;
            }
            break;
        case 2:
            if ((signed char)self->animationStatus < 0) {
                self->animation = 6;
                self->phase++;
                return;
            }
            break;
        case 3:
        case 4:
            if ((signed char)self->animationStatus < 0) {
                if (self->phase == 3) {
                    self->animation = 2;
                }
                self->phase++;
                return;
            }
            break;
        case 5:
            if ((signed char)self->animationStatus < 0) {
                data->status |= DRILL_BON_ARM_LAUNCHED;
            }
            if (self->moveHeading == 0) {
                self->phase++;
                data->flags &= ~DRILL_BON_ALERTED;
                return;
            }
            {
                DrillBonRoamPoint *roamPoints;
                if (IsInCellArea(&self->position.coordinates, &g_drillBonRoamArea.bounds) == 0) {
                    data->roamPoint = 0;
                    self->headPitchData.roamPoint = 0;
                } else {
                    data->roamPoint = 1;
                    self->headPitchData.roamPoint = 1;
                }
                roamPoints = (DrillBonRoamPoint *)g_drillBonRoamArea.pos;
                target.x.parts.units = roamPoints[data->roamPoint].x;
                target.y.parts.units = roamPoints[data->roamPoint].y;
                target.z.parts.units = roamPoints[data->roamPoint].z;
                r = GetHeadingTo(&target, &self->position.coordinates);
                TurnEntityToward((struct EntityBody *)self, r, 32);
            }
            MoveEntityLocal((struct EntityBody *)self, 0, 0, -128);
            r = MoveEntityWithMapCollision((struct EntityBody *)self);
            if (r & 0xf00) {
                data->timer = self->rotation.heading;
                ReflectAnglesOnCollision(&self->rotation, r);
                {
                    int heading = self->rotation.heading;
                    self->rotation.heading = data->timer;
                    data->timer = heading;
                }
                self->phase++;
                return;
            }
            if (GetEntityFloorHeight((EntityBody *)self) - self->position.components.y.parts.units > 256) {
                self->phase++;
                return;
            }
            DrillBon_HoverOverFloor(self);
            return;
        case 6:
            self->animation = 1;
            data->status &= ~DRILL_BON_ARM_LAUNCHED;
            self->parts[2].display &= ~PART_HIDDEN;
            self->parts[3].display &= ~PART_HIDDEN;
            self->parts[4].display &= ~PART_HIDDEN;
            self->parts[5].display &= ~PART_HIDDEN;
            self->phase++;
            return;
        case 7:
            if ((signed char)self->animationStatus < 0) {
                self->animation = 0;
                data->hoverWave = 0;
                self->step = 0;
                self->phase = 0;
                self->subPhase = 0;
                data->heightData.heights.floorHeight = data->heightData.heights.previousFloorHeight =
                    self->position.components.y.parts.units;
            }
            break;
    }
}

/* 0x800F10CC */
void DrillBon_Variant3_DropKeyAndSink(Actor *self)
{
    uint16_t floorHeight;
    Model *model;
    uint32_t collision;
    signed char part;
    struct {
        PaddedShortVector point;
        PaddedShortVector spawnPoint;
    } points;

    switch (self->step) {
        case 0:
            self->step++;
            return;
        case 1:
            SpawnSaulKadaRuinsDoorKeyAtHolderPart(self);
            for (part = 0; part < 3; part = part + 1) {
                points.point.x = 0;
                points.point.y = 0;
                points.point.z = 0;
                TransformPointByModelPart(self, (uint32_t)g_drillBonVariant3EffectParts[part],
                                          ((uint16_t *)&points.point), &points.spawnPoint);
                model = CreateStageModel();
                if (model != 0) {
                    model->flags = 1;
                    model->type = 3;
                    model->variant = 8;
                    model->spawnFlags |= 2;
                    model->position.components.x.parts.units = (uint16_t)points.spawnPoint.x;
                    model->position.components.y.parts.units = (uint16_t)points.spawnPoint.y;
                    model->position.components.z.parts.units = (uint16_t)points.spawnPoint.z;
                    model->spawn.settings.spawnSetting = 0;
                    model->spawn.settings.spawnSetting2 = 0;
                    model->spawn.values.spawnValue2 = 0;
                }
            }
            self->velocity.y = 0;
            self->step++;
            self->acceleration.y = 64;
            return;
        case 2:
            if (*(signed char *)&self->spawn.settings.spawnSetting != 0) {
                self->position.components.y.parts.units += 6;
                collision = MoveEntityWithMapCollision((struct EntityBody *)self);
                if ((collision & (COLLISION_FLOOR | COLLISION_CEILING)) != 0) {
                    self->step++;
                    floorHeight = GetEntityFloorHeight((struct EntityBody *)self);
                    DRILL_BON_DATA(self)->hitData.landingHeight = floorHeight;
                    return;
                }
            }
            break;
        case 3:
            if ((g_frameCounter & 7) == 0) {
                points.point.x = self->position.components.x.parts.units;
                points.point.y = DRILL_BON_DATA(self)->hitData.landingHeight;
                points.point.z = self->position.components.z.parts.units;
                SpawnFlameTrail((EntityBody *)self, 1, &points.point.x);
            }
            self->position.components.y.parts.units += 6;
    }
}

/* 0x800EEBB8 */
void DrillBon_FallAfterThrow(Actor *self)
{
    uint32_t collision;
    DrillBonData *data = DRILL_BON_DATA(self);
    self->velocity.y += self->acceleration.y;
    MoveEntityLocal((struct EntityBody *)self, 0, self->velocity.y, self->velocity.z);
    collision = DrillBon_MoveWithCollision(self);
    if ((data->contact & DRILL_BON_CONTACT_WALL) != 0) {
        ReflectAnglesOnCollision(&self->rotation, collision);
    }
    if ((data->contact & DRILL_BON_CONTACT_LANDED) != 0) {
        self->subPhase = 0;
        self->velocity.y = -1024;
        self->phase++;
        self->acceleration.y = 128;
        PlaySoundAt(SOUND_DRILL_BON_BOUNCE, &self->position.coordinates);
        if ((data->status & 2) != 0) {
            data->status = 1;
            self->animation = 20;
            self->parts[2].display &= ~PART_HIDDEN;
            return;
        }
        self->animation = 19;
    }
}

/* 0x800F0A48 */
void DrillBon_Variant2_Init(Actor *self)
{
    int variant;
    int attached;
    Model *carried;
    struct {
        PaddedShortVector point;
        PaddedShortVector carryPoint;
    } points;

    attached = AttachEntityModelDefault(self);
    if (attached == 0) {
        RemoveActor(self);
        return;
    }
    variant = self->variant;
    self->flags |= ENTITY_VISIBLE;
    if (variant == 0) {
        self->animation = 0;
    } else if (variant == 1) {
        self->animation = 0;
    } else {
        self->animation = 25;
    }
    self->previousAnimation = ANIMATION_NONE;
    self->velocity.x = 0;
    self->velocity.y = -160;
    variant = self->variant;
    if (variant == 0) {
        self->velocity.z = -256;
    } else if (variant == 1) {
        self->velocity.z = -512;
    } else {
        self->velocity.z = -1024;
    }
    self->rotation.roll = 0;
    self->rotation.pitch = 0;
    self->airborne = 0;
    self->onEntity = 0;
    self->groundEntity = 0;
    self->entityCollision = 0;
    self->collisionShape = 0;
    DRILL_BON_DATA(self)->hitData.hit.flags = 0;
    DRILL_BON_DATA(self)->hitData.animation.animating = 1;
    if (self->variant == 2) {
        carried = CreateStageModel();
        if (carried != 0) {
            carried->flags = 1;
            carried->type = 0x40;
            carried->subtype = 1;
            carried->variant = 0;
            carried->statsRow = 0;
            points.point.x = 0;
            points.point.y = 0;
            points.point.z = -32;
            TransformPointByModelPart(self, 3, &points.point, &points.carryPoint);
            carried->position.components.x.value = (int)points.carryPoint.x * 0x10000;
            carried->position.components.y.value = (int)points.carryPoint.y * 0x10000;
            carried->position.components.z.value = (int)points.carryPoint.z * 0x10000;
            carried->rotation.pitch = 0;
            carried->rotation.heading = 0;
            carried->rotation.roll = 0;
            carried->spawn.settings.spawnSetting = 0;
            RUINS_KEY_DATA(carried)->activity.scene.sceneHolder = (Model *)self;
        }
    }
    self->state = 1;
    self->step = 0;
    ENTITY_RESET_PHASE(self);
}

/* 0x800ED9E8 */
void UpdateDrillBon(Actor *self)
{
    DrillBonData *data = (DrillBonData *)&self->data;
    self->previousAnimation = self->animation;
    self->previousPosition = self->position.coordinates;
    SAVE_PREVIOUS_FACING(self);
    self->wasAirborne = self->airborne;
    self->wasOnEntity = self->onEntity;
    if ((data->flags & DRILL_BON_BURNING) != 0) {
        self->spawn.settings.spawnSetting = 0x1f;
        self->tint = 0x421f;
    } else {
        self->spawn.settings.spawnSetting = 0x10;
        self->tint = ENTITY_TINT_NORMAL;
    }
    g_drillBonStates[self->state](self);
    if (self->animation == self->previousAnimation) {
        if ((data->flags & 1) == 0) {
            AdvancePrimaryAnimationFrame(self);
        } else {
            ProcessPrimaryAnimationFrame(self);
        }
    } else {
        SetPrimaryAnimationFrame(self, (uint32_t)self->animation, 0);
    }
    if ((data->flags & DRILL_BON_DRILL_SPINNING) != 0) {
        g_poseParts[0].heading += data->hoverWave;
        if (self->pitchSpeed == 0) {
            PlaySoundAt(SOUND_DRILL_BON_HOVER, &self->position.coordinates);
            self->pitchSpeed = 10;
        } else {
            self->pitchSpeed--;
        }
    }
    UpdateAnimationRootTransform(self);
    if ((self->flags & ENTITY_VISIBLE) != 0) {
        AddShadow((struct EntityBody *)self, 96, 192, 0);
    }
}

/* 0x800F0C08 */
void DrillBon_Variant2_DriveAndDescend(Actor *self, EventScene *scene)
{
    DrillBonData *data = (DrillBonData *)&self->data;
    switch (self->step) {
        case 0:
            MoveEntityLocal((struct EntityBody *)self, 0, 0, self->velocity.z);
            if (scene->cue == 4) {
                self->velocity.z = -768;
                if (scene->cue == 4 && scene->cueTime == 10) {
                    self->step = 1;
                }
            }
            break;
        case 1:
            MoveEntityLocal((struct EntityBody *)self, 0, self->velocity.y, self->velocity.z);
            data->hitData.hit.flags++;
            if (data->hitData.hit.flags < 90) {
                if (data->hitData.hit.flags > 44) {
                    self->rotation.heading -= 28;
                } else if (data->hitData.hit.flags > 7) {
                    self->rotation.heading += 16;
                }
            }
            if (scene->cue == 5 && scene->cueTime == 1) {
                FIObjectPlaced(self); /* frame interpolation */
                self->position.components.x.parts.units = 512;
                self->position.components.y.parts.units = -1408;
                self->position.components.z.parts.units = 2560;
                self->rotation.heading = 0;
                self->step = 2;
                data->hitData.hit.flags = 0;
            }
            break;
        case 2:
            self->position.components.y.parts.units += 12;
            data->hitData.hit.flags++;
            if (data->hitData.hit.flags > 28) {
                self->step = 3;
            }
            break;
    }
}

/* 0x800EE838 */
void DrillBon_Die(Actor *self)
{
    Model *puff;
    DrillBonData *data = DRILL_BON_DATA(self);
    struct {
        short point[4];
        short spawnPoint[4];
    } points;
    switch (self->phase) {
        case 0:
            if ((data->status & 1) != 0) {
                self->animation = 13;
                self->phase = 2;
                data->timer = 30;
                return;
            }
            self->animation = 14;
            self->phase++;
            break;
        case 1:
            if (*(signed char *)&self->animationStatus < 0) {
                self->animation = 15;
                self->phase++;
                data->timer = 30;
                return;
            }
            break;
        case 2:
            if ((*(signed char *)&self->animationStatus < 0) && (data->timer != 0)) {
                data->timer--;
                points.point[2] = 0;
                points.point[1] = 0;
                points.point[0] = 0;
                TransformPointByModelPart(self, 1, points.point, points.spawnPoint);
                puff = CreateCommonModel();
                if (puff != 0) {
                    puff->flags = 1;
                    puff->type = 7;
                    puff->variant = 0;
                    puff->spawnFlags |= 2;
                    puff->position.components.x.parts.units = (uint16_t)points.spawnPoint[0];
                    puff->position.components.y.parts.units = (uint16_t)points.spawnPoint[1];
                    puff->position.components.z.parts.units = (uint16_t)points.spawnPoint[2];
                    puff->spawn.values.spawnValue = 128;
                    puff->spawn.values.spawnValue2 = 0;
                }
                self->state = 2;
            }
            if ((g_frameCounter & 3) == 0) {
                points.point[2] = 0;
                points.point[1] = 0;
                points.point[0] = 0;
                NEXT_RANDOM2();
                TransformPointByModelPart(self, g_randomSeed & 7, points.point, ((uint16_t *)points.spawnPoint));
                puff = CreateCommonModel();
                if (puff != 0) {
                    puff->flags = 1;
                    puff->type = 8;
                    puff->variant = 0;
                    puff->spawnFlags |= 2;
                    puff->position.components.x.parts.units = (uint16_t)points.spawnPoint[0];
                    puff->position.components.y.parts.units = (uint16_t)points.spawnPoint[1];
                    puff->position.components.z.parts.units = (uint16_t)points.spawnPoint[2];
                    puff->spawn.values.spawnValue = 96;
                    puff->spawn.values.spawnValue2 = 40;
                    return;
                }
            }
            break;
    }
}

/* 0x800F0584 */
void DrillBon_HoverOverFloor(Actor *self)
{
    DrillBonData *data = DRILL_BON_DATA(self);
    short *height = &self->position.components.y.parts.units;
    short oldHeight;
    short hoverWave;
    oldHeight = *height;
    *height = data->heightData.heights.floorHeight;
    data->heightData.heights.floorHeight = GetEntityFloorHeight((EntityBody *)self) - 192;
    *height = data->heightData.heights.floorHeight - data->heightData.heights.previousFloorHeight + oldHeight;
    hoverWave = data->hoverWave + 204;
    data->hoverWave = hoverWave;
    data->heightData.heights.previousFloorHeight = data->heightData.heights.floorHeight;
    if (hoverWave > 0xfff) {
        data->hoverWave = 0;
        *height = data->heightData.heights.floorHeight;
    }
    data->hoverWave &= 0xfff;
    MoveEntityLocal((struct EntityBody *)self, 0, rcossin_tbl[(data->hoverWave & 0xfff) * 2] >> 6, 0);
}

/* 0x800EE188 */
void DrillBon_SetAirborne(Actor *self)
{
    self->step = 1;
    self->airborne = 1;
}

/* 0x800F0F78 */
void UpdateDrillBon_Variant3(Actor *self)
{
    self->previousAnimation = self->animation;
    self->previousPosition = self->position.coordinates;
    SAVE_PREVIOUS_FACING(self);
    g_drillBonVariant3States[self->state](self);
    if (self->animation == self->previousAnimation) {
        StepPrimaryAnimation(self);
    } else {
        SetPrimaryAnimationFrameAndUpdate(self, self->animation, 0);
    }
    if ((self->flags & ENTITY_VISIBLE) != 0) {
        AddShadow((struct EntityBody *)self, 96, 192, 0);
    }
}

/* 0x800F0648 */
void UpdateDrillBon_Variant1(Actor *self)
{
    self->previousAnimation = self->animation;
    self->previousPosition = self->position.coordinates;
    SAVE_PREVIOUS_FACING(self);
    self->wasAirborne = self->airborne;
    self->wasOnEntity = self->onEntity;
    self->tint = ENTITY_TINT_NORMAL;
    g_drillBonVariant1States[self->state](self, &g_eventScene);
    if ((self->flags & ENTITY_ACTIVE) != 0) {
        if (self->animation == self->previousAnimation) {
            StepPrimaryAnimation(self);
        } else {
            SetPrimaryAnimationFrameAndUpdate(self, self->animation, 0);
        }
    }
    if ((self->flags & ENTITY_VISIBLE) != 0) {
        AddShadow((struct EntityBody *)self, 128, 192, 0);
    }
}

/* 0x800F0924 */
void UpdateDrillBon_Variant2(Actor *self)
{
    DrillBonData *data;
    self->previousAnimation = self->animation;
    data = DRILL_BON_DATA(self);
    self->previousPosition = self->position.coordinates;
    SAVE_PREVIOUS_FACING(self);
    self->wasAirborne = self->airborne;
    self->wasOnEntity = self->onEntity;
    self->tint = ENTITY_TINT_NORMAL;
    g_drillBonVariant2States[self->state](self, &g_eventScene);
    if ((self->flags & ENTITY_ACTIVE) != 0) {
        if (self->animation == self->previousAnimation) {
            if (data->hitData.animation.animating != 0) {
                StepPrimaryAnimation(self);
            }
        } else {
            SetPrimaryAnimationFrameAndUpdate(self, self->animation, 0);
        }
    }
    if ((self->flags & ENTITY_VISIBLE) != 0) {
        AddShadow((struct EntityBody *)self, 128, 192, 0);
    }
}

/* 0x800F0DA0 */
void DrillBon_Variant2_DriveAndTurn(Actor *self, struct EventScene *context)
{
    DrillBonData *data = (DrillBonData *)&self->data;
    if (self->step == 0) {
        MoveEntityLocal((struct EntityBody *)self, 0, 0, self->velocity.z);
        data->hitData.hit.flags++;
        if ((data->hitData.hit.flags < 82) && (50 < data->hitData.hit.flags)) {
            self->rotation.heading += 16;
        }
        if (120 < (data->hitData.hit.flags)) {
            self->step++;
        }
    }
}

/* 0x800F0E2C */
void DrillBon_Variant2_SpinAndDriveOff(Actor *self, EventScene *scene)
{
    DrillBonData *data;
    data = (DrillBonData *)&self->data;
    switch (self->step) {
        case 0:
            if (scene->cueTime == 83) {
                data->hitData.animation.animating = 0;
                self->step++;
            }
            break;
        case 1:
            if ((scene->cue == 1) && (scene->cueTime == 10)) {
                data->hitData.animation.animating = 1;
                self->animation = 0;
                self->step++;
            }
            break;
        case 2:
            if (scene->cue == 4) {
                self->animation = 15;
                self->step++;
            }
            break;
        case 3:
            self->rotation.heading += 64;
            if (++data->hitData.hit.flags > 31) {
                data->hitData.hit.flags = 0;
                self->step++;
            }
            break;
        case 4:
            MoveEntityLocal((struct EntityBody *)self, 0, 0, self->velocity.z);
            if (++data->hitData.hit.flags > 60) {
                data->hitData.hit.flags = 0;
                self->step++;
            }
            break;
        case 5:
            break;
    }
}

/* 0x800F0754 */
void DrillBon_Variant1_Init(Actor *self)
{
    int attached;
    Model *carried;
    struct {
        short point[4];
        short carryPoint[4];
    } vectors;
    DrillBonData *data;

    attached = AttachEntityModelDefault(self);
    if (attached == 0) {
        RemoveActor(self);
        return;
    }
    data = DRILL_BON_DATA(self);
    self->flags |= ENTITY_VISIBLE;
    self->animation = 0;
    self->previousAnimation = ANIMATION_NONE;
    ACTOR_DATA(self)->velocity.xy = 0;
    ACTOR_DATA(self)->velocity.tail.zAndTypeWork = 0;
    self->rotation.roll = 0;
    self->rotation.pitch = 0;
    self->airborne = 0;
    self->onEntity = 0;
    self->groundEntity = 0;
    self->entityCollision = 0;
    self->collisionShape = 0;
    data->hitData.carry.carrying = 0;
    carried = CreateStageModel();
    if (carried != 0) {
        carried->flags = 1;
        carried->type = 0x40;
        carried->subtype = 0;
        carried->variant = 0;
        carried->statsRow = 0;
        vectors.point[0] = 0;
        vectors.point[1] = 0;
        vectors.point[2] = -32;
        TransformPointByModelPart(self, 3, vectors.point, vectors.carryPoint);
        carried->position.components.x.value = (int)vectors.carryPoint[0] << 16;
        carried->position.components.y.value = (int)vectors.carryPoint[1] << 16;
        carried->position.components.z.value = (int)vectors.carryPoint[2] << 16;
        carried->rotation.pitch = 0;
        carried->rotation.heading = 0;
        carried->rotation.roll = 0;
        carried->spawn.settings.spawnSetting = 0;
        data->hitData.carry.carriedModel = carried;
        data->hitData.carry.carrying = 1;
    }
    self->state = 1;
    self->step = 0;
    ENTITY_RESET_PHASE(self);
}

/* 0x800EC3D0 */
void DrillBon_SaulKadaRuinsB_Variant2_TurnOnCues(Actor *self, EventScene *scene)
{
    uint8_t cue;
    cue = scene->cue;
    switch (cue) {
        case 2:
            if ((5 < scene->cueTime) && (scene->cueTime < 15)) {
                self->rotation.heading += 64;
            }
            break;
        case 4:
            if ((60 < scene->cueTime) && (scene->cueTime < 70)) {
                self->rotation.heading += 128;
                return;
            }
            break;
        case 10:
            if (((650 < scene->cueTime)) && ((scene->cueTime < 674))) {
                self->rotation.heading -= 64;
                return;
            }
            break;
    }
}

/* 0x800EC494 */
void DrillBon_SaulKadaRuinsB_Variant2_TurnAndDriveOff(Actor *self, EventScene *scene)
{
    switch (scene->cue) {
        case 2:
            if ((280 < scene->cueTime) && (scene->cueTime < 290)) {
                self->rotation.heading -= 64;
                return;
            }
            break;
        case 4:
            if ((10 < scene->cueTime) && (scene->cueTime < 30)) {
                self->rotation.heading -= 64;
                return;
            }
            break;
        case 6:
            if (scene->cueTime == 1) {
                FIObjectPlaced(self); /* frame interpolation */
                self->position.components.x.parts.units = -1024;
                self->position.components.z.parts.units = -768;
                self->rotation.heading = ANGLE_180;
                self->velocity.z = -256;
            }
            MoveEntityLocal((struct EntityBody *)self, 0, 0, self->velocity.z);
            return;
        case 7:
            self->state = 2;
    }
}

/* 0x800EC580 */
void DrillBon_SaulKadaRuinsB_Variant2_TurnAround(Actor *self, EventScene *scene)
{
    switch (scene->cue) {
        case 0:
            if ((25 < scene->cueTime) && (scene->cueTime < 50)) {
                self->rotation.heading += 64;
            }
            break;
        case 1:
            if (((self->step == 0)) && ((scene->cueTime == 1))) {
                self->rotation.heading = ANGLE_180;
                self->step++;
                return;
            }
            break;
    }
}

/* 0x800EC308 */
void DrillBon_SaulKadaRuinsB_Variant2_Init(Actor *self)
{
    uint8_t oldFlags;
    int attached;
    attached = AttachEntityModelDefault(self);
    if (attached == 0) {
        RemoveActor(self);
        return;
    }
    oldFlags = self->flags;
    self->previousAnimation = ANIMATION_NONE;
    self->velocity.y = -160;
    self->flags = oldFlags | ENTITY_VISIBLE;
    self->animation = 0;
    self->velocity.x = 0;
    self->velocity.z = 0;
    self->airborne = 0;
    self->onEntity = 0;
    self->groundEntity = 0;
    self->entityCollision = 0;
    self->collisionShape = 0;
    HOVER_GUSTAFF_DATA(self)->hit.flags = 0;
    self->state = 1;
    self->step = 0;
    ENTITY_RESET_PHASE(self);
}

/* 0x800EB518 */
void DrillBon_SaulKadaRuinsB_Variant1_FlinchAndRecoverHeight(Actor *self)
{
    HoverGustaffData *data = HOVER_GUSTAFF_DATA(self);
    switch (self->phase) {
        case 0:
            self->animation = 13;
            self->phase++;
            break;
        case 1:
            if ((signed char)self->animationStatus < 0) {
                data->statusData.bytes.statusLow &= 0xfd;
                if (self->position.components.y.parts.units != -512) {
                    if (self->position.components.y.parts.units < -512) {
                        data->statusData.bytes.statusLow |= 0x20;
                    } else {
                        data->statusData.bytes.statusLow &= 0xdf;
                    }
                    self->animation = 0;
                    self->phase++;
                    return;
                }
                self->step = 1;
                self->phase = 0;
                self->animation = 0;
                return;
            }
            break;
        case 2:
            if ((data->statusData.bytes.statusLow & 0x20) != 0) {
                if (self->position.components.y.parts.units <= -512) {
                    self->velocity.y += 4;
                } else {
                    self->velocity.y = 0;
                    self->position.components.y.parts.units = -512;
                    self->step = 1;
                    self->phase = 0;
                }
            } else if (self->position.components.y.parts.units <= -512) {
                if (self->velocity.y < 0) {
                    self->velocity.y += 20;
                } else {
                    self->velocity.y = 0;
                    data->statusData.bytes.statusLow |= 0x20;
                }
            } else {
                self->velocity.y -= 20;
            }
            MoveEntityLocal((struct EntityBody *)self, 0, self->velocity.y, self->velocity.z);
            MoveEntityWithMapCollision((struct EntityBody *)self);
            break;
    }
}

/* 0x800EECA0 */
void DrillBon_BounceAndLand(Actor *self)
{
    DrillBonData *data;
    EntityPosition *position;
    uint16_t cell;
    int result;
    PaddedShortVector spawnPoint;
    data = (DrillBonData *)&self->data;

    if (self->subPhase < 2) {
        self->velocity.y += self->acceleration.y;
        MoveEntityLocal((struct EntityBody *)self, 0, self->velocity.y, self->velocity.z);
        result = DrillBon_MoveWithCollision(self);
        if (data->contact & DRILL_BON_CONTACT_WALL) {
            ReflectAnglesOnCollision(&self->rotation, result);
        }
        if (data->contact & DRILL_BON_CONTACT_LANDED) {
            if (self->subPhase == 0) {
                self->velocity.y = -(self->velocity.y / 2);
                self->subPhase++;
                PlaySoundAt(SOUND_DRILL_BON_BOUNCE, &self->position.coordinates);
            } else {
                self->subPhase++;
                position = &self->position.coordinates;
                data->flags &= ~DRILL_BON_FALLING;
                cell = *(uint16_t *)&GetMapCellAt(position)->attribute;
                if ((cell & 0x4000) != 0 && ((cell & 0x1f) - 5U) < 4U) {
                    data->timer = 30;
                    data->status |= DRILL_BON_SINKING;
                    PlaySoundAt(SOUND_SINK_SPLASH, position);
                    PlaySoundAt(SOUND_DRILL_BON_HIT_FLOOR, position);
                } else {
                    PlaySoundAt(SOUND_DRILL_BON_BOUNCE, position);
                    PlaySoundAt(SOUND_DRILL_BON_HIT_FLOOR, position);
                }
            }
        }
    } else if (data->status & DRILL_BON_SINKING) {
        result = GetEntityFloorHeight(self);
        if (result + 64 < self->position.components.y.parts.units) {
            if (data->timer == 0) {
                self->extraCollisionShapes = g_drillBonExtraCollisionShapes;
                self->step = 4;
                self->phase = 1;
                self->subPhase = 0;
                if (self->moveHeading != 0) {
                    self->spawn.settings.spawnSetting2 = 1;
                } else {
                    self->spawn.settings.spawnSetting2 = 0;
                }
                self->animation = 21;
            } else {
                data->timer--;
            }
        } else {
            data->flags |= DRILL_BON_BURNING;
            self->position.components.y.parts.units += 2;
        }
        if ((g_frameCounter & 7) == 0) {
            spawnPoint.x = self->position.components.x.parts.units;
            spawnPoint.y = result;
            spawnPoint.z = self->position.components.z.parts.units;
            SpawnFlameTrail((EntityBody *)self, 1, &spawnPoint.x);
        }
        if (AddEntityLife(self, -2) != 0) {
            SetGameFlag(FLAG_DRILL_BON_FIGHT_OVER);
            SetGameFlag(FLAG_DRILL_BON_DEFEATED);
        }
    } else {
        if ((signed char)self->animationStatus < 0) {
            self->extraCollisionShapes = g_drillBonExtraCollisionShapes;
            self->step = 4;
            self->phase = 1;
            self->subPhase = 0;
            if (self->moveHeading != 0) {
                self->spawn.settings.spawnSetting2 = 1;
            } else {
                self->spawn.settings.spawnSetting2 = 0;
            }
            self->animation = 21;
        }
    }
}

/* 0x80106BD8 */
ActorFunc g_drillBonVariant3States[] = {
    DrillBon_Variant3_Init,
    DrillBon_Variant3_DropKeyAndSink,
    RemoveActorState,
};

/* 0x800F0484 */
uint32_t DrillBon_MoveWithCollision(Actor *self)
{
    int floorY;
    uint32_t collision;
    DrillBonData *data = DRILL_BON_DATA(self);
    collision = 0;
    if (TestEntityMapCollision((EntityBody *)self) < 0) {
        collision = MoveEntityWithMapCollision((EntityBody *)self);
        if ((int32_t)collision < 0) {
            self->position.coordinates = self->previousPosition;
        }
        if ((collision & COLLISION_WALL) != 0) {
            data->contact |= DRILL_BON_CONTACT_WALL;
        }
    }
    floorY = GetEntityFloorHeight((EntityBody *)self);
    if ((data->flags & DRILL_BON_FALLING) == 0) {
        if ((int32_t)((uint32_t)floorY - (uint32_t)self->position.components.y.parts.units) > 32) {
            data->contact |= 2;
            return collision;
        }
        self->position.components.y.parts.units = (short)floorY;
    } else if ((collision & (COLLISION_FLOOR | COLLISION_CEILING)) != 0) {
        self->airborne = 0;
        self->position.components.y.parts.units = (short)floorY;
        data->contact |= DRILL_BON_CONTACT_LANDED;
    }
    return collision;
}

/* 0x800EDCCC */
void DrillBon_RunStep(Actor *self)
{
    DrillBonData *data;
    EntityStats *stats;
    EntityPosition *position;
    short lifeBefore;
    uint8_t attack;
    uint32_t attackKind;
    short point[4];
    short center[4];
    signed char i;

    stats = g_entityStats[self->type] + self->subtype;
    data = (DrillBonData *)&self->data;
    data->contact = 0;
    if (data->hitData.hit.flags & HIT_FROM_PLAYER) {
        self->tint = ENTITY_TINT_FLASH;
        lifeBefore = self->life;
        if (AddEntityLife(self, -(data->hitData.hit.flags & HIT_DAMAGE)) != 0) {
            SetGameFlag(FLAG_DRILL_BON_FIGHT_OVER);
            SetGameFlag(FLAG_DRILL_BON_DEFEATED);
            CountEnemyDefeat();
        } else {
            data->damageTaken += (short)(lifeBefore - self->life);
            if (data->damageTaken > (short)stats->stunDamage && !(data->flags & DRILL_BON_ALERTED)) {
                data->damageTaken = 0;
                if (self->moveHeading == 0) {
                    data->flags |= DRILL_BON_ALERTED;
                }
            }
        }
        PlaySoundAt(SOUND_ENEMY_HIT, &self->position.coordinates);
    } else if (!(data->flags & DRILL_BON_LIFTED) && TryPlayerLiftEntity(self, 0) != 0) {
        position = &self->position.coordinates;
        data->flags |= DRILL_BON_LIFTED;
        PlaySoundAt(SOUND_DRILL_BON_LIFTED, position);
        if (data->flags & DRILL_BON_DRILL_SPINNING) {
            data->flags &= ~DRILL_BON_DRILL_SPINNING;
            PlaySoundAt(SOUND_DRILL_BON_DRILL_STOP, position);
        }
        self->step = 3;
        self->phase = 0;
        self->collisionShape = &g_drillBonBuriedCollisionShape;
        data->status &= ~(DRILL_BON_SINKING | DRILL_BON_ARM_LAUNCHED);
        for (i = 2; i < 6; i++) {
            self->parts[i].display &= ~PART_HIDDEN;
        }
        if (data->status & 1) {
            self->animation = 24;
        } else if (data->status & 2) {
            self->animation = 23;
        } else {
            self->animation = 22;
            self->parts[2].display &= ~PART_HIDDEN;
        }
    }
    g_drillBonSteps[self->step](self);
    if (data->flags & DRILL_BON_LIFTED) {
        attack = 0;
    } else {
        attack = stats->contactDamage;
    }
    data->hitData.hit.x = data->drillHit.x = self->previousPosition.x.parts.units;
    data->hitData.hit.z = data->drillHit.z = self->previousPosition.z.parts.units;
    data->drillHit.flags = 0;
    data->hitData.hit.flags = 0;
    attackKind = HIT_ARMOR;
    if ((data->status & DRILL_BON_ARM_LAUNCHED) == 0) {
        attackKind = HIT_BODY;
    }
    point[0] = 0;
    point[1] = 32;
    point[2] = -224;
    TransformPointByModelPart(self, 1, point, center);
    AddHitSphere(center, &data->hitData.hit,
                 ((uint32_t)self->index << 24 | (((uint32_t)stats->hitStrength << 9 | HIT_CLASS_ENEMY) & 0x00ffffffu)) |
                     0x19,
                 attackKind | attack);
    point[0] = 64;
    point[1] = -64;
    point[2] = 0;
    TransformPointByModelPart(self, 0, point, center);
    AddHitSphere(center, &data->hitData.hit,
                 ((uint32_t)self->index << 24 |
                  (((uint32_t)stats->hitStrength << 9 | (HIT_NO_LOCK_ON | HIT_CLASS_ENEMY)) & 0x00ffffffu)) |
                     0xf,
                 attackKind | attack);
    point[0] = -64;
    point[1] = -64;
    point[2] = 0;
    TransformPointByModelPart(self, 0, point, center);
    AddHitSphere(center, &data->hitData.hit,
                 ((uint32_t)self->index << 24 |
                  (((uint32_t)stats->hitStrength << 9 | (HIT_NO_LOCK_ON | HIT_CLASS_ENEMY)) & 0x00ffffffu)) |
                     0xf,
                 attackKind | attack);
    point[0] = 0;
    point[1] = -64;
    point[2] = 64;
    TransformPointByModelPart(self, 0, point, center);
    AddHitSphere(center, &data->hitData.hit,
                 ((uint32_t)self->index << 24 |
                  (((uint32_t)stats->hitStrength << 9 | (HIT_NO_LOCK_ON | HIT_CLASS_ENEMY)) & 0x00ffffffu)) |
                     0xf,
                 attackKind | attack);
    point[0] = 0;
    point[1] = -64;
    point[2] = -88;
    TransformPointByModelPart(self, 0, point, center);
    AddHitSphere(center, &data->hitData.hit,
                 ((uint32_t)self->index << 24 |
                  (((uint32_t)stats->hitStrength << 9 | (HIT_NO_LOCK_ON | HIT_CLASS_ENEMY)) & 0x00ffffffu)) |
                     0x19,
                 attackKind | attack);
    point[0] = 0;
    point[1] = -64;
    point[2] = 0;
    TransformPointByModelPart(self, 7, point, center);
    AddHitSphere(center, &data->drillHit,
                 ((uint32_t)self->index << 24 |
                  (((uint32_t)stats->hitStrength << 9 | (HIT_NO_LOCK_ON | HIT_CLASS_ENEMY)) & 0x00ffffffu)) |
                     0x28,
                 attack | HIT_ARMOR);
}

extern void (*g_drillBonSaulKadaRuinsBVariant1States[])(struct Actor *self);

/* 0x800EA714 */
void UpdateDrillBon_SaulKadaRuinsB_Variant1(Actor *self)
{
    /* Dead code - this stack space is never used. */
    uint8_t unused[16];
    PaddedShortVector point;
    PaddedShortVector carryPoint;
    HoverGustaffData *data;

    self->previousAnimation = self->animation;
    self->previousPosition = self->position.coordinates;
    SAVE_PREVIOUS_FACING(self);
    self->wasAirborne = self->airborne;
    self->wasOnEntity = self->onEntity;
    self->tint = ENTITY_TINT_NORMAL;
    data = HOVER_GUSTAFF_DATA(self);
    g_drillBonSaulKadaRuinsBVariant1States[self->state](self);
    if (self->animation == self->previousAnimation) {
        if ((data->statusData.bytes.statusLow & 1) == 0) {
            AdvancePrimaryAnimationFrame(self);
        } else {
            ProcessPrimaryAnimationFrame(self);
        }
    } else {
        SetPrimaryAnimationFrame(self, (uint32_t)self->animation, (uint32_t)data->statusData.bytes.animationFrame);
    }
    UpdateAnimationRootTransform(self);
    if ((data->statusData.bytes.statusLow & HOVER_GUSTAFF_CARRYING_TARGET) != 0) {
        point.x = 72;
        point.y = -80;
        point.z = -16;
        TransformPointByModelPart(self, 3, &point, &carryPoint);
        g_actors[data->target].position.components.x.value = (uint32_t)(int)carryPoint.x << 16;
        g_actors[data->target].position.components.y.value = (uint32_t)(int)carryPoint.y << 16;
        g_actors[data->target].position.components.z.value = (uint32_t)(int)carryPoint.z << 16;
        g_actors[data->target].rotation.heading = self->rotation.heading;
        g_actors[data->target].spawn.settings.spawnSetting4 = 4;
    }
}

/* 0x800EBCA0 */
uint8_t DrillBon_PickTarget(Actor *self)
{
    uint32_t fallbackDistance;
    uint32_t bestDistance;
    HoverGustaffData *partnerData;
    uint8_t fallbackKoni;
    Actor *partner;
    uint8_t bestKoni;
    uint8_t i;
    DrillBonData *data;
    uint32_t distance;
    fallbackDistance = 0;
    bestDistance = 0;
    fallbackKoni = 0xff;
    bestKoni = 0xff;
    data = DRILL_BON_DATA(self);
    partner = (Actor *)self->spawn.owner;
    partnerData = HOVER_GUSTAFF_DATA(partner);
    for (i = 0; i < 16; i++) {
        if ((signed char)g_actors[i].flags != 0 && g_actors[i].type == 0x64 &&
            (g_actors[i].spawn.settings.spawnSetting4 & 0xd) == 0) {
            distance = GetDistanceXZ(&self->position.coordinates, &g_actors[i].position.coordinates);
            if ((g_actors[i].spawn.settings.spawnSetting4 & 2) != 0 && bestDistance < distance) {
                if ((ReadAreaSignal(data->heightData.target.areaSignal, 0) & (1 << i)) == 0 ||
                    data->heightData.target.targetIndex == i) {
                    if ((*(uint32_t *)&partnerData->statusData & 0xc) != 0) {
                        bestDistance = distance;
                        bestKoni = i;
                    } else if (distance <
                               GetDistanceXZ(&partner->position.coordinates, &g_actors[i].position.coordinates)) {
                        bestDistance = distance;
                        bestKoni = i;
                    }
                }
            }
            if (fallbackDistance < distance) {
                if ((ReadAreaSignal(data->heightData.target.areaSignal, 0) & (1 << i)) == 0 ||
                    data->heightData.target.targetIndex == i) {
                    fallbackDistance = distance;
                    fallbackKoni = i;
                }
            }
        }
    }
    if (bestKoni != 0xff) {
        data->heightData.target.flyFlags |= DRILL_BON_PREFERRED_TARGET;
        return bestKoni;
    } else {
        data->heightData.target.flyFlags &= ~DRILL_BON_PREFERRED_TARGET;
        return fallbackKoni;
    }
}

extern ActorFunc g_drillBonThrownPhases[];

/* 0x800EEA68 */
void DrillBon_RunThrownPhase(Actor *self)
{
    g_drillBonThrownPhases[(uint32_t)self->phase](self);
}

extern void (*g_drillBonSaulKadaRuinsBVariant2States[])(Actor *self, EventScene *scene);

/* 0x800EC1FC */
void UpdateDrillBon_SaulKadaRuinsB_Variant2(Actor *self)
{
    self->previousAnimation = self->animation;
    self->previousPosition = self->position.coordinates;
    SAVE_PREVIOUS_FACING(self);
    self->wasAirborne = self->airborne;
    self->wasOnEntity = self->onEntity;
    self->tint = ENTITY_TINT_NORMAL;
    g_drillBonSaulKadaRuinsBVariant2States[self->state](self, &g_eventScene);
    if ((self->flags & ENTITY_ACTIVE) != 0) {
        if (self->animation == self->previousAnimation) {
            StepPrimaryAnimation(self);
        } else {
            SetPrimaryAnimationFrameAndUpdate(self, self->animation, 0);
        }
    }
    if ((self->flags & ENTITY_VISIBLE) != 0) {
        AddShadow((struct EntityBody *)self, 128, 192, 0);
    }
}
