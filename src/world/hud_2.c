#include "dialogue_event.h"
#include "entity.h"
#include "game_functions.h"
#include "game_globals.h"
#include "collision_state.h"
#include "gameplay_state.h"
#include "minimap_runtime_state.h"
#include "player_struct.h"
#include "scalar_types.h"
#include "main_video_task.h"
#include "gauges.h"

void UpdateMinimapSlide(void);
extern void (*g_minimapDrawer)(void);

#define g_minimapSetting (g_gameplayState.minimapSetting)
#define g_specialWeaponMode (g_player.specialWeaponMode)

/* 0x800BB24C */
void UpdateHud(void)
{
    if (g_dangerWarning != 0) {
        if (g_specialWeaponMode == 0) {
            g_dangerWarning = -1;
        } else if (g_dangerWarning == 1) {
            PlaySoundAlways(0x88);
            g_dangerWarning++;
        }
    }
    UpdateGauges();
    UpdateMinimapSlide();
}

/* 0x800BB2C8 */
void DrawHud(void)
{
    DrawGauges();
    if (g_minimapDrawer != 0) {
        MINIMAP_ON_ITS_SIDE(g_minimapDrawer()); /* widescreen */
    }
}

/* 0x800BB304 */
void UpdateMinimapSlide(void)
{
    Minimap *minimap = &g_minimapRuntimeState;
    uint8_t flags = minimap->flags.bytes.flags;
    if ((flags & 1) == 0) {
        return;
    }
    if (g_minimapSetting == 0 || (flags & 2) == 0) {
        if (minimap->startup.bytes.state == 0) {
            return;
        }
        minimap->startup.bytes.state = 3;
    }
    switch (minimap->startup.bytes.state) {
        case 0:
            if (g_eventSceneFlags == 0 && g_screenFadeDirection == 0 && g_dialogueEvent.active == 0) {
                minimap->startup.bytes.state = 1;
            }
            break;
        case 1:
            if (g_eventSceneFlags != 0 || g_screenFadeDirection != 0 || g_dialogueEvent.active != 0) {
                minimap->startup.bytes.state = 3;
                break;
            }
            minimap->position.halves.x += 16;
            if (minimap->position.halves.x >= 12) {
                minimap->position.halves.x = 12;
                minimap->startup.bytes.state = 2;
            }
            break;
        case 2:
            if (g_eventSceneFlags != 0 || g_screenFadeDirection != 0 || g_dialogueEvent.active != 0) {
                minimap->startup.bytes.state = 3;
            }
            break;
        case 3:
            if (g_eventSceneFlags == 0 && g_screenFadeDirection == 0 && g_dialogueEvent.active == 0) {
                minimap->startup.bytes.state = 1;
            }
            minimap->position.halves.x -= 16;
            if (minimap->position.halves.x <= -136) {
                minimap->position.halves.x = -136;
                minimap->startup.bytes.state = 0;
            }
            break;
    }
}
