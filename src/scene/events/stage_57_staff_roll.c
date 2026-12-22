#include "angles.h"
#include "area_transition.h"
#include "camera.h"
#include "controller.h"
#include "effect_sprite.h"
#include "entity.h"
#include "entity_spawn.h"
#include "event_scene.h"
#include "fixed_point.h"
#include "flag_names.h"
#include "game_bin_functions.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "game_player_status.h"
#include "item_ids.h"
#include "items.h"
#include "libgpu.h"
#include "main_disc.h"
#include "main_video_task.h"
#include "menu_functions.h"
#include "message_functions.h"
#include "player.h"
#include "player_functions.h"
#include "player_views.h"
#include "render_functions.h"
#include "scalar_types.h"
#include "scene_data.h"
#include "scene_functions.h"
#include "ps1_libgpu.h"
#include "staff_roll.h"
#include "staff_roll_picture.h"
#include "staff_roll_render.h"
#include "stage_data.h"
#include "stage_event_state.h"
#include "stage_functions.h"
#include "state_tables.h"
#include "units.h"
#include "world_units.h"

/* 0x800E74A8 */
void Stage57Event_FinishStaffRoll(EventScene *scene)
{
    AreaTransition *transition = &g_areaTransition;
    Player *player;
    switch (scene->phase) {
        case 0:
            if ((g_discRequestFlags & DISC_REQUESTS_QUEUED) != 0) {
                return;
            }
            scene->phase++;
        case 1:
            Stage57_DrawScreenTint(scene);
            if (g_screenFadeDirection == 0) {
                transition->state = 2;
                transition->placement = 0;
                transition->doorId = 0;
                transition->doorParam = 0;
                transition->stage = 0x54;
                transition->area = 0;
                transition->posX = 0;
                transition->posY = -641;
                transition->posZ = 0;
                transition->angle = 0;
                transition->fadeIn = 0xff;
                transition->fadeOut = 2;
                scene->phase++;
            }
            break;
        case 2:
            if (transition->state != 0) {
                return;
            }
            if (g_screenFadeDirection != 0) {
                return;
            }
            ReleasePlayerFromEvent();
            RestoreSceneControlLock();
            player = &g_player;
            player->flags |= ENTITY_VISIBLE;
            player->airborne = 0;
            ClearGameFlag(FLAG_PAUSE_AND_RESET_DISABLED);
            SetPendingVoiceClipSeek(-1);
            FinishEventScene();
            break;
    }
}

/* 0x800E7BC8 */
void Stage57_DrawScreenTint(EventScene *scene)
{
    uint32_t *packet;
    uint32_t shade;
    packet = g_nextPacket;
    shade = STAFF_ROLL_DATA(scene)->roll.tint >> 4;
    ((SPRT *)packet)->tag = 0x4000000;
    shade = shade << 16 | shade << 8 | shade;
    PRIM_RGBC((SPRT *)packet) = shade | 0x64000000;
    PRIM_XY((SPRT *)packet, 0) = GPU_XY(0, 0);
    PRIM_UV((SPRT *)packet) = 0x7dc00000;
    PRIM_WH((SPRT *)packet) = GPU_WH(0x100, 0xf0);
    addPrims(&g_currentDrawBuffer->orderingTable[STAFF_ROLL_TINT_ORDER], packet, packet);
    packet += GPU_PACKET_WORDS(SPRT);
    SetDrawMode((DR_MODE *)packet, 1, 1, 0xbc, 0);
    addPrims(&g_currentDrawBuffer->orderingTable[STAFF_ROLL_TINT_ORDER], packet, packet);
    packet += GPU_PACKET_WORDS(DR_MODE);
    ((SPRT *)packet)->tag = 0x4000000;
    PRIM_RGBC((SPRT *)packet) = shade | 0x64000000;
    PRIM_XY((SPRT *)packet, 0) = GPU_XY(0x100, 0);
    PRIM_UV((SPRT *)packet) = 0x7dc00000;
    PRIM_WH((SPRT *)packet) = GPU_WH(0x40, 0xf0);
    addPrims(&g_currentDrawBuffer->orderingTable[STAFF_ROLL_TINT_ORDER], packet, packet);
    packet += GPU_PACKET_WORDS(SPRT);
    SetDrawMode((DR_MODE *)packet, 1, 1, 0xbe, 0);
    addPrims(&g_currentDrawBuffer->orderingTable[STAFF_ROLL_TINT_ORDER], packet, packet);
    packet += GPU_PACKET_WORDS(DR_MODE);
    g_nextPacket = packet;
}

/* 0x800E7900 */
void Stage57EventDrawFadingImage(EventScene *scene)
{
    StaffRollPicture *picture;
    StaffRollData *data;
    uint32_t *packet;
    uint32_t *firstPacket;
    uint32_t *overlayMode;
    StaffRollPictureOverlay *overlay;
    uint32_t color;
    int x, y, w, h;
    int u, v;
    data = STAFF_ROLL_DATA(scene);
    picture = data->roll.picture;
    v = picture->textureY;
    u = picture->textureX + (picture->page << (picture->colorMode + 6));
    packet = g_nextPacket;
    color = data->roll.brightness;
    color = color << 16 | color << 8 | color;
    SetDrawMode((DR_MODE *)packet, 1, 1, getTPage(picture->colorMode, 1, u, v), 0);
    ((DR_MODE *)packet)->tag = PACKET_TAG(packet + GPU_PACKET_WORDS(DR_MODE), 2);
    firstPacket = packet;
    packet += GPU_PACKET_WORDS(DR_MODE);
    ((SPRT *)packet)->tag = 0x4000000;
    PRIM_RGBC((SPRT *)packet) = color | 0x66000000;
    PRIM_XY((SPRT *)packet, 0) = (uint32_t)picture->y << 16 | (uint32_t)picture->x;
    PRIM_UV((SPRT *)packet) = (uint32_t)(picture->clutRow + picture->page) << 22;
    PRIM_WH((SPRT *)packet) = GPU_WH(0x100, g_englishVoices ? 0xf0 : 0xd0);
    addPrims(&g_currentDrawBuffer->orderingTable[STAFF_ROLL_PICTURE_ORDER], firstPacket, packet);
    packet += GPU_PACKET_WORDS(SPRT);
    if (picture->overlay != 0) {
        overlay = &(g_englishVoices ? g_staffRollPictureOverlays : g_staffRollPictureOverlaysJapanese)[picture->overlay];
        x = overlay->geometry.u + picture->x;
        y = overlay->geometry.v + picture->y;
        w = overlay->geometry.w;
        h = overlay->geometry.h;
        SetDrawMode((DR_MODE *)packet, 1, 1, getTPage(picture->colorMode, 2, u, v), 0);
        ((DR_MODE *)packet)->tag = PACKET_TAG(packet + GPU_PACKET_WORDS(DR_MODE), 2);
        overlayMode = packet;
        packet += GPU_PACKET_WORDS(DR_MODE);
        u = overlay->geometry.u;
        v = overlay->geometry.v;
        ((SPRT *)packet)->tag = 0x4000000;
        PRIM_RGBC((SPRT *)packet) = color | 0x66000000;
        PRIM_UV((SPRT *)packet) = 0x7cc00000 | (v & 0xff) << 8 | (u & 0xff);
        PRIM_XY((SPRT *)packet, 0) = (uint32_t)y << 16 | (uint32_t)x;
        PRIM_WH((SPRT *)packet) = (uint32_t)h << 16 | (w & 0xffff);
        addPrims(&g_currentDrawBuffer->orderingTable[STAFF_ROLL_PICTURE_ORDER], overlayMode, packet);
        packet += GPU_PACKET_WORDS(SPRT);
    }
    g_nextPacket = packet;
}

/* 0x800E76E0 */
void Stage57Event_ShowPicturesToMusic(EventScene *scene, AudioStreamState *stream)
{
    StaffRollData *data = STAFF_ROLL_DATA(scene);
    AudioStreamChannel *channel = &g_audioStreamState.channels[0];
    switch (scene->cueSubPhase) {
        case 0:
            data->roll.fadeStepFlag = 1;
            data->roll.brightness = 0;
            data->fadeFrames = 30;
            scene->cueSubPhase++;
        case 1:
            if (--data->fadeFrames == 0) {
                data->roll.brightness = 128;
                data->roll.fadeStepFlag = 1;
                data->fadeFrames = data->roll.picture->holdFrames;
                scene->cueSubPhase++;
            } else {
                data->roll.brightness = (30 - data->fadeFrames) * 128 / 30;
            }
            break;
        case 2:
            if (--data->fadeFrames == 0) {
                data->roll.fadeStepFlag = 1;
                data->fadeFrames = 30;
                data->roll.brightness = 128;
                scene->cueSubPhase++;
            }
            break;
        case 3:
            if (--data->fadeFrames == 0) {
                data->roll.brightness = 0;
                scene->cueSubPhase++;
            } else {
                data->roll.brightness = data->fadeFrames * 128 / 30;
            }
            break;
        case 4:
            if (STAFF_ROLL_CHANNEL_BEATS(channel) >= data->nextBeat) {
                data->nextBeat += data->roll.picture->duration;
                data->roll.picture++;
                scene->cueSubPhase = 0;
                if (data->roll.picture->overlay == -1) {
                    EVENT_START_CUE_PHASE(scene, 3);
                    data->roll.tintChange = 2;
                }
            }
            break;
    }
    Stage57EventDrawFadingImage(scene);
}

/* Queues the STAFF.BIN stream. */
/* 0x800E7650 */
void Stage57Event_StartPicturesAndMusic(EventScene *scene, AudioStreamState *stream)
{
    StaffRollData *data = STAFF_ROLL_DATA(scene);
    data->roll.picture = g_englishVoices ? g_staffRollPictures : g_staffRollPicturesJapanese;
    data->roll.brightness = 128;
    data->roll.fadeStepFlag = 0;
    QueueAudioStream(0);
    scene->cuePhase = 1;
}
