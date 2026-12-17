#include "game_platform/trace/trace.h"

#include "game_platform/debug/crash_report.h"
#include "game_platform/drawing/game_display.h"
#include "game_platform/game_loop.h"
#include "game_platform/sound/game_sound.h"
#include "game_platform/trace/watches.h"
#include "platform/log_file.h"
#include "platform/program_folder.h"

#include <SDL3/SDL.h>

#include <array>
#include <cstddef>
#include <cstdio>
#include <cstdlib>
#include <set>
#include <string>
#include <vector>

#include "game_platform/game_objects.h"

extern "C" {
#include "message_window.h"
#include "camera_orbit.h"
#include "flat_triangle_drawing.h"
#include "frame_counter.h"
#include "game_globals.h"
#include "game_macros.h"
#include "message_flags.h"
#include "player.h"
#include "random.h"
#include "controller.h"
#include "message_data.h"
#include "main_tables.h"
}

namespace {

std::FILE* g_trace = nullptr;
int g_dump_at = -1;  // Elysium --dump-at FRAME[#N]
int g_dump_at_pass = -1;
int g_memory_dump_at = -1;  // Elysium --dump-memory-at FRAME#N
int g_memory_dump_pass = 0;    // how many times the frame is still to come first
int g_memory_dump_passes = 0;
int g_watch_seed_first = 0, g_watch_seed_last = -1;  // set by trace::start
std::set<uintptr_t> g_draw_addresses;  // every address in a draws= list, named at the end of the trace

void trace_character(const char* name, const EntityBody& body)
{
    std::fprintf(g_trace, " %s=%u,%u,%u,%u,%u,%d,%d,%d,%d,%d", name, body.type, body.state, body.step, body.phase,
                 body.subPhase, body.position.components.x.value, body.position.components.y.value, body.position.components.z.value,
                 body.rotation.heading, body.life);
}

void trace_object(const char* name, const EntityBody& body)
{
    std::fprintf(g_trace, " %s=%u,%u,%u,%u,%u,%d,%d,%d,%d,%d", name, body.type, body.state, body.step, body.phase,
                 body.subPhase, body.position.components.x.value, body.position.components.y.value, body.position.components.z.value,
                 body.rotation.pitch, body.rotation.heading);
}

}  // namespace

extern "C" void WriteGameTrace(unsigned mode, unsigned play, int demoOffset, const uint16_t* pad)
{
    const uint16_t frame = g_frameCounter;
    if (int(frame) == g_memory_dump_at && g_memory_dump_pass-- == 0) {
        g_memory_dump_at = -1;
        write_memory_dump(program_folder() + "elysium-memory-at-" + std::to_string(frame) +
                          (g_memory_dump_passes ? "-" + std::to_string(g_memory_dump_passes) : "") + ".dmp");
    }
    bool dump = false;
    if (int(frame) == g_dump_at) {
        if (g_dump_at_pass < 0) {
            dump = (mode & 0xFF) == 2;
        } else if (g_dump_at_pass-- == 0) {
            dump = true;
            g_dump_at = -1;
        }
    }
    if (dump) {
        const std::string folder = program_folder();
        game_display::write_drawing_report(folder + "elysium-drawing-report-at-" + std::to_string(frame) + ".txt", 6,
                                           false);
        game_display::write_drawing_calls(folder + "elysium-drawing-calls-at-" + std::to_string(frame) + ".txt");
    }
    if (!g_trace) {
        return;
    }
    std::fprintf(g_trace, "frame=%u seed=%08x bios=%08x mode=%u play=%u demo=%d pad=%04x,%04x,%04x,%04x,%04x", frame,
                 g_randomSeed, Ps1RandomSeed(), mode & 0xFF, play & 0xFF, demoOffset, pad[0], pad[1], pad[2], pad[3],
                 pad[4]);
    // The controller from its type on, so a replay can hand it to DuckStation. The last 8 bytes belong to what follows
    // it on the PS1.
    std::fprintf(g_trace, " ctl=");
    const auto* controller = reinterpret_cast<const uint8_t*>(&g_controller0);
    for (size_t i = offsetof(ControllerState, type); i < offsetof(ControllerState, _58); ++i) {
        std::fprintf(g_trace, "%02x", controller[i]);
    }
    // The camera and auto lock-on settings, so a replay can give them to DuckStation, where loading a save sets them.
    std::fprintf(g_trace, " opt=%02x%02x%02x", g_gameplayState.buttonSettings.values.invertLook,
                 g_gameplayState.autoLockSettings.values.specialWeaponAutoLockOn,
                 g_gameplayState.autoLockSettings.values.mainWeaponAutoLockOn);
    // The draw buffer, so a replay keeps it in step. Some steps wait for one of the two, and loads take other numbers
    // of frames on the PS1.
    std::fprintf(g_trace, " db=%u", g_drawBufferIndex);
    // Where the frame plays, which the PS1's recording leaves out.
    std::fprintf(g_trace, " st=%u,%u", g_gameplayState.location.bytes.stage, g_gameplayState.location.bytes.area);
    // Whether the voice clip is playing and whether it has stopped, as the game sees them when its tasks start.
    // DuckStation's disc starts and stops a clip later, so a replay hands these over.
    std::fprintf(g_trace, " voice=%d%d", IsCurrentStreamPlaying(), IsCurrentStreamStopped());
    // Each open message box's place in its text and how far it has typed and opened or closed.
    for (int i = 0; i < MESSAGE_WINDOW_COUNT; ++i) {
        const MessageWindow& box = g_messageBoxes[i];
        if (box.flags != 0) {
            std::fprintf(g_trace, " mb%d=%08x,%d,%u,%u,%u,%d,%d,%d", i, box.flags, box.timer, box.line, box.openPhase,
                         box.animStage, box.frameSize.w, box.frameSize.h,
                         box.textTable ? static_cast<int>(box.script - box.textTable) : -1);
        }
    }
    // MegaMan is traced like an actor.
    trace_character("mm", reinterpret_cast<const EntityBody&>(g_player));
    {
        const ShortVector& aim = g_player.lockOnAimPoint;
        std::fprintf(g_trace, " lk=%d,%u,%u,%u,%d,%d,%d", g_player.rotation.pitch, g_player.lockOnIndex,
                     g_player.nearbyTargetIndex, g_player.aimedAtTarget, aim.x, aim.y, aim.z);
        std::fprintf(g_trace, " cam=");
        for (int i = 0; i < 32; ++i) {
            std::fprintf(g_trace, "%02x", reinterpret_cast<const uint8_t*>(&g_viewMatrix)[i]);
        }
    }
    {
        char state[2048];
        DescribeTraceState(state, int(sizeof(state)));
        std::fputs(state, g_trace);
    }
    // What the frame before drew.
    std::fprintf(g_trace, " draw=%016llx", static_cast<unsigned long long>(game_display::frame_fingerprint()));
    const auto* actors = reinterpret_cast<const Actor*>(g_actors);
    for (int i = 0; i < 24; ++i) {
        if (actors[i].flags & ENTITY_ACTIVE) {
            const std::string name = "a" + std::to_string(i);
            trace_character(name.c_str(), reinterpret_cast<const EntityBody&>(actors[i]));
            // Named only for an actor UpdateActors runs in normal play, since the area setup, the pause, the
            // sub-screen and the world map put other tables in g_actorTypes.
            const bool updated = (play & 0xFF) == 3 && (int8_t(actors[i].flags) & actors[i].engineFlags & 1) != 0;
            const ActorFunc* const subtypes = updated ? g_actorTypes[actors[i].type] : nullptr;
            const auto update = subtypes ? reinterpret_cast<uintptr_t>(subtypes[actors[i].subtype]) : uintptr_t(0);
            std::fprintf(g_trace, " %sfn=%zx", name.c_str(), size_t(update));
            g_draw_addresses.insert(update);
        }
    }
    const auto* objects = reinterpret_cast<const SceneObject*>(g_objects);
    for (int i = 0; i < 32; ++i) {
        if (objects[i].flags & ENTITY_ACTIVE) {
            const std::string name = "o" + std::to_string(i);
            trace_object(name.c_str(), reinterpret_cast<const EntityBody&>(objects[i]));
        }
    }
    const auto* effects = reinterpret_cast<const Effect*>(g_effects);
    for (int i = 0; i < 16; ++i) {
        if (effects[i].flags & ENTITY_ACTIVE) {
            const std::string name = "e" + std::to_string(i);
            trace_object(name.c_str(), reinterpret_cast<const EntityBody&>(effects[i]));
        }
    }
    const auto* models = reinterpret_cast<const Model*>(g_models);
    for (int i = 0; i < 64; ++i) {
        if (models[i].flags & ENTITY_ACTIVE) {
            const std::string name = "m" + std::to_string(i);
            trace_object(name.c_str(), reinterpret_cast<const EntityBody&>(models[i]));
        }
    }
    // Units and small entities are traced by their place in whole units.
    const auto* units = reinterpret_cast<const Unit*>(g_units);
    for (int i = 0; i < 64; ++i) {
        const Unit& u = units[i];
        if (u.flags & ENTITY_ACTIVE) {
            std::fprintf(g_trace, " u%d=%u,%u,%u,%u,%u,%d,%d,%d,%d", i, u.type, u.state, u.step, u.phase, u.subPhase,
                         u.position.x, u.position.y, u.position.z, u.extra.heading);
        }
    }
    const auto* smalls = reinterpret_cast<const SmallEntity*>(g_smallEntities);
    for (int i = 0; i < 32; ++i) {
        const SmallEntity& s = smalls[i];
        if (s.flags & ENTITY_ACTIVE) {
            std::fprintf(g_trace, " s%d=%u,%u,%u,%u,%u,%d,%d,%d,%d", i, s.type, s.state, s.step, s.phase, s.subPhase,
                         s.position.x, s.position.y, s.position.z, s.extra.heading);
        }
    }
    // What the game asked of the sound since the last line.
    if (const std::string sound = game_sound::take_trace(); !sound.empty()) {
        std::fprintf(g_trace, " snd=%s", sound.c_str());
    }
    // The functions that drew random numbers since the last line, as "writer<caller<caller<caller". Only watched
    // around demo 1's first difference from the PS1.
    static std::vector<std::array<uintptr_t, 4>> draws;
    take_seed_draws(draws);
    for (size_t i = 0; i < draws.size(); ++i) {
        const auto& d = draws[i];
        std::fprintf(g_trace, "%s%llx<%llx<%llx<%llx", i ? ";" : " draws=", (unsigned long long)d[0],
                     (unsigned long long)d[1], (unsigned long long)d[2], (unsigned long long)d[3]);
        g_draw_addresses.insert(d.begin(), d.end());
    }
    std::fputc('\n', g_trace);
    static bool watching = false;
    const bool watch = (mode & 0xFF) == 2 && frame >= g_watch_seed_first && frame <= g_watch_seed_last;
    if (watch != watching) {
        watching = watch;
        watch_random_seed(watch ? static_cast<void*>(&g_randomSeed) : nullptr);
    }
}

namespace trace {

void start(const GameOptions& options)
{
    if (!options.trace.empty()) {
        g_trace = open_log_file(options.trace.string());
        game_display::fingerprint_frames(true);
        game_sound::trace(true);
    }
    g_dump_at = options.dump_at;
    g_dump_at_pass = options.dump_at_pass;
    g_memory_dump_at = options.dump_memory_at;
    g_memory_dump_pass = options.dump_memory_pass;
    g_memory_dump_passes = options.dump_memory_pass;
    g_watch_seed_first = options.watch_seed_first;
    g_watch_seed_last = options.watch_seed_last;
}

void finish()
{
    if (g_trace) {
        g_draw_addresses.erase(0);
        std::fputs(describe_addresses({g_draw_addresses.begin(), g_draw_addresses.end()}).c_str(), g_trace);
        close_log_file(g_trace);
        g_trace = nullptr;
    }
}

bool drawing_report_due()
{
    return g_dump_at >= 0;
}

}  // namespace trace
