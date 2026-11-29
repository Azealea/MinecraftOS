#include "vk/renderer/vk_shaders.h"

#include <shaderc/shaderc.h>
#include <stdio.h>
#include <stdlib.h>

VkPipelineShaderStageCreateInfo load_shader_module(const App* app, const char* filename,
                                                   VkShaderStageFlagBits stage)
{
    static const char* shaderEntryFunctionName = "main";
    char path[512];
    snprintf(path, sizeof(path), "%s/%s", SHADER_DIR, filename);

    size_t src_size;
    char* src = read_file(path, &src_size);

    shaderc_compiler_t compiler = shaderc_compiler_initialize();
    shaderc_compile_options_t options = shaderc_compile_options_initialize();
    shaderc_compile_options_set_target_env(options, shaderc_target_env_vulkan,
                                           shaderc_env_version_vulkan_1_4);

    shaderc_shader_kind kind;
    if (stage == VK_SHADER_STAGE_VERTEX_BIT)
    {
        kind = shaderc_vertex_shader;
    }
    if (stage == VK_SHADER_STAGE_FRAGMENT_BIT)
    {
        kind = shaderc_fragment_shader;
    }
    // TODO maybe dont forget other kind of shaders

    shaderc_compilation_result_t result = shaderc_compile_into_spv(
        compiler, src, src_size, kind, filename, shaderEntryFunctionName, options);
    ASSERT(shaderc_result_get_compilation_status(result)
               == shaderc_compilation_status_success,
           "Shader %s failed to compile:\n%s", filename,
           shaderc_result_get_error_message(result));

    VkShaderModule shader_module;
    ASSERTVK(vkCreateShaderModule(
                 app->renderer.context.device,
                 &(VkShaderModuleCreateInfo){
                     .sType = VK_STRUCTURE_TYPE_SHADER_MODULE_CREATE_INFO,
                     .pCode = (const uint32_t*)shaderc_result_get_bytes(result),
                     .codeSize = shaderc_result_get_length(result),
                 },
                 app->renderer.allocator, &shader_module),
             "Couldn't create shader module for %s", filename);

    shaderc_result_release(result);
    shaderc_compile_options_release(options);
    shaderc_compiler_release(compiler);
    free(src);

    return (VkPipelineShaderStageCreateInfo){
        .sType = VK_STRUCTURE_TYPE_PIPELINE_SHADER_STAGE_CREATE_INFO,
        .module = shader_module,
        .stage = stage,
        .pName = shaderEntryFunctionName,
    };
}
