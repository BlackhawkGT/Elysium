#pragma once
// The shaders, compiled from GLSL to SPIR-V by glslang and kept in compiled_shaders.bin in the shader cache folder
// until their source changes, each for the SPIR-V versions it was asked for. Mods add theirs with add().
#include <cstdint>
#include <span>
#include <string>
#include <string_view>
#include <vector>

namespace shaders {

// The SPIR-V a Vulkan version takes, 1.6 from Vulkan 1.3 on and 1.5 for Vulkan 1.2
enum class Target : uint8_t { kSpirv16, kSpirv15 };
// The target of the device that draws, which code() and the shaders below are compiled for
void use_target(Target target);

// A GLSL file, and names (with spaces between) defined before its source for another version of the same file
struct Shader {
    std::string file;
    std::string define;
};

// Puts a shader on the list of those compiled in advance, before the game is prepared
void add(const Shader& shader);
// The shaders on that list that aren't compiled yet for a target
std::vector<Shader> left_to_compile(Target target);
bool compile(const Shader& shader, Target target, std::string& error);
// A shader's SPIR-V, compiled first if it isn't yet
std::span<const uint32_t> code(const Shader& shader);
// Forgets every compiled shader and deletes their file, so each is compiled again
void forget_compiled();

std::span<const uint32_t> game_draw_vertex();
std::span<const uint32_t> game_draw_vertex_run();
// The fragment shaders that take `plain` also come in a form for shapes that use none of the rarer paths
std::span<const uint32_t> game_draw_fragment(bool plain = false);
std::span<const uint32_t> game_draw_fragment_solid(bool plain = false);
std::span<const uint32_t> game_draw_fragment_order(bool plain = false);
std::span<const uint32_t> game_draw_fragment_order_by_card(bool plain = false);
std::span<const uint32_t> game_draw_fragment_behind(bool plain = false);
std::span<const uint32_t> game_draw_fragment_depths(bool plain = false);
std::span<const uint32_t> game_draw_fragment_run();
std::span<const uint32_t> game_draw_fragment_wave();
std::span<const uint32_t> game_draw_fragment_surface(bool plain = false);
std::span<const uint32_t> game_draw_fragment_plane(bool plain = false);
std::span<const uint32_t> game_draw_fragment_plane_depths(bool plain = false);
std::span<const uint32_t> game_draw_fragment_plane_places(bool plain = false);
std::span<const uint32_t> texture_layer();
std::span<const uint32_t> overlay_vertex();
std::span<const uint32_t> overlay_fragment();
std::span<const uint32_t> show_vertex();
std::span<const uint32_t> show_fragment();
std::span<const uint32_t> show_fragment_copy();

// A shader file's GLSL source as built into the program, or empty when there is no such file
std::string_view source(std::string_view file);

}  // namespace shaders
