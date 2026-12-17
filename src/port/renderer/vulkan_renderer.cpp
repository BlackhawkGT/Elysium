#include "renderer/vulkan_renderer.h"

#include <SDL3/SDL.h>

#ifdef _WIN32
#define WIN32_LEAN_AND_MEAN
#define NOMINMAX
#include <windows.h>
#include <vulkan/vulkan_win32.h>
#endif

#include "renderer/pipeline_parts.h"
#include "renderer/shaders.h"

#include <algorithm>
#include <cmath>
#include <cstdio>

namespace {

// The window's pixels, a byte each of blue, green, red and alpha
enum WindowChannel { kBlue, kGreen, kRed, kAlpha, kWindowChannels };

}  // namespace

bool VulkanRenderer::init(SDL_Window* window, Renderer wanted, int scale_x, int scale_y, std::string& error)
{
    window_ = window;
    if (!device_.init(window, wanted, error) || !game_.init(device_, scale_x, scale_y, error)) {
        return false;
    }
    SDL_Log("GPU: %s, %s", device_.gpu_name().c_str(), renderer_name(device_.renderer()));
    if (!make_device_objects(error) || !overlay_.init(device_, swapchain_.image_format, error)) {
        return false;
    }
    overlay_.set_waiting([this] { thread_.wait(); });
    game_.use_thread(&thread_);
    thread_.start();
    return true;
}

bool VulkanRenderer::make_device_objects(std::string& error)
{
    VkDevice vk = device_.device();
    if (!make_command_pool(vk, device_.queue_family(), command_pool_, error)) {
        return false;
    }
    for (Frame& f : frames_) {
        if (!make_command_buffer(vk, command_pool_, f.cmd, error) || !make_semaphore(vk, f.image_available, error) ||
            !make_fence(vk, VK_FENCE_CREATE_SIGNALED_BIT, f.in_flight, error)) {
            return false;
        }
    }
    if (!make_timestamp_pool(vk, kWindowTimes * kFramesInFlight, window_times_, error)) {
        return false;
    }
    if (!create_swapchain(read_window())) {
        error = "Could not create the swapchain";
        return false;
    }
    return create_showing(error);
}

bool VulkanRenderer::set_renderer(Renderer wanted, std::string& error)
{
    thread_.wait();
    return change_device(wanted, false, error);
}

bool VulkanRenderer::remake_device(std::string& error)
{
    thread_.wait();
    return change_device(device_.renderer(), true, error);
}

bool VulkanRenderer::change_device(Renderer wanted, bool again, std::string& error)
{
    const Renderer before = device_.renderer();
    if (!again && std::min(wanted, device_.newest_renderer()) == before) {
        return true;
    }
    game_.finish();
    vkDeviceWaitIdle(device_.device());
    game_.leave_device();
    overlay_.leave_device();
    drop_device_objects();
    device_.shutdown();
    if (!device_.init(window_, wanted, error)) {
        SDL_Log("%s could not start, so %s stays: %s", renderer_name(wanted), renderer_name(before), error.c_str());
        if (!device_.init(window_, before, error)) {
            return false;
        }
    }
    SDL_Log("Rendering with %s", renderer_name(device_.renderer()));
    return game_.enter_device(error) && make_device_objects(error) &&
           overlay_.enter_device(swapchain_.image_format, error);
}

VulkanRenderer::WindowState VulkanRenderer::read_window() const
{
    WindowState state;
    SDL_GetWindowSizeInPixels(window_, &state.width, &state.height);
#ifdef _WIN32
    state.exclusive = device_.full_screen_exclusive() && (SDL_GetWindowFlags(window_) & SDL_WINDOW_FULLSCREEN) &&
                      SDL_GetWindowFullscreenMode(window_);
    if (state.exclusive) {
        const auto window = static_cast<HWND>(
            SDL_GetPointerProperty(SDL_GetWindowProperties(window_), SDL_PROP_WINDOW_WIN32_HWND_POINTER, nullptr));
        state.monitor = MonitorFromWindow(window, MONITOR_DEFAULTTONEAREST);
    }
#endif
    return state;
}

VkExtent2D VulkanRenderer::window_size() const
{
    const uint64_t extent = window_extent_;
    return {uint32_t(extent >> 32), uint32_t(extent)};
}

void VulkanRenderer::request_resize()
{
    thread_.post([this] { swapchain_dirty_ = true; });
}

void VulkanRenderer::set_vsync(bool on)
{
    thread_.post([this, on] {
        swapchain_dirty_ = swapchain_dirty_ || on != vsync_;
        vsync_ = on;
    });
}

void VulkanRenderer::request_screenshot(const std::filesystem::path& file, int frames)
{
    screenshot_done_ = false;
    thread_.post([this, file, frames] {
        screenshot_file_ = file;
        screenshot_countdown_ = frames;
    });
}

bool VulkanRenderer::create_swapchain(const WindowState& state)
{
    vkb::SwapchainBuilder builder(device_.vkb_device());
    builder.set_old_swapchain(swapchain_)
        .set_desired_format({VK_FORMAT_B8G8R8A8_UNORM, VK_COLOR_SPACE_SRGB_NONLINEAR_KHR})
        .set_desired_extent(static_cast<uint32_t>(state.width), static_cast<uint32_t>(state.height))
        .set_image_usage_flags(VK_IMAGE_USAGE_TRANSFER_DST_BIT | VK_IMAGE_USAGE_TRANSFER_SRC_BIT |
                               VK_IMAGE_USAGE_COLOR_ATTACHMENT_BIT);
    // vk-bootstrap takes FIFO, which every screen has, when none of these is there
    if (vsync_) {
        builder.set_desired_present_mode(VK_PRESENT_MODE_FIFO_KHR);
    } else {
        builder.set_desired_present_mode(VK_PRESENT_MODE_IMMEDIATE_KHR)
            .add_fallback_present_mode(VK_PRESENT_MODE_MAILBOX_KHR);
    }
#ifdef _WIN32
    // Exclusive fullscreen is disallowed unless chosen, or the driver may switch a borderless window covering the
    // screen into it. Linux and macOS have no exclusive fullscreen.
    const bool exclusive = state.exclusive;
    VkSurfaceFullScreenExclusiveInfoEXT full_screen{VK_STRUCTURE_TYPE_SURFACE_FULL_SCREEN_EXCLUSIVE_INFO_EXT};
    full_screen.fullScreenExclusive =
        exclusive ? VK_FULL_SCREEN_EXCLUSIVE_APPLICATION_CONTROLLED_EXT : VK_FULL_SCREEN_EXCLUSIVE_DISALLOWED_EXT;
    VkSurfaceFullScreenExclusiveWin32InfoEXT screen{VK_STRUCTURE_TYPE_SURFACE_FULL_SCREEN_EXCLUSIVE_WIN32_INFO_EXT};
    if (device_.full_screen_exclusive()) {
        builder.add_pNext(&full_screen);
        if (exclusive) {
            screen.hmonitor = static_cast<HMONITOR>(state.monitor);
            builder.add_pNext(&screen);
        }
    }
    // A swapchain made from one that has the screen to itself takes that over, unless the screen is given back first
    if (exclusive_ && !exclusive) {
        const auto release = reinterpret_cast<PFN_vkReleaseFullScreenExclusiveModeEXT>(
            vkGetDeviceProcAddr(device_.device(), "vkReleaseFullScreenExclusiveModeEXT"));
        if (release) {
            release(device_.device(), swapchain_.swapchain);
        }
        exclusive_ = false;
    }
#endif
    // The framebuffers of a window size no longer drawn at would pile up, and the card is idle here
    device_.drop_framebuffers();
    auto swapchain = builder.build();
    if (!swapchain) {
        SDL_LogError(SDL_LOG_CATEGORY_APPLICATION, "Swapchain: %s", swapchain.error().message().c_str());
        const VkResult why = swapchain.vk_result();
        if (why == VK_ERROR_DEVICE_LOST || why == VK_ERROR_SURFACE_LOST_KHR) {
            device_.works(why, "vkCreateSwapchainKHR");
        }
        return false;
    }
    destroy_swapchain_resources();
    swapchain_ = swapchain.value();
    window_extent_ = uint64_t(swapchain_.extent.width) << 32 | swapchain_.extent.height;
#ifdef _WIN32
    if (exclusive && !exclusive_) {
        // Fails while the window isn't in front; it is tried again with the next swapchain
        const auto acquire = reinterpret_cast<PFN_vkAcquireFullScreenExclusiveModeEXT>(
            vkGetDeviceProcAddr(device_.device(), "vkAcquireFullScreenExclusiveModeEXT"));
        exclusive_ = acquire && acquire(device_.device(), swapchain_.swapchain) == VK_SUCCESS;
    }
#endif
    images_ = swapchain_.get_images().value();
    image_views_ = swapchain_.get_image_views().value();
    render_finished_.resize(images_.size());
    std::string error;
    for (VkSemaphore& s : render_finished_) {
        if (!make_semaphore(device_.device(), s, error)) {
            SDL_LogError(SDL_LOG_CATEGORY_APPLICATION, "Swapchain: %s", error.c_str());
            return false;
        }
    }
    swapchain_dirty_ = false;
    return true;
}

void VulkanRenderer::destroy_swapchain_resources()
{
    for (VkSemaphore s : render_finished_) {
        vkDestroySemaphore(device_.device(), s, nullptr);
    }
    render_finished_.clear();
    if (!image_views_.empty()) {
        swapchain_.destroy_image_views(image_views_);
        image_views_.clear();
    }
    if (swapchain_.swapchain != VK_NULL_HANDLE) {
        vkb::destroy_swapchain(swapchain_);
        swapchain_ = {};
    }
}

bool VulkanRenderer::create_showing(std::string& error)
{
    VkDevice vk = device_.device();
    const VkDescriptorPoolSize pool_size{VK_DESCRIPTOR_TYPE_COMBINED_IMAGE_SAMPLER, kFramesInFlight};
    if (!make_sampler(vk, VK_FILTER_LINEAR, VK_SAMPLER_ADDRESS_MODE_CLAMP_TO_EDGE, show_sampler_, error) ||
        !make_set_layout(vk, {&kImageBinding, 1}, show_set_layout_, error) ||
        !make_descriptor_pool(vk, {&pool_size, 1}, kFramesInFlight, 0, show_pool_, error)) {
        return false;
    }
    for (Frame& f : frames_) {
        if (!allocate_descriptor_sets(vk, show_pool_, {&show_set_layout_, 1}, &f.shown_set, error)) {
            return false;
        }
    }
    return make_show_pipeline(device_, show_set_layout_, shaders::show_fragment(), swapchain_.image_format,
                              show_layout_, show_pipeline_, error);
}

void VulkanRenderer::present()
{
    const WindowState state = read_window();
    {
        std::unique_lock lock(shown_mutex_);
        shown_.wait(lock, [this] { return !showing_; });
        showing_ = true;
    }
    Overlay::Drawing& drawing = drawings_[next_drawing_];
    next_drawing_ ^= 1;
    overlay_.take(drawing);
    thread_.post([this, state, &drawing] {
        const Uint64 started = SDL_GetPerformanceCounter();
        waited_ms_ = 0.0;
        show(state, drawing);
        drawing.clear();
        const double showing =
            double(SDL_GetPerformanceCounter() - started) * 1000.0 / double(SDL_GetPerformanceFrequency());
        rendering_ms_ = std::max(0.0, thread_.take_busy_ms() - showing);
        showing_ms_ = showing - waited_ms_;
        {
            std::lock_guard lock(shown_mutex_);
            showing_ = false;
        }
        shown_.notify_one();
    });
}

void VulkanRenderer::show(const WindowState& state, const Overlay::Drawing& drawing)
{
    game_.finish();
    // A lost device shows nothing more until the game's thread has made it again
    if (device_.lost()) {
        return;
    }
    VkDevice device = device_.device();
    if (swapchain_dirty_) {
        vkDeviceWaitIdle(device);
        if (!create_swapchain(state)) {
            return;
        }
    }
    Frame& f = frames_[frame_index_];
    uint32_t image_index = 0;
    if (!acquire_image(f, image_index)) {
        return;
    }
    vkResetFences(device, 1, &f.in_flight);
    begin_recording(f.cmd);
    const uint32_t first_time = first_window_time();
    const bool timed = game_.timing() && window_times_ != VK_NULL_HANDLE;
    if (timed) {
        vkCmdResetQueryPool(f.cmd, window_times_, first_time, kWindowTimes);
        device_.write_timestamp(f.cmd, window_times_, first_time);
    }
    VkImage image = images_[image_index];
    draw_window(f, image, image_views_[image_index], drawing);
    if (timed) {
        device_.write_timestamp(f.cmd, window_times_, first_time + 1);
        f.timed = true;
    }

    const VkExtent2D window = swapchain_.extent;
    MappedBuffer shot;
    const bool screenshot = make_screenshot_buffer(shot, window);
    hand_over_image(f, image, screenshot, shot, window);
    vkEndCommandBuffer(f.cmd);

    const VkResult r = submit_and_present(f, image_index);
    if (screenshot) {
        save_screenshot(f, shot, window);
    }
    if (screenshot_countdown_ >= 0) {
        --screenshot_countdown_;
    }
    check_present(r);
    frame_index_ = (frame_index_ + 1) % kFramesInFlight;
}

bool VulkanRenderer::acquire_image(Frame& f, uint32_t& image_index)
{
    VkDevice device = device_.device();
    const Uint64 wait_started = SDL_GetPerformanceCounter();
    if (!device_.wait_for(f.in_flight)) {
        return false;
    }
    const VkResult r = vkAcquireNextImageKHR(device, swapchain_.swapchain, UINT64_MAX, f.image_available,
                                             VK_NULL_HANDLE, &image_index);
    waited_ms_ = double(SDL_GetPerformanceCounter() - wait_started) * 1000.0 / double(SDL_GetPerformanceFrequency());
    read_window_time(f);
    if (r == VK_ERROR_OUT_OF_DATE_KHR || r == VK_ERROR_FULL_SCREEN_EXCLUSIVE_MODE_LOST_EXT) {
        exclusive_ = exclusive_ && r != VK_ERROR_FULL_SCREEN_EXCLUSIVE_MODE_LOST_EXT;
        swapchain_dirty_ = true;
        return false;
    }
    return device_.works(r, "vkAcquireNextImageKHR");
}

void VulkanRenderer::read_window_time(Frame& f)
{
    if (!f.timed) {
        return;
    }
    uint64_t ticks[kWindowTimes];
    if (vkGetQueryPoolResults(device_.device(), window_times_, first_window_time(), kWindowTimes, sizeof(ticks), ticks,
                              sizeof(uint64_t), VK_QUERY_RESULT_64_BIT) == VK_SUCCESS) {
        game_.add_window_time(ticks[1] - ticks[0]);
    }
    f.timed = false;
}

void VulkanRenderer::image_barrier(VkCommandBuffer cmd, VkImage image, VkImageLayout from, VkImageLayout to,
                                   VkPipelineStageFlags2 src_stage, VkAccessFlags2 src_access,
                                   VkPipelineStageFlags2 dst_stage, VkAccessFlags2 dst_access)
{
    device_.barrier(cmd, layout_barrier(image, from, to, src_stage, src_access, dst_stage, dst_access));
}

void VulkanRenderer::draw_window(Frame& f, VkImage image, VkImageView view, const Overlay::Drawing& drawing)
{
    image_barrier(f.cmd, image, VK_IMAGE_LAYOUT_UNDEFINED, VK_IMAGE_LAYOUT_COLOR_ATTACHMENT_OPTIMAL,
                  VK_PIPELINE_STAGE_2_COLOR_ATTACHMENT_OUTPUT_BIT, 0, VK_PIPELINE_STAGE_2_COLOR_ATTACHMENT_OUTPUT_BIT,
                  VK_ACCESS_2_COLOR_ATTACHMENT_READ_BIT | VK_ACCESS_2_COLOR_ATTACHMENT_WRITE_BIT);
    // Everything drawn into the shown area's frame is finished before it is read here
    const GameRenderer::ShownFrame frame = game_.shown_frame();
    image_barrier(f.cmd, frame.image, VK_IMAGE_LAYOUT_GENERAL, VK_IMAGE_LAYOUT_GENERAL,
                  VK_PIPELINE_STAGE_2_ALL_COMMANDS_BIT, VK_ACCESS_2_MEMORY_WRITE_BIT,
                  VK_PIPELINE_STAGE_2_FRAGMENT_SHADER_BIT, VK_ACCESS_2_SHADER_SAMPLED_READ_BIT);
    // The frame's earlier commands that read this set are done, since its fence was waited for above
    write_set_image(device_.device(), f.shown_set, 0, {show_sampler_, frame.view, VK_IMAGE_LAYOUT_GENERAL});

    const VkExtent2D window = swapchain_.extent;
    const ShowSettings settings = show_settings(frame);

    // Every window pixel gets written, so the image isn't cleared first
    DrawingPass pass{{{0, 0}, window}};
    pass.colors[0] = {view,
                      swapchain_.image_format,
                      window.width,
                      window.height,
                      swapchain_.image_usage_flags,
                      VK_IMAGE_LAYOUT_COLOR_ATTACHMENT_OPTIMAL,
                      VK_ATTACHMENT_LOAD_OP_DONT_CARE};
    device_.begin_pass(f.cmd, pass);
    set_whole_viewport(f.cmd, window);
    vkCmdBindPipeline(f.cmd, VK_PIPELINE_BIND_POINT_GRAPHICS, show_pipeline_);
    vkCmdBindDescriptorSets(f.cmd, VK_PIPELINE_BIND_POINT_GRAPHICS, show_layout_, 0, 1, &f.shown_set, 0, nullptr);
    vkCmdPushConstants(f.cmd, show_layout_, VK_SHADER_STAGE_FRAGMENT_BIT, 0, sizeof(settings), &settings);
    vkCmdDraw(f.cmd, 3, 1, 0, 0);
    overlay_.record(f.cmd, window, drawing);
    device_.end_pass(f.cmd);
}

ShowSettings VulkanRenderer::show_settings(const GameRenderer::ShownFrame& frame) const
{
    const GameRenderer::Rect area = game_.shown_area();
    int left, top, width, height;
    frame_place(area, game_.shown_aspect(), swapchain_.extent, left, top, width, height);
    const bool shown = game_.shown_enabled() && frame.width > 0 && frame.height > 0;
    return ShowSettings({{left, top}, {uint32_t(shown ? width : 0), uint32_t(height)}},
                        {{frame.x, frame.y}, {uint32_t(frame.width), uint32_t(frame.height)}});
}

bool VulkanRenderer::make_screenshot_buffer(MappedBuffer& shot, VkExtent2D window)
{
    if (screenshot_countdown_ != 0) {
        return false;
    }
    std::string error;
    if (!make_buffer(device_, shot, size_t(window.width) * window.height * kWindowChannels,
                     VK_BUFFER_USAGE_TRANSFER_DST_BIT, error)) {
        SDL_Log("The screenshot can't be taken: %s", error.c_str());
        screenshot_done_ = true;
        return false;
    }
    return true;
}

void VulkanRenderer::hand_over_image(Frame& f, VkImage image, bool screenshot, const MappedBuffer& shot,
                                     VkExtent2D window)
{
    if (screenshot) {
        image_barrier(f.cmd, image, VK_IMAGE_LAYOUT_COLOR_ATTACHMENT_OPTIMAL, VK_IMAGE_LAYOUT_TRANSFER_SRC_OPTIMAL,
                      VK_PIPELINE_STAGE_2_COLOR_ATTACHMENT_OUTPUT_BIT, VK_ACCESS_2_COLOR_ATTACHMENT_WRITE_BIT,
                      VK_PIPELINE_STAGE_2_TRANSFER_BIT, VK_ACCESS_2_TRANSFER_READ_BIT);
        VkBufferImageCopy region{};
        region.imageSubresource = {VK_IMAGE_ASPECT_COLOR_BIT, 0, 0, 1};
        region.imageExtent = {window.width, window.height, 1};
        vkCmdCopyImageToBuffer(f.cmd, image, VK_IMAGE_LAYOUT_TRANSFER_SRC_OPTIMAL, shot.buffer, 1, &region);
        image_barrier(f.cmd, image, VK_IMAGE_LAYOUT_TRANSFER_SRC_OPTIMAL, VK_IMAGE_LAYOUT_PRESENT_SRC_KHR,
                      VK_PIPELINE_STAGE_2_TRANSFER_BIT, VK_ACCESS_2_TRANSFER_READ_BIT,
                      VK_PIPELINE_STAGE_2_BOTTOM_OF_PIPE_BIT, 0);
    } else {
        image_barrier(f.cmd, image, VK_IMAGE_LAYOUT_COLOR_ATTACHMENT_OPTIMAL, VK_IMAGE_LAYOUT_PRESENT_SRC_KHR,
                      VK_PIPELINE_STAGE_2_COLOR_ATTACHMENT_OUTPUT_BIT, VK_ACCESS_2_COLOR_ATTACHMENT_WRITE_BIT,
                      VK_PIPELINE_STAGE_2_BOTTOM_OF_PIPE_BIT, 0);
    }
}

VkResult VulkanRenderer::submit_and_present(Frame& f, uint32_t image_index)
{
    const VkCommandBuffer commands[1] = {f.cmd};
    device_.submit(commands, f.in_flight, f.image_available, render_finished_[image_index]);

    VkPresentInfoKHR present{VK_STRUCTURE_TYPE_PRESENT_INFO_KHR};
    present.waitSemaphoreCount = 1;
    present.pWaitSemaphores = &render_finished_[image_index];
    present.swapchainCount = 1;
    present.pSwapchains = &swapchain_.swapchain;
    present.pImageIndices = &image_index;
    return device_.lost() ? VK_SUCCESS : vkQueuePresentKHR(device_.queue(), &present);
}

void VulkanRenderer::save_screenshot(Frame& f, MappedBuffer& shot, VkExtent2D window)
{
    if (device_.wait_for(f.in_flight)) {
        // The PNG wants red first and every pixel opaque
        uint8_t* pixels = shot.mapped;
        for (size_t i = 0; i < size_t(window.width) * window.height; ++i) {
            uint8_t* const pixel = pixels + i * kWindowChannels;
            std::swap(pixel[kBlue], pixel[kRed]);
            pixel[kAlpha] = 255;
        }
        SDL_Surface* surface = SDL_CreateSurfaceFrom(int(window.width), int(window.height), SDL_PIXELFORMAT_RGBA32,
                                                     pixels, int(window.width * kWindowChannels));
        if (!surface || !SDL_SavePNG(surface, screenshot_file_.string().c_str())) {
            SDL_Log("The screenshot %s can't be written: %s", screenshot_file_.string().c_str(), SDL_GetError());
        }
        SDL_DestroySurface(surface);
    }
    drop_buffer(device_, shot);
    screenshot_done_ = true;
}

void VulkanRenderer::check_present(VkResult r)
{
    if (r == VK_ERROR_FULL_SCREEN_EXCLUSIVE_MODE_LOST_EXT) {
        exclusive_ = false;
    }
    if (r == VK_ERROR_OUT_OF_DATE_KHR || r == VK_SUBOPTIMAL_KHR || r == VK_ERROR_FULL_SCREEN_EXCLUSIVE_MODE_LOST_EXT) {
        swapchain_dirty_ = true;
    } else {
        device_.works(r, "vkQueuePresentKHR");
    }
}

void VulkanRenderer::frame_place(GameRenderer::Rect shown, float shape, VkExtent2D window, int& left, int& top,
                                 int& width, int& height)
{
    // The shown area in its shape, square pixels unless the shape is given
    const double aspect = shape > 0                          ? shape
                          : shown.width > 0 && shown.height > 0 ? double(shown.width) / shown.height
                                                                 : 4.0 / 3.0;
    const double fit = std::min(double(window.width) / aspect, double(window.height));
    // The nearest whole pixels, so the shape's rounding as a float can't cost a row or a column
    width = int(std::lround(fit * aspect));
    height = int(std::lround(fit));
    left = int(window.width - uint32_t(width)) / 2;
    top = int(window.height - uint32_t(height)) / 2;
}

bool VulkanRenderer::window_to_display(float x, float y, float& display_x, float& display_y) const
{
    const GameRenderer::Rect shown = game_.display_area();
    int left, top, width, height;
    frame_place(shown, game_.display_aspect(), window_size(), left, top, width, height);
    if (width <= 0 || height <= 0) {
        return false;
    }
    display_x = (x - float(left)) / float(width) * float(shown.width);
    display_y = (y - float(top)) / float(height) * float(shown.height);
    return x >= float(left) && x < float(left + width) && y >= float(top) && y < float(top + height);
}

void VulkanRenderer::drop_device_objects()
{
    vkDestroyPipeline(device_.device(), show_pipeline_, nullptr);
    vkDestroyQueryPool(device_.device(), window_times_, nullptr);
    vkDestroyPipelineLayout(device_.device(), show_layout_, nullptr);
    vkDestroyDescriptorPool(device_.device(), show_pool_, nullptr);
    vkDestroyDescriptorSetLayout(device_.device(), show_set_layout_, nullptr);
    vkDestroySampler(device_.device(), show_sampler_, nullptr);
    show_pipeline_ = VK_NULL_HANDLE;
    window_times_ = VK_NULL_HANDLE;
    show_layout_ = VK_NULL_HANDLE;
    show_pool_ = VK_NULL_HANDLE;
    show_set_layout_ = VK_NULL_HANDLE;
    show_sampler_ = VK_NULL_HANDLE;
    destroy_swapchain_resources();
    exclusive_ = false;
    for (Frame& f : frames_) {
        vkDestroyFence(device_.device(), f.in_flight, nullptr);
        vkDestroySemaphore(device_.device(), f.image_available, nullptr);
        f = {};
    }
    vkDestroyCommandPool(device_.device(), command_pool_, nullptr);
    command_pool_ = VK_NULL_HANDLE;
}

void VulkanRenderer::shutdown()
{
    if (device_.device() == VK_NULL_HANDLE) {
        return;
    }
    thread_.stop();
    game_.use_thread(nullptr);
    vkDeviceWaitIdle(device_.device());
    overlay_.shutdown();
    game_.shutdown();
    drop_device_objects();
    device_.shutdown();
}
