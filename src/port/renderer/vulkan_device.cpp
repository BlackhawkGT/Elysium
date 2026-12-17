#include "renderer/vulkan_device.h"

#include "platform/cache_folder.h"
#include "platform/file_writing.h"
#include "platform/sha256.h"

#include <SDL3/SDL.h>
#include <SDL3/SDL_vulkan.h>

#include <algorithm>
#include <cstring>
#include <filesystem>
#include <fstream>
#include <string_view>
#include <vector>

#ifdef _WIN32
#define WIN32_LEAN_AND_MEAN
#define NOMINMAX
#include <windows.h>
#include <vulkan/vulkan_win32.h>
#endif

namespace {

// What vk-bootstrap says a card lacks, as "AMD Radeon(TM) 535: VK_EXT_extended_dynamic_state not supported"
std::string card_lacks(std::string reason)
{
    auto replace = [&reason](std::string_view from, std::string_view to) {
        const size_t at = reason.find(from);
        if (at != std::string::npos) {
            reason.replace(at, from.size(), to);
        }
        return at != std::string::npos;
    };
    replace("Physical Device ", "");
    replace(" not selected due to: ", ": ");
    replace("Device extension ", "");
    if (replace("Missing feature ", "")) {
        reason += " not supported";
    }
    return reason;
}

}  // namespace

bool VulkanDevice::init(SDL_Window* window, Renderer wanted, std::string& error)
{
    // The instance comes from the same Vulkan library as the window's surface
    const auto window_library =
        window ? reinterpret_cast<PFN_vkGetInstanceProcAddr>(SDL_Vulkan_GetVkGetInstanceProcAddr()) : nullptr;
    if (window_library) {
        volkInitializeCustom(window_library);
    } else if (volkInitialize() != VK_SUCCESS) {
        error = "No Vulkan library found (vulkan-1.dll, libvulkan.so.1 or libMoltenVK.dylib)";
        return false;
    }
    lost_ = false;
    bool stepped_down = false;
    for (Renderer version = wanted; !make(window, version, error); version = Renderer(int(version) - 1)) {
        shutdown();
        if (version == Renderer::kVulkan12) {
            return false;
        }
        SDL_Log("%s could not start, so the next older version is tried: %s", renderer_name(version), error.c_str());
        stepped_down = true;
    }
    // A version that could not be made counts as one the driver lacks
    if (stepped_down) {
        newest_ = renderer_;
    }
    shaders::use_target(shader_target(renderer_));
    return true;
}

bool VulkanDevice::make(SDL_Window* window, Renderer version, std::string& error)
{
    const uint32_t minor = version == Renderer::kVulkan14 ? 4 : version == Renderer::kVulkan13 ? 3 : 2;
    // The instance takes the extensions SDL needs for the window, plus validation when the Vulkan SDK is installed
    vkb::InstanceBuilder instance_builder(vkGetInstanceProcAddr);
    // The system's Vulkan library needs only 1.1 to start a newer version the card has
    instance_builder.set_app_name("Elysium").set_minimum_instance_version(1, 1, 0).require_api_version(1, minor, 0);
    if (window) {
        Uint32 count = 0;
        const char* const* extensions = SDL_Vulkan_GetInstanceExtensions(&count);
        for (Uint32 i = 0; i < count; ++i) {
            instance_builder.enable_extension(extensions[i]);
        }
    } else {
        instance_builder.set_headless(true);
    }
    auto system = vkb::SystemInfo::get_system_info(vkGetInstanceProcAddr);
#ifdef _WIN32
    // Needed to tell the driver how the window may go fullscreen (VK_EXT_full_screen_exclusive), which Linux and macOS
    // don't have
    const bool surface_capabilities2 =
        window && system && system->is_extension_available(VK_KHR_GET_SURFACE_CAPABILITIES_2_EXTENSION_NAME);
    if (surface_capabilities2) {
        instance_builder.enable_extension(VK_KHR_GET_SURFACE_CAPABILITIES_2_EXTENSION_NAME);
    }
#endif
#ifndef NDEBUG
    // The validation layers take several times the renderer's own time, so only when ELYSIUM_VULKAN_VALIDATION is set
    const char* validation = SDL_getenv("ELYSIUM_VULKAN_VALIDATION");
    if (validation && *validation && *validation != '0' && system && system->validation_layers_available) {
        instance_builder.enable_validation_layers();
        if (system->debug_utils_available) {
            instance_builder.use_default_debug_messenger();
        }
    }
#endif
    auto instance = instance_builder.build();
    if (!instance) {
        error = "Vulkan instance: " + instance.error().message();
        return false;
    }
    instance_ = instance.value();
    volkLoadInstance(instance_.instance);

    if (window && !SDL_Vulkan_CreateSurface(window, instance_.instance, nullptr, &surface_)) {
        error = std::string("SDL_Vulkan_CreateSurface: ") + SDL_GetError();
        return false;
    }

    // From Vulkan 1.3 on, dynamic rendering (no render pass objects) and synchronization2
    VkPhysicalDeviceVulkan13Features features13{VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_VULKAN_1_3_FEATURES};
    features13.dynamicRendering = VK_TRUE;
    features13.synchronization2 = VK_TRUE;
    features13.shaderDemoteToHelperInvocation = VK_TRUE;  // shaders that discard pixels use it
    // Vulkan 1.2 draws with render pass objects whose framebuffers hold no images, and sets the depth and stencil
    // tests for each batch through VK_EXT_extended_dynamic_state, which Vulkan 1.3 has built in
    VkPhysicalDeviceVulkan12Features features12{VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_VULKAN_1_2_FEATURES};
    features12.imagelessFramebuffer = VK_TRUE;
    VkPhysicalDeviceExtendedDynamicStateFeaturesEXT dynamic_state{
        VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_EXTENDED_DYNAMIC_STATE_FEATURES_EXT};
    dynamic_state.extendedDynamicState = VK_TRUE;
    // Blending is set for each frame drawn into, since the 3D's places are drawn beside its colors and never blended
    VkPhysicalDeviceFeatures features{};
    features.independentBlend = VK_TRUE;
    vkb::PhysicalDeviceSelector selector(instance_);
    selector.set_minimum_version(1, minor).set_required_features(features);
    if (minor >= 3) {
        selector.set_required_features_13(features13);
    } else {
        selector.set_required_features_12(features12)
            .add_required_extension(VK_EXT_EXTENDED_DYNAMIC_STATE_EXTENSION_NAME)
            .add_required_extension_features(dynamic_state);
    }
    if (surface_) {
        selector.set_surface(surface_);
    }
    auto physical = selector.select();
    if (!physical) {
        error = std::string("No suitable GPU for ") + renderer_name(version) + ": " + physical.error().message();
        for (const std::string& reason : physical.detailed_failure_reasons()) {
            error += "\n" + card_lacks(reason);
        }
        return false;
    }
    const uint32_t newest = physical.value().properties.apiVersion;
    newest_ = VK_API_VERSION_MINOR(newest) >= 4   ? Renderer::kVulkan14
              : VK_API_VERSION_MINOR(newest) == 3 ? Renderer::kVulkan13
                                                  : Renderer::kVulkan12;
#ifdef _WIN32
    full_screen_exclusive_ = surface_capabilities2 &&
                             physical.value().enable_extension_if_present(VK_EXT_FULL_SCREEN_EXCLUSIVE_EXTENSION_NAME);
#endif
    gpu_name_ = physical.value().name;
    VkPhysicalDeviceIDProperties ids{VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_ID_PROPERTIES};
    VkPhysicalDeviceProperties2 properties{VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_PROPERTIES_2, &ids};
    vkGetPhysicalDeviceProperties2(physical.value().physical_device, &properties);
    std::memcpy(gpu_luid_, ids.deviceLUID, VK_LUID_SIZE);
    gpu_luid_valid_ = ids.deviceLUIDValid == VK_TRUE;
    auto device = vkb::DeviceBuilder(physical.value()).build();
    if (!device) {
        error = "Vulkan device: " + device.error().message();
        return false;
    }
    device_ = device.value();
    volkLoadDevice(device_.device);
    renderer_ = version;
    older_calls_ = minor < 3;
    if (older_calls_) {
        // The extension's calls under the names Vulkan 1.3 gives them, as the drawing calls them
        vkCmdSetDepthTestEnable = vkCmdSetDepthTestEnableEXT;
        vkCmdSetDepthWriteEnable = vkCmdSetDepthWriteEnableEXT;
        vkCmdSetDepthCompareOp = vkCmdSetDepthCompareOpEXT;
        vkCmdSetStencilTestEnable = vkCmdSetStencilTestEnableEXT;
        vkCmdSetStencilOp = vkCmdSetStencilOpEXT;
    }
    queue_ = device_.get_queue(vkb::QueueType::graphics).value();
    queue_family_ = device_.get_queue_index(vkb::QueueType::graphics).value();

    VmaVulkanFunctions functions{};
    functions.vkGetInstanceProcAddr = vkGetInstanceProcAddr;
    functions.vkGetDeviceProcAddr = vkGetDeviceProcAddr;
    VmaAllocatorCreateInfo allocator_info{};
    allocator_info.physicalDevice = physical.value().physical_device;
    allocator_info.device = device_.device;
    allocator_info.instance = instance_.instance;
    allocator_info.vulkanApiVersion = VK_MAKE_API_VERSION(0, 1, minor, 0);
    allocator_info.pVulkanFunctions = &functions;
    if (vmaCreateAllocator(&allocator_info, &allocator_) != VK_SUCCESS) {
        error = "vmaCreateAllocator failed";
        return false;
    }
    keeps_pipeline_cache_ = window != nullptr;
    load_pipeline_cache();
    return true;
}

void VulkanDevice::shutdown()
{
    drop_framebuffers();
    for (const MadePass& made : passes_) {
        vkDestroyRenderPass(device_.device, made.pass, nullptr);
    }
    passes_.clear();
    if (pipeline_cache_) {
        save_pipeline_cache();
        vkDestroyPipelineCache(device_.device, pipeline_cache_, nullptr);
        pipeline_cache_ = VK_NULL_HANDLE;
    }
    if (allocator_) {
        vmaDestroyAllocator(allocator_);
        allocator_ = VK_NULL_HANDLE;
    }
    if (device_.device) {
        vkb::destroy_device(device_);
        device_ = {};
    }
    if (surface_) {
        vkb::destroy_surface(instance_, surface_);
        surface_ = VK_NULL_HANDLE;
    }
    if (instance_.instance) {
        vkb::destroy_instance(instance_);
        instance_ = {};
    }
}

namespace {

// A stage or an access of Vulkan 1.3's barriers in the older form. Those the renderer uses keep their bits, except
// that a sampled read is a shader read there and no stage at all is the pipeline's start or end.
VkPipelineStageFlags older_stages(VkPipelineStageFlags2 stages, VkPipelineStageFlags none)
{
    return stages ? VkPipelineStageFlags(stages) : none;
}

VkAccessFlags older_access(VkAccessFlags2 access)
{
    return VkAccessFlags(access & ~VK_ACCESS_2_SHADER_SAMPLED_READ_BIT) |
           ((access & VK_ACCESS_2_SHADER_SAMPLED_READ_BIT) ? VK_ACCESS_SHADER_READ_BIT : 0);
}

}  // namespace

void VulkanDevice::barrier(VkCommandBuffer commands, const VkMemoryBarrier2& barrier) const
{
    if (older_calls_) {
        VkMemoryBarrier older{VK_STRUCTURE_TYPE_MEMORY_BARRIER};
        older.srcAccessMask = older_access(barrier.srcAccessMask);
        older.dstAccessMask = older_access(barrier.dstAccessMask);
        vkCmdPipelineBarrier(commands, older_stages(barrier.srcStageMask, VK_PIPELINE_STAGE_TOP_OF_PIPE_BIT),
                             older_stages(barrier.dstStageMask, VK_PIPELINE_STAGE_BOTTOM_OF_PIPE_BIT), 0, 1, &older, 0,
                             nullptr, 0, nullptr);
        return;
    }
    VkDependencyInfo dependency{VK_STRUCTURE_TYPE_DEPENDENCY_INFO};
    dependency.memoryBarrierCount = 1;
    dependency.pMemoryBarriers = &barrier;
    vkCmdPipelineBarrier2(commands, &dependency);
}

void VulkanDevice::barrier(VkCommandBuffer commands, const VkImageMemoryBarrier2& barrier) const
{
    if (older_calls_) {
        VkImageMemoryBarrier older{VK_STRUCTURE_TYPE_IMAGE_MEMORY_BARRIER};
        older.srcAccessMask = older_access(barrier.srcAccessMask);
        older.dstAccessMask = older_access(barrier.dstAccessMask);
        older.oldLayout = barrier.oldLayout;
        older.newLayout = barrier.newLayout;
        older.srcQueueFamilyIndex = barrier.srcQueueFamilyIndex;
        older.dstQueueFamilyIndex = barrier.dstQueueFamilyIndex;
        older.image = barrier.image;
        older.subresourceRange = barrier.subresourceRange;
        vkCmdPipelineBarrier(commands, older_stages(barrier.srcStageMask, VK_PIPELINE_STAGE_TOP_OF_PIPE_BIT),
                             older_stages(barrier.dstStageMask, VK_PIPELINE_STAGE_BOTTOM_OF_PIPE_BIT), 0, 0, nullptr, 0,
                             nullptr, 1, &older);
        return;
    }
    VkDependencyInfo dependency{VK_STRUCTURE_TYPE_DEPENDENCY_INFO};
    dependency.imageMemoryBarrierCount = 1;
    dependency.pImageMemoryBarriers = &barrier;
    vkCmdPipelineBarrier2(commands, &dependency);
}

void VulkanDevice::write_timestamp(VkCommandBuffer commands, VkQueryPool pool, uint32_t query) const
{
    if (older_calls_) {
        vkCmdWriteTimestamp(commands, VK_PIPELINE_STAGE_ALL_COMMANDS_BIT, pool, query);
    } else {
        vkCmdWriteTimestamp2(commands, VK_PIPELINE_STAGE_2_ALL_COMMANDS_BIT, pool, query);
    }
}

void VulkanDevice::submit_older(const VkCommandBuffer* commands, uint32_t count, VkFence fence, VkSemaphore wait,
                                VkSemaphore signal) const
{
    const VkPipelineStageFlags wait_stage = VK_PIPELINE_STAGE_COLOR_ATTACHMENT_OUTPUT_BIT;
    VkSubmitInfo info{VK_STRUCTURE_TYPE_SUBMIT_INFO};
    info.waitSemaphoreCount = wait ? 1 : 0;
    info.pWaitSemaphores = &wait;
    info.pWaitDstStageMask = &wait_stage;
    info.commandBufferCount = count;
    info.pCommandBuffers = commands;
    info.signalSemaphoreCount = signal ? 1 : 0;
    info.pSignalSemaphores = &signal;
    works(vkQueueSubmit(queue_, 1, &info, fence), "vkQueueSubmit");
}

bool VulkanDevice::works(VkResult result, const char* call) const
{
    if (result >= VK_SUCCESS) {
        return true;
    }
    if (!lost_.exchange(true)) {
        SDL_Log("The graphics device is lost: %s gave error %d", call, int(result));
    }
    return false;
}

bool VulkanDevice::wait_for(VkFence fence) const
{
    return !lost() && works(vkWaitForFences(device_.device, 1, &fence, VK_TRUE, UINT64_MAX), "vkWaitForFences");
}

VkRenderPass VulkanDevice::render_pass(const PassShape& shape)
{
    for (const MadePass& made : passes_) {
        if (made.shape == shape) {
            return made.pass;
        }
    }
    const uint32_t count = shape.color_count + (shape.has_depth ? 1 : 0);
    VkAttachmentDescription images[3]{};
    VkAttachmentReference references[3]{};
    for (uint32_t i = 0; i < count; ++i) {
        const PassShape::Image& image = shape.images[i];
        images[i].format = image.format;
        images[i].samples = VK_SAMPLE_COUNT_1_BIT;
        images[i].loadOp = images[i].stencilLoadOp = image.load;
        images[i].storeOp = images[i].stencilStoreOp = VK_ATTACHMENT_STORE_OP_STORE;
        images[i].initialLayout = images[i].finalLayout = image.layout;
        references[i] = {i, image.layout};
    }
    VkSubpassDescription subpass{};
    subpass.pipelineBindPoint = VK_PIPELINE_BIND_POINT_GRAPHICS;
    subpass.colorAttachmentCount = shape.color_count;
    subpass.pColorAttachments = references;
    subpass.pDepthStencilAttachment = shape.has_depth ? &references[shape.color_count] : nullptr;
    VkRenderPassCreateInfo info{VK_STRUCTURE_TYPE_RENDER_PASS_CREATE_INFO};
    info.attachmentCount = count;
    info.pAttachments = images;
    info.subpassCount = 1;
    info.pSubpasses = &subpass;
    MadePass made{shape};
    works(vkCreateRenderPass(device_.device, &info, nullptr, &made.pass), "vkCreateRenderPass");
    passes_.push_back(made);
    return made.pass;
}

void VulkanDevice::begin_pass(VkCommandBuffer commands, const DrawingPass& pass)
{
    const uint32_t count = pass.color_count + (pass.has_depth ? 1 : 0);
    const PassImage* images[3] = {&pass.colors[0], &pass.colors[1], &pass.depth};
    images[pass.color_count] = &pass.depth;
    if (!older_calls_) {
        VkRenderingAttachmentInfo attached[4]{};
        for (uint32_t i = 0; i < count; ++i) {
            attached[i].sType = VK_STRUCTURE_TYPE_RENDERING_ATTACHMENT_INFO;
            attached[i].imageView = images[i]->view;
            attached[i].imageLayout = images[i]->layout;
            attached[i].loadOp = images[i]->load;
            attached[i].storeOp = images[i]->store;
            attached[i].clearValue = images[i]->clear;
        }
        // Depths that are only read aren't stored again, while the stencil's marks still are
        VkRenderingAttachmentInfo& stencil = attached[3];
        stencil = attached[pass.color_count];
        stencil.storeOp = VK_ATTACHMENT_STORE_OP_STORE;
        const bool stencil_too = pass.has_depth && has_stencil(pass.depth.format);
        VkRenderingInfo rendering{VK_STRUCTURE_TYPE_RENDERING_INFO};
        rendering.renderArea = pass.area;
        rendering.layerCount = 1;
        rendering.colorAttachmentCount = pass.color_count;
        rendering.pColorAttachments = attached;
        rendering.pDepthAttachment = pass.has_depth ? &attached[pass.color_count] : nullptr;
        rendering.pStencilAttachment = stencil_too ? &stencil : nullptr;
        vkCmdBeginRendering(commands, &rendering);
        return;
    }
    PassShape shape{pass.color_count, pass.has_depth};
    MadeFramebuffer wanted;
    VkImageView views[3];
    VkClearValue clears[3];
    uint32_t width = UINT32_MAX, height = UINT32_MAX;
    for (uint32_t i = 0; i < count; ++i) {
        shape.images[i] = {images[i]->format, images[i]->layout, images[i]->load};
        wanted.sizes[i][0] = images[i]->width;
        wanted.sizes[i][1] = images[i]->height;
        wanted.usages[i] = images[i]->usage;
        views[i] = images[i]->view;
        clears[i] = images[i]->clear;
        width = std::min(width, images[i]->width);
        height = std::min(height, images[i]->height);
    }
    VkRenderPassBeginInfo begin{VK_STRUCTURE_TYPE_RENDER_PASS_BEGIN_INFO};
    {
        const std::lock_guard lock(passes_mutex_);
        wanted.pass = begin.renderPass = render_pass(shape);
        for (const MadeFramebuffer& made : framebuffers_) {
            if (made.pass == wanted.pass && !std::memcmp(made.sizes, wanted.sizes, sizeof(wanted.sizes)) &&
                !std::memcmp(made.usages, wanted.usages, sizeof(wanted.usages))) {
                begin.framebuffer = made.framebuffer;
            }
        }
        if (!begin.framebuffer) {
            VkFramebufferAttachmentImageInfo each[3]{};
            for (uint32_t i = 0; i < count; ++i) {
                each[i].sType = VK_STRUCTURE_TYPE_FRAMEBUFFER_ATTACHMENT_IMAGE_INFO;
                each[i].usage = images[i]->usage;
                each[i].width = images[i]->width;
                each[i].height = images[i]->height;
                each[i].layerCount = 1;
                each[i].viewFormatCount = 1;
                each[i].pViewFormats = &images[i]->format;
            }
            VkFramebufferAttachmentsCreateInfo attached{VK_STRUCTURE_TYPE_FRAMEBUFFER_ATTACHMENTS_CREATE_INFO};
            attached.attachmentImageInfoCount = count;
            attached.pAttachmentImageInfos = each;
            VkFramebufferCreateInfo info{VK_STRUCTURE_TYPE_FRAMEBUFFER_CREATE_INFO, &attached};
            info.flags = VK_FRAMEBUFFER_CREATE_IMAGELESS_BIT;
            info.renderPass = wanted.pass;
            info.attachmentCount = count;
            info.width = width;
            info.height = height;
            info.layers = 1;
            works(vkCreateFramebuffer(device_.device, &info, nullptr, &wanted.framebuffer), "vkCreateFramebuffer");
            framebuffers_.push_back(wanted);
            begin.framebuffer = wanted.framebuffer;
        }
    }
    VkRenderPassAttachmentBeginInfo attached{VK_STRUCTURE_TYPE_RENDER_PASS_ATTACHMENT_BEGIN_INFO};
    attached.attachmentCount = count;
    attached.pAttachments = views;
    begin.pNext = &attached;
    begin.renderArea = pass.area;
    begin.clearValueCount = count;
    begin.pClearValues = clears;
    vkCmdBeginRenderPass(commands, &begin, VK_SUBPASS_CONTENTS_INLINE);
}

void VulkanDevice::end_pass(VkCommandBuffer commands) const
{
    if (older_calls_) {
        vkCmdEndRenderPass(commands);
    } else {
        vkCmdEndRendering(commands);
    }
}

void VulkanDevice::set_pipeline_pass(VkGraphicsPipelineCreateInfo& info, const PassFormats& formats,
                                     VkPipelineRenderingCreateInfo& rendering)
{
    if (older_calls_) {
        PassShape shape{formats.color_count, formats.depth != VK_FORMAT_UNDEFINED};
        for (uint32_t i = 0; i < formats.color_count; ++i) {
            shape.images[i].format = formats.colors[i];
        }
        shape.images[formats.color_count].format = formats.depth;
        const std::lock_guard lock(passes_mutex_);
        info.pNext = nullptr;
        info.renderPass = render_pass(shape);
        return;
    }
    rendering = {VK_STRUCTURE_TYPE_PIPELINE_RENDERING_CREATE_INFO};
    rendering.colorAttachmentCount = formats.color_count;
    rendering.pColorAttachmentFormats = formats.colors;
    rendering.depthAttachmentFormat = formats.depth;
    rendering.stencilAttachmentFormat = formats.stencil ? formats.depth : VK_FORMAT_UNDEFINED;
    info.pNext = &rendering;
}

void VulkanDevice::drop_framebuffers()
{
    const std::lock_guard lock(passes_mutex_);
    for (const MadeFramebuffer& made : framebuffers_) {
        vkDestroyFramebuffer(device_.device, made.framebuffer, nullptr);
    }
    framebuffers_.clear();
}

namespace {

// Written before the driver's own data, which drivers don't always check, so a cache from another card, driver or
// program is left unused
struct PipelineCacheHeader {
    uint32_t magic;
    uint32_t data_size;
    uint64_t data_hash;
    uint32_t vendor_id;
    uint32_t device_id;
    uint32_t driver_version;
    uint32_t pointer_size;  // a 32-bit and a 64-bit driver can give the same cache ID
    uint8_t cache_uuid[VK_UUID_SIZE];
};

constexpr uint32_t kPipelineCacheMagic = 0x504C4D4D;  // "MMLP"

PipelineCacheHeader header_for(VkPhysicalDevice physical)
{
    VkPhysicalDeviceProperties properties{};
    vkGetPhysicalDeviceProperties(physical, &properties);
    PipelineCacheHeader header{};
    header.magic = kPipelineCacheMagic;
    header.vendor_id = properties.vendorID;
    header.device_id = properties.deviceID;
    header.driver_version = properties.driverVersion;
    header.pointer_size = uint32_t(sizeof(void*));
    std::memcpy(header.cache_uuid, properties.pipelineCacheUUID, VK_UUID_SIZE);
    return header;
}

bool same_device(const PipelineCacheHeader& a, const PipelineCacheHeader& b)
{
    return a.magic == b.magic && a.vendor_id == b.vendor_id && a.device_id == b.device_id &&
           a.driver_version == b.driver_version && a.pointer_size == b.pointer_size &&
           std::memcmp(a.cache_uuid, b.cache_uuid, VK_UUID_SIZE) == 0;
}

std::filesystem::path pipeline_cache_file()
{
    return shader_cache_folder() / "pipeline_cache.bin";
}

}  // namespace

void VulkanDevice::load_pipeline_cache()
{
    std::vector<uint8_t> data;
    if (keeps_pipeline_cache_) {
        std::ifstream in(pipeline_cache_file(), std::ios::binary);
        PipelineCacheHeader saved{};
        if (in.read(reinterpret_cast<char*>(&saved), sizeof(saved)) &&
            same_device(saved, header_for(physical_device()))) {
            data.resize(saved.data_size);
            if (!in.read(reinterpret_cast<char*>(data.data()), std::streamsize(data.size())) ||
                Sha256::checksum(data.data(), data.size()) != saved.data_hash) {
                data.clear();
            }
        }
    }
    saved_pipeline_hash_ = data.empty() ? 0 : Sha256::checksum(data.data(), data.size());
    VkPipelineCacheCreateInfo info{VK_STRUCTURE_TYPE_PIPELINE_CACHE_CREATE_INFO};
    info.initialDataSize = data.size();
    info.pInitialData = data.empty() ? nullptr : data.data();
    if (vkCreatePipelineCache(device(), &info, nullptr, &pipeline_cache_) != VK_SUCCESS && !data.empty()) {
        info.initialDataSize = 0;
        info.pInitialData = nullptr;
        saved_pipeline_hash_ = 0;
        vkCreatePipelineCache(device(), &info, nullptr, &pipeline_cache_);
    }
}

void VulkanDevice::forget_pipeline_cache()
{
    keeps_pipeline_cache_ = false;
    std::error_code error;
    std::filesystem::remove(pipeline_cache_file(), error);
}

void VulkanDevice::save_pipeline_cache() const
{
    size_t size = 0;
    if (!keeps_pipeline_cache_ || vkGetPipelineCacheData(device(), pipeline_cache_, &size, nullptr) != VK_SUCCESS ||
        size == 0) {
        return;
    }
    std::vector<uint8_t> data(size);
    if (vkGetPipelineCacheData(device(), pipeline_cache_, &size, data.data()) != VK_SUCCESS) {
        return;
    }
    data.resize(size);
    PipelineCacheHeader header = header_for(physical_device());
    header.data_size = uint32_t(size);
    header.data_hash = Sha256::checksum(data.data(), data.size());
    if (header.data_hash == saved_pipeline_hash_) {
        return;
    }
    std::string bytes(reinterpret_cast<const char*>(&header), sizeof(header));
    bytes.append(reinterpret_cast<const char*>(data.data()), data.size());
    std::string error;
    if (!write_whole_file(pipeline_cache_file(), bytes, error)) {
        SDL_Log("%s", error.c_str());
    }
}

bool make_image(const VulkanDevice& device, Image& image, uint32_t width, uint32_t height, VkImageUsageFlags usage,
                std::string& error, VkFormat format, uint32_t layers)
{
    VkImageCreateInfo info{VK_STRUCTURE_TYPE_IMAGE_CREATE_INFO};
    info.imageType = VK_IMAGE_TYPE_2D;
    info.format = format;
    info.extent = {width, height, 1};
    info.mipLevels = 1;
    info.arrayLayers = layers;
    info.samples = VK_SAMPLE_COUNT_1_BIT;
    info.tiling = VK_IMAGE_TILING_OPTIMAL;
    info.usage = usage;
    VmaAllocationCreateInfo allocation{};
    allocation.usage = VMA_MEMORY_USAGE_AUTO;
    // Images drawn into get memory of their own, since sharing a block lost the device now and then
    if (usage & (VK_IMAGE_USAGE_COLOR_ATTACHMENT_BIT | VK_IMAGE_USAGE_DEPTH_STENCIL_ATTACHMENT_BIT)) {
        allocation.flags = VMA_ALLOCATION_CREATE_DEDICATED_MEMORY_BIT;
    }
    if (!made(vmaCreateImage(device.allocator(), &info, &allocation, &image.image, &image.allocation, nullptr),
              "vmaCreateImage", error)) {
        return false;
    }
    image.width = width;
    image.height = height;
    image.format = format;
    image.usage = usage;
    const bool depth = usage & VK_IMAGE_USAGE_DEPTH_STENCIL_ATTACHMENT_BIT;
    if (!depth && !(usage & (VK_IMAGE_USAGE_SAMPLED_BIT | VK_IMAGE_USAGE_COLOR_ATTACHMENT_BIT))) {
        return true;  // only copied to and from, so no view is needed
    }
    VkImageViewCreateInfo view{VK_STRUCTURE_TYPE_IMAGE_VIEW_CREATE_INFO};
    view.image = image.image;
    view.viewType = layers > 1 ? VK_IMAGE_VIEW_TYPE_2D_ARRAY : VK_IMAGE_VIEW_TYPE_2D;
    view.format = format;
    view.subresourceRange = {image_aspects(format, depth), 0, 1, 0, layers};
    if (!made(vkCreateImageView(device.device(), &view, nullptr, &image.view), "vkCreateImageView", error)) {
        return false;
    }
    if (!depth) {
        return true;
    }
    view.subresourceRange.aspectMask = VK_IMAGE_ASPECT_DEPTH_BIT;
    return made(vkCreateImageView(device.device(), &view, nullptr, &image.depths), "vkCreateImageView", error);
}

void drop_image(const VulkanDevice& device, Image& image)
{
    vkDestroyImageView(device.device(), image.view, nullptr);
    vkDestroyImageView(device.device(), image.depths, nullptr);
    vmaDestroyImage(device.allocator(), image.image, image.allocation);
    image = {};
}

bool make_buffer(const VulkanDevice& device, MappedBuffer& buffer, size_t size, VkBufferUsageFlags usage,
                 std::string& error, bool written_in_order)
{
    VkBufferCreateInfo info{VK_STRUCTURE_TYPE_BUFFER_CREATE_INFO};
    info.size = size;
    info.usage = usage;
    VmaAllocationCreateInfo allocation{};
    allocation.usage = VMA_MEMORY_USAGE_AUTO;
    allocation.flags = (written_in_order ? VMA_ALLOCATION_CREATE_HOST_ACCESS_SEQUENTIAL_WRITE_BIT
                                         : VMA_ALLOCATION_CREATE_HOST_ACCESS_RANDOM_BIT) |
                       VMA_ALLOCATION_CREATE_MAPPED_BIT;
    VmaAllocationInfo result{};
    if (!made(vmaCreateBuffer(device.allocator(), &info, &allocation, &buffer.buffer, &buffer.allocation, &result),
              "vmaCreateBuffer", error)) {
        return false;
    }
    buffer.mapped = static_cast<uint8_t*>(result.pMappedData);
    buffer.size = size;
    return true;
}

void drop_buffer(const VulkanDevice& device, MappedBuffer& buffer)
{
    vmaDestroyBuffer(device.allocator(), buffer.buffer, buffer.allocation);
    buffer = {};
}
