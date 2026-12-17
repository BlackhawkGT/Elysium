#pragma once
// The parts every pipeline of the renderer shares, and the pipeline that shows an image with show.frag
#include <volk.h>

#include <span>
#include <string>

class VulkanDevice;

constexpr VkColorComponentFlags kEveryChannel =
    VK_COLOR_COMPONENT_R_BIT | VK_COLOR_COMPONENT_G_BIT | VK_COLOR_COMPONENT_B_BIT | VK_COLOR_COMPONENT_A_BIT;

// Makes a shader module of each code. Nothing is left made when one is empty or fails.
inline bool make_shader_modules(VkDevice device, std::span<const std::span<const uint32_t>> code,
                                VkShaderModule* modules)
{
    for (size_t i = 0; i < code.size(); ++i) {
        VkShaderModuleCreateInfo info{VK_STRUCTURE_TYPE_SHADER_MODULE_CREATE_INFO};
        info.codeSize = code[i].size_bytes();
        info.pCode = code[i].data();
        modules[i] = VK_NULL_HANDLE;
        if (code[i].empty() || vkCreateShaderModule(device, &info, nullptr, &modules[i]) != VK_SUCCESS) {
            for (size_t j = 0; j < i; ++j) {
                vkDestroyShaderModule(device, modules[j], nullptr);
                modules[j] = VK_NULL_HANDLE;
            }
            return false;
        }
    }
    return true;
}

// A vertex stage from the first module and a fragment stage from the second
inline void fill_shader_stages(const VkShaderModule* modules, VkPipelineShaderStageCreateInfo (&stages)[2])
{
    for (int i = 0; i < 2; ++i) {
        stages[i].sType = VK_STRUCTURE_TYPE_PIPELINE_SHADER_STAGE_CREATE_INFO;
        stages[i].stage = i == 0 ? VK_SHADER_STAGE_VERTEX_BIT : VK_SHADER_STAGE_FRAGMENT_BIT;
        stages[i].module = modules[i];
        stages[i].pName = "main";
    }
}

// What show.frag draws, an area of the target and the frame's area shown in it, each as left, top, width and height
// in pixels (a width of 0 shows nothing), and 1 / (2 * the target area's width and height)
struct ShowSettings {
    int32_t place[4];
    int32_t source[4];
    float per_step[2];

    ShowSettings(const VkRect2D& to, const VkRect2D& from)
        : place{to.offset.x, to.offset.y, int32_t(to.extent.width), int32_t(to.extent.height)},
          source{from.offset.x, from.offset.y, int32_t(from.extent.width), int32_t(from.extent.height)},
          per_step{0.5f / float(to.extent.width > 0 ? to.extent.width : 1),
                   0.5f / float(to.extent.height > 0 ? to.extent.height : 1)}
    {
    }
};

// Makes the pipeline's layout too, with ShowSettings as its push constants
bool make_show_pipeline(VulkanDevice& device, VkDescriptorSetLayout set_layout, std::span<const uint32_t> fragment,
                        VkFormat format, VkPipelineLayout& layout, VkPipeline& pipeline, std::string& error);

// Triangles in one viewport, filled and not culled, without multisampling, with the viewport and the scissor set while
// recording
struct PlainPipelineState {
    static constexpr VkDynamicState kViewStates[] = {VK_DYNAMIC_STATE_VIEWPORT, VK_DYNAMIC_STATE_SCISSOR};
    VkPipelineInputAssemblyStateCreateInfo assembly{VK_STRUCTURE_TYPE_PIPELINE_INPUT_ASSEMBLY_STATE_CREATE_INFO};
    VkPipelineViewportStateCreateInfo viewport{VK_STRUCTURE_TYPE_PIPELINE_VIEWPORT_STATE_CREATE_INFO};
    VkPipelineRasterizationStateCreateInfo raster{VK_STRUCTURE_TYPE_PIPELINE_RASTERIZATION_STATE_CREATE_INFO};
    VkPipelineMultisampleStateCreateInfo multisample{VK_STRUCTURE_TYPE_PIPELINE_MULTISAMPLE_STATE_CREATE_INFO};
    VkPipelineDynamicStateCreateInfo dynamic{VK_STRUCTURE_TYPE_PIPELINE_DYNAMIC_STATE_CREATE_INFO};

    PlainPipelineState()
    {
        assembly.topology = VK_PRIMITIVE_TOPOLOGY_TRIANGLE_LIST;
        viewport.viewportCount = 1;
        viewport.scissorCount = 1;
        raster.polygonMode = VK_POLYGON_MODE_FILL;
        raster.cullMode = VK_CULL_MODE_NONE;
        raster.lineWidth = 1.0f;
        multisample.rasterizationSamples = VK_SAMPLE_COUNT_1_BIT;
        dynamic.dynamicStateCount = uint32_t(std::size(kViewStates));
        dynamic.pDynamicStates = kViewStates;
    }

    void connect(VkGraphicsPipelineCreateInfo& info, const VkPipelineShaderStageCreateInfo* stages) const
    {
        info.stageCount = 2;
        info.pStages = stages;
        info.pInputAssemblyState = &assembly;
        info.pViewportState = &viewport;
        info.pRasterizationState = &raster;
        info.pMultisampleState = &multisample;
        info.pDynamicState = &dynamic;
    }
};

// A plain pipeline that draws into one image, with `name` in its errors
bool make_plain_pipeline(VulkanDevice& device, const char* name, std::span<const uint32_t> vertex,
                         std::span<const uint32_t> fragment, VkFormat format,
                         const VkPipelineVertexInputStateCreateInfo& vertex_input,
                         const VkPipelineColorBlendAttachmentState& blend, VkPipelineLayout layout,
                         VkPipeline& pipeline, std::string& error);
