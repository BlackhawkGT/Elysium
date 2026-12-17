#include "angles.h"
#include "audio_functions.h"
#include "dialogue_event.h"
#include "effect_sprite.h"
#include "entity_allocators.h"
#include "entity_pool_updates.h"
#include "entity_spawn.h"
#include "event_scene.h"
#include "fixed_point.h"
#include "flag_names.h"
#include "item_ids.h"
#include "items.h"
#include "player.h"
#include "player_position_words.h"
#include "player_struct.h"
#include "scalar_types.h"
#include "stage_event_state.h"
#include "state_tables.h"
#include "units.h"
#include "world_units.h"
#include "audio_listener.h"
#include "spawn_group_triggers.h"
#include "entity.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "game_records.h"
#include "message_trigger_controllers.h"
#include "main_video_task.h"

/* 0x800ED2E4 */
void UpdateTutorialHints(SmallEntity *self)
{
    if (self->variant == 0xff) {
        g_player.life = g_player.maxLife;
        return;
    }
    switch (self->state) {
        case 0:
            if ((g_storyProgress & 0xFF) > (signed char)self->spawn.settings.spawnSetting3) {
                RemoveSmallEntity(self);
                return;
            }
            ++self->state;
        case 1:
            if (g_eventSceneFlags || g_dialogueEvent.active)
                return;
            if (self->extra.heading != -1 && IsGameFlagSet(*(uint16_t *)&self->extra.heading)) {
                RemoveSmallEntity(self);
                return;
            }
            g_tutorialHintVariants[self->variant](self);
            return;
        case 2:
            RemoveSmallEntity(self);
            return;
    }
}

/* 0x801000BC */
void TriggerSpawnGroupWhenPlayerCrosses(SmallEntity *trigger)
{
    Player *player = &g_player;
    if (!trigger->state) {
        ZeroWordRange(&trigger->data.words[0], &trigger->data.words[1]);
        trigger->state = 1;
    }
    switch (trigger->variant) {
        case 0:
            if (player->position.components.x.parts.units >= trigger->position.x)
                TriggerSpawnGroupByKind(trigger);
            break;
        case 1:
            if (player->position.components.x.parts.units <= trigger->position.x)
                TriggerSpawnGroupByKind(trigger);
            break;
        case 2:
            if (player->position.components.z.parts.units >= trigger->position.z)
                TriggerSpawnGroupByKind(trigger);
            break;
        case 3:
            if (player->position.components.z.parts.units <= trigger->position.z)
                TriggerSpawnGroupByKind(trigger);
            break;
    }
}

/* 0x800EF3B8 */
void MotherZoneC_WhiteOutAfterWojigairon(SmallEntity *self)
{
    uint16_t timer;
    if (IsGameFlagSet(FLAG_MOTHER_ZONE_C_AREA1_CLEARED))
        return;
    switch (self->step) {
        case 0:
            if (IsGameFlagSet(FLAG_MOTHER_ZONE_WOJIGAIRON_DEFEATED)) {
                self->spawn.values.spawnValue = 90;
                ++self->step;
            }
            return;
        case 1:
            timer = (uint16_t)self->spawn.values.spawnValue;
            if (!self->spawn.values.spawnValue) {
                StartScreenFade(FADE_OUT_TO_WHITE, 0);
                self->spawn.values.spawnValue = 10;
                ++self->step;
            } else
                self->spawn.values.spawnValue = timer - 1;
            return;
        case 2:
            if (g_screenFadeDirection)
                return;
            timer = (uint16_t)self->spawn.values.spawnValue;
            if (!self->spawn.values.spawnValue) {
                ControlEntityPools(POOLS_SPAWNED_UNITS | POOLS_SPAWNED_MODELS | POOLS_OBJECTS | POOLS_SPAWNED_ACTORS,
                                   POOLS_REMOVE);
                self->spawn.values.spawnValue = 20;
                ++self->step;
            } else
                self->spawn.values.spawnValue = timer - 1;
        case 3:
            timer = (uint16_t)self->spawn.values.spawnValue;
            if (!self->spawn.values.spawnValue) {
                StartScreenFade(FADE_IN_FROM_WHITE, 0);
                ++self->step;
            } else {
                self->spawn.values.spawnValue = timer - 1;
            }
            return;
        case 4:
            if (!g_screenFadeDirection) {
                g_playerInvincible = 0;
                SetGameFlag(FLAG_MOTHER_ZONE_C_AREA1_CLEARED);
                ++self->step;
            }
            return;
        case 5:
            return;
    }
}
