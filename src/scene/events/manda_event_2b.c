#include "angles.h"
#include "area_transition.h"
#include "camera.h"
#include "colors.h"
#include "dialogue_event.h"
#include "drache_ships.h"
#include "draw_env.h"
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
#include "game_player_animation.h"
#include "game_player_status.h"
#include "gpu_primitives.h"
#include "item_ids.h"
#include "items.h"
#include "libgpu.h"
#include "main_disc.h"
#include "main_resource_updates.h"
#include "main_video_task.h"
#include "manda_event_2b.h"
#include "manda_quiz_data.h"
#include "manda_quiz_spawns.h"
#include "manda_quiz_steps.h"
#include "message_data.h"
#include "message_flags.h"
#include "message_functions.h"
#include "message_ids.h"
#include "packet_tags.h"
#include "player.h"
#include "player_functions.h"
#include "player_struct.h"
#include "player_views.h"
#include "pokte_mayors_home.h"
#include "quiz.h"
#include "random.h"
#include "runtime_effect_tables.h"
#include "save_state_views.h"
#include "scalar_types.h"
#include "scene_data.h"
#include "scene_functions.h"
#include "sound_names.h"
#include "stage_data.h"
#include "stage_event_state.h"
#include "stage_shared_values.h"
#include "state_tables.h"
#include "texture_pages.h"
#include "townsperson.h"
#include "units.h"
#include "weapon_functions.h"
#include "world_functions.h"
#include "world_units.h"

/* 0x800E87C4 */
void MandaEvent2B_ReturnPlayerAndFinish(EventScene *scene)
{
    Player *player = &g_player;
    int i;
    QuizSession *session = &g_stageSharedValues.mayorsHome;
    EntitySpawn *descriptor;
    switch (scene->phase) {
        case 0:
            StartVibration(0, VIBRATION_STOP);
            RequestPlayerAnimation(PLAYER_ANIMATION_STAND, 0, PLAYER_ANIMATION_RESTART);
            ClearGameFlag(FLAG_POKTE_MAYORS_HOME_SCENE_REQUESTED);
            ClearGameFlag(FLAG_QUIZ_COURSE_1_CHOSEN);
            ClearGameFlag(FLAG_QUIZ_COURSE_2_CHOSEN);
            ClearGameFlag(FLAG_QUIZ_COURSE_3_CHOSEN);
            ClearGameFlag(FLAG_QUIZ_COURSE_4_CHOSEN);
            FadeOutAudioChannels(AUDIO_CHANNELS_ALL_STREAMS, 4095, 0);
            scene->phase++;
        case 1:
            if (AreAudioChannelFadesDone(AUDIO_CHANNELS_ALL_STREAMS) != 0) {
                PlaySoundAlways(MUSIC_POKTE_MAYORS_HOME);
                scene->phase++;
                return;
            }
            break;
        case 2:
            StartScreenFade(0x31, 0);
            scene->phase++;
            return;
        case 3:
            ControlEntityPools(POOLS_ALL_SPAWNED, POOLS_REMOVE);
            ResetAllMessageBoxes(0);
            SetMessageGlobalModeFlags(0);
            player->flags |= ENTITY_ACTIVE | ENTITY_VISIBLE;
            FICameraCut(); /* frame interpolation */
            g_cameraState.modeData.bytes.mode = 0;
            FIObjectPlaced(&g_player); /* frame interpolation */
            player->position.components.x.parts.units = session->returnX;
            g_cameraState.shake = 0;
            g_cameraState.shakeHigh = 0;
            g_cameraState.shakeStep = 0;
            FIObjectPlaced(&g_player); /* frame interpolation */
            player->position.components.y.parts.units = session->returnY;
            player->position.components.z.parts.units = session->returnZ;
            player->rotation.heading = session->returnHeading;
            i = 0;
            descriptor = g_quizEndResidents;
            do {
                session->residents[i] = SpawnStageEntity(descriptor);
                i++;
                descriptor++;
            } while (i < 3);
            SpawnStageEntity(&g_mandaEvent2BReturnPlayerAndFinishSpawn);
            scene->phase++;
            return;
        case 4:
            if (g_screenFadeDirection == 0) {
                ReleasePlayerFromEvent();
                RestoreSceneControlLock();
                FinishEventScene();
            }
    }
}

/* 0x800E8A1C */
void MandaEvent2B_SetUpQuiz(Quiz *quiz)
{
    uint8_t host;
    uint32_t questionSet;
    uint32_t random;
    EntitySpawn *props;
    if (quiz->progress.bytes.phase == 0) {
        props = g_mandaQuizProps;
        SpawnEventEntity(props);
        if (IsGameFlagSet(FLAG_QUIZ_COURSE_1_CHOSEN) != 0) {
            quiz->course = 0;
            host = 0;
            quiz->hostLines = MESSAGE_POKTE_MAYORS_HOME_COURSE_1_HOST_LINES;
        } else if (IsGameFlagSet(FLAG_QUIZ_COURSE_2_CHOSEN) != 0) {
            quiz->course = 1;
            host = 1;
            quiz->hostLines = MESSAGE_POKTE_MAYORS_HOME_COURSE_2_HOST_LINES;
            SpawnEventEntity(props + 1);
        } else if (IsGameFlagSet(FLAG_QUIZ_COURSE_3_CHOSEN) != 0) {
            quiz->course = 2;
            host = 2;
            quiz->hostLines = MESSAGE_POKTE_MAYORS_HOME_COURSE_3_HOST_LINES;
        } else {
            quiz->course = 3;
            host = 2;
            quiz->hostLines = MESSAGE_POKTE_MAYORS_HOME_COURSE_4_HOST_LINES;
        }
        quiz->host = SpawnEventEntity(&g_quizHosts[host]);
        do {
            random = NEXT_RANDOM2();
            switch (quiz->course) {
                case 0:
                    questionSet = random & 7;
                    break;
                case 1:
                    questionSet = random & 7;
                    break;
                case 2:
                    questionSet = random & 0xf;
                    break;
                default:
                    questionSet = random & 0xf;
                    break;
            }
        } while (quiz->questionSet == questionSet);
        quiz->questionSet = (uint8_t)questionSet;
        if (quiz->course == 3) {
            quiz->questionCount = 100;
        } else {
            quiz->questionCount = 10;
        }
        quiz->questionNumber = 0;
        switch (quiz->course) {
            case 0:
                quiz->prizesWon = g_saveGameplayState.quizCourse1Record & 0xf;
                quiz->wrongAnswers = g_saveGameplayState.quizCourse1Record >> 4;
                break;
            case 1:
                quiz->prizesWon = g_saveGameplayState.quizCourse2Record & 0xf;
                quiz->wrongAnswers = g_saveGameplayState.quizCourse2Record >> 4;
                break;
            default:
                quiz->prizesWon = g_saveGameplayState.quizCourse3Record & 0xf;
                quiz->wrongAnswers = g_saveGameplayState.quizCourse3Record >> 4;
                break;
        }
        quiz->progress.bytes.phase++;
    }
    if (g_screenFadeDirection == 0 && AreAudioChannelFadesDone(AUDIO_CHANNELS_ALL_STREAMS) != 0) {
        PlaySoundAlways(MUSIC_QUIZ);
        quiz->progress.steps = 1;
    }
}

/* 0x800E8C64 */
void MandaEvent2B_AskQuestions(Quiz *quiz)
{
    uint8_t *questions;
    MessageWindow *window;
    short message;
    int opened;
    uint32_t choice;
    int sx, sy;
    switch (quiz->progress.bytes.phase) {
        case 0:
            switch (quiz->progress.bytes.phases.bytes.subPhase) {
                case 0:
                    ResetMessageBox(3, 1);
                    quiz->progress.bytes.phases.bytes.subPhase++;
                case 1:
                    opened = OpenMessageBox(3, g_loadedMessages, MESSAGE_POKTE_MAYORS_HOME_QUESTIONS_LEFT);
                    if (opened != -1) {
                        quiz->progress.bytes.phases.bytes.subPhase = 0;
                        quiz->progress.bytes.phase++;
                    }
                    break;
            }
            break;
        case 1:
            switch (quiz->progress.bytes.phases.bytes.subPhase) {
                case 0:
                    ResetMessageBox(4, 1);
                    ResetMessageBox(0, 1);
                    quiz->progress.bytes.phases.bytes.subPhase++;
                case 1:
                    switch (quiz->course) {
                        case 0:
                            questions = g_quizCourse1Questions + quiz->questionSet * 10;
                            break;
                        case 1:
                            questions = g_quizCourse2Questions + quiz->questionSet * 10;
                            break;
                        case 2:
                            questions = g_quizCourse3Questions + quiz->questionSet * 10;
                            break;
                        default:
                            questions = g_quizMarathonQuestions + quiz->questionSet * 100;
                            break;
                    }
                    quiz->question = questions[quiz->questionNumber];
                    quiz->progress.bytes.phases.bytes.subPhase++;
                case 2:
                    opened =
                        OpenMessageBox(4, g_loadedMessages, g_quizQuestionLeadIns[quiz->question / 5][quiz->course]);
                    if (opened == -1) {
                        break;
                    }
                    quiz->progress.bytes.phases.bytes.subPhase++;
                case 3:
                    opened = OpenMessageBox(0, g_mandaEvent2BMessages, quiz->question);
                    if (opened != -1) {
                        quiz->progress.bytes.phases.bytes.subPhase++;
                    }
                    break;
                case 4:
                    if (GetMessageBoxStatus(0) & 4) {
                        choice = (g_messageGlobalFlags & MESSAGE_CHOICE_MASK(0)) + 1;
                        if (g_quizAnswers[quiz->question] == choice) {
                            quiz->progress.bytes.phase = 2;
                            quiz->questionNumber++;
                        } else {
                            quiz->progress.bytes.phase = 4;
                            quiz->wrongAnswers++;
                        }
                        quiz->progress.bytes.phases.bytes.subPhase = 0;
                    }
                    break;
            }
            break;
        case 2:
            switch (quiz->progress.bytes.phases.bytes.subPhase) {
                case 0:
                    if (quiz->questionCount <= quiz->questionNumber) {
                        quiz->progress.bytes.phase = 3;
                        quiz->progress.bytes.phases.subPhases = 0;
                        break;
                    }
                    quiz->progress.bytes.phases.bytes.subPhase++;
                case 1:
                    ResetMessageBox(4, 1);
                    quiz->progress.bytes.phases.bytes.subPhase++;
                case 2:
                    if (quiz->course == 3) {
                        switch (quiz->questionNumber) {
                            case 50:
                                message = quiz->hostLines;
                                break;
                            case 80:
                                message = quiz->hostLines + 1;
                                break;
                            case 90:
                                message = quiz->hostLines + 2;
                                break;
                            case 99:
                                message = quiz->hostLines + 3;
                                break;
                            default:
                                message = quiz->hostLines + 4;
                                break;
                        }
                    } else if (quiz->questionNumber == quiz->questionCount - 1) {
                        message = quiz->hostLines;
                    } else {
                        message = quiz->hostLines + 1;
                    }
                    opened = OpenMessageBox(4, g_loadedMessages, message);
                    if (opened == -1) {
                        break;
                    }
                    quiz->progress.bytes.phases.bytes.subPhase++;
                case 3:
                    if (quiz->course == 3) {
                        switch (quiz->questionNumber) {
                            case 50:
                            case 80:
                            case 90:
                            case 99:
                                quiz->host->spawn.settings.spawnSetting = 2;
                                break;
                            default:
                                quiz->host->spawn.settings.spawnSetting = 1;
                                break;
                        }
                    } else {
                        quiz->host->spawn.settings.spawnSetting = 1;
                    }
                    quiz->progress.bytes.phases.bytes.subPhase++;
                case 4:
                    PlaySound(SOUND_QUIZ_CORRECT_ANSWER);
                    quiz->progress.bytes.phases.bytes.subPhase++;
                case 5:
                    window = &g_messageBoxes[0];
                    sx = window->choiceTargetX + window->x;
                    sy = window->choiceTargetY + window->y;
                    MandaEvent2B_BuildScreenPacket(sx, sy, 1);
                    if (GetMessageBoxStatus(4) == 0) {
                        quiz->progress.bytes.phases.bytes.subPhase++;
                    }
                    break;
                case 6:
                    if ((signed char)quiz->host->spawn.settings.spawnSetting == 0) {
                        quiz->progress.bytes.phase = 1;
                        quiz->progress.bytes.phases.bytes.subPhase = 0;
                    }
                    break;
            }
            break;
        case 3:
            switch (quiz->progress.bytes.phases.bytes.subPhase) {
                case 0:
                    switch (quiz->progress.bytes.phases.bytes.subSubPhase) {
                        case 0:
                            ResetMessageBox(4, 1);
                            quiz->progress.bytes.phases.bytes.subSubPhase++;
                        case 1:
                            switch (quiz->course) {
                                case 2:
                                    quiz->progress.bytes.phases.subPhases = 1;
                                    quiz->progress.bytes.phases.bytes.subSubPhase = 1;
                                    break;
                                case 0:
                                case 1:
                                    quiz->progress.bytes.phases.subPhases = 1;
                                    break;
                                default:
                                    quiz->progress.bytes.phases.subPhases = 2;
                                    break;
                            }
                            break;
                    }
                    break;
                case 1:
                    switch (quiz->progress.bytes.phases.bytes.subSubPhase) {
                        case 0:
                            if (quiz->prizesWon < 4) {
                                SetGameFlag((uint16_t)(g_messageBoxes[4].itemValue =
                                                           g_quizPrizeFlags[quiz->course][quiz->prizesWon]));
                                if (quiz->prizesWon == 3) {
                                    if (quiz->course == 0) {
                                        SetGameFlag(FLAG_QUIZ_COURSE_1_LAST_PRIZE_WON);
                                    } else {
                                        SetGameFlag(FLAG_QUIZ_LATER_COURSE_LAST_PRIZE_WON);
                                    }
                                }
                            }
                            quiz->progress.bytes.phases.bytes.subSubPhase++;
                        case 1:
                            if (quiz->course == 2) {
                                message = quiz->hostLines + 4;
                            } else if (quiz->prizesWon < 4) {
                                message = quiz->hostLines + 4;
                            } else {
                                message = quiz->hostLines + 5;
                            }
                            opened = OpenMessageBox(4, g_loadedMessages, message);
                            if (opened == -1) {
                                break;
                            }
                            quiz->progress.bytes.phases.bytes.subSubPhase++;
                        case 2:
                            quiz->host->spawn.settings.spawnSetting = 2;
                            quiz->progress.bytes.phases.subPhases = 3;
                            break;
                    }
                    break;
                case 2:
                    switch (quiz->progress.bytes.phases.bytes.subSubPhase) {
                        case 0:
                            opened = OpenMessageBox(4, g_loadedMessages, quiz->hostLines + 7);
                            if (opened == -1) {
                                break;
                            }
                            quiz->progress.bytes.phases.bytes.subSubPhase++;
                        case 1:
                            quiz->host->spawn.settings.spawnSetting = 3;
                            quiz->progress.bytes.phases.subPhases = 3;
                            break;
                    }
                    break;
                case 3:
                    switch (quiz->progress.bytes.phases.bytes.subSubPhase) {
                        case 0:
                            PlaySound(SOUND_QUIZ_CORRECT_ANSWER);
                            quiz->progress.bytes.phases.bytes.subSubPhase++;
                        case 1:
                            window = &g_messageBoxes[0];
                            sx = window->choiceTargetX + window->x;
                            sy = window->choiceTargetY + window->y;
                            MandaEvent2B_BuildScreenPacket(sx, sy, 1);
                            if (GetMessageBoxStatus(4) == 0) {
                                quiz->progress.bytes.phases.bytes.subSubPhase++;
                            }
                            break;
                        case 2:
                            if ((signed char)quiz->host->spawn.settings.spawnSetting == 0) {
                                quiz->prizesWon++;
                                if (quiz->course == 2) {
                                    quiz->prizesWon = 0;
                                    quiz->wrongAnswers = 0;
                                }
                                quiz->progress.steps = 2;
                            }
                            break;
                    }
                    break;
            }
            break;
        case 4:
            switch (quiz->progress.bytes.phases.bytes.subPhase) {
                case 0:
                    switch (quiz->progress.bytes.phases.bytes.subSubPhase) {
                        case 0:
                            ResetMessageBox(4, 1);
                            quiz->progress.bytes.phases.bytes.subSubPhase++;
                        case 1:
                            if (quiz->course == 3) {
                                quiz->progress.bytes.phases.subPhases = 2;
                            } else {
                                quiz->progress.bytes.phases.subPhases = 1;
                            }
                            break;
                    }
                    break;
                case 1:
                    switch (quiz->progress.bytes.phases.bytes.subSubPhase) {
                        case 0:
                            if (quiz->questionNumber == quiz->questionCount - 1) {
                                quiz->progress.bytes.phases.bytes.subSubPhase = 20;
                            } else {
                                quiz->progress.bytes.phases.bytes.subSubPhase = 10;
                            }
                            break;
                        case 10:
                            opened = OpenMessageBox(4, g_loadedMessages, quiz->hostLines + 2);
                            if (opened == -1) {
                                break;
                            }
                            quiz->progress.bytes.phases.bytes.subSubPhase++;
                        case 11:
                            quiz->host->spawn.settings.spawnSetting = 4;
                            quiz->progress.bytes.phases.subPhases = 3;
                            break;
                        case 20:
                            opened = OpenMessageBox(4, g_loadedMessages, quiz->hostLines + 3);
                            if (opened == -1) {
                                break;
                            }
                            quiz->progress.bytes.phases.bytes.subSubPhase++;
                        case 21:
                            quiz->host->spawn.settings.spawnSetting = 5;
                            quiz->progress.bytes.phases.subPhases = 3;
                            break;
                    }
                    break;
                case 2:
                    switch (quiz->progress.bytes.phases.bytes.subSubPhase) {
                        case 0:
                            if (quiz->questionNumber >= 80) {
                                quiz->progress.bytes.phases.bytes.subSubPhase = 20;
                            } else {
                                quiz->progress.bytes.phases.bytes.subSubPhase = 10;
                            }
                            break;
                        case 10:
                            opened = OpenMessageBox(4, g_loadedMessages, quiz->hostLines + 5);
                            if (opened == -1) {
                                break;
                            }
                            quiz->progress.bytes.phases.bytes.subSubPhase++;
                        case 11:
                            quiz->host->spawn.settings.spawnSetting = 4;
                            quiz->progress.bytes.phases.subPhases = 3;
                            break;
                        case 20:
                            opened = OpenMessageBox(4, g_loadedMessages, quiz->hostLines + 6);
                            if (opened == -1) {
                                break;
                            }
                            quiz->progress.bytes.phases.bytes.subSubPhase++;
                        case 21:
                            quiz->host->spawn.settings.spawnSetting = 5;
                            quiz->progress.bytes.phases.subPhases = 3;
                            break;
                    }
                    break;
                case 3:
                    switch (quiz->progress.bytes.phases.bytes.subSubPhase) {
                        case 0:
                            PlaySound(SOUND_QUIZ_WRONG_ANSWER);
                            quiz->progress.bytes.phases.bytes.subSubPhase++;
                        case 1:
                            window = &g_messageBoxes[0];
                            sx = window->choiceTargetX + window->x;
                            sy = window->choiceTargetY + window->y;
                            MandaEvent2B_BuildScreenPacket(sx, sy, 0);
                            if (GetMessageBoxStatus(4) == 0) {
                                quiz->progress.bytes.phases.bytes.subSubPhase++;
                            }
                            break;
                        case 2:
                            if ((signed char)quiz->host->spawn.settings.spawnSetting == 0) {
                                quiz->progress.steps = 2;
                            }
                            break;
                    }
                    break;
            }
            break;
    }
    MandaEvent2B_DrawNumber(quiz->questionCount - quiz->questionNumber);
}

/* 0x800E89B0 */
void MandaEvent2B_RunQuiz(EventScene *scene)
{
    Quiz *quiz = &g_stageSharedValues.mayorsHome.quiz;
    g_quizSteps[quiz->progress.bytes.step](quiz);
    if ((quiz->finished & 1) != 0) {
        EVENT_START_STEP(scene, 2);
    }
}

/* 0x800E85D0 */
void MandaEvent2B_SaveReturnSpotAndStart(EventScene *scene)
{
    Player *player = &g_player;
    QuizSessionWords *session = (QuizSessionWords *)&g_stageSharedValues.mayorsHome;
    switch (scene->phase) {
        case 0:
            StartScreenFade(0x30, 0);
            session->reset.steps = 0;
            session->reset.questionStatus = 0;
            FadeOutAudioChannels(AUDIO_CHANNELS_ALL_STREAMS, 4095, 0);
            session->session.returnX = player->position.components.x.parts.units;
            session->session.returnY = player->position.components.y.parts.units;
            session->session.returnZ = player->position.components.z.parts.units;
            session->session.returnHeading = player->rotation.heading;
            scene->phase++;
            break;
        case 1:
            if (g_dialogueEvent.active != 0) {
                ResetAllMessageBoxes(1);
                player->controlLock = 0;
                player->invincible = 0;
                g_dialogueEvent.active = 0;
            }
            ResetSceneViewState();
            scene->phase++;
        case 2:
            if (TryEnterPlayerEventState() == 0) {
                player->flags &= ~(ENTITY_ACTIVE | ENTITY_VISIBLE);
                PLAYER_DATA(player)->scene.eyesHeld = 0;
                PLAYER_DATA(player)->scene.mouthHeld = 0;
                PLAYER_DATA(player)->scene.rotationOffset[0] = 0;
                PLAYER_DATA(player)->scene.rotationOffset[1] = 0;
                FIObjectPlaced(&g_player); /* frame interpolation */
                player->position.components.x.value = 0xffb00000;
                player->position.components.y.value = 0xffff0000;
                player->position.components.z.value = 0xb00000;
                player->rotation.heading = 2048;
                RequestPlayerAnimation(PLAYER_ANIMATION_STAND, 0, PLAYER_ANIMATION_RESTART);
                BeginEventSceneTimeline(g_mandaEvent2BCameraScript, g_mandaEvent2BTimeline);
                ControlEntityPools(POOLS_ALL_SPAWNED, POOLS_REMOVE);
                SetMessageGlobalModeFlags(0);
                EVENT_START_STEP(scene, 1);
                return;
            }
            break;
    }
}

/* 0x800E97D4 */
void MandaEvent2B_BuildScreenPacket(short x, short y, short correct)
{
    uint32_t *packet;
    uint32_t *orderingTable;
    PacketCursor *cursor;
    uint16_t tpage;
    uint16_t clut;
    uint16_t u;
    uint16_t v;
    if (correct != 0) {
        tpage = 0x1b;
        clut = 0x7f3e;
        u = 0x78;
        v = 0;
    } else {
        tpage = 0x1b;
        clut = 0x7f7c;
        u = 0x90;
        v = 0;
    }
    x -= 10;
    packet = g_nextPacket;
    orderingTable = &g_currentDrawBuffer->orderingTable[2];
    *packet = PACKET_TAG(packet + 2, 1);
    packet[1] = GPU_DRAW_MODE(tpage, 0, 0);
    packet += 2;
    *packet = PACKET_TAG(packet + 5, 4);
    PRIM_XY((SPRT *)packet, 0) = ((uint16_t)(y - 7) << 16) | (uint16_t)x;
    PRIM_RGBC((SPRT *)packet) = GPU_SPRITE_COLOR | COLOR_NEUTRAL;
    PRIM_UV((SPRT *)packet) = (uint8_t)u | ((clut << 16) | ((uint8_t)v << 8));
    PRIM_WH((SPRT *)packet) = GPU_WH(24, 24);
    packet += 5;
    cursor = (PacketCursor *)&g_nextPacket;
    packet[-5] = *orderingTable | 0x4000000;
    *orderingTable = PACKET_LINK(cursor->packet);
    cursor->packet = packet;
}

/* The number's top-left corner on screen; the US version moved it. */
#if MML2_REGION_JP
#define NUMBER_LEFT 46
#define NUMBER_TOP 25
#else
#define NUMBER_LEFT 64
#define NUMBER_TOP 26
#endif

/* 0x800E98C4 */
void MandaEvent2B_DrawNumber(short value)
{
    short div;
    short digitShown;
    short i;
    short digit;
    short y;
    short x;
    short u;
    short v;
    uint32_t *packet;
    uint32_t *orderingTable;

    div = 100;
    digitShown = 0;
    y = NUMBER_TOP;
    v = 108;
    if ((GetMessageBoxStatus(3) & 4) != 0) {
        orderingTable = &g_currentDrawBuffer->orderingTable[2];
        packet = g_nextPacket;
        GPU_PACKET_FIELD(packet, DR_TPAGE, tag) = PACKET_TAG(packet + GPU_PACKET_WORDS(DR_TPAGE), 1);
        GPU_PACKET_FIELD(packet, DR_TPAGE, code[0]) = GPU_DRAW_MODE(INTERFACE_TEXTURE_PAGE, 0, 0);
        packet += GPU_PACKET_WORDS(DR_TPAGE);
        i = 0;
        do {
            digit = value / div;
            value %= div;
            div /= 10;
            if (digit == 0) {
                if (digitShown == 0 && i != 2) {
                    continue;
                }
            } else {
                digitShown = 1;
            }
            u = digit * 8 - 128;
            x = i * 9 + NUMBER_LEFT;
            GPU_PACKET_FIELD(packet, SPRT, tag) = PACKET_TAG(packet + GPU_PACKET_WORDS(SPRT), 4);
            GPU_PACKET_FIELD(packet, SPRT, r0) = GPU_SPRITE_COLOR | COLOR_NEUTRAL;
            GPU_PACKET_FIELD(packet, SPRT, x0) = (uint32_t)(uint16_t)y << 16 | (uint16_t)x;
            GPU_PACKET_FIELD(packet, SPRT, u0) = 0x7f11 << 16 | v << 8 | (uint8_t)u;
            GPU_PACKET_FIELD(packet, SPRT, w) = GPU_WH(8, 12);
            packet += GPU_PACKET_WORDS(SPRT);
        } while (++i < 3);
        *(packet - GPU_PACKET_WORDS(SPRT)) = *orderingTable | 0x04000000;
        *orderingTable = PACKET_ADDRESS(g_nextPacket);
        g_nextPacket = packet;
    }
}

/* 0x800E9AB0 */
void MandaEvent2B_SaveQuizRecord(Quiz *quiz)
{
    uint8_t record;
    if (quiz->prizesWon > 15) {
        quiz->prizesWon = 15;
    }
    if (quiz->wrongAnswers > 15) {
        quiz->wrongAnswers = 15;
    }
    record = quiz->wrongAnswers << 4 | quiz->prizesWon & 0xf;
    switch (quiz->course) {
        case 0:
            g_quizCourse1Record = record;
            break;
        case 1:
            g_quizCourse2Record = record;
            break;
        case 2:
            g_quizCourse3Record = record;
            if (quiz->wrongAnswers >= 10) {
                SetGameFlag(FLAG_QUIZ_COURSE_3_TEN_WRONG_ANSWERS);
            }
            break;
        default:
            g_quizCourse3Record = record;
            break;
    }
    ResetMessageBox(3, 1);
    quiz->finished |= 1;
}
