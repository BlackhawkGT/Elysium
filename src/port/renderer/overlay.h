#pragma once
// Text, colored rectangles and images at the window's own resolution on top of the PS1 frame, for the launcher
// menu. The caller fills it each frame and the window draws and empties it.
#include "renderer/vulkan_device.h"
#include "ui/font.h"

#include <cstdint>
#include <functional>
#include <string>
#include <string_view>
#include <vector>

// Outside the class so GCC accepts it as a default argument inside the class
struct OverlayColor {
    uint8_t r = 255, g = 255, b = 255, a = 255;
};

class Overlay {
public:
    using Color = OverlayColor;

    bool init(VulkanDevice& device, VkFormat target_format, std::string& error);
    void shutdown();
    // For a change of Vulkan version, with the textures kept in memory in between
    void leave_device();
    bool enter_device(VkFormat target_format, std::string& error);
    // Called before a texture changes, to wait until nothing is drawn with the textures
    void set_waiting(std::function<void()> wait) { wait_ = std::move(wait); }

    // Puts a font's atlas of letters on the graphics card, again whenever the font changes size
    bool set_font(const ui::Font& font, std::string& error);
    const ui::Font* font() const { return font_; }
    // The font given is going away, so the next one to draw text gives its own
    void forget_font() { font_ = nullptr; }
    // An image (red, green, blue, alpha bytes); returns its number for add_image, or -1. `repeat` tiles it past
    // 0 to 1.
    int add_image_texture(int width, int height, const uint8_t* rgba, bool repeat, std::string& error);
    // Puts a new image in the place of an earlier one (same number, same tiling)
    bool replace_image_texture(int number, int width, int height, const uint8_t* rgba, std::string& error);

    void clear()
    {
        vertices_.clear();
        batches_.clear();
    }
    // A rectangle whose color runs from `left` on its left edge to `right` on its right edge
    void add_rectangle(float x0, float y0, float x1, float y1, Color left, Color right);
    // The same with rounded corners of the given radius
    void add_rounded_rectangle(float x0, float y0, float x1, float y1, float radius, Color left, Color right);
    // Text on a baseline starting at x, `scale` times the font's size; returns where the pen ends
    float add_text(float x, float baseline, std::string_view text, Color color, float scale = 1.0f);
    // An image over a rectangle, with texture coordinates (0 to 1 is the whole image), shaded from `left` to
    // `right` (white leaves it as it is)
    void add_image(int number, float x0, float y0, float x1, float y1, float u0, float v0, float u1, float v1,
                     Color left = {}, Color right = {});

private:
    struct Vertex {
        float x, y, u, v;
        uint32_t color;  // red in the low byte
    };
    // A run of vertices drawn with one texture
    struct Batch {
        int texture;
        uint32_t first, count;
    };

public:
    // What was added for one frame, taken out to be drawn while the next one is filled
    struct Drawing {
        std::vector<Vertex> vertices;
        std::vector<Batch> batches;
        void clear()
        {
            vertices.clear();
            batches.clear();
        }
    };
    // Moves what was added into `into`, which should be empty, and fills `into`'s empty lists next
    void take(Drawing& into)
    {
        std::swap(vertices_, into.vertices);
        std::swap(batches_, into.batches);
    }
    // Records a drawing into a command buffer, inside the drawing pass onto the window's image
    void record(VkCommandBuffer cmd, VkExtent2D window, const Drawing& drawing);

private:
    struct Texture {
        Image image;
        VkDescriptorSet set = VK_NULL_HANDLE;
        bool is_image = false;
        bool repeat = false;
        std::vector<uint8_t> carried;  // its pixels between leave_device and enter_device
    };

    bool make_device_objects(VkFormat target_format, std::string& error);
    void drop_device_objects();
    // Records commands with `record`, sends them and waits until the card has done them
    void run_commands(const std::function<void(VkCommandBuffer)>& record);
    std::vector<uint8_t> read(const Texture& texture);
    bool upload(Texture& texture, VkFormat format, int width, int height, const uint8_t* data, size_t bytes,
                bool repeat, std::string& error);
    void destroy(Texture& texture);
    void use_texture(int texture);

    VulkanDevice* device_ = nullptr;
    const ui::Font* font_ = nullptr;
    std::vector<Texture> textures_;  // [0] the letters, then the images
    VkSampler clamp_sampler_ = VK_NULL_HANDLE;
    VkSampler repeat_sampler_ = VK_NULL_HANDLE;
    VkDescriptorSetLayout set_layout_ = VK_NULL_HANDLE;
    VkDescriptorPool pool_ = VK_NULL_HANDLE;
    VkPipelineLayout layout_ = VK_NULL_HANDLE;
    VkPipeline pipeline_ = VK_NULL_HANDLE;
    VkCommandPool command_pool_ = VK_NULL_HANDLE;
    VkCommandBuffer commands_ = VK_NULL_HANDLE;
    static constexpr int kFrames = 2;  // vertex buffers in turn, so the next frame doesn't overwrite one in use
    MappedBuffer buffers_[kFrames];
    int next_buffer_ = 0;
    std::vector<Vertex> vertices_;
    std::vector<Batch> batches_;
    std::function<void()> wait_;
};
