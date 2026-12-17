#include "frame_counter.h"
#include "player_damage_state.h"
#include "angles.h"
#include "callbacks.h"
#include "collision_shape.h"
#include "colors.h"
#include "effect_sprite.h"
#include "entity.h"
#include "entity_spawn.h"
#include "event_scene.h"
#include "fixed_point.h"
#include "flag_names.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "item_ids.h"
#include "items.h"
#include "player.h"
#include "player_animation_weapon_tables.h"
#include "player_struct.h"
#include "player_views.h"
#include "save_state_views.h"
#include "scalar_types.h"
#include "scene_data.h"
#include "stage_event_state.h"
#include "state_tables.h"
#include "units.h"
#include "weapon.h"
#include "weapon_functions.h"
#include "world_functions.h"
#include "world_units.h"
#include "entity_allocators.h"
#include "main_functions.h"
void ApplyPlayerHitDamage();


/* 0x800CB274 */
void ProcessPlayerHitsAndStatus(Player *player)
{
    int damage;
    uint32_t hits;
    hits = player->bodyHit.hit.flags | player->hitSphere.hit.flags;
    damage = (player->bodyHit.hit.flags & HIT_DAMAGE) + (player->hitSphere.hit.flags & HIT_DAMAGE);
    if (damage != 0) {
        if ((hits & HIT_ATTACK) != 0 || ((hits & (HIT_ARMOR | HIT_BODY)) != 0 && (hits & HIT_STRENGTH_RESULT) == 0)) {
            ApplyPlayerHitDamage(player, HIT_KNOCKDOWN, hits, damage);
        } else if ((hits & 0x6000000) != 0) {
            ApplyPlayerHitDamage(player, 0x4080000, hits, damage);
        }
    } else if ((hits & (HIT_KNOCKDOWN | HIT_BODY)) == (HIT_KNOCKDOWN | HIT_BODY)) {
        ApplyPlayerHitDamage(player, HIT_KNOCKDOWN, hits, 0);
    } else if (player->action != 14 && player->action != 15) {
        player->recentDamage -= 4;
        if (player->recentDamage < 0) {
            player->recentDamage = 0;
            player->recentHits = 0;
        }
    }
    if ((hits & HIT_WATER) != 0) {
        player->status |= PLAYER_FREEZING;
        player->statusTimers[0] = 512;
    }
    if ((hits & HIT_FIRE) != 0) {
        damage = IsGameFlagSet(ITEM_FLAG_BASE + ITEM_FLAME_BARRIER);
        if (damage == 0) {
            player->status |= PLAYER_BURNING;
            player->statusTimers[1] = 512;
        }
    }
    if ((hits & HIT_ELECTRIC) != 0) {
        damage = IsGameFlagSet(ITEM_FLAG_BASE + ITEM_LIGHT_BARRIER);
        if (damage == 0) {
            player->status |= PLAYER_NUMB;
            player->statusTimers[2] = 512;
        }
    }
    if ((hits & 0x8000) != 0) {
        player->status |= PLAYER_BUSTER_WEAKENED;
        player->statusTimers[3] = 512;
    }
}

/* 0x800CE290 */
void LaunchPlayerUpward(Player *player, int straightUp)
{
    int startFrame;
    int16_t *forwardSpeed = (int16_t *)&player->velocity.z;
    if (straightUp == 0) {
        startFrame = 6;
        if (player->actionStep == 0)
            startFrame = 0;
        if (player->actionPhase == 0) {
            SetEntityAnimation(player, 0x22, startFrame, 1);
            *forwardSpeed = 512;
        } else {
            SetEntityAnimation(player, 0x26, startFrame, 1);
            *forwardSpeed = -512;
        }
    } else {
        *forwardSpeed = 0;
    }
    player->lastLockOnTarget = 0;
    player->interactTarget = 0;
    player->carryFlags = 0;
    player->velocity.x = 0;
    player->velocity.y = -352;
    player->airborne = 1;
    *(signed char *)&player->invincible = -1;
    player->noLean = 0;
    player->lockOnBlocked = 1;
    player->levelPitch = 1;
    player->jumpQueued = 0;
    SetPlayerMotionSequences(player, 1, 1);
    *(uint16_t *)&player->skating = 0;
    ClearPlayerActionFlags(player);
    SetCameraMode(0);
}

/* 0x800CDCC0 */
void ApplyPlayerStatusDamage(Player *player)
{
    Model *model;
    int i;
    if (IsGameFlagSet(ITEM_FLAG_BASE + ITEM_FLAME_BARRIER) != 0) {
        player->status &= ~PLAYER_BURNING;
    }
    if (IsGameFlagSet(ITEM_FLAG_BASE + ITEM_LIGHT_BARRIER) != 0) {
        player->status &= ~PLAYER_NUMB;
    }
    if ((player->status & (PLAYER_FREEZING | PLAYER_ON_FREEZING_FLOOR)) != 0) {
        if ((player->status & PLAYER_ON_FREEZING_FLOOR) != 0) {
            player->slowdown = 8;
        }
        if ((signed char)player->invincible == 0 && player->life > 0) {
            if ((player->status & PLAYER_ON_FREEZING_FLOOR) != 0) {
                if (player->shoes != 3 || (g_frameCounter & 0xf) == 0) {
                    AdjustEntityLife(player, -1);
                }
            } else if ((g_frameCounter & 0xf) == 0) {
                AdjustEntityLife(player, -1);
            }
        }
        if ((player->status & PLAYER_FREEZING_EFFECT_SHOWN) == 0) {
            player->status &= ~(PLAYER_ON_HOT_FLOOR | PLAYER_BURNING);
            model = CreateCommonModel();
            if (model != 0) {
                int variant;
                model->flags = 1;
                model->type = 0x12;
                model->engineFlags |= ENGINE_KEEP_ON_AREA_CHANGE;
                model->spawnFlags |= 4;
                variant = 1;
                if ((player->status & PLAYER_EFFECTS_CONTINUE) != 0) {
                    variant = 0x81;
                }
                model->variant = variant;
            }
            player->status |= PLAYER_FREEZING_EFFECT_SHOWN;
        }
        if ((player->status & PLAYER_FREEZING) != 0) {
            if ((player->buttonsPressed & MOVEMENT_BUTTONS(player)) != 0) {
                player->statusTimers[0] -= 4;
            }
            player->statusTimers[0]--;
            if (player->statusTimers[0] <= 0) {
                player->status &= ~PLAYER_FREEZING;
            }
        }
    }
    if ((player->status & (PLAYER_BURNING | PLAYER_ON_HOT_FLOOR)) != 0) {
        if ((signed char)player->invincible == 0 && player->life > 0) {
            if ((player->status & PLAYER_ON_HOT_FLOOR) != 0) {
                if (player->shoes != 3) {
                    AdjustEntityLife(player, -2);
                } else if ((g_frameCounter & 7) == 0) {
                    AdjustEntityLife(player, -1);
                }
            } else if ((g_frameCounter & 7) == 0) {
                AdjustEntityLife(player, -1);
            }
        }
        if ((player->status & PLAYER_BURNING_EFFECT_SHOWN) == 0) {
            player->status &= ~(PLAYER_ON_FREEZING_FLOOR | PLAYER_FREEZING);
            model = CreateCommonModel();
            if (model != 0) {
                int variant;
                model->flags = 1;
                model->type = 0x12;
                model->engineFlags |= ENGINE_KEEP_ON_AREA_CHANGE;
                model->spawnFlags |= 4;
                variant = player->status & PLAYER_EFFECTS_CONTINUE;
                variant = variant > 0;
                model->variant = variant << 7;
            }
            player->status |= PLAYER_BURNING_EFFECT_SHOWN;
        }
        if ((player->status & PLAYER_BURNING) != 0) {
            if ((player->buttonsPressed & MOVEMENT_BUTTONS(player)) != 0) {
                player->statusTimers[1] -= 4;
            }
            player->statusTimers[1]--;
            if (player->statusTimers[1] <= 0) {
                player->status &= ~PLAYER_BURNING;
            }
        }
    }
    if ((player->status & (PLAYER_NUMB | PLAYER_ON_ELECTRIC_FLOOR)) != 0) {
        player->slowdown = 12;
        if ((player->status & PLAYER_NUMB_EFFECT_SHOWN) == 0) {
            model = CreateCommonModel();
            if (model != 0) {
                model->flags = 1;
                model->type = 0x13;
                model->engineFlags |= ENGINE_KEEP_ON_AREA_CHANGE;
                model->spawnFlags |= 4;
                model->variant = 0;
            }
            player->status |= PLAYER_NUMB_EFFECT_SHOWN;
        }
        if ((player->status & PLAYER_NUMB) != 0) {
            player->statusTimers[2]--;
            if (player->statusTimers[2] <= 0) {
                player->status &= ~PLAYER_NUMB;
            }
        }
    }
    if ((player->status & (PLAYER_BUSTER_WEAKENED | PLAYER_ON_WEAKENING_FLOOR)) != 0) {
        if ((player->status & PLAYER_WEAKENED_EFFECT_SHOWN) == 0) {
            for (i = 0; i < 4; i++) {
                uint8_t *bodyParts;
                model = CreateCommonModel();
                if (model == 0) {
                    break;
                }
                model->flags = 1;
                model->type = 0x14;
                model->variant = 2;
                model->engineFlags |= ENGINE_KEEP_ON_AREA_CHANGE;
                model->spawnFlags |= 4;
                bodyParts = g_statusTrailBodyParts;
                model->spawn.settings.spawnSetting = bodyParts[i];
            }
            player->status |= PLAYER_WEAKENED_EFFECT_SHOWN;
        }
        if ((player->status & PLAYER_BUSTER_WEAKENED) != 0) {
            player->statusTimers[3]--;
            if (player->statusTimers[3] <= 0) {
                player->status &= ~PLAYER_BUSTER_WEAKENED;
            }
        }
    }
    if ((uint8_t)player->status == 0) {
        i = g_reputation;
        if (i >= 0) {
            if (i > 16384) {
                player->tint = 0xc0c0c0;
            } else if (i < 8192) {
                player->tint = COLOR_NEUTRAL;
            } else {
                i = (i + 8192) >> 7;
                player->tint = (i << 16) | (i << 8) | i;
            }
        } else {
            if (i < -16384) {
                player->tint = 0x404040;
            } else if (i > -8192) {
                player->tint = COLOR_NEUTRAL;
            } else {
                i = (i + 24576) >> 7;
                player->tint = (i << 16) | (i << 8) | i;
            }
        }
    }
    if ((signed char)player->maxSinkDepth != 0) {
        i = (-player->collisionShape->maxY >> 3) + 7;
        if ((signed char)player->slowdown < i) {
            player->slowdown = (uint8_t)i;
        }
    }
    player->status &= PLAYER_STATUSES | PLAYER_FLOOR_STATUSES | PLAYER_STATUS_EFFECTS_SHOWN;
}
