#include "renderer/pipeline_parts.h"

#include "renderer/shaders.h"
#include "renderer/vulkan_device.h"

bool make_show_pipeline(VulkanDevice& device, VkDescriptorSetLayout set_layout, std::span<const uint32_t> fragment,
                        VkFormat format, VkPipelineLayout& layout, VkPipeline& pipeline, std::string& error)
{
    const VkPushConstantRange push{VK_SHADER_STAGE_FRAGMENT_BIT, 0, sizeof(ShowSettings)};
    const VkPipelineVertexInputStateCreateInfo no_vertices{VK_STRUCTURE_TYPE_PIPELINE_VERTEX_INPUT_STATE_CREATE_INFO};
    VkPipelineColorBlendAttachmentState unblended{};
    unblended.colorWriteMask = kEveryChannel;
    return make_pipeline_layout(device.device(), {&set_layout, 1}, push, layout, error) &&
           make_plain_pipeline(device, "the pipeline that shows the frame", shaders::show_vertex(), fragment, format,
                               no_vertices, unblended, layout, pipeline, error);
}

bool make_plain_pipeline(VulkanDevice& device, const char* name, std::span<const uint32_t> vertex,
                         std::span<const uint32_t> fragment, VkFormat format,
                         const VkPipelineVertexInputStateCreateInfo& vertex_input,
                         const VkPipelineColorBlendAttachmentState& blend, VkPipelineLayout layout,
                         VkPipeline& pipeline, std::string& error)
{
    VkDevice vk = device.device();
    VkShaderModule modules[2] = {};
    const std::span<const uint32_t> code[2] = {vertex, fragment};
    if (!make_shader_modules(vk, code, modules)) {
        error = std::string("Could not load the shaders for ") + name;
        return false;
    }
    VkPipelineShaderStageCreateInfo stages[2]{};
    fill_shader_stages(modules, stages);
    const PlainPipelineState plain;
    VkPipelineColorBlendStateCreateInfo blending{VK_STRUCTURE_TYPE_PIPELINE_COLOR_BLEND_STATE_CREATE_INFO};
    blending.attachmentCount = 1;
    blending.pAttachments = &blend;
    const PassFormats formats{1, {format}};
    VkPipelineRenderingCreateInfo rendering{};
    VkGraphicsPipelineCreateInfo info{VK_STRUCTURE_TYPE_GRAPHICS_PIPELINE_CREATE_INFO};
    plain.connect(info, stages);
    device.set_pipeline_pass(info, formats, rendering);
    info.pVertexInputState = &vertex_input;
    info.pColorBlendState = &blending;
    info.layout = layout;
    const bool created =
        vkCreateGraphicsPipelines(vk, device.pipeline_cache(), 1, &info, nullptr, &pipeline) == VK_SUCCESS;
    for (VkShaderModule module : modules) {
        vkDestroyShaderModule(vk, module, nullptr);
    }
    if (!created) {
        error = std::string("Could not create ") + name;
    }
    return created;
}
