#include "angles.h"
#include "area_transition.h"
#include "camera.h"
#include "controller.h"
#include "effect_sprite.h"
#include "entity.h"
#include "entity_spawn.h"
#include "event_scene.h"
#include "event_scene_14.h"
#include "fixed_point.h"
#include "flag_names.h"
#include "game_bin_functions.h"
#include "game_dialogue_files.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "item_ids.h"
#include "items.h"
#include "libgpu.h"
#include "main_disc.h"
#include "main_video_task.h"
#include "math_macros.h"
#include "menu_functions.h"
#include "message_functions.h"
#include "packet_tags.h"
#include "player.h"
#include "player_functions.h"
#include "player_views.h"
#include "random.h"
#include "render_functions.h"
#include "scalar_types.h"
#include "scene_data.h"
#include "scene_functions.h"
#include "sine_cosine_table.h"
#include "sound_names.h"
#include "stage_data.h"
#include "stage_event_state.h"
#include "stage_functions.h"
#include "state_tables.h"
#include "units.h"
#include "world_units.h"

extern EventSceneStepFunc g_eventScene14Steps[];

/* 0x800ED508 */
void EventScene14_MovePlayerToModel(EventScene *scene)
{
    EntityBody *player = (EntityBody *)&g_player;
    EntityBody *model = GetEntityByHandle(scene->actorTimeData.data.scene14.lift);
    int counter;
    if (!scene->cueTime) {
        FIObjectPlaced(&g_player); /* frame interpolation */
        player->position = model->position;
        player->position.components.y.parts.units -= 64;
        player->rotation.heading = (model->rotation.heading - ANGLE_180) & ANGLE_MASK;
        scene->actorTimeData.data.scene14.liftSpeed = 0;
        EVENT_RESET_CUE_PHASES(scene);
    }
    switch (scene->cuePhase) {
        case 0:
            if (scene->cueTime == 60) {
                StartScreenFade(FADE_OUT_TO_BLACK, 0);
                scene->cuePhase++;
            }
            break;
        case 1:
            if (!g_screenFadeDirection) {
                EVENT_RESET_CUE_PHASES(scene);
                AdvanceEventSceneCue(1);
            }
            break;
    }
    if (scene->cueTime) {
        if (scene->actorTimeData.data.scene14.liftSpeed < 48)
            scene->actorTimeData.data.scene14.liftSpeed += 4;
        if (!*(signed char *)&model->spawn.settings.spawnSetting2) {
            MoveEntityLocal(player, 0, -scene->actorTimeData.data.scene14.liftSpeed, 0);
            MoveEntityLocal(model, 0, -scene->actorTimeData.data.scene14.liftSpeed, 0);
        } else {
            MoveEntityLocal(player, 0, scene->actorTimeData.data.scene14.liftSpeed, 0);
            MoveEntityLocal(model, 0, scene->actorTimeData.data.scene14.liftSpeed, 0);
        }
    }
    counter = scene->cueTime;
    if (counter >= 1 && counter <= 64) {
        if (g_ticksPerFrame == 3) {
            if ((counter - 1) % 3 == 0)
                PlaySoundAt(SOUND_LIFT_MOVING, &model->position.coordinates);
        } else if ((counter - 1) % 9 == 0)
            PlaySoundAt(SOUND_LIFT_MOVING, &model->position.coordinates);
    }
}

/* 0x800ED088 */
void RunEventScene14(EventScene *scene)
{
    g_eventScene14Steps[scene->step](scene);
}

/* 0x800EBC78 */
void Rain_Init(Unit *rain)
{
    RainData *data = (RainData *)&rain->spawn;
    if (!data->interval)
        data->interval = 48;
    if (!data->maximumCount)
        data->maximumCount = 16;
    data->timer = data->interval + (uint16_t)NEXT_RANDOM2() % data->interval;
    data->count = 1;
    rain->state = 1;
}

/* 0x800EBD20 */
void Rain_Update(Unit *rain)
{
    int yawSin;
    int yawCos;
    int pitchSin;
    int pitchCos;
    int windZ;
    short windDepth;
    short windX;
    short fallY;
    short spread;
    int pitchAngle;
    int yawAngle;
    RainData *data = (RainData *)&rain->spawn;
    short dropsLeft;
    int random;
    short screenX;
    short screenY;
    short depth;
    short nearness;
    uint8_t brightness;
    GouraudLineAndTexturePageBlock *packet;
    uint32_t *ot;
    short slantX;
    short slantY;
    yawAngle = g_cameraState.rotation.angles.yaw & ANGLE_MASK;
    yawSin = g_sinCosPairs[yawAngle][0];
    yawCos = g_sinCosPairs[yawAngle][1];
    pitchAngle = g_cameraState.rotation.angles.pitch & ANGLE_MASK;
    pitchSin = g_sinCosPairs[pitchAngle][0];
    pitchCos = g_sinCosPairs[pitchAngle][1];
    windZ = data->windZ;
    windX = (data->windX * yawCos - windZ * yawSin) >> 12;
    windDepth = (data->windX * yawSin + windZ * yawCos) >> 12;
    fallY = (pitchCos * 64 + windDepth * pitchSin) >> 12;
    spread = (windDepth * pitchCos - pitchSin * 128) >> 12;
    packet = (GouraudLineAndTexturePageBlock *)g_nextPacket;
    dropsLeft = data->count;
    while (--dropsLeft != 0) {
        random = NEXT_RANDOM_SEED2(g_randomSeed);
        screenX = (uint16_t)random % 360;
        depth = random >> 17 & 0x7ff;
        slantX = windX - ((screenX - 180) * spread >> 9);
        nearness = 2048 - depth;
        packet->page.tag = PACKET_TAG(packet, 1);
        packet->page.code[0] = GPU_DRAW_MODE(0x20, 1, 0);
        PRIM_VERTEX_COLOR(&packet->gouraudLine, 1) = 0x80808;
        brightness = ((2048 - depth) >> 5) + 8;
        screenY = random >> 9 & 0xff;
        g_randomSeed = random;
        PRIM_RGBC(&packet->gouraudLine) = brightness << 16 | 0x52000000 | brightness << 8 | brightness;
        slantY = ((180 - screenY) * spread >> 9) + fallY;
        slantX = (slantX * nearness >> 10) + (uint16_t)(random >> 28) % 3 - 1;
        slantY = slantY * nearness >> 10;
        PRIM_XY(&packet->gouraudLine, 0) = screenY << 16 | (screenX - 20) & 0xffff;
        PRIM_XY(&packet->gouraudLine, 1) = (screenY - slantY) << 16 | (screenX - 20 - slantX) & 0xffff;
        HookFixedOnScreen(&packet->gouraudLine); /* frame interpolation */
        ot = &g_orderingTable[depth >> 2];
        packet->gouraudLine.tag = *ot | 0x4000000;
        *ot = PACKET_ADDRESS(&packet->page);
        packet = (GouraudLineAndTexturePageBlock *)((uint32_t *)packet + 8);
    }
    g_nextPacket = (uint32_t *)packet;
    switch (rain->step) {
        case 0:
            rain->step = 1;
            return;
        case 1:
            if (--data->timer == 0xffff) {
                data->timer = data->interval + (uint16_t)NEXT_RANDOM2() % data->interval;
                if ((data->count = data->count * 3 + 1 >> 1) > data->maximumCount) {
                    data->count = data->maximumCount;
                    rain->step = 2;
                    return;
                }
            }
            break;
        case 2:
            if (--data->timer == 0xffff) {
                data->timer = data->interval + (uint16_t)NEXT_RANDOM2() % data->interval;
                if ((data->count += (uint16_t)NEXT_RANDOM2() % 30 - 15) > data->maximumCount) {
                    data->count = data->maximumCount;
                    return;
                }
                if (data->count < data->maximumCount * 3 / 4) {
                    data->count = data->maximumCount * 3 / 4;
                    return;
                }
            }
            break;
        case 3:
            if (--data->timer == 0xffff) {
                data->timer = data->interval + (uint16_t)NEXT_RANDOM2() % data->interval;
                data->count = data->count * 2 / 3;
                if (data->count < 1) {
                    data->count = 1;
                    rain->step = 0;
                }
            }
            break;
    }
}

/* 0x800ED0C4 */
void StartEventScene14(EventScene *scene)
{
    Model *model;
    AreaDoor *door;
    PlayerValues *player;
    uint32_t(*rotationOffset)[2];
    unsigned i;
    int angle;
    switch (scene->phase) {
        case 0:
            ResetSceneViewState();
            scene->actorTimeData.data.scene14.lift = 0;
            for (i = 0, model = g_models; i < 64; model++, i++) {
                if ((model->flags & ENTITY_ACTIVE) && model->type == 0x19 &&
                    ABSDIFF(g_player.position.components.x.parts.units, model->position.components.x.parts.units) <
                        512 &&
                    ABSDIFF(g_player.position.components.z.parts.units, model->position.components.z.parts.units) <
                        512) {
                    door = g_areaDoors;
                    scene->actorTimeData.data.scene14.door = 0;
                    for (; door->id != -1; door++, scene->actorTimeData.data.scene14.door++) {
                        if (model->position.components.x.parts.units == door->trigger.x &&
                            model->position.components.y.parts.units == door->trigger.y &&
                            model->position.components.z.parts.units == door->trigger.z) {
                            scene->actorTimeData.data.scene14.lift = model->index;
                            goto selectedDoor;
                        }
                    }
                }
            }
            if (!scene->actorTimeData.data.scene14.lift) {
                ClearGameFlag(FLAG_STAGE_SCENE_REQUESTED);
                RestoreSceneControlLock();
                FinishEventScene();
                return;
            }
        selectedDoor:
            scene->flags |= EVENT_SKIP_LOCKED;
            scene->phase++;
            break;
        case 1:
            if (!TryEnterPlayerEventState()) {
                ControlEntityPools(POOLS_ALL_SPAWNED, POOLS_REMOVE);
                ResetAllMessageBoxes(1);
                EVENT_START_STEP(scene, 1);
                model = GetEntityByHandle(scene->actorTimeData.data.scene14.lift);
                angle = model->rotation.heading;
                switch (angle) {
                    case 0:
                        i = 0;
                        break;
                    case ANGLE_90:
                        i = 1;
                        break;
                    case ANGLE_180:
                        i = 2;
                        break;
                    default:
                        i = 3;
                        break;
                }
                BeginEventSceneTimeline(g_eventScene14Timelines[i], g_eventScene14SharedTimeline);
                g_playerRotOffsetXY = 0;
                rotationOffset = (uint32_t(*)[2]) & g_playerRotOffsetXY;
                (*rotationOffset)[1] = 0;
                player = PLAYER_DATA(&g_player);
                player->scene.eyesHeld = 0;
                player->scene.mouthHeld = 0;
                door = &g_areaDoors[scene->actorTimeData.data.scene14.door];
                g_areaTransition.state = 1;
                g_areaTransition.placement = 0;
                g_areaTransition.doorId = door->id;
                g_areaTransition.doorParam = door->param;
                g_areaTransition.doorStyle = door->style;
                g_areaTransition.stage = door->stage;
                g_areaTransition.area = door->area;
                *(AreaDoorSpot *)&g_areaTransition.doorX = door->trigger;
                *(AreaDoorSpot *)&g_areaTransition.posX = door->destination;
                g_areaTransition.fadeIn = 16;
                g_areaTransition.fadeOut = 2;
                QueueStageDiscSeek(0);
            }
            break;
    }
}
