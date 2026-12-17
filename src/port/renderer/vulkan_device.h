#pragma once
// The Vulkan instance, GPU and device, shared by the window and the PS1 drawing, and made without a window for the
// tests. It also holds the calls that differ between Vulkan versions, so the drawing is written once.
#include "platform/settings.h"
#include "renderer/shaders.h"

#include <vulkan/vulkan.h>
#include <volk.h>
#include <VkBootstrap.h>
#include <vk_mem_alloc.h>

#include <atomic>
#include <cstring>
#include <mutex>
#include <span>
#include <string>
#include <vector>

struct SDL_Window;

// A barrier that takes a color image from one layout to another
inline VkImageMemoryBarrier2 layout_barrier(VkImage image, VkImageLayout from, VkImageLayout to,
                                            VkPipelineStageFlags2 src_stage, VkAccessFlags2 src_access,
                                            VkPipelineStageFlags2 dst_stage, VkAccessFlags2 dst_access)
{
    VkImageMemoryBarrier2 barrier{VK_STRUCTURE_TYPE_IMAGE_MEMORY_BARRIER_2};
    barrier.srcStageMask = src_stage;
    barrier.srcAccessMask = src_access;
    barrier.dstStageMask = dst_stage;
    barrier.dstAccessMask = dst_access;
    barrier.oldLayout = from;
    barrier.newLayout = to;
    barrier.srcQueueFamilyIndex = barrier.dstQueueFamilyIndex = VK_QUEUE_FAMILY_IGNORED;
    barrier.image = image;
    barrier.subresourceRange = {VK_IMAGE_ASPECT_COLOR_BIT, 0, 1, 0, 1};
    return barrier;
}

inline bool has_stencil(VkFormat depth_format)
{
    return depth_format == VK_FORMAT_D32_SFLOAT_S8_UINT || depth_format == VK_FORMAT_D24_UNORM_S8_UINT;
}

// The depths and any stencil of a depth image, else its colors
inline VkImageAspectFlags image_aspects(VkFormat format, bool depth)
{
    if (!depth) {
        return VK_IMAGE_ASPECT_COLOR_BIT;
    }
    return VK_IMAGE_ASPECT_DEPTH_BIT | (has_stencil(format) ? VK_IMAGE_ASPECT_STENCIL_BIT : 0);
}

// False with `error` naming the call when a Vulkan call that makes something failed
inline bool made(VkResult result, const char* call, std::string& error)
{
    if (result != VK_SUCCESS) {
        error = std::string(call) + " failed (" + std::to_string(int(result)) + ")";
    }
    return result == VK_SUCCESS;
}

// The one image a fragment shader reads from its set
constexpr VkDescriptorSetLayoutBinding kImageBinding{0, VK_DESCRIPTOR_TYPE_COMBINED_IMAGE_SAMPLER, 1,
                                                     VK_SHADER_STAGE_FRAGMENT_BIT, nullptr};

inline bool make_sampler(VkDevice device, VkFilter filter, VkSamplerAddressMode edges, VkSampler& sampler,
                         std::string& error)
{
    VkSamplerCreateInfo info{VK_STRUCTURE_TYPE_SAMPLER_CREATE_INFO};
    info.magFilter = info.minFilter = filter;
    info.addressModeU = info.addressModeV = info.addressModeW = edges;
    return made(vkCreateSampler(device, &info, nullptr, &sampler), "vkCreateSampler", error);
}

inline bool make_set_layout(VkDevice device, std::span<const VkDescriptorSetLayoutBinding> bindings,
                            VkDescriptorSetLayout& layout, std::string& error)
{
    VkDescriptorSetLayoutCreateInfo info{VK_STRUCTURE_TYPE_DESCRIPTOR_SET_LAYOUT_CREATE_INFO};
    info.bindingCount = uint32_t(bindings.size());
    info.pBindings = bindings.data();
    return made(vkCreateDescriptorSetLayout(device, &info, nullptr, &layout), "vkCreateDescriptorSetLayout", error);
}

inline bool make_descriptor_pool(VkDevice device, std::span<const VkDescriptorPoolSize> sizes, uint32_t sets,
                                 VkDescriptorPoolCreateFlags flags, VkDescriptorPool& pool, std::string& error)
{
    VkDescriptorPoolCreateInfo info{VK_STRUCTURE_TYPE_DESCRIPTOR_POOL_CREATE_INFO};
    info.flags = flags;
    info.maxSets = sets;
    info.poolSizeCount = uint32_t(sizes.size());
    info.pPoolSizes = sizes.data();
    return made(vkCreateDescriptorPool(device, &info, nullptr, &pool), "vkCreateDescriptorPool", error);
}

// One set of each layout
inline bool allocate_descriptor_sets(VkDevice device, VkDescriptorPool pool,
                                     std::span<const VkDescriptorSetLayout> layouts, VkDescriptorSet* sets,
                                     std::string& error)
{
    VkDescriptorSetAllocateInfo info{VK_STRUCTURE_TYPE_DESCRIPTOR_SET_ALLOCATE_INFO};
    info.descriptorPool = pool;
    info.descriptorSetCount = uint32_t(layouts.size());
    info.pSetLayouts = layouts.data();
    return made(vkAllocateDescriptorSets(device, &info, sets), "vkAllocateDescriptorSets", error);
}

// Gives a set's binding one image for a shader to sample
inline void write_set_image(VkDevice device, VkDescriptorSet set, uint32_t binding, const VkDescriptorImageInfo& image)
{
    VkWriteDescriptorSet write{VK_STRUCTURE_TYPE_WRITE_DESCRIPTOR_SET};
    write.dstSet = set;
    write.dstBinding = binding;
    write.descriptorCount = 1;
    write.descriptorType = VK_DESCRIPTOR_TYPE_COMBINED_IMAGE_SAMPLER;
    write.pImageInfo = &image;
    vkUpdateDescriptorSets(device, 1, &write, 0, nullptr);
}

inline bool make_pipeline_layout(VkDevice device, std::span<const VkDescriptorSetLayout> set_layouts,
                                 const VkPushConstantRange& push, VkPipelineLayout& layout, std::string& error)
{
    VkPipelineLayoutCreateInfo info{VK_STRUCTURE_TYPE_PIPELINE_LAYOUT_CREATE_INFO};
    info.setLayoutCount = uint32_t(set_layouts.size());
    info.pSetLayouts = set_layouts.data();
    info.pushConstantRangeCount = 1;
    info.pPushConstantRanges = &push;
    return made(vkCreatePipelineLayout(device, &info, nullptr, &layout), "vkCreatePipelineLayout", error);
}

// A pool whose command buffers are each reset and recorded again
inline bool make_command_pool(VkDevice device, uint32_t queue_family, VkCommandPool& pool, std::string& error)
{
    VkCommandPoolCreateInfo info{VK_STRUCTURE_TYPE_COMMAND_POOL_CREATE_INFO};
    info.flags = VK_COMMAND_POOL_CREATE_RESET_COMMAND_BUFFER_BIT;
    info.queueFamilyIndex = queue_family;
    return made(vkCreateCommandPool(device, &info, nullptr, &pool), "vkCreateCommandPool", error);
}

inline bool make_command_buffer(VkDevice device, VkCommandPool pool, VkCommandBuffer& commands, std::string& error)
{
    VkCommandBufferAllocateInfo info{VK_STRUCTURE_TYPE_COMMAND_BUFFER_ALLOCATE_INFO};
    info.commandPool = pool;
    info.level = VK_COMMAND_BUFFER_LEVEL_PRIMARY;
    info.commandBufferCount = 1;
    return made(vkAllocateCommandBuffers(device, &info, &commands), "vkAllocateCommandBuffers", error);
}

// Starts a command buffer's recording over, to be sent once
inline void begin_recording(VkCommandBuffer commands)
{
    vkResetCommandBuffer(commands, 0);
    VkCommandBufferBeginInfo info{VK_STRUCTURE_TYPE_COMMAND_BUFFER_BEGIN_INFO};
    info.flags = VK_COMMAND_BUFFER_USAGE_ONE_TIME_SUBMIT_BIT;
    vkBeginCommandBuffer(commands, &info);
}

inline bool make_fence(VkDevice device, VkFenceCreateFlags flags, VkFence& fence, std::string& error)
{
    VkFenceCreateInfo info{VK_STRUCTURE_TYPE_FENCE_CREATE_INFO};
    info.flags = flags;
    return made(vkCreateFence(device, &info, nullptr, &fence), "vkCreateFence", error);
}

inline bool make_semaphore(VkDevice device, VkSemaphore& semaphore, std::string& error)
{
    const VkSemaphoreCreateInfo info{VK_STRUCTURE_TYPE_SEMAPHORE_CREATE_INFO};
    return made(vkCreateSemaphore(device, &info, nullptr, &semaphore), "vkCreateSemaphore", error);
}

inline bool make_timestamp_pool(VkDevice device, uint32_t count, VkQueryPool& pool, std::string& error)
{
    VkQueryPoolCreateInfo info{VK_STRUCTURE_TYPE_QUERY_POOL_CREATE_INFO};
    info.queryType = VK_QUERY_TYPE_TIMESTAMP;
    info.queryCount = count;
    return made(vkCreateQueryPool(device, &info, nullptr, &pool), "vkCreateQueryPool", error);
}

// The viewport and the scissor over the whole of an image this size
inline void set_whole_viewport(VkCommandBuffer commands, VkExtent2D size)
{
    const VkViewport viewport{0, 0, float(size.width), float(size.height), 0, 1};
    const VkRect2D scissor{{0, 0}, size};
    vkCmdSetViewport(commands, 0, 1, &viewport);
    vkCmdSetScissor(commands, 0, 1, &scissor);
}

// The formats of the images a pipeline's drawing pass draws into
struct PassFormats {
    uint32_t color_count = 1;
    VkFormat colors[2] = {};
    VkFormat depth = VK_FORMAT_UNDEFINED;
    bool stencil = false;  // the depth format has one
};

// An image a drawing pass draws into, with its size and usage, which Vulkan 1.2 makes a framebuffer for
struct PassImage {
    VkImageView view = VK_NULL_HANDLE;
    VkFormat format = VK_FORMAT_UNDEFINED;
    uint32_t width = 0, height = 0;
    VkImageUsageFlags usage = 0;
    VkImageLayout layout = VK_IMAGE_LAYOUT_GENERAL;
    VkAttachmentLoadOp load = VK_ATTACHMENT_LOAD_OP_LOAD;
    VkAttachmentStoreOp store = VK_ATTACHMENT_STORE_OP_STORE;
    VkClearValue clear{};
};

// A drawing pass over an area of its images. A stencil is loaded as the depths are and always stored.
struct DrawingPass {
    VkRect2D area{};
    uint32_t color_count = 1;
    PassImage colors[2];
    bool has_depth = false;
    PassImage depth;
};

class VulkanDevice {
public:
    VulkanDevice() = default;
    VulkanDevice(const VulkanDevice&) = delete;
    VulkanDevice& operator=(const VulkanDevice&) = delete;
    ~VulkanDevice() { shutdown(); }

    // With a window the device can present to it, and without one it only draws off screen. When the wanted Vulkan
    // version can't be made, the next older one is tried.
    bool init(SDL_Window* window, Renderer wanted, std::string& error);
    void shutdown();
    Renderer renderer() const { return renderer_; }
    // The newest Vulkan version the graphics card's driver has
    Renderer newest_renderer() const { return newest_; }
    static shaders::Target shader_target(Renderer renderer)
    {
        return renderer == Renderer::kVulkan12 ? shaders::Target::kSpirv15 : shaders::Target::kSpirv16;
    }

    // Barriers are written in Vulkan 1.3's form and turned into the older one for Vulkan 1.2
    void barrier(VkCommandBuffer commands, const VkMemoryBarrier2& barrier) const;
    void barrier(VkCommandBuffer commands, const VkImageMemoryBarrier2& barrier) const;
    void write_timestamp(VkCommandBuffer commands, VkQueryPool pool, uint32_t query) const;
    // False for an error from a call that sends work, waits for it or shows it. The device then counts as lost
    // until it is made again, and nothing more is sent to it or waited for.
    bool works(VkResult result, const char* call) const;
    bool lost() const { return lost_.load(std::memory_order_acquire); }
    // Returns once the card has done what the fence was sent with; false when the device is lost
    bool wait_for(VkFence fence) const;
    // Sends command buffers to the card in their order. They start once `wait` is signaled, at the stage that writes
    // colors, and `signal` is signaled when they are done.
    template <size_t Count>
    void submit(const VkCommandBuffer (&commands)[Count], VkFence fence, VkSemaphore wait = VK_NULL_HANDLE,
                VkSemaphore signal = VK_NULL_HANDLE) const
    {
        if (lost()) {
            return;
        }
        if (older_calls_) {
            submit_older(commands, uint32_t(Count), fence, wait, signal);
            return;
        }
        VkCommandBufferSubmitInfo each[Count]{};
        for (size_t i = 0; i < Count; ++i) {
            each[i].sType = VK_STRUCTURE_TYPE_COMMAND_BUFFER_SUBMIT_INFO;
            each[i].commandBuffer = commands[i];
        }
        VkSemaphoreSubmitInfo waited{VK_STRUCTURE_TYPE_SEMAPHORE_SUBMIT_INFO};
        waited.semaphore = wait;
        waited.stageMask = VK_PIPELINE_STAGE_2_COLOR_ATTACHMENT_OUTPUT_BIT;
        VkSemaphoreSubmitInfo signaled{VK_STRUCTURE_TYPE_SEMAPHORE_SUBMIT_INFO};
        signaled.semaphore = signal;
        signaled.stageMask = VK_PIPELINE_STAGE_2_ALL_COMMANDS_BIT;
        VkSubmitInfo2 info{VK_STRUCTURE_TYPE_SUBMIT_INFO_2};
        info.waitSemaphoreInfoCount = wait ? 1 : 0;
        info.pWaitSemaphoreInfos = &waited;
        info.commandBufferInfoCount = uint32_t(Count);
        info.pCommandBufferInfos = each;
        info.signalSemaphoreInfoCount = signal ? 1 : 0;
        info.pSignalSemaphoreInfos = &signaled;
        works(vkQueueSubmit2(queue_, 1, &info, fence), "vkQueueSubmit2");
    }
    // Begins a drawing pass, dynamic rendering from Vulkan 1.3 on and a render pass object before
    void begin_pass(VkCommandBuffer commands, const DrawingPass& pass);
    void end_pass(VkCommandBuffer commands) const;
    // Tells a pipeline which pass it draws in; `formats` and `rendering` must stay as they are until it is made
    void set_pipeline_pass(VkGraphicsPipelineCreateInfo& info, const PassFormats& formats,
                           VkPipelineRenderingCreateInfo& rendering);
    // Lets go of the framebuffers, once the card has finished everything drawn into them
    void drop_framebuffers();

    VkInstance instance() const { return instance_.instance; }
    VkPhysicalDevice physical_device() const { return device_.physical_device.physical_device; }
    VkDevice device() const { return device_.device; }
    const vkb::Device& vkb_device() const { return device_; }
    VkQueue queue() const { return queue_; }
    uint32_t queue_family() const { return queue_family_; }
    VmaAllocator allocator() const { return allocator_; }
    // The pipelines' compiled code, shared by every pipeline and, with a window, kept in pipeline_cache.bin between
    // runs
    VkPipelineCache pipeline_cache() const { return pipeline_cache_; }
    // Deletes pipeline_cache.bin, and this device's pipelines aren't saved into it when it shuts down
    void forget_pipeline_cache();
    VkSurfaceKHR surface() const { return surface_; }
    const std::string& gpu_name() const { return gpu_name_; }
    // Whether a swapchain can tell the driver how its window may go fullscreen (VK_EXT_full_screen_exclusive). Only
    // Windows has the extension; on Linux and macOS the window is fullscreen as SDL makes it.
    bool full_screen_exclusive() const { return full_screen_exclusive_; }
    bool gpu_luid(uint8_t luid[VK_LUID_SIZE]) const
    {
        std::memcpy(luid, gpu_luid_, VK_LUID_SIZE);
        return gpu_luid_valid_;
    }

private:
    bool make(SDL_Window* window, Renderer version, std::string& error);
    void load_pipeline_cache();
    void save_pipeline_cache() const;
    void submit_older(const VkCommandBuffer* commands, uint32_t count, VkFence fence, VkSemaphore wait,
                      VkSemaphore signal) const;
    // What a render pass object is made for, its color images first and then its depths
    struct PassShape {
        uint32_t color_count = 0;
        bool has_depth = false;
        struct Image {
            VkFormat format = VK_FORMAT_UNDEFINED;
            VkImageLayout layout = VK_IMAGE_LAYOUT_GENERAL;
            VkAttachmentLoadOp load = VK_ATTACHMENT_LOAD_OP_LOAD;
            bool operator==(const Image&) const = default;
        } images[3];
        bool operator==(const PassShape&) const = default;
    };
    VkRenderPass render_pass(const PassShape& shape);
    struct MadePass {
        PassShape shape;
        VkRenderPass pass = VK_NULL_HANDLE;
    };
    // A framebuffer holds no images, only the sizes and usages of those its pass is begun with
    struct MadeFramebuffer {
        VkRenderPass pass = VK_NULL_HANDLE;
        uint32_t sizes[3][2] = {};
        VkImageUsageFlags usages[3] = {};
        VkFramebuffer framebuffer = VK_NULL_HANDLE;
    };

    vkb::Instance instance_;
    vkb::Device device_;
    VkSurfaceKHR surface_ = VK_NULL_HANDLE;
    Renderer renderer_ = Renderer::kVulkan14, newest_ = Renderer::kVulkan14;
    bool older_calls_ = false;  // Vulkan 1.2's render pass objects, barriers and submits
    // Pipelines are made on the game's thread while the drawing thread begins passes
    std::mutex passes_mutex_;
    std::vector<MadePass> passes_;
    std::vector<MadeFramebuffer> framebuffers_;
    VkQueue queue_ = VK_NULL_HANDLE;
    uint32_t queue_family_ = 0;
    VmaAllocator allocator_ = VK_NULL_HANDLE;
    VkPipelineCache pipeline_cache_ = VK_NULL_HANDLE;
    bool keeps_pipeline_cache_ = false;
    uint64_t saved_pipeline_hash_ = 0;  // of the cache as the file had it, so an unchanged cache isn't written again
    std::string gpu_name_;
    uint8_t gpu_luid_[VK_LUID_SIZE] = {};
    bool gpu_luid_valid_ = false;
    bool full_screen_exclusive_ = false;
    mutable std::atomic<bool> lost_{false};
};

struct Image {
    VkImage image = VK_NULL_HANDLE;
    VmaAllocation allocation = VK_NULL_HANDLE;
    VkImageView view = VK_NULL_HANDLE;
    VkImageView depths = VK_NULL_HANDLE;  // a depth image's depths alone, for shaders to read
    uint32_t width = 0, height = 0;
    VkFormat format = VK_FORMAT_UNDEFINED;
    VkImageUsageFlags usage = 0;
};

bool make_image(const VulkanDevice& device, Image& image, uint32_t width, uint32_t height, VkImageUsageFlags usage,
                std::string& error, VkFormat format = VK_FORMAT_R8G8B8A8_UNORM, uint32_t layers = 1);
void drop_image(const VulkanDevice& device, Image& image);

struct MappedBuffer {
    VkBuffer buffer = VK_NULL_HANDLE;
    VmaAllocation allocation = VK_NULL_HANDLE;
    uint8_t* mapped = nullptr;
    size_t size = 0;
};

// `written_in_order` is for a buffer only written front to back and never read, so it can live where the card
// reads fastest
bool make_buffer(const VulkanDevice& device, MappedBuffer& buffer, size_t size, VkBufferUsageFlags usage,
                 std::string& error, bool written_in_order = false);
void drop_buffer(const VulkanDevice& device, MappedBuffer& buffer);
