#include "vk_despcriptor.h"

void create_descriptor_set_layout(App* app)
{
    VkDescriptorSetLayoutBinding samplerLayoutBinding = {
        .binding = 1,
        .descriptorCount = 1,
        .descriptorType = VK_DESCRIPTOR_TYPE_COMBINED_IMAGE_SAMPLER,
        .pImmutableSamplers = nullptr,
        .stageFlags = VK_SHADER_STAGE_FRAGMENT_BIT,
    };

    VkDescriptorSetLayoutBinding bindings[1] = {samplerLayoutBinding};
    VkDescriptorSetLayoutCreateInfo layoutInfo = {
        .sType = VK_STRUCTURE_TYPE_DESCRIPTOR_SET_LAYOUT_CREATE_INFO,
        .flags = VK_DESCRIPTOR_SET_LAYOUT_CREATE_PUSH_DESCRIPTOR_BIT,
        .bindingCount = COUNTOF(bindings),
        .pBindings = bindings,
    };

    ASSERTVK(vkCreateDescriptorSetLayout(app->renderer.context.device, &layoutInfo,
                                         app->renderer.allocator,
                                         &app->renderer.pipeline.descriptorSetLayout),
             "failed to create descriptor set layout!")
}

void destroy_descriptor_set_layout(App* app)
{
    vkDestroyDescriptorSetLayout(app->renderer.context.device,
                                 app->renderer.pipeline.descriptorSetLayout,
                                 app->renderer.allocator);
}
