#include "angles.h"
#include "area_transition.h"
#include "audio_functions.h"
#include "callbacks.h"
#include "camera.h"
#include "controller.h"
#include "dialogue_event.h"
#include "draw_env.h"
#include "effect_functions.h"
#include "effect_sprite.h"
#include "effects_small.h"
#include "entity.h"
#include "entity_allocation_views.h"
#include "entity_allocators.h"
#include "entity_spawn.h"
#include "entity_views.h"
#include "event_scene.h"
#include "event_scene_views.h"
#include "fixed_point.h"
#include "flag_names.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "gameplay_state.h"
#include "gpu_primitives.h"
#include "item_ids.h"
#include "items.h"
#include "main_disc.h"
#include "main_functions.h"
#include "main_state_words.h"
#include "main_video.h"
#include "map_piece.h"
#include "menu_functions.h"
#include "menus.h"
#include "message_functions.h"
#include "model_animation.h"
#include "packet_tags.h"
#include "player.h"
#include "player_data.h"
#include "player_functions.h"
#include "player_position_words.h"
#include "player_struct.h"
#include "player_views.h"
#include "player_weapon_aim_views.h"
#include "player_weapon_energy_stats.h"
#include "player_weapon_fire_tables.h"
#include "player_weapons.h"
#include "race_state.h"
#include "random.h"
#include "render_functions.h"
#include "scalar_types.h"
#include "scene_data.h"
#include "scene_functions.h"
#include "scene_objects.h"
#include "screen_fade_state.h"
#include "shop_tables.h"
#include "ps1_libc.h"
#include "stage_data.h"
#include "stage_event_state.h"
#include "stage_functions.h"
#include "state_tables.h"
#include "units.h"
#include "weapon.h"
#include "world_functions.h"
#include "world_map.h"
#include "world_map_views.h"
#include "world_units.h"

/* 0x800CEF44 */
int SteerTowardTarget(Effect *self, EntityBody *target, int step, int flags)
{
    EntityPosition aimPoint;
    int aimed;
    int turnStep;
    int targetAngle;
    int angle;
    int difference;

    aimPoint.x.value = target->position.components.x.value + self->aimOffset.x * 65536;
    aimPoint.y.value = target->position.components.y.value + self->aimOffset.y * 65536;
    aimPoint.z.value = target->position.components.z.value + self->aimOffset.z * 65536;
    aimed = 0;
    turnStep = step << self->variant;
    targetAngle = GetPitchTo(&self->position.coordinates, &aimPoint) - ANGLE_180;
    angle = self->rotation.pitch;
    difference = (targetAngle - angle) & ANGLE_MASK;
    if (difference >= ANGLE_180) {
        difference -= ANGLE_360;
    }
    if (difference != 0) {
        if (abs(difference) < 512 || (flags & 2)) {
            if (difference > 0) {
                if (difference > turnStep) {
                    angle += turnStep;
                } else {
                    angle = targetAngle;
                }
            } else if (difference < -turnStep) {
                angle -= turnStep;
            } else {
                angle = targetAngle;
            }
            self->rotation.pitch = angle;
        } else if (!(flags & 1)) {
            self->target = 0;
            return 0;
        }
    }
    if (targetAngle == angle) {
        aimed |= 1;
    }
    turnStep <<= 1;
    targetAngle = GetHeadingTo(&self->position.coordinates, &aimPoint) - ANGLE_180;
    angle = self->rotation.heading;
    difference = (targetAngle - angle) & ANGLE_MASK;
    if (difference >= ANGLE_180) {
        difference -= ANGLE_360;
    }
    if (difference != 0) {
        if (abs(difference) < 512 || (flags & 2)) {
            if (difference > 0) {
                if (difference > turnStep) {
                    angle += turnStep;
                } else {
                    angle = targetAngle;
                }
            } else if (difference < -turnStep) {
                angle -= turnStep;
            } else {
                angle = targetAngle;
            }
            self->rotation.heading = angle;
        } else if (!(flags & 1)) {
            self->target = 0;
        }
    }
    if (targetAngle == angle) {
        aimed |= 2;
    }
    return aimed == 3;
}

/* 0x800CED68 */
void AnimateMainWeaponFire(Player *player)
{
    int phase;
    int buttons;
    int weapon;
    WeaponRecord *timing;
    phase = (signed char)player->firePhase;
    buttons = player->buttonsHeld;
    weapon = player->currentMainWeapon;
    timing = &g_weaponRecords[weapon];
    switch (phase) {
        case 0:
            if ((signed char)player->secondaryPose == timing->fireFrame) {
                player->firePhase += 2;
                player->weaponFireFlags |= PLAYER_MAIN_SHOT_RELEASED;
            }
            break;
        case 1:
            if ((player->weaponFireFlags & PLAYER_FIRE_UPPER_BODY_ONLY) == 0) {
                SetPrimaryAnimationSequence(player, player->animation, timing->fireFrame);
            }
            SetSecondaryAnimationSequence(player, player->weaponFireFlags & 3, ChoosePlayerMotion112(player),
                                          timing->fireFrame);
            player->firePhase++;
            player->weaponFireFlags |= PLAYER_MAIN_SHOT_RELEASED;
            break;
        case 2:
            player->weaponFireFlags &= ~(PLAYER_SPECIAL_SHOT_RELEASED | PLAYER_MAIN_SHOT_RELEASED);
            if (timing->canRepeat != 0) {
                if ((signed char)player->secondaryPose != timing->rapidFireBaseFrame + GetWeaponRapid(player, weapon)) {
                    break;
                }
                player->firePhase++;
            } else {
                player->firePhase += 2;
                break;
            }
        case 3:
            if ((signed char)player->secondaryPose == timing->endFireFrame) {
                player->firePhase++;
            } else if ((buttons & player->mainWeaponButton) != 0 &&
                       (player->weaponFireFlags & (PLAYER_CAN_FIRE | PLAYER_MAIN_WEAPON_READY)) ==
                           (PLAYER_CAN_FIRE | PLAYER_MAIN_WEAPON_READY)) {
                player->weaponFireFlags = player->weaponFireFlags & 0xff38 | PLAYER_MAIN_REFIRE;
            }
            break;
        case 4:
            if ((signed char)player->secondaryAnimationStatus == -1) {
                player->weaponFireFlags &= 0x3f38;
            }
            break;
    }
}

/* 0x800CE5A0 */
void AnimateSpecialWeaponFire(Player *player)
{
    signed char phase;
    int buttons;
    int weapon;
    WeaponRecord *timing;
    phase = (signed char)player->firePhase;
    buttons = player->buttonsHeld;
    weapon = (signed char)player->currentSpecialWeapon;
    timing = &g_weaponRecords[weapon];
    switch (phase) {
        case 0:
            if ((signed char)player->secondaryPose == timing->fireFrame) {
                player->firePhase += 2;
                player->weaponFireFlags |= PLAYER_SPECIAL_SHOT_RELEASED;
            }
            break;
        case 1:
            if ((player->weaponFireFlags & PLAYER_FIRE_UPPER_BODY_ONLY) == 0) {
                SetPrimaryAnimationSequence(player, player->animation, timing->fireFrame);
            }
            SetSecondaryAnimationSequence(player, player->weaponFireFlags & 3, ChoosePlayerMotion96(player),
                                          timing->fireFrame);
            player->firePhase++;
            player->weaponFireFlags |= PLAYER_SPECIAL_SHOT_RELEASED;
            break;
        case 2:
            player->weaponFireFlags &= ~(PLAYER_SPECIAL_SHOT_RELEASED | PLAYER_MAIN_SHOT_RELEASED);
            if (timing->canRepeat != 0 &&
                (int16_t)player->specialWeaponEnergy >= (int16_t)player->specialWeaponShotCost) {
                if ((signed char)player->secondaryPose != timing->rapidFireBaseFrame + GetWeaponRapid(player, weapon)) {
                    break;
                }
                player->firePhase++;
            } else {
                player->firePhase += 2;
                break;
            }
        case 3:
            if ((signed char)player->secondaryPose >= timing->endFireFrame) {
                player->firePhase++;
                break;
            }
            if ((buttons & player->specialWeaponButton) != 0 &&
                (player->weaponFireFlags & (PLAYER_CAN_FIRE | PLAYER_SPECIAL_WEAPON_READY)) ==
                    (PLAYER_CAN_FIRE | PLAYER_SPECIAL_WEAPON_READY)) {
                player->weaponFireFlags = player->weaponFireFlags & 0xff38 | PLAYER_SPECIAL_REFIRE;
            }
            break;
        case 4:
            if ((signed char)player->secondaryAnimationStatus == -1) {
                player->weaponFireFlags &= 0x3f38;
            }
            break;
    }
}

/* 0x800CE36C */
void FireSpecialWeapon(Player *player)
{
    Effect *effect;
    g_specialWeaponFireActions[player->currentSpecialWeapon](player);
    if ((player->weaponFireFlags & PLAYER_SPECIAL_SHOT_RELEASED) != 0) {
        effect = CreateEffect();
        if (effect != 0) {
            effect->flags = 1;
            effect->type = g_weaponRecords[player->currentSpecialWeapon].effectType;
            effect->spawnFlags |= 1;
            if (player->lockOnIndex != 0 && player->lockOnBlocked == 0) {
                effect->variant = 1;
                EFFECT_AIM_DATA(effect)->targeting.aimPoint = PLAYER_AIM_DATA(player)->targeting.lockOnAimPoint;
                effect->target = player->lockOnTarget;
            } else {
                effect->variant = 0;
                EFFECT_AIM_DATA(effect)->targeting.aimPoint = PLAYER_AIM_DATA(player)->targeting.nearbyAimPoint;
                effect->target = player->nearbyTarget;
            }
            effect->spawn.spawnSettings = 0;
        }
    }
}

/* 0x800CE488 */
void FireMainWeapon(Player *player)
{
    Effect *effect;
    g_mainWeaponFireActions[player->currentMainWeapon](player);
    if ((player->weaponFireFlags & PLAYER_MAIN_SHOT_RELEASED) != 0) {
        effect = CreateEffect();
        if (effect != 0) {
            effect->flags = 3;
            effect->type = g_weaponRecords[player->currentMainWeapon].effectType;
            effect->spawnFlags |= 1;
            if (player->lockOnIndex != 0 && player->lockOnBlocked == 0) {
                effect->variant = 1;
                EFFECT_AIM_DATA(effect)->targeting.aimPoint = PLAYER_AIM_DATA(player)->targeting.lockOnAimPoint;
                effect->target = player->lockOnTarget;
                return;
            }
            effect->variant = 0;
            EFFECT_AIM_DATA(effect)->targeting.aimPoint = PLAYER_AIM_DATA(player)->targeting.nearbyAimPoint;
            effect->target = player->nearbyTarget;
        }
    }
}

/* 0x800CF314 */
void LoadSpecialWeaponStats(int refill)
{
    Player *player = &g_player;
    if (refill != 0) {
        player->specialWeaponMaxReserve = player->specialWeaponReserve =
            (int16_t)GetWeaponEnergy(player, player->equippedSpecialWeapon);
    }
    player->specialWeaponRecharge = g_specialWeaponEnergyStats[player->equippedSpecialWeapon].recharge;
    player->specialWeaponShotCost = g_specialWeaponEnergyStats[player->equippedSpecialWeapon].shotCost;
    player->specialWeaponEnergy = player->specialWeaponMaxEnergy =
        g_specialWeaponEnergyStats[player->equippedSpecialWeapon].maxEnergy;
}

/* 0x800CF38C */
void UpdateSpecialWeaponEnergy(Player *player)
{
    int amount;
    if (player->currentSpecialWeapon != 0 &&
        (player->status & (PLAYER_BUSTER_WEAKENED | PLAYER_ON_WEAKENING_FLOOR)) != 0 &&
        player->specialWeaponMaxReserve < 0x7fff) {
        amount = player->specialWeaponRecharge * 2;
        if (player->specialWeaponReserve != 0) {
            if (player->specialWeaponReserve > amount) {
                player->specialWeaponReserve -= amount;
            } else {
                player->specialWeaponReserve = 0;
            }
        } else if (player->specialWeaponEnergy > amount) {
            player->specialWeaponEnergy -= amount;
        } else {
            player->specialWeaponEnergy = 0;
        }
    }
    if ((player->weaponFireFlags & PLAYER_FIRING_SPECIAL) == 0 && player->specialWeaponActive == 0) {
        if (player->specialWeaponMaxReserve == 0) {
            player->specialWeaponEnergy += player->specialWeaponRecharge;
            if (player->specialWeaponEnergy >= player->specialWeaponShotCost) {
                player->weaponFireFlags |= PLAYER_SPECIAL_WEAPON_READY;
                return;
            }
        } else if (player->currentSpecialWeapon != 0) {
            amount = player->specialWeaponMaxEnergy - player->specialWeaponEnergy;
            if (amount != 0) {
                if (amount > player->specialWeaponRecharge) {
                    amount = player->specialWeaponRecharge;
                }
                if (amount > player->specialWeaponReserve) {
                    amount = player->specialWeaponReserve;
                }
                if (player->specialWeaponMaxReserve < 0x7fff) {
                    player->specialWeaponReserve -= amount;
                }
                player->specialWeaponEnergy += amount;
                if (player->specialWeaponEnergy >= player->specialWeaponShotCost) {
                    player->weaponFireFlags |= PLAYER_SPECIAL_WEAPON_READY;
                }
            }
        }
    }
}

/* 0x800CD9D4 */
void UpdateWeaponEnergyFlags(Player *player)
{
    int mainWeaponEnergy;
    int mainWeaponShotCount;
    player->weaponFireFlags |= PLAYER_CAN_FIRE;
    mainWeaponShotCount = player->mainWeaponShotCount;
    mainWeaponEnergy = GetWeaponEnergy(player, player->currentMainWeapon);
    if (mainWeaponShotCount < mainWeaponEnergy) {
        player->weaponFireFlags |= PLAYER_MAIN_WEAPON_READY;
    }
    if (player->specialWeaponEnergy >= player->specialWeaponShotCost) {
        player->weaponFireFlags |= PLAYER_SPECIAL_WEAPON_READY;
    }
}

/* 0x800CF240 */
void SelectSpecialWeaponMode(int mode)
{
    Player *player = &g_player;
    player->specialWeaponMode = (signed char)mode;
    if ((signed char)mode < 0) {
        return;
    }
    switch ((signed char)mode) {
        case 0:
            player->currentSpecialWeapon = WEAPON_LIFTER;
            player->currentMainWeapon = WEAPON_KICK;
            return;
        case 1:
            if (player->variant == 0 && (signed char)player->specialWeaponAllowed != 0) {
                player->currentSpecialWeapon = player->equippedSpecialWeapon;
            } else {
                player->currentSpecialWeapon = WEAPON_LIFTER;
            }
            player->currentMainWeapon = player->selectedMainWeapon;
            return;
        case 2:
            player->equippedSpecialWeapon = WEAPON_AQUA_BLASTER;
            if (player->variant == 0 && (signed char)player->specialWeaponAllowed != 0) {
                player->currentSpecialWeapon = player->equippedSpecialWeapon;
            } else {
                player->currentSpecialWeapon = WEAPON_LIFTER;
            }
            player->currentMainWeapon = WEAPON_KICK;
            return;
    }
}

/* 0x800CE79C */
void FireBusterCannon(Player *player)
{
    int phase;
    WeaponRecord *timing;
    timing = &g_weaponRecords[player->currentSpecialWeapon];
    phase = (signed char)player->firePhase;
    switch (phase) {
        case 0:
            if ((signed char)player->secondaryPose == timing->fireFrame) {
                player->velocity.z = 768;
                player->firePhase += 2;
                player->weaponFireFlags |= PLAYER_SPECIAL_SHOT_RELEASED;
                return;
            }
            break;
        case 1:
            player->firePhase++;
            player->weaponFireFlags |= PLAYER_SPECIAL_SHOT_RELEASED;
            return;
        case 2:
            player->weaponFireFlags &= ~(PLAYER_SPECIAL_SHOT_RELEASED | PLAYER_MAIN_SHOT_RELEASED);
            player->firePhase++;
            return;
        case 3:
            if ((signed char)player->slipping == 0) {
                player->velocity.z -= 224;
                if (player->velocity.z < 0) {
                    player->velocity.z = 0;
                }
            }
            if ((signed char)player->secondaryAnimationStatus == -1) {
                player->weaponFireFlags &= 0x3f38;
            }
    }
}

/* 0x800DCAA0 */
PlayerStateFunc g_specialWeaponFireActions[18] = {
    0,
    AnimateSpecialWeaponFire,
    AnimateSpecialWeaponFire,
    AnimateSpecialWeaponFire,
    FireBusterCannon,
    AnimateSpecialWeaponFire,
    AnimateSpecialWeaponFire,
    AnimateSpecialWeaponFire,
    FireHeldSpecialWeapon,
    AnimateSpecialWeaponFire,
    0,
    SwingBladeArm,
    FireHeldSpecialWeapon,
    AnimateSpecialWeaponFire,
    AnimateSpecialWeaponFire,
    FireHeldSpecialWeapon,
    AnimateSpecialWeaponFire,
    FireHeldSpecialWeapon,
};

/* 0x800DC710 */
WeaponRecord g_weaponRecords[18] = {
    { 0, 0, 0, 0, 0, 0, 0, 0 },   { 1, 0, 0, 0, 0, 0, 0, 0 },   { 1, 4, 13, 1, 1, 1, 1, 1 },
    { 0, 0, 0, 0, 0, 0, 0, 2 },   { 7, 0, 0, 0, 0, 0, 0, 3 },   { 5, 9, 13, 0, 0, 0, 0, 4 },
    { 5, 14, 17, 1, 1, 1, 1, 5 }, { 1, 8, 13, 1, 1, 1, 1, 6 },  { 5, 6, 13, 0, 0, 0, 1, 7 },
    { 1, 6, 13, 1, 1, 1, 1, 8 },  { 0, 0, 0, 0, 1, 1, 1, 0 },   { 2, 0, 0, 0, 0, 0, 0, 10 },
    { 2, 5, 8, 0, 0, 0, 1, 11 },  { 4, 6, 10, 1, 1, 1, 1, 12 }, { 2, 10, 13, 1, 1, 1, 1, 13 },
    { 5, 6, 13, 0, 0, 0, 1, 14 }, { 4, 0, 0, 0, 1, 1, 1, 15 },  { 5, 6, 13, 0, 0, 0, 1, 16 },
};

/* 0x800DCAE8 */
PlayerStateFunc g_mainWeaponFireActions[3] = { 0, AnimateMainWeaponFire, AnimateMainWeaponFire };

/* 0x800CBCD4 */
int ShouldStopFiringOnLanding(Player *player)
{
    int mode;
    signed char weapon;
    if (player->carryFlags & PLAYER_THROWING) {
    stopFiring:
        return 1;
    }
    mode = player->weaponFireFlags & (PLAYER_FIRING_MAIN | PLAYER_FIRING_SPECIAL);
    if (mode == PLAYER_FIRING_SPECIAL) {
        weapon = player->currentSpecialWeapon;
        if (weapon != 0 && g_weaponRecords[weapon].keepsFiringOnLanding == 0) {
            goto stopFiring;
        }
    }
    if (mode == PLAYER_FIRING_MAIN && g_weaponRecords[player->currentMainWeapon].keepsFiringOnLanding == 0) {
        goto stopFiring;
    }
    return 0;
}

/* 0x800CBD68 */
int ShouldStopTurningWhileFiring(Player *player)
{
    int mode;
    signed char weapon;
    if (player->carryFlags & PLAYER_THROWING) {
    stopFiring:
        return 1;
    }
    mode = player->weaponFireFlags & (PLAYER_FIRING_MAIN | PLAYER_FIRING_SPECIAL);
    if (mode == PLAYER_FIRING_SPECIAL) {
        weapon = player->currentSpecialWeapon;
        if (weapon != 0 && g_weaponRecords[weapon].canTurnWhileFiring == 0) {
            goto stopFiring;
        }
    }
    if (mode == PLAYER_FIRING_MAIN && g_weaponRecords[player->currentMainWeapon].canTurnWhileFiring == 0) {
        goto stopFiring;
    }
    return 0;
}

/* 0x800CB670 */
int TryFirePlayerWeapons(Player *player, int mode)
{
    uint16_t buttons;
    int specialFiresWhileMoving;
    int mainFiresWhileMoving;

    buttons = player->buttonsHeld;
    if (player->carryFlags != 0) {
        return 0;
    }
    if (player->specialWeaponActive != 0) {
        return 0;
    }
    if (ClassifyPlayerMotionFlags(player) == 0 && (buttons & player->specialWeaponButton) != 0 &&
        player->currentSpecialWeapon == 0) {
        return 0;
    }
    specialFiresWhileMoving = g_weaponRecords[player->currentSpecialWeapon].firesWhileMoving;
    mainFiresWhileMoving = g_weaponRecords[player->currentMainWeapon].firesWhileMoving;
    if ((player->weaponFireFlags & (PLAYER_FIRING_SPECIAL | PLAYER_FIRING_MAIN)) == 0) {
        if (player->currentSpecialWeapon == WEAPON_SHIELD_ARM &&
            (player->weaponFireFlags & (PLAYER_SPECIAL_REFIRE | PLAYER_MAIN_REFIRE)) == 0 &&
            (player->weaponFireFlags & (PLAYER_CAN_FIRE | PLAYER_SPECIAL_WEAPON_READY)) ==
                (PLAYER_CAN_FIRE | PLAYER_SPECIAL_WEAPON_READY)) {
            player->weaponFireFlags &= ~PLAYER_SPECIAL_FIRE_QUEUED;
            if ((buttons & player->specialWeaponButton) != 0) {
                return 0;
            }
        }
        if ((player->weaponFireFlags & PLAYER_MAIN_REFIRE) != 0 &&
            ((buttons & player->mainWeaponButton) != 0 || (player->weaponFireFlags & PLAYER_MAIN_FIRE_QUEUED) != 0) &&
            (player->weaponFireFlags & (PLAYER_CAN_FIRE | PLAYER_MAIN_WEAPON_READY)) ==
                (PLAYER_CAN_FIRE | PLAYER_MAIN_WEAPON_READY) &&
            TryStartPlayerFirePose(player, 0, mode, mainFiresWhileMoving) != 0) {
            player->weaponFireFlags &=
                ~(PLAYER_SPECIAL_FIRE_QUEUED | PLAYER_MAIN_FIRE_QUEUED | PLAYER_SPECIAL_REFIRE | PLAYER_MAIN_REFIRE);
            PLAYER_DATA(player)->fire.state.halfword = 1;
            return 1;
        }
        if ((player->weaponFireFlags & PLAYER_SPECIAL_REFIRE) != 0 &&
            ((buttons & player->specialWeaponButton) != 0 ||
             (player->weaponFireFlags & PLAYER_SPECIAL_FIRE_QUEUED) != 0) &&
            (player->weaponFireFlags & (PLAYER_CAN_FIRE | PLAYER_SPECIAL_WEAPON_READY)) ==
                (PLAYER_CAN_FIRE | PLAYER_SPECIAL_WEAPON_READY) &&
            TryStartPlayerFirePose(player, 2, mode, specialFiresWhileMoving) != 0) {
            player->weaponFireFlags &=
                ~(PLAYER_SPECIAL_FIRE_QUEUED | PLAYER_MAIN_FIRE_QUEUED | PLAYER_SPECIAL_REFIRE | PLAYER_MAIN_REFIRE);
            PLAYER_DATA(player)->fire.state.halfword = 1;
            return 1;
        }
        if (((buttons & player->mainWeaponButton) != 0 || (player->weaponFireFlags & PLAYER_MAIN_FIRE_QUEUED) != 0) &&
            (player->weaponFireFlags & (PLAYER_CAN_FIRE | PLAYER_MAIN_WEAPON_READY)) ==
                (PLAYER_CAN_FIRE | PLAYER_MAIN_WEAPON_READY)) {
            player->weaponFireFlags &= ~(PLAYER_SPECIAL_FIRE_QUEUED | PLAYER_MAIN_FIRE_QUEUED);
            return TryStartPlayerFirePose(player, 4, mode, mainFiresWhileMoving);
        }
        if (((buttons & player->specialWeaponButton) != 0 ||
             (player->weaponFireFlags & PLAYER_SPECIAL_FIRE_QUEUED) != 0) &&
            (player->weaponFireFlags & (PLAYER_CAN_FIRE | PLAYER_SPECIAL_WEAPON_READY)) ==
                (PLAYER_CAN_FIRE | PLAYER_SPECIAL_WEAPON_READY)) {
            player->weaponFireFlags &= ~(PLAYER_SPECIAL_FIRE_QUEUED | PLAYER_MAIN_FIRE_QUEUED);
            return TryStartPlayerFirePose(player, 6, mode, specialFiresWhileMoving);
        }
    }
    player->weaponFireFlags &= ~(PLAYER_SPECIAL_FIRE_QUEUED | PLAYER_MAIN_FIRE_QUEUED);
    return 0;
}

/* 0x800CBC34 */
uint32_t IsFireButtonHeldForWeapon(Player *player)
{
    uint16_t buttonsHeld = player->buttonsHeld;
    if (((buttonsHeld & player->specialWeaponButton) != 0 && player->currentSpecialWeapon != 0 &&
         player->specialWeaponEnergy >= player->specialWeaponShotCost &&
         g_weaponRecords[player->currentSpecialWeapon].firesWhileMoving == 0) ||
        ((buttonsHeld & player->mainWeaponButton) != 0 &&
         g_weaponRecords[player->currentMainWeapon].firesWhileMoving == 0)) {
        return 1;
    }
    return 0;
}
