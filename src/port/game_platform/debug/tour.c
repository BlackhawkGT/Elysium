/* With Elysium --tour SLOT[:FRAMES[:FIRST]] the game warps through every area from FIRST, FRAMES frames each (150
   by default), so two builds' traces can be compared. With --story-tour FRAMES[:FIRST] it goes through the visits
   of story_visits.c instead, each loaded as a save of its chapter that starts in the visit's area. */
#include <stdint.h>

#include "game_globals.h"
#include "game_macros.h"
#include "game_functions.h"
#include "flag_names.h"
#include "area_door.h"
#include "area_transition.h"
#include "dialogue_event.h"
#include "event_scene.h"
#include "gameplay_state.h"
#include "player_struct.h"
#include "controller.h"
#include "main_flow_boot.h"
#include "message_functions.h"
#include "save_data.h"
#include "save_data_functions.h"
#include "scene_spawn_state.h"

#include "game_platform/game_frame.h"
#include "game_platform/debug/tour.h"
#include "game_platform/debug/warps.h"
#include "game_platform/generated/stage_areas.h"
#include "game_platform/generated/story_visits.h"
#include "main_threads.h"
#include "game_flag_load.h"
#include "main_video_task.h"

/* SDL's, declared here because the game's headers don't mix with the system's */
void SDL_Log(const char *format, ...);

enum { TOUR_OFF, TOUR_WAIT_FOR_TITLE, TOUR_LOAD_AGAIN, TOUR_WAIT_FOR_PLAY, TOUR_MENU_WALK, TOUR_IN_AREA, TOUR_DONE };
enum { CONFIRM_EVERY = 20, GIVE_UP_AFTER = 1800, SHOOT_EVERY = 8, SPECIAL_EVERY = 64 };
/* How long a story visit waits for the game's scenes to end, 10 minutes, since some run longer than a minute */
enum { STORY_SCENE_FRAMES = 18000 };
enum { NO_SAVE = -1 };

static int s_step = TOUR_OFF;
static int s_slot;
static int s_frames;
static int s_next;  /* the next area in the list */
static int s_count; /* frames in this area, or waited for it */
static uint16_t s_buttons;
static uint8_t s_areas[STAGE_COUNT * 16][2];
static int s_area_count;
static int s_walked;       /* the sub-screen walk has been made */
static int s_walk_start;   /* the frame it started, or -1 until the game allows it */
static int s_story;        /* the story tour */
static int s_chapter_slots[STORY_CHAPTERS]; /* each chapter's save, NO_SAVE when made from the one before */
static int s_chapters_found;
static int s_scene_frames; /* frames in the visit the game held MegaMan for a scene or a message */

/* The walk's frames and presses. Options is left out, since it changes the settings. */
enum { CONFIRM = -1, CANCEL = -2 };
static const struct {
    short frame;
    int buttons;
} s_menu_walk[] = {
    {0, PAD_SELECT},                                                                       /* open */
    {90, CONFIRM},  {180, PAD_DOWN},  {200, PAD_DOWN}, {220, PAD_UP},  {250, CANCEL},      /* the map */
    {300, PAD_DOWN}, {330, CONFIRM}, {420, PAD_DOWN}, {440, PAD_DOWN}, {460, PAD_UP},      /* the items */
    {490, CANCEL},
    {540, PAD_DOWN}, {570, CONFIRM}, {660, PAD_DOWN}, {680, PAD_DOWN}, {710, CANCEL},      /* the equipment */
    {760, PAD_DOWN}, {790, PAD_DOWN}, {830, CONFIRM},                                      /* closed */
};
enum { WALK_LENGTH = 1000 };

/* As the warp menu lists them, without the debug room's second area, whose props have no models */
static int toured(int stage, int area)
{
    return stage < STAGE_COUNT && area < 16 && AreaEntrance(stage, area) && !(stage == 0 && area == 1);
}

void TourStart(int slot, int frames, int first)
{
    int stage, area;
    s_slot = slot - 1;
    s_frames = frames > 0 ? frames : 150;
    s_step = TOUR_WAIT_FOR_TITLE;
    s_area_count = 0;
    for (stage = 0; stage < STAGE_COUNT; ++stage) {
        for (area = 0; area < g_stageAreas[stage].count; ++area) {
            if (toured(stage, area)) {
                s_areas[s_area_count][0] = (uint8_t)stage;
                s_areas[s_area_count][1] = (uint8_t)area;
                ++s_area_count;
            }
        }
    }
    s_next = first > 1 && first <= s_area_count ? first - 1 : 0;
    s_walked = 0;
}

void StoryTourStart(int frames, int first)
{
    s_story = 1;
    s_frames = frames > 0 ? frames : 150;
    s_step = TOUR_WAIT_FOR_TITLE;
    s_next = first > 1 && first <= g_storyVisitCount ? first - 1 : 0;
    s_walked = 0;
}

static void change_flag(SaveData *save, unsigned flag, int set)
{
    if (set) {
        save->gameFlags[flag >> 3] |= (uint8_t)(1u << (flag & 7));
    } else {
        save->gameFlags[flag >> 3] &= (uint8_t)~(1u << (flag & 7));
    }
}

static int flags_set(const SaveData *save)
{
    int count = 0;
    unsigned i;
    for (i = 0; i < sizeof(save->gameFlags); ++i) {
        unsigned bits = save->gameFlags[i];
        for (; bits; bits &= bits - 1) {
            ++count;
        }
    }
    return count;
}

/* For each chapter the save in its story value with the fewest flags set, the nearest to the chapter's start */
static void find_chapter_saves(void)
{
    int fewest[STORY_CHAPTERS], slot, chapter;
    for (chapter = 0; chapter < STORY_CHAPTERS; ++chapter) {
        s_chapter_slots[chapter] = NO_SAVE;
        fewest[chapter] = 0;
    }
    for (slot = 0; slot <= HighestSaveSlot(); ++slot) {
        const SaveData *save = &g_saveBuffer;
        if (!SaveSlotUsed(slot) || !ReadSaveSlot(slot, &g_saveBuffer, sizeof(SaveData)) ||
            VerifySaveChecksum(&g_saveBuffer, 0) != 0 || save->storyProgress != save->sceneCommandCounter ||
            save->storyProgress >= STORY_CHAPTERS) {
            continue;
        }
        chapter = save->storyProgress;
        if (s_chapter_slots[chapter] == NO_SAVE || flags_set(save) < fewest[chapter]) {
            s_chapter_slots[chapter] = slot;
            fewest[chapter] = flags_set(save);
        }
    }
    for (chapter = 0; chapter < STORY_CHAPTERS; ++chapter) {
        if (s_chapter_slots[chapter] != NO_SAVE) {
            SDL_Log("Story tour: chapter %d from save %d", chapter, s_chapter_slots[chapter] + 1);
        } else if (chapter > 0) {
            SDL_Log("Story tour: chapter %d made from chapter %d after %s", chapter, chapter - 1,
                    g_storyChapters[chapter].events);
        }
    }
    s_chapters_found = 1;
}

/* Puts the chapter's start in the save buffer, from its save or from the nearest earlier one with the flags each
   chapter's own events change on the way. The story part's flags start cleared, as the game clears them when the
   story goes on. */
static int load_chapter(int chapter)
{
    SaveData *save = &g_saveBuffer;
    int first = chapter, next, i;
    while (first >= 0 && s_chapter_slots[first] == NO_SAVE) {
        --first;
    }
    if (first < 0 || !ReadSaveSlot(s_chapter_slots[first], save, sizeof(SaveData))) {
        return 0;
    }
    for (next = first + 1; next <= chapter; ++next) {
        const StoryChapter *step = &g_storyChapters[next];
        for (i = 0; i < 6 && step->sets[i]; ++i) {
            change_flag(save, step->sets[i], 1);
        }
        for (i = 0; i < 6 && step->clears[i]; ++i) {
            change_flag(save, step->clears[i], 0);
        }
    }
    save->storyProgress = save->sceneCommandCounter = (uint8_t)chapter;
    for (i = FLAG_GROUP_STORY_PART; i < FLAG_GROUP_STAGE; ++i) {
        change_flag(save, i, 0);
    }
    return 1;
}

/* The next visit as a save of its chapter that starts at the visit's area */
static int load_visit(void)
{
    SaveData *save = &g_saveBuffer;
    AreaDoorSpot spot;
    const AreaDoor *door;
    const StoryVisit *visit = 0;
    int i;
    if (!s_chapters_found) {
        find_chapter_saves();
    }
    for (; s_next < g_storyVisitCount; ++s_next) {
        visit = &g_storyVisits[s_next];
        if (!toured(visit->stage, visit->area)) {
            continue;
        }
        if (load_chapter(visit->story)) {
            break;
        }
        SDL_Log("Story tour: no save before chapter %d, visit %d left out", visit->story, s_next + 1);
    }
    if (s_next == g_storyVisitCount) {
        return 0;
    }
    for (i = 0; i < 4 && visit->flags[i]; ++i) {
        change_flag(save, visit->flags[i], 1);
    }
    AreaArrival(visit->stage, visit->area, &spot, &door);
    save->stage = visit->stage;
    save->area = visit->area;
    save->playerPosition[0] = spot.x * 65536;
    save->playerPosition[1] = spot.y * 65536;
    save->playerPosition[2] = spot.z * 65536;
    save->playerHeading = (uint16_t)spot.heading;
    ComputeBlockChecksums(save);
    SDL_Log("Story tour: visit %d of %d, stage %02X area %d, story %d, flags %X %X %X %X", s_next + 1,
            g_storyVisitCount, visit->stage, visit->area, visit->story, visit->flags[0], visit->flags[1],
            visit->flags[2], visit->flags[3]);
    ++s_next;
    return 1;
}

/* At the start of a frame, before the tasks. 1 once the save is loaded, and the main task starts again from it. */
int TourLoadSave(void)
{
    /* A fade runs as a task of its own, which the load removes, so it would never end */
    if (!((s_step == TOUR_WAIT_FOR_TITLE && g_gameplayState.gameMode == 1) || s_step == TOUR_LOAD_AGAIN) ||
        g_drawBufferIndex == 0 || g_screenFadeDirection != 0) {
        return 0;
    }
    if (s_story && !load_visit()) {
        SDL_Log("Story tour: done");
        s_step = TOUR_DONE;
        g_quitRequested = 1;
        return 0;
    }
    if (!s_story &&
        (!ReadSaveSlot(s_slot, &g_saveBuffer, sizeof(SaveData)) || VerifySaveChecksum(&g_saveBuffer, 0) != 0)) {
        SDL_Log("The tour can't load save %d", s_slot + 1);
        s_step = TOUR_DONE;
        g_quitRequested = 1;
        return 0;
    }
    StopAllSound();
    ResetAllMessageBoxes(1);
    RemoveTask(0);
    RemoveTask(1);
    RemoveTask(2);
    RemoveTask(3);
    /* What the title's Load Game screen leaves behind (ShowBackgroundScreen, RunBackgroundScreen) */
    g_drawClearBackground = 1;
    SetScreenMode(0);
    ClearGameFlag(FLAG_PAUSE_AND_RESET_DISABLED);
    g_gameplayState.loadingSavedGame = 1;
    g_gameplayState.startingLoadout = 0;
    g_mainFlowStateAll = 4;
    s_step = TOUR_WAIT_FOR_PLAY;
    s_count = 0;
    s_scene_frames = 0;
    return 1;
}

/* The save tour loads its save again and goes on warping; the story tour goes on with its next visit */
static void give_up(void)
{
    SDL_Log("Tour: stuck in stage %02X area %d, game mode %d, scene %X, fade %d, message %d, controls %X, %s",
            g_gameplayState.location.bytes.stage, g_gameplayState.location.bytes.area, g_gameplayState.gameMode,
            g_eventScene.flags, g_screenFadeDirection, g_dialogueEvent.active, g_player.controlLock,
            s_story ? "going on" : "loading the save again");
    s_step = TOUR_LOAD_AGAIN;
}

void TourStep(void)
{
    s_buttons = 0;
    if (s_step < TOUR_WAIT_FOR_PLAY || s_step == TOUR_DONE) {
        return;
    }
    if (g_gameplayState.gameMode != 3) {
        /* A visit can end outside play, on the game over screen, say */
        if (s_story && ++s_count > 2 * GIVE_UP_AFTER) {
            give_up();
        }
        return;
    }
    if (g_player.life >= 0) {
        g_player.life = g_player.maxLife;
    }
    ++s_count;
    if (s_step == TOUR_WAIT_FOR_PLAY) {
        /* Until the area has loaded */
        if (g_gameplayState.stateData.bytes.state == 3 && g_areaTransition.state == 0) {
            s_step = s_walked ? TOUR_IN_AREA : TOUR_MENU_WALK;
            s_walked = 1;
            s_walk_start = -1;
            s_count = 0;
        } else if (s_count > 2 * GIVE_UP_AFTER) {
            give_up();
        }
        return;
    }
    if (s_step == TOUR_MENU_WALK) {
        int i;
        if (s_walk_start < 0 && CanWarp()) {
            SDL_Log("Tour: through the sub-screen in stage %02X area %d", g_gameplayState.location.bytes.stage, g_gameplayState.location.bytes.area);
            s_walk_start = s_count;
        }
        if (s_walk_start < 0 ? s_count > GIVE_UP_AFTER : s_count - s_walk_start > WALK_LENGTH) {
            s_step = TOUR_IN_AREA;
            s_count = 0;
            return;
        }
        for (i = 0; s_walk_start >= 0 && i < (int)(sizeof(s_menu_walk) / sizeof(s_menu_walk[0])); ++i) {
            const int since = s_count - s_walk_start - s_menu_walk[i].frame;
            if (since >= 0 && since < 2) {
                const int b = s_menu_walk[i].buttons;
                s_buttons = (uint16_t)(b == CONFIRM ? CONFIRM_BUTTON : b == CANCEL ? CANCEL_BUTTON : b);
            }
        }
        return;
    }
    if (!CanWarp()) {
        ++s_scene_frames;
        if (s_count >= s_frames + (s_story ? STORY_SCENE_FRAMES : GIVE_UP_AFTER)) {
            give_up();
        } else if (s_count % CONFIRM_EVERY < 2) {
            s_buttons = CONFIRM_BUTTON;
        }
        return;
    }
    if (s_count < s_frames) {
        /* Layout 3 is the one used while playing. R2 locks on, Square shoots and Triangle fires the special
           weapon. */
        s_buttons = (uint16_t)(PAD_R2 | (s_count % SHOOT_EVERY < 2 ? PAD_SQUARE : 0) |
                               (s_count % SPECIAL_EVERY == SPECIAL_EVERY / 2 ? PAD_TRIANGLE : 0));
        return;
    }
    if (s_story) {
        SDL_Log("Story tour: visit %d ends in stage %02X area %d after %d frames of scenes", s_next,
                g_gameplayState.location.bytes.stage, g_gameplayState.location.bytes.area, s_scene_frames);
        s_step = TOUR_LOAD_AGAIN;
        return;
    }
    if (s_next == s_area_count) {
        s_step = TOUR_DONE;
        g_quitRequested = 1;
        return;
    }
    SDL_Log("Tour: area %d of %d, stage %02X area %d", s_next + 1, s_area_count, s_areas[s_next][0], s_areas[s_next][1]);
    WarpToEntrance(s_areas[s_next][0], s_areas[s_next][1]);
    ++s_next;
    s_step = TOUR_WAIT_FOR_PLAY;
    s_count = 0;
}

uint16_t TourButtons(void)
{
    return s_buttons;
}

int TourActive(void)
{
    return s_step != TOUR_OFF;
}
