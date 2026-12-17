// The one source file that compiles VulkanMemoryAllocator. Vulkan functions come from volk at run time.
#include <vulkan/vulkan.h>
#include <volk.h>

#define VMA_STATIC_VULKAN_FUNCTIONS 0
#define VMA_DYNAMIC_VULKAN_FUNCTIONS 1
#define VMA_IMPLEMENTATION
#include <vk_mem_alloc.h>
