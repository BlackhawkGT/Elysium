#include "angles.h"
#include "callbacks.h"
#include "callbacks_entity.h"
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
#include "map_piece.h"
#include "message_ids.h"
#include "player.h"
#include "quailbon.h"
#include "scalar_types.h"
#include "scene_functions.h"
#include "stage_data.h"
#include "stage_event_state.h"
#include "stage_functions.h"
#include "state_tables.h"
#include "units.h"
#include "world_units.h"
#include "kimotoma_e_stage_flags.h"
#include "main_resource_bits.h"

/* 0x800E7778 */
void UpdateCalincaRuinsC_Area1(CalincaAreaEventState *event)
{
    int j;
    int mammoosInPits;
    SmallEntity *spawnedEntity;
    Actor *mammoo;
    switch (event->state) {
        case 0:
            for (mammoosInPits = 0; mammoosInPits < 3; mammoosInPits++) {
                j = mammoosInPits << 2;
                mammoo = CreateActor();
                if (mammoo != 0) {
                    event->ents[mammoosInPits] = mammoo;
                    mammoo->flags = ENTITY_ACTIVE | ENTITY_VISIBLE;
                    mammoo->spawnFlags |= 2;
                    mammoo->type = 0x34;
                    mammoo->subtype = 5;
                    if (IsGameFlagSet(g_pitMammooFlags[mammoosInPits]) == 0) {
                        mammoo->variant = 0;
                        mammoo->statsRow = 5;
                        mammoo->spawn.settings.spawnSetting3 = 0;
                        mammoo->position.components.x.parts.units = g_pitMammooSpots[j++];
                        mammoo->position.components.y.parts.units = g_pitMammooSpots[j++];
                        mammoo->position.components.z.parts.units = g_pitMammooSpots[j++];
                        mammoo->rotation.heading = g_pitMammooSpots[j];
                    } else {
                        mammoo->variant = 1;
                        mammoo->spawn.settings.spawnSetting3 = mammoosInPits;
                    }
                }
            }
            SetGameFlag(FLAG_DOOR_LOCKED(1));
            SetGameFlag(FLAG_DOOR_LOCKED(2));
            SetGameFlag(FLAG_DOOR_LOCKED(3));
            event->state = 1;
            event->timer = 600;
        case 1:
            mammoosInPits = 0;
            if (IsGameFlagSet(FLAG_CALINCA_RUINS_MAMMOO_IN_PIT_1) != 0) {
                mammoosInPits = 1;
                ClearGameFlag(FLAG_DOOR_LOCKED(1));
            }
            if (IsGameFlagSet(FLAG_CALINCA_RUINS_MAMMOO_IN_PIT_2) != 0) {
                mammoosInPits++;
                ClearGameFlag(FLAG_DOOR_LOCKED(2));
            }
            if (IsGameFlagSet(FLAG_CALINCA_RUINS_MAMMOO_IN_PIT_3) != 0) {
                mammoosInPits++;
                ClearGameFlag(FLAG_DOOR_LOCKED(3));
            }
            if (mammoosInPits == 1 && IsGameFlagSet(FLAG_CALINCA_RUINS_C_HINT_13_SHOWN) == 0) {
                SetGameFlag(FLAG_CALINCA_RUINS_C_HINT_13_SHOWN);
                SpawnCalincaMessageTrigger(0, MESSAGE_CALINCA_RUINS_C_FIRST_DOOR_OPEN);
            } else if (mammoosInPits == 2 && IsGameFlagSet(FLAG_CALINCA_RUINS_C_HINT_14_SHOWN) == 0) {
                SetGameFlag(FLAG_CALINCA_RUINS_C_HINT_14_SHOWN);
                SpawnCalincaMessageTrigger(0, MESSAGE_CALINCA_RUINS_C_SECOND_DOOR_OPEN);
            } else if (mammoosInPits == 3 && IsGameFlagSet(FLAG_CALINCA_RUINS_C_HINT_15_SHOWN) == 0) {
                SetGameFlag(FLAG_CALINCA_RUINS_C_HINT_15_SHOWN);
                SpawnCalincaMessageTrigger(0, MESSAGE_CALINCA_RUINS_C_LAST_DOOR_OPEN);
            }
            if (IsGameFlagSet(FLAG_CALINCA_RUINS_C_HINT_11_SHOWN) == 0 && mammoosInPits == 0) {
                j = event->timer;
                if (j != 0) {
                    j--;
                    if (j == 0) {
                        SetGameFlag(FLAG_CALINCA_RUINS_C_HINT_11_SHOWN);
                        SpawnCalincaMessageTrigger(0, MESSAGE_CALINCA_RUINS_C_DOORS_STAY_LOCKED);
                    }
                    event->timer = j;
                }
            }
            if (IsGameFlagSet(FLAG_CALINCA_RUINS_C_HINT_12_SHOWN) == 0) {
                for (j = 0; j < 3; j++) {
                    mammoo = event->ents[j];
                    if (!(mammoo->flags & ENTITY_ACTIVE)) {
                        SetGameFlag(FLAG_CALINCA_RUINS_C_HINT_12_SHOWN);
                        spawnedEntity = SpawnCalincaMessageTrigger(0xe, MESSAGE_CALINCA_RUINS_C_REAVERBOTS_REGENERATE);
                        if (spawnedEntity != 0) {
                            spawnedEntity->position.x = 30; /* frames for ShowMessageAfterDelay to wait */
                        }
                    }
                }
            }
            break;
    }
    if (IsGameFlagSet(FLAG_STAGE_SCENE_REQUESTED) != 0) {
        StartEventScene(EVENT_SCENE_STAGE_SCENE);
    }
}

/* 0x80102E48 */
/* Three x, y, z and heading groups, one for each Mammoo. */
int16_t g_pitMammooSpots[12] = {
    -768, -512, 640, 1024, 256, -512, 640, 1024, -1792, -512, 640, 1024,
};

/* 0x800E7A28 */
void CopyKimotomaEStageFlags(void)
{
    uint16_t *flagPair;
    uint32_t remaining;
    flagPair = g_kimotomaEDefeatFlags;
    remaining = 17;
    do {
        if (IsStageFlagSet(flagPair[0]) != 0) {
            SetGameFlag(flagPair[1]);
        }
        flagPair += 2;
    } while (remaining-- > 0);
}
