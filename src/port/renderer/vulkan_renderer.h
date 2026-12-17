#pragma once
// The game window. It shows the game's frame as large as it fits with black bars, and the overlay on top, drawn
// and shown on a thread of its own a frame behind the game.
#include "renderer/drawing_thread.h"
#include "renderer/overlay.h"
#include "renderer/game_renderer.h"
#include "renderer/vulkan_device.h"

#include <array>
#include <atomic>
#include <condition_variable>
#include <cstdint>
#include <filesystem>
#include <mutex>
#include <string>
#include <vector>

struct SDL_Window;
struct ShowSettings;

class VulkanRenderer {
public:
    // The Vulkan version to draw with, and how many times the PS1's resolution to draw at, across and down
    bool init(SDL_Window* window, Renderer wanted, int scale_x, int scale_y, std::string& error);
    // The Vulkan version it draws with, and the newest one the graphics card's driver has
    Renderer renderer() const { return device_.renderer(); }
    Renderer newest_renderer() const { return device_.newest_renderer(); }
    // Draws with another Vulkan version from the next frame on, with everything on the screen kept. Its shaders
    // should be compiled before. A version that can't be made leaves the one in use; false only when no device
    // could be made at all, and then nothing can be drawn any more.
    bool set_renderer(Renderer wanted, std::string& error);
    // Makes the device again at the same version; false as for set_renderer
    bool remake_device(std::string& error);
    // Deletes pipeline_cache.bin, and the pipelines made so far aren't saved into it
    void forget_pipeline_cache() { device_.forget_pipeline_cache(); }
    // The drawing thread found the device lost, and nothing is shown until it is made again
    bool device_lost() const { return device_.lost(); }
    GameRenderer& game() { return game_; }
    // Makes the game's pipelines, once the game's data is there
    bool prepare_game(std::string& error) { return game_.make_pipelines(error); }
    Overlay& overlay() { return overlay_; }
    const std::string& gpu_name() const { return device_.gpu_name(); }
    bool gpu_luid(uint8_t luid[VK_LUID_SIZE]) const { return device_.gpu_luid(luid); }
    // The window's size in pixels, for laying out the overlay
    VkExtent2D window_size() const;
    // Hands the game frame's PS1 drawing and the overlay to the drawing thread to be shown, once the frame before has
    // been
    void present();
    // Returns once everything handed to the drawing thread has been drawn and shown
    void wait_for_drawing() { thread_.wait(); }
    // The drawing thread's work before the last frame shown, its work showing it, and its wait for a free
    // swapchain image, in milliseconds
    double rendering_ms() const { return rendering_ms_; }
    double showing_ms() const { return showing_ms_; }
    double waited_ms() const { return waited_ms_; }
    void request_resize();
    void set_vsync(bool on);
    // Saves the frame shown after `frames` more frames to a PNG file, overlay included
    void request_screenshot(const std::filesystem::path& file, int frames);
    bool screenshot_done() const { return screenshot_done_; }
    void shutdown();
    // Where a point of the window lies in the shown frame, in PS1 pixels from its top left; false
    // outside the frame
    bool window_to_display(float x, float y, float& display_x, float& display_y) const;

private:
    // What the swapchain is made for, read from the window on the game's thread, which SDL wants its windows used on
    struct WindowState {
        int width = 0, height = 0;
        bool exclusive = false;   // fullscreen with the screen to itself
        void* monitor = nullptr;  // the screen it is on, for that (Windows)
    };
    WindowState read_window() const;
    // Places the shown area in the window, as large as fits in its shape
    static void frame_place(GameRenderer::Rect shown, float aspect, VkExtent2D window, int& left, int& top,
                            int& width, int& height);
    // Finishes the PS1 drawing and shows it with the overlay, on the drawing thread
    void show(const WindowState& state, const Overlay::Drawing& drawing);
    static constexpr int kFramesInFlight = 2;
    // The window pass's start and end
    static constexpr uint32_t kWindowTimes = 2;
    uint32_t first_window_time() const { return kWindowTimes * frame_index_; }

    struct Frame {
        VkCommandBuffer cmd = VK_NULL_HANDLE;
        VkSemaphore image_available = VK_NULL_HANDLE;
        VkFence in_flight = VK_NULL_HANDLE;
        VkDescriptorSet shown_set = VK_NULL_HANDLE;  // the frame the shown area is drawn from
        bool timed = false;  // its window's pass has timestamps to read
    };

    // False when there is no image to draw into this time
    bool acquire_image(Frame& f, uint32_t& image_index);
    // Adds the window pass's time, as measured when the frame was last shown, to the game's timings
    void read_window_time(Frame& f);
    void image_barrier(VkCommandBuffer cmd, VkImage image, VkImageLayout from, VkImageLayout to,
                       VkPipelineStageFlags2 src_stage, VkAccessFlags2 src_access, VkPipelineStageFlags2 dst_stage,
                       VkAccessFlags2 dst_access);
    // Draws the game's frame and the overlay into the window's image
    void draw_window(Frame& f, VkImage image, VkImageView view, const Overlay::Drawing& drawing);
    ShowSettings show_settings(const GameRenderer::ShownFrame& frame) const;
    // False when no screenshot is due or its buffer can't be made
    bool make_screenshot_buffer(MappedBuffer& shot, VkExtent2D window);
    // Readies the image for presenting, after copying it into the screenshot's buffer when there is one
    void hand_over_image(Frame& f, VkImage image, bool screenshot, const MappedBuffer& shot, VkExtent2D window);
    VkResult submit_and_present(Frame& f, uint32_t image_index);
    void save_screenshot(Frame& f, MappedBuffer& shot, VkExtent2D window);
    // Marks the swapchain for remaking when presenting says it no longer fits
    void check_present(VkResult r);

    bool create_swapchain(const WindowState& state);
    void destroy_swapchain_resources();
    // What draws the game's frame into the window, in the same pass as the overlay
    bool create_showing(std::string& error);
    bool make_device_objects(std::string& error);
    void drop_device_objects();
    // Makes the device again at another Vulkan version, or with `again` at the same one, on the game's thread, which
    // SDL wants its windows used on, while the drawing thread has nothing to do
    bool change_device(Renderer wanted, bool again, std::string& error);

    SDL_Window* window_ = nullptr;
    VulkanDevice device_;
    GameRenderer game_;
    Overlay overlay_;
    vkb::Swapchain swapchain_;
    VkCommandPool command_pool_ = VK_NULL_HANDLE;
    std::array<Frame, kFramesInFlight> frames_{};
    std::vector<VkImage> images_;
    std::vector<VkImageView> image_views_;
    std::vector<VkSemaphore> render_finished_;  // one per swapchain image, as presentation requires
    VkSampler show_sampler_ = VK_NULL_HANDLE;
    VkDescriptorSetLayout show_set_layout_ = VK_NULL_HANDLE;
    VkDescriptorPool show_pool_ = VK_NULL_HANDLE;
    VkPipelineLayout show_layout_ = VK_NULL_HANDLE;
    VkPipeline show_pipeline_ = VK_NULL_HANDLE;
    VkQueryPool window_times_ = VK_NULL_HANDLE;  // two timestamps around each frame's window pass
    uint32_t frame_index_ = 0;
    bool swapchain_dirty_ = false;
    bool vsync_ = true;
    bool exclusive_ = false;  // the swapchain has the screen to itself
    std::filesystem::path screenshot_file_;
    int screenshot_countdown_ = -1;
    std::atomic<bool> screenshot_done_ = false;
    std::atomic<uint64_t> window_extent_ = 0;  // width << 32 | height
    std::atomic<double> rendering_ms_ = 0.0, showing_ms_ = 0.0, waited_ms_ = 0.0;
    // The overlay's lists of the frame being shown and of the one before
    Overlay::Drawing drawings_[2];
    int next_drawing_ = 0;
    std::mutex shown_mutex_;
    std::condition_variable shown_;
    bool showing_ = false;  // a frame was handed over and isn't shown yet
    // Last, so that it ends before what it draws with
    DrawingThread thread_;
};
