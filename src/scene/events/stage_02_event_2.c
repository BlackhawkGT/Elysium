#include "angles.h"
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
#include "packet_tags.h"
#include "player.h"
#include "scalar_types.h"
#include "stage_event_state.h"
#include "state_tables.h"
#include "units.h"
#include "world_units.h"
#include "event_scene_views.h"
#include "scene_data.h"
#include "audio_functions.h"
#include "main_disc.h"
#include "area_transition.h"
#include "screen_fade_state.h"
#include "draw_env.h"
#include "main_state_words.h"

/* 0x800F01A4 */
void Stage02_DrawBlinkingQuad(EventScene *scene)
{
    uint8_t blinkTimer;
    uint8_t frameU;
    uint32_t *packet;
    blinkTimer = scene->actorTimeData.data.stage02.blinkTimer;
    frameU = ((blinkTimer & 2) == 0) << 6;
    scene->actorTimeData.data.stage02.blinkTimer = blinkTimer + 1;
    packet = g_nextEffectPacket;
    packet[1] = 0x2c808080;
    packet[2] = ((uint32_t)g_stage02BlinkingQuadCorner0Y << 16) | g_stage02BlinkingQuadCorner0X;
    packet[4] = g_stage02BlinkingQuadCorner1X;
    packet[3] = frameU | 0x3dc0c000;
    packet[5] = (frameU + 0x3f) | 0x25c000;
    packet[7] = frameU | 0xff00;
    packet[9] = (frameU + 0x3f) | 0xff00;
    packet[6] = ((uint32_t)g_stage02BlinkingQuadCorner2Y << 16) | g_stage02BlinkingQuadCorner2X;
    packet[8] = 0;
    g_nextEffectPacket = packet + 10;
}

/* 0x800EF658 */
void Stage02Event_GoToArea1(EventScene *scene)
{
    AreaTransition *transition = &g_areaTransition;
    switch (scene->cueTime) {
        case 0:
            break;
        case 350:
            transition->state = -1;
            transition->stage = 2;
            transition->area = 1;
            transition->placement = 0;
            transition->doorId = 0;
            transition->doorParam = 0;
            transition->posX = 0;
            transition->posY = 0;
            transition->posZ = 0;
            transition->angle = 0;
            transition->fadeOut = 0xff;
            transition->fadeIn = 0xff;
            AdvanceEventSceneCue(1);
            break;
    }
}

/* 0x800EFD08 */
void Stage02Event_LoadAndPlayVoice(EventScene *scene)
{
    switch (scene->cuePhase) {
        case 0:
            BeginCurrentStreamFade(8);
            scene->flags |= EVENT_SKIP_LOCKED;
            scene->cuePhase++;
        case 1:
            if (IsCurrentStreamStopped() != 0) {
                QueueDiscFile(0x41);
                scene->cuePhase++;
                return;
            }
            break;
        case 2:
            if ((g_discRequestFlags & DISC_REQUESTS_QUEUED) == 0) {
                g_modelBufferIndex ^= 1;
                SelectActorRenderBuffer();
                PlayVoiceClip(7);
                scene->cuePhase++;
                return;
            }
            break;
        case 3:
            if (IsCurrentStreamPlaying() != 0) {
                scene->cuePhase = 0;
                AdvanceEventSceneCue(1);
            }
    }
}

/* 0x800F00E0 */
void Stage02_DrawFadingQuad(EventScene *scene)
{
    EffectSprite *packet;
    int color;
    signed char level = scene->actorTimeData.data.stage02.quadFade;
    if (level != 0) {
        scene->actorTimeData.data.stage02.quadFade--;
        color = 0xf0f0f0 >> (4 - level);
        packet = (EffectSprite *)g_nextEffectPacket;
        packet->colorCode = color | 0x2e000000;
        packet->xy = ((uint32_t)g_stage02FadingQuadCorner0Y << 16) | g_stage02FadingQuadCorner0X;
        packet->z = g_stage02FadingQuadCorner1X;
        packet->uv0Clut = 0x3dc08000;
        packet->uv1Tpage = 0x25802f;
        packet->uv2 = 0xbf00;
        packet->uv3 = 0xbf2f;
        packet->sizeAngle = ((uint32_t)g_stage02FadingQuadCorner2Y << 16) | g_stage02FadingQuadCorner2X;
        packet->x3y3 = 0;
        g_nextEffectPacket = (uint32_t *)(packet + 1);
    }
}
