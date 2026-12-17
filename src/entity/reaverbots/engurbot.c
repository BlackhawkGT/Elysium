#include "ps1_libc.h"
#include "engurbot_motion.h"
#include "angles.h"
#include "audio_state.h"
#include "callbacks_entity.h"
#include "drache_ships.h"
#include "effects_small.h"
#include "engurbot_callbacks.h"
#include "engurbot_pickups.h"
#include "engurbot_glyde_car.h"
#include "entity.h"
#include "entity_views.h"
#include "entity_stats.h"
#include "event_scene.h"
#include "fixed_point.h"
#include "flag_names.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "hit_record.h"
#include "long_vector_views.h"
#include "map_piece.h"
#include "map_cell_grid.h"
#include "menu_data.h"
#include "model_state_views.h"
#include "models_misc.h"
#include "player_position_words.h"
#include "player_struct.h"
#include "player_views.h"
#include "reaverbot_functions.h"
#include "scalar_types.h"
#include "scene_data.h"
#include "sera.h"
#include "stage_data.h"
#include "state_tables.h"
#include "struct_copies.h"
#include "world_functions.h"
#include "wrapped_weapon_updates.h"
#include "zimmerman_variant1_steps.h"
#include "engurbot_spawn_steps.h"
#include "sound_names.h"
#include "entity_allocators.h"
#include "entity_animation_functions.h"
#include "entity_model_parts.h"
#include "life_and_energy.h"
#include "collision_cell_tests.h"


/* 0x800EC824 */
void DarkEngurbot_RunStep(Actor *self)
{
    EngurbotData *data;
    EntityStats *stats = (EntityStats *)0;
    uint16_t status;
    uint32_t hitKind;
    short sphereCenter[3];
    data = ENGURBOT_DATA(self);
    if ((data->hit.flags & HIT_FROM_PLAYER) != 0) {
        self->tint = ENTITY_TINT_FLASH;
        if (AddEntityLife(self, -(int)(data->hit.flags & HIT_DAMAGE)) != 0) {
            if ((data->statusData.status & ENGURBOT_DYING) == 0) {
                self->step = 2;
                self->phase = 0;
                data->statusData.status |= ENGURBOT_HARMLESS;
                self->animation = 3;
                data->statusData.status |= ENGURBOT_DYING;
                data->animationFrame = 0;
            }
        } else {
            if (--data->hitsToStagger == 0 && (data->statusData.status & ENGURBOT_STAGGERED) == 0) {
                self->animation = 2;
                data->statusData.status |= ENGURBOT_STAGGERED;
                data->animationFrame = 0;
                self->step = 3;
                PlaySoundAt(SOUND_ENEMY_HIT_HARD, &self->position.coordinates);
            } else {
                PlaySoundAt(SOUND_ENEMY_HIT, &self->position.coordinates);
            }
        }
    }
    g_darkEngurbotHoverSteps[self->step](self);
    status = data->statusData.status;
    if ((status & 0x200) == 0) {
        if ((status & 1) != 0) {
            (stats != 0 ? stats : EmptyStatsRow())->contactDamage = 0;
            hitKind = HIT_TOUCH;
        } else {
            hitKind = HIT_NO_DANGER_WARNING | HIT_BODY;
            if ((status & 4) == 0) {
                hitKind = HIT_BODY;
            }
        }
        sphereCenter[0] = self->position.components.x.parts.units;
        sphereCenter[1] = self->position.components.y.parts.units - 100;
        sphereCenter[2] = self->position.components.z.parts.units;
        data->hit.x = self->previousPosition.x.parts.units;
        data->hit.z = self->previousPosition.z.parts.units;
        data->hit.flags = 0;
        stats = g_entityStats[self->type];
        if (data->statusData.statusLow & ENGURBOT_FLIP) {
            uint32_t indexBits = (uint32_t)(uint8_t)self->index << 24;
            uint32_t hitFlags = stats->hitStrength << 9 | (HIT_RECORD_ATTACKER_DIRECTION | HIT_CLASS_ENEMY);
            AddHitSphere(sphereCenter, &data->hit, indexBits | hitFlags | 0x24, hitKind | stats->contactDamage);
        } else {
            uint32_t indexBits = (uint32_t)(uint8_t)self->index << 24;
            uint32_t hitFlags = stats->hitStrength << 9 | (HIT_RECORD_ATTACKER_DIRECTION | HIT_CLASS_ENEMY);
            AddHitSphere(sphereCenter, &data->hit, indexBits | hitFlags | 0x24, hitKind | stats->contactDamage);
        }
    }
}

/* 0x800ECA24 */
void DarkEngurbot_AppearAheadOfPlayer(Actor *self)
{
    uint16_t cellFlags;
    uint16_t *cell;
    EntityPosition spawnPosition;
    EngurbotData *data = ENGURBOT_DATA(self);
    Player *player = &PLAYER_DATA(&g_player)->player;
    spawnPosition = player->position.coordinates;
    MovePositionAtHeading(&spawnPosition, (int16_t)player->rotation.heading, 0, -8192, -32752);
    MovePositionAtHeading(&spawnPosition, (int16_t)player->rotation.heading, 0, -8192, -32752);
    MovePositionAtHeading(&spawnPosition, (int16_t)player->rotation.heading, 0, -8192, -32752);
    self->position.coordinates = spawnPosition;
    self->rotation.heading = player->rotation.heading + ANGLE_180;
    cell = (uint16_t *)GetMapCellAtXZ(self->position.components.x.parts.units, self->position.components.z.parts.units);
    cellFlags = cell != 0 ? *cell : 3;
    if ((short)cellFlags >= 0 || (cellFlags & 0x4400) != 0x4000) {
        RemoveActor(self);
        return;
    }
    self->step = 1;
    ACTOR_DATA(self)->velocity.xy = 0;
    self->velocity.z = -256;
    data->statusData.status ^= ENGURBOT_FLIP;
    self->flags |= ENTITY_VISIBLE;
}

/* 0x800ED0A0 */
void Engurbot_Explode(Actor *self)
{
    PartPosition *partPosition;
    Model *explosion;
    EngurbotData *data = ENGURBOT_DATA(self);
    switch (self->phase) {
        case 0:
            partPosition = GetModelPartPosition(self, 0);
            explosion = CreateCommonModel();
            if (explosion != 0) {
                explosion->flags = 1;
                explosion->type = 8;
                explosion->variant = 0;
                explosion->spawnFlags |= 2;
                explosion->position.components.x.parts.units = partPosition->x;
                explosion->position.components.y.parts.units = partPosition->y;
                explosion->position.components.z.parts.units = partPosition->z;
                explosion->spawn.values.spawnValue = 0x60;
                explosion->spawn.values.spawnValue2 = 0x1e;
            }
            self->phase++;
            data->timer = 30;
            CountEnemyDefeat();
            break;
        case 1:
            if (((uint16_t)data->timer & 1) != 0) {
                self->tint = 0x421f;
            }
            if (data->timer == 0) {
                self->state = 2;
                return;
            }
            data->timer--;
            return;
    }
}

/* 0x800EC550 */
void Engurbot_TurnAndSpawnHorokkos(Actor *self)
{
    char phase;
    Actor *horokko;
    signed char actorIndex;
    signed char horokkoCount;
    int playerDistance;
    uint32_t playerHeading;
    EngurbotData *data = ENGURBOT_DATA(self);
    horokkoCount = 0;
    phase = self->phase;
    switch ((uint8_t)phase) {
        case 0:
            if ((data->statusData.status & ENGURBOT_HOROKKO_DROPPED) != 0) {
                if ((signed char)self->animationStatus < 0) {
                    data->statusData.status &= 0xffc0;
                    data->timer = 30;
                    self->animation = 4;
                    data->animationFrame = 0;
                }
            } else {
                if (data->timer == 0) {
                    for (actorIndex = 0; actorIndex < 16; actorIndex++) {
                        if (((signed char)g_actors[actorIndex].flags != 0) && (g_actors[actorIndex].type == 5)) {
                            horokkoCount++;
                        }
                    }
                    playerDistance = GetDistanceXZ(&g_player.position.coordinates, &self->position.coordinates);
                    if (playerDistance < 1500 && horokkoCount < 3) {
                        self->animation = 0;
                        self->phase++;
                        data->statusData.status |= ENGURBOT_STAGGERED;
                        data->animationFrame = 0;
                    }
                } else {
                    data->timer--;
                }
            }
            playerHeading = GetHeadingTo(&g_player.position.coordinates, &self->position.coordinates);
            TurnEntityToward((struct EntityBody *)self, playerHeading, 64);
            break;
        case 1:
            if ((signed char)self->animationStatus < 0) {
                data->timer = 30;
                self->phase++;
                horokko = CreateActor();
                if (horokko != 0) {
                    horokko->flags = 1;
                    horokko->type = 5;
                    horokko->subtype = 0;
                    horokko->variant = 4;
                    horokko->statsRow = g_engurbotHorokkoVariants[self->statsRow];
                    horokko->spawnFlags |= 2;
                    horokko->spawn.settings.spawnSetting = 3;
                    horokko->spawn.settings.spawnSetting2 = 0;
                    *(uint16_t *)&horokko->spawn.settings.spawnSetting3 = 0xffff;
                    horokko->position.components.x.value = self->position.components.x.value;
                    horokko->position.components.y.value = self->position.components.y.value;
                    horokko->position.components.z.value = self->position.components.z.value;
                    return;
                }
            }
            break;
        case 2:
            if (--data->timer == 0) {
                self->animation = 1;
                data->statusData.status |= ENGURBOT_HOROKKO_DROPPED;
                data->animationFrame = 0;
                self->phase = 0;
                return;
            }
            break;
    }
}

/* 0x800ED458 */
signed char Engurbot_IsFloorCellTargetable(Actor *self)
{
    short pos[3];
    MapCell *cell;
    short cellFlags;
    int cellType;
    pos[1] = GetEntityFloorHeight((EntityBody *)self);
    pos[0] = self->position.components.x.parts.units;
    pos[2] = self->position.components.z.parts.units;
    cell = GetMapCellAtPoint(pos);
    cellFlags = cell != 0 ? cell->attribute : 3;
    if ((short)(cellFlags & 0x4000) != 0) {
        cellType = cellFlags & 0x1f;
        if (cellType < 5 || cellType > 8) {
            return 0;
        }
    } else {
        if (MatchListedMapPieceSide_Engurbot(self, &g_mapPieces->pieces[cellFlags & 0x7ff]) < 0) {
            return 0;
        }
    }
    return 1;
}

/* 0x800ED4F8 */
signed char MatchListedMapPieceSide_Engurbot(void *self, MapPiece *mapPiece)
{
    char *pieces;
    signed char count;
    signed char i;
    char pieceCode;
    pieces = g_engurbotLavaSmokeMapPieceLists[0];
    count = *pieces++;
    for (i = 0; i < count; i++) {
        if (mapPiece->def == *pieces) {
            pieceCode = *pieces;
            if (pieceCode == 0x40) {
                return 1;
            }
            if (pieceCode == 0x41) {
                return 2;
            }
            if (pieceCode == 0x42)
                return 3;
            return 0;
        }
        pieces++;
    }
    return -1;
}

/* 0x800ED234 */
char Engurbot_RollSpawnHorokko(Actor *self)
{
    Actor *horokko;
    uint8_t spawnFlags;
    switch (g_engurbotReleaseOutcomes[rand() & 0xf]) {
        case 0:
        case 1:
        case 2:
        case 3:
        case 4:
        case 5:
            return 1;
        case 6:
            horokko = CreateActor();
            if (horokko == 0) {
                goto finished;
            }
            {
                horokko->flags = 1;
                horokko->type = 5;
                horokko->subtype = 0;
                horokko->variant = 4;
                spawnFlags = horokko->spawnFlags;
                horokko->statsRow = g_darkEngurbotHorokkoVariants[self->statsRow];
                horokko->spawn.settings.spawnSetting2 = 0;
                horokko->spawnFlags = spawnFlags | 2;
                horokko->spawn.settings.spawnSetting = 3;
                *(uint16_t *)&horokko->spawn.settings.spawnSetting3 = 0xffff;
            }
            break;
        case 7:
            horokko = CreateActor();
            if (horokko == 0) {
                goto finished;
            }
            {
                horokko->flags = 1;
                horokko->type = 5;
                horokko->subtype = 0;
                horokko->variant = 4;
                horokko->statsRow = g_darkEngurbotHorokkoVariants[self->statsRow];
                horokko->spawn.settings.spawnSetting2 = 0;
                horokko->spawn.settings.spawnSetting = 3;
                *(uint16_t *)&horokko->spawn.settings.spawnSetting3 = 0xffff;
                horokko->spawnFlags |= 2;
            }
            break;
        default:
            goto finished;
    }
    horokko->position.components.x.value = self->position.components.x.value;
    horokko->position.components.y.value = self->position.components.y.value;
    horokko->position.components.z.value = self->position.components.z.value;
finished:
    return 0;
}

/* 0x800EC6EC */
void DarkEngurbot_Init(Actor *self)
{
    EngurbotData *data = ENGURBOT_DATA(self);
    EntityStats *stats;
    int life;
    short distance;
    short angles[2];
    if (AttachEntityModelVariant(self, &self->statsRow) == 0) {
        RemoveActor(self);
        return;
    }
    self->animation = 4;
    self->previousAnimation = ANIMATION_NONE;
    data->animationFrame = 0;
    stats = EntityStatsOf(self->type);
    life = stats->life << 3;
    self->maxLife = life;
    self->life = life;
    data->hitsToStagger = EntityStatsOf(self->type)->stunDamage;
    self->collisionShape = g_engurbotCollisionShape;
    self->extraCollisionShapes = 0;
    self->extraCollisionShapeCount = 0;
    ACTOR_DATA(self)->velocity.xy = 0;
    ACTOR_DATA(self)->velocity.tail.zAndTypeWork = 0;
    self->rotation.roll = 0;
    self->rotation.pitch = 0;
    self->airborne = 0;
    self->onEntity = 0;
    self->groundEntity = 0;
    self->entityCollision = 0;
    data->hit.flags = 0;
    data->statusData.status = 4;
    data->swayAngle = 0;
    data->bobAngle = 0;
    data->spawnCounter = 0;
    data->spinSpeed = 32;
    angles[1] = 0;
    angles[0] = 0;
    distance = GetAnglesAndDistanceToPlayer(self, &angles[0], &angles[1]);
    TransformPlayerRelativePoint(self, distance, angles[0], angles[1]);
    self->state = 1;
    self->step = 0;
    self->engineFlags |= ENGINE_ALWAYS_IN_VIEW;
}

/* 0x800EC15C */
void UpdateEngurbot(Actor *self)
{
    EngurbotData *data = ENGURBOT_DATA(self);
    self->previousAnimation = self->animation;
    self->previousPosition = self->position.coordinates;
    SAVE_PREVIOUS_FACING(self);
    self->tint = ENTITY_TINT_NORMAL;
    self->wasAirborne = self->airborne;
    self->wasOnEntity = self->onEntity;
    g_engurbotStates[self->state](self);
    if (self->animation == self->previousAnimation) {
        StepPrimaryAnimation(self);
    } else {
        SetPrimaryAnimationFrameAndUpdate(self, (uint32_t)self->animation, (uint32_t)data->animationFrame);
    }
    if ((self->flags & ENTITY_VISIBLE) != 0) {
        AddShadow((struct EntityBody *)self, 96, 192, 0);
    }
}

/* 0x800ED39C */
void Engurbot_SpawnEffectAroundPoint(const EntityPosition *position, uint32_t pickupIndex)
{
    uint32_t angleIndex;
    EntityPosition pos;
    short rot[4];
    angleIndex = (rand() & 0xf) * 4;
    pos.x.parts.units = (g_sinTable64[angleIndex] >> 6) + position->x.parts.units;
    pos.y.parts.units = position->y.parts.units;
    pos.z.parts.units = (g_cosTable64[angleIndex] >> 6) + position->z.parts.units;
    rot[0] = 0;
    rot[1] = 0;
    rot[2] = 0;
    rot[3] = 0;
    ThrowPickup(&pos, (uint32_t *)rot, 0, g_engurbotPickups[pickupIndex & 0xff]);
}

/* 0x801067FC */
ActorFunc g_darkEngurbotHoverSteps[4] = { DarkEngurbot_AppearAheadOfPlayer, DarkEngurbot_HoverAndDropHorokkos,
                                          Engurbot_Explode, DarkEngurbot_RecoverFromStagger };

/* 0x8010680C */
uint8_t g_engurbotReleaseOutcomes[16] = { 0, 0, 1, 1, 2, 2, 3, 3, 4, 4, 5, 5, 6, 6, 7, 7 };

/* 0x8010681C */
uint8_t g_darkEngurbotHorokkoVariants[4] = { 3, 5, 0, 0 };

/* 0x800EC380 */
void Engurbot_RunStep(Actor *self)
{
    EngurbotData *data;
    EntityStats *stats;
    uint16_t status;
    short sphereCenter[3];
    uint32_t hitKind;
    uint32_t hitFlags;
    uint32_t indexBits;
    data = ENGURBOT_DATA(self);
    if ((data->hit.flags & HIT_FROM_PLAYER) != 0) {
        self->tint = ENTITY_TINT_FLASH;
        if (AddEntityLife(self, -(data->hit.flags & HIT_DAMAGE)) != 0) {
            if ((data->statusData.status & ENGURBOT_DYING) == 0) {
                self->step = 1;
                self->phase = 0;
                data->statusData.status |= ENGURBOT_HARMLESS;
                self->animation = 3;
                data->statusData.status |= ENGURBOT_DYING;
                data->animationFrame = 0;
            }
        } else if (--data->hitsToStagger == 0 && (data->statusData.status & ENGURBOT_STAGGERED) == 0) {
            self->animation = 2;
            data->statusData.status |= ENGURBOT_STAGGERED;
            data->animationFrame = 0;
            self->step = 2;
            PlaySoundAt(SOUND_ENEMY_HIT_HARD, &self->position.coordinates);
        } else {
            PlaySoundAt(SOUND_ENEMY_HIT, &self->position.coordinates);
        }
    }
    g_engurbotSpawnSteps[self->step](self);
    status = data->statusData.status;
    if ((status & 0x200) == 0) {
        if (status & 1)
            hitKind = HIT_TOUCH;
        else
            hitKind = HIT_BODY;
        sphereCenter[0] = self->position.components.x.parts.units;
        sphereCenter[1] = self->position.components.y.parts.units - 100;
        sphereCenter[2] = self->position.components.z.parts.units;
        data->hit.x = self->previousPosition.x.parts.units;
        data->hit.z = self->previousPosition.z.parts.units;
        data->hit.flags = 0;
        stats = g_entityStats[self->type];
        indexBits = (uint32_t)(uint8_t)self->index << 24;
        hitFlags = stats->hitStrength << 9 | (HIT_RECORD_ATTACKER_DIRECTION | HIT_CLASS_ENEMY);
        AddHitSphere(sphereCenter, &data->hit, indexBits | hitFlags | 0x2e, hitKind | stats->contactDamage);
    }
}

extern ActorFunc g_darkEngurbotStates[];

/* 0x800EC5EC */
void UpdateDarkEngurbot(Actor *self)
{
    EngurbotData *data = ENGURBOT_DATA(self);
    self->previousAnimation = self->animation;
    self->previousPosition = self->position.coordinates;
    SAVE_PREVIOUS_FACING(self);
    self->tint = ENTITY_TINT_NORMAL;
    self->wasAirborne = self->airborne;
    self->wasOnEntity = self->onEntity;
    g_darkEngurbotStates[self->state](self);
    if (self->animation == self->previousAnimation) {
        StepPrimaryAnimation(self);
    } else {
        SetPrimaryAnimationFrameAndUpdate(self, self->animation, data->animationFrame);
    }
    if ((self->flags & ENTITY_VISIBLE) != 0) {
        AddShadow((struct EntityBody *)self, 96, 192, 0);
    }
}
