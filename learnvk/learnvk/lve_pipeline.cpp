#include "lve_pipeline.hpp"
#include <fstream>
#include <stdexcept>
#include <iostream>
#include <cassert>

#include <memory>

#include "lve_model.hpp"

namespace lve
{

LvePipeline::LvePipeline(LveDevice& device,
            const std::string& vertPath,
            const std::string& fragPath,
            const PipelineConfigInfo& configInfo)
    :_device(device)
{
    createGraphicsPipeline(vertPath,fragPath,configInfo);
}

LvePipeline::~LvePipeline()
{
    vkDestroyShaderModule(_device.device(), _vertShaderModule, nullptr);
    vkDestroyShaderModule(_device.device(), _fragShaderModule, nullptr);
    vkDestroyPipeline(_device.device(), _graphicsPipeline, nullptr);
}

void LvePipeline::bind(VkCommandBuffer commandBuffer)
{
    if(_graphicsPipeline != nullptr)
    {
        vkCmdBindPipeline(commandBuffer, VK_PIPELINE_BIND_POINT_GRAPHICS, _graphicsPipeline);
    }
}

void LvePipeline::createGraphicsPipeline(const std::string& vertPath,
                                         const std::string& fragPath,
                                         const PipelineConfigInfo& configInfo)
{
    assert(configInfo.pipelineLayout != VK_NULL_HANDLE
           && "Cannot create graphics pipelines: no pipline provided in configInfo");
    assert(configInfo.renderPass != VK_NULL_HANDLE
           && "Cannot create graphics pipelines: no render pass provided in configInfo");
    
    auto vertCode = readFile(vertPath);
    auto fragCode = readFile(fragPath);
    
    std::cout << "Vert Shader Code Size:" << vertCode.size() << std::endl;
    std::cout << "Vert Shader Code Size:" << fragCode.size() << std::endl;
    
    createShaderModule(vertCode, &_vertShaderModule);
    createShaderModule(fragCode, &_fragShaderModule);
    
    VkPipelineShaderStageCreateInfo shaderStages[2];
    shaderStages[0].sType = VK_STRUCTURE_TYPE_PIPELINE_SHADER_STAGE_CREATE_INFO;
    shaderStages[0].stage = VK_SHADER_STAGE_VERTEX_BIT;
    shaderStages[0].module = _vertShaderModule;
    shaderStages[0].pName = "main"; // 入口函数名
    shaderStages[0].flags = 0;
    shaderStages[0].pNext = nullptr;
    shaderStages[0].pSpecializationInfo = nullptr;
    
    shaderStages[1].sType = VK_STRUCTURE_TYPE_PIPELINE_SHADER_STAGE_CREATE_INFO;
    shaderStages[1].stage = VK_SHADER_STAGE_FRAGMENT_BIT;
    shaderStages[1].module = _fragShaderModule;
    shaderStages[1].pName = "main"; // 入口函数名
    shaderStages[1].flags = 0;
    shaderStages[1].pNext = nullptr;
    shaderStages[1].pSpecializationInfo = nullptr;
    
    // 设置管线的原始输入
    auto bindingDecriptions = LveModel::Vertex::getBindingDescriptions();
    auto attributeDescriptions = LveModel::Vertex::getAttributeDescriptions();
    VkPipelineVertexInputStateCreateInfo vertexInputInfo {};
    vertexInputInfo.sType = VK_STRUCTURE_TYPE_PIPELINE_VERTEX_INPUT_STATE_CREATE_INFO;
    vertexInputInfo.vertexAttributeDescriptionCount = static_cast<uint32_t>(attributeDescriptions.size());
    vertexInputInfo.vertexBindingDescriptionCount = static_cast<uint32_t>(bindingDecriptions.size());
    vertexInputInfo.pVertexAttributeDescriptions = attributeDescriptions.data();
    vertexInputInfo.pVertexBindingDescriptions = bindingDecriptions.data();

    // viewport & scissor
    VkPipelineViewportStateCreateInfo viewportInfo {};
    viewportInfo.sType = VK_STRUCTURE_TYPE_PIPELINE_VIEWPORT_STATE_CREATE_INFO;
    viewportInfo.viewportCount = 1;      // 有多少个 viewport
    viewportInfo.pViewports = &configInfo.viewport;  // 首个 viewport 指针
    viewportInfo.scissorCount = 1;       // 有多少个 scissor
    viewportInfo.pScissors = &configInfo.scissor;    // 首个 scissor 指针
    
    // 使用所有配置, 最终创建一个 vk pipeline
    VkGraphicsPipelineCreateInfo pipelineInfo {};
    pipelineInfo.sType = VK_STRUCTURE_TYPE_GRAPHICS_PIPELINE_CREATE_INFO;
    pipelineInfo.stageCount = 2;        // 设置 有多少个 "编程阶段" ,对应单词 stage. 现在是 vert,frag, 一共2个着色器阶段
    pipelineInfo.pStages = shaderStages;    // stages 设置到 shader stage上
    
    // 把所有的 info 和 pipelineInfo 关联上
    pipelineInfo.pVertexInputState = &vertexInputInfo;
    pipelineInfo.pInputAssemblyState = &configInfo.inputAssemblyInfo;
    pipelineInfo.pViewportState = &viewportInfo;
    pipelineInfo.pRasterizationState = &configInfo.rasterizationInfo;
    pipelineInfo.pMultisampleState = &configInfo.multiSampleInfo;
    pipelineInfo.pColorBlendState = &configInfo.colorBlendInfo;
    pipelineInfo.pDepthStencilState = &configInfo.depthStencilInfo;
    pipelineInfo.pDynamicState = nullptr;
    
    pipelineInfo.layout = configInfo.pipelineLayout;
    pipelineInfo.renderPass = configInfo.renderPass;
    pipelineInfo.subpass = configInfo.subpass;
    
    pipelineInfo.basePipelineIndex = -1;
    pipelineInfo.basePipelineHandle = VK_NULL_HANDLE;
    
    
    // 终于, 最后要 create vkGraphicsPipeline 了
    if(vkCreateGraphicsPipelines(_device.device(), VK_NULL_HANDLE, 1, &pipelineInfo, nullptr, &_graphicsPipeline) != VK_SUCCESS)
    {
        throw std::runtime_error("failed to create graphics pipeline!");
    }
}

void LvePipeline::createShaderModule(const std::vector<char>& code,VkShaderModule* shaderModule)
{
    VkShaderModuleCreateInfo createInfo {};
    createInfo.sType = VK_STRUCTURE_TYPE_SHADER_MODULE_CREATE_INFO;
    createInfo.codeSize = code.size();
    createInfo.pCode = reinterpret_cast<const uint32_t*>(code.data());
    if(vkCreateShaderModule(_device.device(), &createInfo, nullptr, shaderModule) != VK_SUCCESS)
    {
        throw std::runtime_error("failed to create shader module");
    }
}

std::vector<char> LvePipeline::readFile(const std::string& filePath)
{
    std::ifstream file {filePath,std::ios::ate | std::ios::binary};
    if(!file.is_open())
    {
        throw std::runtime_error("failed to open file:" + filePath);
    }
    size_t fileSize = static_cast<size_t>(file.tellg());
    
    std::vector<char> buffer(fileSize);
    
    file.seekg(0);
    file.read(buffer.data(),fileSize);
    file.close();
    return buffer;
}

PipelineConfigInfo LvePipeline::defaultPipelineConfigInfo(uint32_t width,uint32_t height)
{
    PipelineConfigInfo configInfo {};
    
    // primitive assembly
    configInfo.inputAssemblyInfo.sType = VK_STRUCTURE_TYPE_PIPELINE_INPUT_ASSEMBLY_STATE_CREATE_INFO;
    configInfo.inputAssemblyInfo.topology = VK_PRIMITIVE_TOPOLOGY_TRIANGLE_LIST;
    configInfo.inputAssemblyInfo.primitiveRestartEnable = VK_FALSE;
    
    // viewport
    configInfo.viewport.x = 0.0f;
    configInfo.viewport.y = 0.0f;
    configInfo.viewport.width = static_cast<float>(width);
    configInfo.viewport.height = static_cast<float>(height);
    configInfo.viewport.minDepth = 0.0f;
    configInfo.viewport.maxDepth = 1.0f;
    
    // scissor
    configInfo.scissor.offset = {0,0};
    configInfo.scissor.extent = {width,height};
    
//    // viewport & scissor
//    configInfo.viewportInfo.sType = VK_STRUCTURE_TYPE_PIPELINE_VIEWPORT_STATE_CREATE_INFO;
//    configInfo.viewportInfo.viewportCount = 1;      // 有多少个 viewport
//    configInfo.viewportInfo.pViewports = &configInfo.viewport;  // 首个 viewport 指针
//    configInfo.viewportInfo.scissorCount = 1;       // 有多少个 scissor
//    configInfo.viewportInfo.pScissors = &configInfo.scissor;    // 首个 scissor 指针
    
    // rasterization
    configInfo.rasterizationInfo.sType = VK_STRUCTURE_TYPE_PIPELINE_RASTERIZATION_STATE_CREATE_INFO;
    configInfo.rasterizationInfo.depthClampEnable = VK_FALSE;   // 是否强制把 z 限制在 [0,1]
    configInfo.rasterizationInfo.rasterizerDiscardEnable = VK_FALSE;
    configInfo.rasterizationInfo.polygonMode = VK_POLYGON_MODE_FILL;
    configInfo.rasterizationInfo.lineWidth = 1.0f;
    configInfo.rasterizationInfo.cullMode = VK_CULL_MODE_NONE;
    configInfo.rasterizationInfo.frontFace = VK_FRONT_FACE_CLOCKWISE;
    configInfo.rasterizationInfo.depthBiasEnable = VK_FALSE;
    configInfo.rasterizationInfo.depthBiasConstantFactor = 0.0f;    // optional
    configInfo.rasterizationInfo.depthBiasClamp = 0.0f;             // optional
    configInfo.rasterizationInfo.depthBiasSlopeFactor = 0.0f;       // optional
    
    // multiple samples 多重采样, 处理集合边缘, 抗锯齿设置
    configInfo.multiSampleInfo.sType = VK_STRUCTURE_TYPE_PIPELINE_MULTISAMPLE_STATE_CREATE_INFO;
    configInfo.multiSampleInfo.sampleShadingEnable = VK_FALSE;
    configInfo.multiSampleInfo.rasterizationSamples = VK_SAMPLE_COUNT_1_BIT;
    configInfo.multiSampleInfo.minSampleShading = 1.0f;             // optional
    configInfo.multiSampleInfo.pSampleMask = nullptr;               // optional
    configInfo.multiSampleInfo.alphaToCoverageEnable = VK_FALSE;    // optional
    configInfo.multiSampleInfo.alphaToOneEnable = VK_FALSE;         // optional
    
    // color blend
    configInfo.colorBlendAttachment.colorWriteMask =
        VK_COLOR_COMPONENT_R_BIT |
        VK_COLOR_COMPONENT_G_BIT |
        VK_COLOR_COMPONENT_B_BIT |
        VK_COLOR_COMPONENT_A_BIT;
    configInfo.colorBlendAttachment.blendEnable = VK_FALSE;     // 是否启用 blend
    configInfo.colorBlendAttachment.srcColorBlendFactor = VK_BLEND_FACTOR_ONE;
    configInfo.colorBlendAttachment.dstColorBlendFactor = VK_BLEND_FACTOR_ZERO;
    configInfo.colorBlendAttachment.colorBlendOp = VK_BLEND_OP_ADD;
    configInfo.colorBlendAttachment.srcAlphaBlendFactor = VK_BLEND_FACTOR_ONE;
    configInfo.colorBlendAttachment.dstAlphaBlendFactor = VK_BLEND_FACTOR_ZERO;
    configInfo.colorBlendAttachment.alphaBlendOp = VK_BLEND_OP_ADD;
    
    configInfo.colorBlendInfo.sType = VK_STRUCTURE_TYPE_PIPELINE_COLOR_BLEND_STATE_CREATE_INFO;
    configInfo.colorBlendInfo.logicOpEnable = VK_FALSE; // ?
    configInfo.colorBlendInfo.logicOp = VK_LOGIC_OP_COPY;   // optional
    configInfo.colorBlendInfo.attachmentCount = 1;  // 有多少个 attachments
    configInfo.colorBlendInfo.pAttachments = &configInfo.colorBlendAttachment;  // 首个 color attachment 指针
    configInfo.colorBlendInfo.blendConstants[0] = 0.0f;     // optional
    configInfo.colorBlendInfo.blendConstants[1] = 0.0f;     // optional
    configInfo.colorBlendInfo.blendConstants[2] = 0.0f;     // optional
    configInfo.colorBlendInfo.blendConstants[3] = 0.0f;     // optional
    
    // depth stencil
    configInfo.depthStencilInfo.sType = VK_STRUCTURE_TYPE_PIPELINE_DEPTH_STENCIL_STATE_CREATE_INFO;
    configInfo.depthStencilInfo.depthTestEnable = VK_TRUE;
    configInfo.depthStencilInfo.depthWriteEnable = VK_TRUE;
    configInfo.depthStencilInfo.depthCompareOp = VK_COMPARE_OP_LESS;
    configInfo.depthStencilInfo.depthBoundsTestEnable = VK_FALSE;
    configInfo.depthStencilInfo.minDepthBounds = 0.0f;  // optional
    configInfo.depthStencilInfo.maxDepthBounds = 1.0f;  // optional
    configInfo.depthStencilInfo.stencilTestEnable = VK_FALSE;
    configInfo.depthStencilInfo.front = {};             // optional
    configInfo.depthStencilInfo.back = {};              // optional
    

    return configInfo;
}
}
