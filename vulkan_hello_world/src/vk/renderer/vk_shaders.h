#pragma once

#include "app.h"

VkPipelineShaderStageCreateInfo load_shader_module(const App* app, const char* filename,
                                                   VkShaderStageFlagBits stage);

#define create_vert_frag(app, SHADER)                                                    \
    {                                                                                    \
        load_shader_module(app, #SHADER ".vert", VK_SHADER_STAGE_VERTEX_BIT),            \
        load_shader_module(app, #SHADER ".frag", VK_SHADER_STAGE_FRAGMENT_BIT),          \
    };
