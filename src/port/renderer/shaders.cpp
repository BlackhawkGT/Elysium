#include "renderer/shaders.h"

#include "platform/built_in_files.h"
#include "platform/cache_folder.h"
#include "platform/file_writing.h"
#include "platform/sha256.h"
#include "renderer/shader_shared.h"

#include <SDL3/SDL.h>
#include <glslang/Public/ResourceLimits.h>
#include <glslang/Public/ShaderLang.h>
#include <SPIRV/GlslangToSpv.h>

#include <atomic>
#include <cstring>
#include <filesystem>
#include <fstream>
#include <iterator>
#include <mutex>
#include <unordered_map>
#include <unordered_set>

namespace {

using shaders::Shader;
using shaders::Target;

constexpr Target kTargets[] = {Target::kSpirv16, Target::kSpirv15};

const std::string& shared_defines()
{
    static const std::string lines = [] {
        std::string text;
        for (const shader_shared::Named& number : shader_shared::kAll) {
            text += std::string("#define ") + number.name + " " + std::to_string(number.value) + "u\n";
        }
        return text;
    }();
    return lines;
}

// What a compiled shader is kept under, made from glslang's version, its target when that isn't SPIR-V 1.6, the
// shared defines, its define and its source
uint64_t made_from(const Shader& shader, Target target)
{
    const glslang::Version version = glslang::GetVersion();
    const std::string text = std::to_string(version.major) + "." + std::to_string(version.minor) + "." +
                             std::to_string(version.patch) + (target == Target::kSpirv15 ? " SPIR-V 1.5" : "") +
                             '\0' + shared_defines() + '\0' + shader.define + '\0' +
                             std::string(shaders::source(shader.file));
    return Sha256::checksum(text.data(), text.size());
}

std::string name_of(const Shader& shader)
{
    return shader.define.empty() ? shader.file : shader.file + " " + shader.define;
}

std::vector<uint32_t> compile_glsl(const Shader& shader, Target target, std::string& error)
{
    static std::once_flag started;
    std::call_once(started, [] { glslang::InitializeProcess(); });
    const std::string_view text = shaders::source(shader.file);
    if (text.empty()) {
        error = "There is no shader " + shader.file;
        return {};
    }
    const EShLanguage stage = shader.file.ends_with(".vert")   ? EShLangVertex
                              : shader.file.ends_with(".comp") ? EShLangCompute
                                                               : EShLangFragment;
    const char *strings[] = {text.data()};
    const int lengths[] = {int(text.size())};
    std::string preamble = shared_defines();
    for (size_t at = 0; at < shader.define.size();) {
        const size_t end = std::min(shader.define.find(' ', at), shader.define.size());
        preamble += "#define " + shader.define.substr(at, end - at) + "\n";
        at = end + 1;
    }
    glslang::TShader compiler(stage);
    compiler.setStringsWithLengths(strings, lengths, 1);
    compiler.setPreamble(preamble.c_str());
    compiler.setEnvInput(glslang::EShSourceGlsl, stage, glslang::EShClientVulkan, 100);
    const bool older = target == Target::kSpirv15;
    compiler.setEnvClient(glslang::EShClientVulkan, older ? glslang::EShTargetVulkan_1_2 : glslang::EShTargetVulkan_1_3);
    compiler.setEnvTarget(glslang::EShTargetSpv, older ? glslang::EShTargetSpv_1_5 : glslang::EShTargetSpv_1_6);
    const EShMessages messages = EShMessages(EShMsgSpvRules | EShMsgVulkanRules);
    if (!compiler.parse(GetDefaultResources(), 450, false, messages)) {
        error = "The shader " + name_of(shader) + " didn't compile: " + compiler.getInfoLog();
        return {};
    }
    glslang::TProgram program;
    program.addShader(&compiler);
    if (!program.link(messages)) {
        error = "The shader " + name_of(shader) + " didn't link: " + program.getInfoLog();
        return {};
    }
    std::vector<uint32_t> spirv;
    spv::SpvBuildLogger logger;
    glslang::GlslangToSpv(*program.getIntermediate(stage), spirv, &logger);
    if (const std::string notes = logger.getAllMessages(); !notes.empty()) {
        SDL_Log("The shader %s: %s", name_of(shader).c_str(), notes.c_str());
    }
    return spirv;
}

class Compiled {
public:
    void add(const Shader& shader)
    {
        const std::lock_guard lock(mutex_);
        listed_.push_back(shader);
    }

    void use(Target target) { target_ = target; }

    std::vector<Shader> left(Target target)
    {
        const std::lock_guard lock(mutex_);
        load();
        std::vector<Shader> left;
        for (const Shader& shader : listed_) {
            if (!code_.contains(made_from(shader, target))) {
                left.push_back(shader);
            }
        }
        return left;
    }

    std::span<const uint32_t> get(const Shader& shader, std::string& error) { return get(shader, target_, error); }

    std::span<const uint32_t> get(const Shader& shader, Target target, std::string& error)
    {
        const std::lock_guard lock(mutex_);
        load();
        const uint64_t key = made_from(shader, target);
        auto found = code_.find(key);
        if (found == code_.end()) {
            const Uint64 start = SDL_GetTicksNS();
            std::vector<uint32_t> spirv = compile_glsl(shader, target, error);
            if (spirv.empty()) {
                SDL_LogError(SDL_LOG_CATEGORY_RENDER, "%s", error.c_str());
                return {};
            }
            SDL_Log("Compiled the shader %s in %.1f ms", name_of(shader).c_str(), (SDL_GetTicksNS() - start) / 1e6);
            found = code_.emplace(key, std::move(spirv)).first;
            save();
        }
        return found->second;
    }

    void forget()
    {
        const std::lock_guard lock(mutex_);
        code_.clear();
        loaded_ = true;
        std::error_code error;
        std::filesystem::remove(file(), error);
    }

private:
    static std::filesystem::path file() { return shader_cache_folder() / "compiled_shaders.bin"; }

    // The file holds its mark, the shader count, each shader (its source, length in words and SPIR-V) and a hash,
    // so a damaged file is left unused
    void load()
    {
        if (loaded_) {
            return;
        }
        loaded_ = true;
        std::ifstream in(file(), std::ios::binary);
        const std::vector<char> bytes{std::istreambuf_iterator<char>(in), std::istreambuf_iterator<char>()};
        if (bytes.size() < 16) {
            return;
        }
        uint64_t hash = 0;
        std::memcpy(&hash, bytes.data() + bytes.size() - 8, 8);
        if (Sha256::checksum(bytes.data(), bytes.size() - 8) != hash) {
            return;
        }
        size_t at = 0;
        const auto take = [&](void *to, size_t size) {
            if (at + size > bytes.size() - 8) {
                return false;
            }
            std::memcpy(to, bytes.data() + at, size);
            at += size;
            return true;
        };
        uint32_t mark = 0, count = 0;
        if (!take(&mark, 4) || mark != kFileMark || !take(&count, 4)) {
            return;
        }
        for (uint32_t n = 0; n < count; ++n) {
            uint64_t key = 0;
            uint32_t words = 0;
            if (!take(&key, 8) || !take(&words, 4)) {
                return;
            }
            std::vector<uint32_t> spirv(words);
            if (!take(spirv.data(), size_t(words) * 4)) {
                return;
            }
            code_.emplace(key, std::move(spirv));
        }
    }

    // Only the listed shaders as they are now are written, for each target they are compiled for, to a second file
    // first, so a run that stops partway never leaves half a file
    void save() const
    {
        std::unordered_set<uint64_t> listed;
        for (const Shader& shader : listed_) {
            for (const Target target : kTargets) {
                listed.insert(made_from(shader, target));
            }
        }
        std::vector<char> bytes;
        const auto put = [&](const void *from, size_t size) {
            bytes.insert(bytes.end(), static_cast<const char *>(from), static_cast<const char *>(from) + size);
        };
        uint32_t count = 0;
        for (const auto& compiled : code_) {
            count += listed.contains(compiled.first);
        }
        put(&kFileMark, 4);
        put(&count, 4);
        for (const auto& [key, spirv] : code_) {
            if (!listed.contains(key)) {
                continue;
            }
            const uint32_t words = uint32_t(spirv.size());
            put(&key, 8);
            put(&words, 4);
            put(spirv.data(), size_t(words) * 4);
        }
        const uint64_t hash = Sha256::checksum(bytes.data(), bytes.size());
        put(&hash, 8);
        std::string error;
        if (!write_whole_file(file(), {bytes.data(), bytes.size()}, error)) {
            SDL_Log("%s", error.c_str());
        }
    }

    static constexpr uint32_t kFileMark = 0x5653524D;  // "MRSV"

    std::mutex mutex_;
    std::atomic<Target> target_ = Target::kSpirv16;
    bool loaded_ = false;
    std::vector<Shader> listed_ = {
        {"game_draw.vert", ""},           {"game_draw.vert", "FOLLOWS_RUN"},  {"game_draw.frag", ""},
        {"game_draw.frag", "SOLID_PART"}, {"game_draw.frag", "DRAWING_ORDER"}, {"game_draw.frag", "BEHIND_3D"},
        {"game_draw.frag", "DEPTH_ONLY"}, {"game_draw.frag", "FOLLOWS_RUN"},  {"game_draw.frag", "ROW_WAVE"},
        {"game_draw.frag", "ON_SURFACE"}, {"game_draw.frag", "IN_PLANE"},     {"game_draw.frag", "IN_PLANE_DEPTHS"},
        {"game_draw.frag", "IN_PLANE_PLACES"}, {"overlay.vert", ""},       {"overlay.frag", ""},
        {"show.vert", ""},                {"show.frag", ""},                  {"show.frag", "COPIES_ALPHA"},
        {"game_draw.frag", "PLAIN"},            {"game_draw.frag", "SOLID_PART PLAIN"},
        {"game_draw.frag", "DRAWING_ORDER PLAIN"}, {"game_draw.frag", "BEHIND_3D PLAIN"},
        {"game_draw.frag", "DEPTH_ONLY PLAIN"}, {"game_draw.frag", "ON_SURFACE PLAIN"},
        {"game_draw.frag", "IN_PLANE PLAIN"},   {"game_draw.frag", "IN_PLANE_DEPTHS PLAIN"},
        {"game_draw.frag", "IN_PLANE_PLACES PLAIN"}, {"texture_layer.comp", ""},
    };
    std::unordered_map<uint64_t, std::vector<uint32_t>> code_;
};

Compiled g_compiled;

std::span<const uint32_t> fragment(std::string define, bool plain)
{
    if (plain) {
        define += define.empty() ? "PLAIN" : " PLAIN";
    }
    return shaders::code({"game_draw.frag", define});
}

}  // namespace

namespace shaders {

void add(const Shader& shader) { g_compiled.add(shader); }

void use_target(Target target) { g_compiled.use(target); }

std::vector<Shader> left_to_compile(Target target) { return g_compiled.left(target); }

bool compile(const Shader& shader, Target target, std::string& error)
{
    return !g_compiled.get(shader, target, error).empty();
}

std::span<const uint32_t> code(const Shader& shader)
{
    std::string error;
    return g_compiled.get(shader, error);
}

void forget_compiled() { g_compiled.forget(); }

std::span<const uint32_t> game_draw_vertex() { return code({"game_draw.vert", ""}); }
std::span<const uint32_t> game_draw_vertex_run() { return code({"game_draw.vert", "FOLLOWS_RUN"}); }
std::span<const uint32_t> game_draw_fragment(bool plain) { return fragment("", plain); }
std::span<const uint32_t> game_draw_fragment_solid(bool plain) { return fragment("SOLID_PART", plain); }
std::span<const uint32_t> game_draw_fragment_order(bool plain) { return fragment("DRAWING_ORDER", plain); }
std::span<const uint32_t> game_draw_fragment_order_by_card(bool plain) { return fragment("ORDER_BY_CARD", plain); }
std::span<const uint32_t> game_draw_fragment_behind(bool plain) { return fragment("BEHIND_3D", plain); }
std::span<const uint32_t> game_draw_fragment_depths(bool plain) { return fragment("DEPTH_ONLY", plain); }
std::span<const uint32_t> game_draw_fragment_run() { return code({"game_draw.frag", "FOLLOWS_RUN"}); }
std::span<const uint32_t> game_draw_fragment_wave() { return code({"game_draw.frag", "ROW_WAVE"}); }
std::span<const uint32_t> game_draw_fragment_surface(bool plain) { return fragment("ON_SURFACE", plain); }
std::span<const uint32_t> game_draw_fragment_plane(bool plain) { return fragment("IN_PLANE", plain); }
std::span<const uint32_t> game_draw_fragment_plane_depths(bool plain) { return fragment("IN_PLANE_DEPTHS", plain); }
std::span<const uint32_t> game_draw_fragment_plane_places(bool plain) { return fragment("IN_PLANE_PLACES", plain); }
std::span<const uint32_t> texture_layer() { return code({"texture_layer.comp", ""}); }
std::span<const uint32_t> overlay_vertex() { return code({"overlay.vert", ""}); }
std::span<const uint32_t> overlay_fragment() { return code({"overlay.frag", ""}); }
std::span<const uint32_t> show_vertex() { return code({"show.vert", ""}); }
std::span<const uint32_t> show_fragment() { return code({"show.frag", ""}); }
std::span<const uint32_t> show_fragment_copy() { return code({"show.frag", "COPIES_ALPHA"}); }

std::string_view source(std::string_view file)
{
    const std::span<const uint8_t> bytes = built_in_files::find("shaders/" + std::string(file));
    return {reinterpret_cast<const char*>(bytes.data()), bytes.size()};
}

}  // namespace shaders
