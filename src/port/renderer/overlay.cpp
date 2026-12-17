#include "renderer/overlay.h"

#include "platform/portable_math.h"
#include "renderer/pipeline_parts.h"
#include "renderer/shaders.h"

#include <SDL3/SDL_log.h>

#include <algorithm>
#include <cmath>
#include <cstring>

namespace {

constexpr size_t kMaxVertices = 65536;
constexpr uint32_t kMaxTextures = 16;

uint32_t pack(Overlay::Color c)
{
    return uint32_t(c.r) | (uint32_t(c.g) << 8) | (uint32_t(c.b) << 16) | (uint32_t(c.a) << 24);
}

struct OverlaySettings {
    float window_size[2];
    uint32_t is_image;
};

}  // namespace

bool Overlay::init(VulkanDevice& device, VkFormat target_format, std::string& error)
{
    device_ = &device;
    textures_.resize(1);  // the letters' place, filled by set_font
    return make_device_objects(target_format, error);
}

bool Overlay::make_device_objects(VkFormat target_format, std::string& error)
{
    VulkanDevice& device = *device_;
    VkDevice vk = device.device();

    const VkDescriptorPoolSize pool_size{VK_DESCRIPTOR_TYPE_COMBINED_IMAGE_SAMPLER, kMaxTextures};
    const VkPushConstantRange push{VK_SHADER_STAGE_VERTEX_BIT | VK_SHADER_STAGE_FRAGMENT_BIT, 0,
                                   sizeof(OverlaySettings)};
    if (!make_sampler(vk, VK_FILTER_LINEAR, VK_SAMPLER_ADDRESS_MODE_CLAMP_TO_EDGE, clamp_sampler_, error) ||
        !make_sampler(vk, VK_FILTER_LINEAR, VK_SAMPLER_ADDRESS_MODE_REPEAT, repeat_sampler_, error) ||
        !make_set_layout(vk, {&kImageBinding, 1}, set_layout_, error) ||
        !make_descriptor_pool(vk, {&pool_size, 1}, kMaxTextures, VK_DESCRIPTOR_POOL_CREATE_FREE_DESCRIPTOR_SET_BIT,
                              pool_, error) ||
        !make_pipeline_layout(vk, {&set_layout_, 1}, push, layout_, error) ||
        !make_command_pool(vk, device.queue_family(), command_pool_, error) ||
        !make_command_buffer(vk, command_pool_, commands_, error)) {
        return false;
    }

    const VkVertexInputBindingDescription vertex_binding{0, sizeof(Vertex), VK_VERTEX_INPUT_RATE_VERTEX};
    const VkVertexInputAttributeDescription attributes[] = {
        {0, 0, VK_FORMAT_R32G32_SFLOAT, offsetof(Vertex, x)},
        {1, 0, VK_FORMAT_R32G32_SFLOAT, offsetof(Vertex, u)},
        {2, 0, VK_FORMAT_R8G8B8A8_UNORM, offsetof(Vertex, color)},
    };
    VkPipelineVertexInputStateCreateInfo vertex_input{VK_STRUCTURE_TYPE_PIPELINE_VERTEX_INPUT_STATE_CREATE_INFO};
    vertex_input.vertexBindingDescriptionCount = 1;
    vertex_input.pVertexBindingDescriptions = &vertex_binding;
    vertex_input.vertexAttributeDescriptionCount = 3;
    vertex_input.pVertexAttributeDescriptions = attributes;
    VkPipelineColorBlendAttachmentState attachment{};
    attachment.blendEnable = VK_TRUE;
    attachment.srcColorBlendFactor = VK_BLEND_FACTOR_SRC_ALPHA;
    attachment.dstColorBlendFactor = VK_BLEND_FACTOR_ONE_MINUS_SRC_ALPHA;
    attachment.colorBlendOp = VK_BLEND_OP_ADD;
    attachment.srcAlphaBlendFactor = VK_BLEND_FACTOR_ONE;
    attachment.dstAlphaBlendFactor = VK_BLEND_FACTOR_ONE_MINUS_SRC_ALPHA;
    attachment.alphaBlendOp = VK_BLEND_OP_ADD;
    attachment.colorWriteMask = kEveryChannel;
    if (!make_plain_pipeline(device, "the overlay pipeline", shaders::overlay_vertex(), shaders::overlay_fragment(),
                             target_format, vertex_input, attachment, layout_, pipeline_, error)) {
        return false;
    }
    for (MappedBuffer& buffer : buffers_) {
        if (!make_buffer(device, buffer, kMaxVertices * sizeof(Vertex), VK_BUFFER_USAGE_VERTEX_BUFFER_BIT, error,
                         true)) {
            return false;
        }
    }
    return true;
}

void Overlay::run_commands(const std::function<void(VkCommandBuffer)>& record)
{
    if (device_->lost()) {
        return;
    }
    begin_recording(commands_);
    record(commands_);
    vkEndCommandBuffer(commands_);
    const VkCommandBuffer commands[1] = {commands_};
    device_->submit(commands, VK_NULL_HANDLE);
    device_->works(vkQueueWaitIdle(device_->queue()), "vkQueueWaitIdle");
}

std::vector<uint8_t> Overlay::read(const Texture& t)
{
    std::vector<uint8_t> pixels;
    if (!t.image.image) {
        return pixels;
    }
    pixels.resize(size_t(t.image.width) * t.image.height * (t.image.format == VK_FORMAT_R8_UNORM ? 1 : 4));
    MappedBuffer taken;
    std::string error;
    if (!make_buffer(*device_, taken, pixels.size(), VK_BUFFER_USAGE_TRANSFER_DST_BIT, error)) {
        SDL_Log("An overlay texture isn't carried over: %s", error.c_str());
        return {};
    }
    run_commands([&](VkCommandBuffer cmd) {
        device_->barrier(cmd, layout_barrier(t.image.image, VK_IMAGE_LAYOUT_SHADER_READ_ONLY_OPTIMAL,
                                             VK_IMAGE_LAYOUT_TRANSFER_SRC_OPTIMAL, VK_PIPELINE_STAGE_2_ALL_COMMANDS_BIT,
                                             VK_ACCESS_2_MEMORY_WRITE_BIT, VK_PIPELINE_STAGE_2_TRANSFER_BIT,
                                             VK_ACCESS_2_TRANSFER_READ_BIT));
        VkBufferImageCopy region{};
        region.imageSubresource = {VK_IMAGE_ASPECT_COLOR_BIT, 0, 0, 1};
        region.imageExtent = {t.image.width, t.image.height, 1};
        vkCmdCopyImageToBuffer(cmd, t.image.image, VK_IMAGE_LAYOUT_TRANSFER_SRC_OPTIMAL, taken.buffer, 1, &region);
    });
    std::memcpy(pixels.data(), taken.mapped, pixels.size());
    drop_buffer(*device_, taken);
    // A lost device gives nothing back
    if (device_->lost()) {
        pixels.clear();
    }
    return pixels;
}

void Overlay::leave_device()
{
    for (Texture& t : textures_) {
        Texture kept;
        kept.is_image = t.is_image;
        kept.repeat = t.repeat;
        kept.image.format = t.image.format;
        kept.image.width = t.image.width;
        kept.image.height = t.image.height;
        kept.carried = read(t);
        destroy(t);
        t = std::move(kept);
    }
    drop_device_objects();
}

bool Overlay::enter_device(VkFormat target_format, std::string& error)
{
    if (!make_device_objects(target_format, error)) {
        return false;
    }
    for (Texture& t : textures_) {
        std::vector<uint8_t> pixels = std::move(t.carried);
        t.carried.clear();
        // The letters come from the font again when a lost device gave them up
        if (pixels.empty() && &t == &textures_[0] && font_ &&
            font_->atlas().size() == size_t(t.image.width) * t.image.height) {
            pixels = font_->atlas();
        }
        if (!pixels.empty() && !upload(t, t.image.format, int(t.image.width), int(t.image.height), pixels.data(),
                                       pixels.size(), t.repeat, error)) {
            return false;
        }
    }
    return true;
}

void Overlay::destroy(Texture& t)
{
    if (!t.image.image) {
        return;
    }
    if (t.set) {
        vkFreeDescriptorSets(device_->device(), pool_, 1, &t.set);
    }
    drop_image(*device_, t.image);
    t = {};
}

bool Overlay::upload(Texture& t, VkFormat format, int width, int height, const uint8_t* data, size_t bytes,
                     bool repeat, std::string& error)
{
    VkDevice vk = device_->device();
    constexpr VkImageUsageFlags kTextureUsage =
        VK_IMAGE_USAGE_SAMPLED_BIT | VK_IMAGE_USAGE_TRANSFER_DST_BIT | VK_IMAGE_USAGE_TRANSFER_SRC_BIT;
    MappedBuffer staging;
    if (!make_image(*device_, t.image, uint32_t(width), uint32_t(height), kTextureUsage, error, format) ||
        !make_buffer(*device_, staging, bytes, VK_BUFFER_USAGE_TRANSFER_SRC_BIT, error, true)) {
        return false;
    }
    std::memcpy(staging.mapped, data, bytes);
    run_commands([&](VkCommandBuffer cmd) {
        device_->barrier(cmd, layout_barrier(t.image.image, VK_IMAGE_LAYOUT_UNDEFINED,
                                             VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL,
                                             VK_PIPELINE_STAGE_2_TOP_OF_PIPE_BIT, 0, VK_PIPELINE_STAGE_2_TRANSFER_BIT,
                                             VK_ACCESS_2_TRANSFER_WRITE_BIT));
        VkBufferImageCopy region{};
        region.imageSubresource = {VK_IMAGE_ASPECT_COLOR_BIT, 0, 0, 1};
        region.imageExtent = {t.image.width, t.image.height, 1};
        vkCmdCopyBufferToImage(cmd, staging.buffer, t.image.image, VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL, 1, &region);
        device_->barrier(cmd, layout_barrier(t.image.image, VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL,
                                             VK_IMAGE_LAYOUT_SHADER_READ_ONLY_OPTIMAL, VK_PIPELINE_STAGE_2_TRANSFER_BIT,
                                             VK_ACCESS_2_TRANSFER_WRITE_BIT, VK_PIPELINE_STAGE_2_FRAGMENT_SHADER_BIT,
                                             VK_ACCESS_2_SHADER_SAMPLED_READ_BIT));
    });
    drop_buffer(*device_, staging);

    if (!allocate_descriptor_sets(vk, pool_, {&set_layout_, 1}, &t.set, error)) {
        error = "Too many overlay textures";
        return false;
    }
    const VkSampler sampler = repeat ? repeat_sampler_ : clamp_sampler_;
    write_set_image(vk, t.set, 0, {sampler, t.image.view, VK_IMAGE_LAYOUT_SHADER_READ_ONLY_OPTIMAL});
    return true;
}

bool Overlay::set_font(const ui::Font& font, std::string& error)
{
    if (wait_) {
        wait_();
    }
    vkDeviceWaitIdle(device_->device());
    destroy(textures_[0]);
    font_ = &font;
    return upload(textures_[0], VK_FORMAT_R8_UNORM, font.atlas_width(), font.atlas_height(), font.atlas().data(),
                  font.atlas().size(), false, error);
}

int Overlay::add_image_texture(int width, int height, const uint8_t* rgba, bool repeat, std::string& error)
{
    if (wait_) {
        wait_();
    }
    Texture t;
    t.is_image = true;
    t.repeat = repeat;
    if (!upload(t, VK_FORMAT_R8G8B8A8_UNORM, width, height, rgba, size_t(width) * size_t(height) * 4, repeat, error)) {
        destroy(t);
        return -1;
    }
    textures_.push_back(t);
    return int(textures_.size() - 1);
}

bool Overlay::replace_image_texture(int number, int width, int height, const uint8_t* rgba, std::string& error)
{
    if (wait_) {
        wait_();
    }
    if (number <= 0 || number >= int(textures_.size())) {
        return false;
    }
    vkDeviceWaitIdle(device_->device());
    Texture& t = textures_[size_t(number)];
    const bool repeat = t.repeat;
    destroy(t);
    t.is_image = true;
    t.repeat = repeat;
    return upload(t, VK_FORMAT_R8G8B8A8_UNORM, width, height, rgba, size_t(width) * size_t(height) * 4, repeat, error);
}

void Overlay::use_texture(int texture)
{
    if (batches_.empty() || batches_.back().texture != texture) {
        batches_.push_back({texture, uint32_t(vertices_.size()), 0});
    }
}

void Overlay::add_rectangle(float x0, float y0, float x1, float y1, Color left, Color right)
{
    use_texture(0);
    const uint32_t l = pack(left), r = pack(right);
    const Vertex a{x0, y0, -1, -1, l}, b{x1, y0, -1, -1, r}, c{x0, y1, -1, -1, l}, d{x1, y1, -1, -1, r};
    vertices_.insert(vertices_.end(), {a, b, c, b, d, c});
    batches_.back().count += 6;
}

void Overlay::add_rounded_rectangle(float x0, float y0, float x1, float y1, float radius, Color left, Color right)
{
    use_texture(0);
    const size_t before = vertices_.size();
    radius = std::min({radius, (x1 - x0) / 2, (y1 - y0) / 2});
    auto color_at = [&](float x) {
        const float t = (x1 > x0) ? (x - x0) / (x1 - x0) : 0.0f;
        auto mix = [t](uint8_t a, uint8_t b) { return uint8_t(std::lround(a + (b - a) * t)); };
        return pack(Color{mix(left.r, right.r), mix(left.g, right.g), mix(left.b, right.b), mix(left.a, right.a)});
    };
    auto vertex = [&](float x, float y) { return Vertex{x, y, -1, -1, color_at(x)}; };
    // The middle band, then the top and bottom bands between the corners
    auto quad = [&](float ax, float ay, float bx, float by) {
        const Vertex a = vertex(ax, ay), b = vertex(bx, ay), c = vertex(ax, by), d = vertex(bx, by);
        vertices_.insert(vertices_.end(), {a, b, c, b, d, c});
    };
    quad(x0, y0 + radius, x1, y1 - radius);
    quad(x0 + radius, y0, x1 - radius, y0 + radius);
    quad(x0 + radius, y1 - radius, x1 - radius, y1);
    // Each corner a quarter circle of small triangles around its center
    const float centers[4][2] = {{x0 + radius, y0 + radius}, {x1 - radius, y0 + radius}, {x1 - radius, y1 - radius},
                                 {x0 + radius, y1 - radius}};
    constexpr float kQuarterTurn = float(portable_math::kPi / 2);
    const float start_angles[4] = {2 * kQuarterTurn, 3 * kQuarterTurn, 0.0f, kQuarterTurn};
    constexpr int kSteps = 8;
    for (int corner = 0; corner < 4; ++corner) {
        const float cx = centers[corner][0], cy = centers[corner][1];
        for (int i = 0; i < kSteps; ++i) {
            const float a0 = start_angles[corner] + kQuarterTurn * float(i) / kSteps;
            const float a1 = start_angles[corner] + kQuarterTurn * float(i + 1) / kSteps;
            vertices_.push_back(vertex(cx, cy));
            vertices_.push_back(vertex(cx + radius * portable_math::cos(a0), cy + radius * portable_math::sin(a0)));
            vertices_.push_back(vertex(cx + radius * portable_math::cos(a1), cy + radius * portable_math::sin(a1)));
        }
    }
    batches_.back().count += uint32_t(vertices_.size() - before);
}

float Overlay::add_text(float x, float baseline, std::string_view text, Color color, float scale)
{
    if (!font_) {
        return x;
    }
    use_texture(0);
    const uint32_t packed = pack(color);
    for (char ch : text) {
        const ui::Glyph* g = font_->glyph(ch);
        if (!g) {
            continue;
        }
        if (g->right > g->left) {
            const float x0 = x + g->left * scale, y0 = baseline + g->top * scale;
            const float x1 = x + g->right * scale, y1 = baseline + g->bottom * scale;
            const Vertex a{x0, y0, g->atlas_x0, g->atlas_y0, packed}, b{x1, y0, g->atlas_x1, g->atlas_y0, packed},
                c{x0, y1, g->atlas_x0, g->atlas_y1, packed}, d{x1, y1, g->atlas_x1, g->atlas_y1, packed};
            vertices_.insert(vertices_.end(), {a, b, c, b, d, c});
            batches_.back().count += 6;
        }
        x += g->advance * scale;
    }
    return x;
}

void Overlay::add_image(int number, float x0, float y0, float x1, float y1, float u0, float v0, float u1, float v1,
                          Color left, Color right)
{
    if (number <= 0 || number >= int(textures_.size())) {
        return;
    }
    use_texture(number);
    const uint32_t l = pack(left), r = pack(right);
    const Vertex a{x0, y0, u0, v0, l}, b{x1, y0, u1, v0, r}, cc{x0, y1, u0, v1, l}, d{x1, y1, u1, v1, r};
    vertices_.insert(vertices_.end(), {a, b, cc, b, d, cc});
    batches_.back().count += 6;
}

void Overlay::record(VkCommandBuffer cmd, VkExtent2D window, const Drawing& drawing)
{
    if (drawing.vertices.empty()) {
        return;
    }
    const size_t count = std::min(drawing.vertices.size(), kMaxVertices);
    std::memcpy(buffers_[next_buffer_].mapped, drawing.vertices.data(), count * sizeof(Vertex));
    vkCmdBindPipeline(cmd, VK_PIPELINE_BIND_POINT_GRAPHICS, pipeline_);
    set_whole_viewport(cmd, window);
    const VkDeviceSize offset = 0;
    vkCmdBindVertexBuffers(cmd, 0, 1, &buffers_[next_buffer_].buffer, &offset);
    for (const Batch& batch : drawing.batches) {
        const Texture& t = textures_[size_t(batch.texture)];
        if (!t.set || batch.first + batch.count > count) {
            continue;
        }
        vkCmdBindDescriptorSets(cmd, VK_PIPELINE_BIND_POINT_GRAPHICS, layout_, 0, 1, &t.set, 0, nullptr);
        const OverlaySettings settings{{float(window.width), float(window.height)}, t.is_image ? 1u : 0u};
        vkCmdPushConstants(cmd, layout_, VK_SHADER_STAGE_VERTEX_BIT | VK_SHADER_STAGE_FRAGMENT_BIT, 0, sizeof(settings),
                           &settings);
        vkCmdDraw(cmd, batch.count, 1, batch.first, 0);
    }
    next_buffer_ = (next_buffer_ + 1) % kFrames;
}

void Overlay::drop_device_objects()
{
    VkDevice vk = device_->device();
    for (MappedBuffer& buffer : buffers_) {
        drop_buffer(*device_, buffer);
    }
    vkDestroyCommandPool(vk, command_pool_, nullptr);
    vkDestroyPipeline(vk, pipeline_, nullptr);
    vkDestroyPipelineLayout(vk, layout_, nullptr);
    vkDestroyDescriptorPool(vk, pool_, nullptr);
    vkDestroyDescriptorSetLayout(vk, set_layout_, nullptr);
    vkDestroySampler(vk, clamp_sampler_, nullptr);
    vkDestroySampler(vk, repeat_sampler_, nullptr);
    pipeline_ = VK_NULL_HANDLE;
    layout_ = VK_NULL_HANDLE;
    pool_ = VK_NULL_HANDLE;
    set_layout_ = VK_NULL_HANDLE;
    clamp_sampler_ = repeat_sampler_ = VK_NULL_HANDLE;
    command_pool_ = VK_NULL_HANDLE;
    commands_ = VK_NULL_HANDLE;
}

void Overlay::shutdown()
{
    if (!device_) {
        return;
    }
    for (Texture& t : textures_) {
        destroy(t);
    }
    textures_.clear();
    drop_device_objects();
    device_ = nullptr;
}
