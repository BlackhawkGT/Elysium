#include "flag_names.h"
#include "game_functions.h"
#include "game_globals.h"
#include "gameplay_state.h"
#include "nino_ruins_currents.h"
#include "player_struct.h"
#include "random.h"
#include "stage_event_reset.h"
#include "sound_names.h"

/* 0x800F815C */
void RunNinoRuinsCCurrentsAndBubbles(SmallEntity *self)
{
    ShortVector playerPoint;
    Player *player;
    StageEventState *event = &g_stageEventEntityTable.event;
    int bubbles;
    uint32_t seed;
    uint32_t index;
    NinoRuinsCurrentData *data = NINO_RUINS_CURRENT_DATA(self);
    int r;
    int radius;

    if (!IsGameFlagSet(FLAG_NINO_RUINS_C_DRAINED)) {
        switch (g_gameplayState.location.bytes.area) {
            case 2:
            case 13:
                if (self->phase == 0) {
                    event->entities[2].body->spawn.settings.spawnSetting = 2;
                    self->phase++;
                }
                if ((signed char)event->entities[1].body->spawn.settings.spawnSetting == 0) {
                    if (data->soundTimer == 0) {
                        PlaySoundAtShortPosition(SOUND_NINO_RUINS_CURRENT, &self->position.x);
                        data->soundTimer = 20;
                        self->phase++;
                    }
                    data->soundTimer--;
                    player = &g_player;
                    playerPoint.x = player->position.components.x.parts.units;
                    playerPoint.y = player->position.components.y.parts.units;
                    playerPoint.z = player->position.components.z.parts.units;
                    r = GetDistanceXZShort(&playerPoint.x, &self->position.x);
                    radius = self->spawn.values.spawnValue2;
                    if (r < radius) {
                        player->beingPulled = 1;
                        player->pullCenter.x = self->position.x;
                        player->pullCenter.y = self->position.y;
                        player->pullCenter.z = self->position.z;
                        player->pullStrength = self->spawn.values.spawnValue;
                        player->pullRadius = radius;
                    }
                    bubbles = 1;
                    do {
                        SpawnUnderwaterBubblesAt(
                            &g_ninoRuinsCUnderwaterBubblePlacements[g_gameplayState.location.bytes.area]
                                                                   [data->bubbleIndex],
                            1);
                        data->bubbleIndex++;
                        bubbles--;
                        if (data->bubbleIndex == 8) {
                            data->bubbleIndex = 0;
                        }
                    } while (bubbles != 0);
                    data->timer--;
                    if (data->timer < 0) {
                        data->timer = 0;
                        data->bubbleFrames = 0;
                    }
                    return;
                }
                if (self->subPhase == 0) {
                    SetGameFlag(FLAG_NINO_RUINS_C_CURRENT_WARNING_SHOWN);
                    self->subPhase = 1;
                }
                data->soundTimer = 0;
        }
        if (data->timer <= data->bubbleFrames) {
            SpawnUnderwaterBubblesAt(
                &g_ninoRuinsCUnderwaterBubblePlacements[g_gameplayState.location.bytes.area][data->bubbleIndex], 0);
            if (data->timer == 0) {
                seed = NEXT_RANDOM2();
                data->timer = (seed & 0x3f) + 64;
                seed = g_randomSeed = NEXT_RANDOM_SEED2(seed);
                index = seed % g_ninoRuinsCUnderwaterBubblePlacementCounts[g_gameplayState.location.bytes.area];
                data->bubbleIndex = index;
                data->bubbleFrames =
                    g_ninoRuinsCUnderwaterBubblePlacements[g_gameplayState.location.bytes.area][index].delay +
                    ((g_randomSeed = NEXT_RANDOM_SEED2(seed)) & 0xf);
            }
        }
    } else {
        switch (g_gameplayState.location.bytes.area) {
            case 2:
            case 13:
                if (self->phase == 0) {
                    event->entities[2].body->spawn.settings.spawnSetting = 2;
                    self->phase++;
                }
        }
    }
    data->timer--;
    if (data->timer < 0) {
        data->timer = 0;
        data->bubbleFrames = 0;
    }
}
