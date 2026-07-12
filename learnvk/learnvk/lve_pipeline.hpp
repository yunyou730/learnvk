#pragma once
#include <string>
#include <vector>
#include "lve_device.hpp"

namespace lve
{

struct PipelineConfigInfo {
    /*
     View port & scissor
     */
    VkViewport viewport;
    VkRect2D scissor;
//    VkPipelineViewportStateCreateInfo viewportInfo;
    
    // Primitive Assembly
    VkPipelineInputAssemblyStateCreateInfo inputAssemblyInfo;
    
    // Rasterization
    VkPipelineRasterizationStateCreateInfo rasterizationInfo;
    
    // Multi Sample
    VkPipelineMultisampleStateCreateInfo multiSampleInfo;
    
    // Color attachment
    VkPipelineColorBlendAttachmentState colorBlendAttachment;
    
    // Blend
    VkPipelineColorBlendStateCreateInfo colorBlendInfo;
    
    // Depth Stencil
    VkPipelineDepthStencilStateCreateInfo depthStencilInfo;
    
    // layout, render pass
    VkPipelineLayout pipelineLayout = nullptr;
    VkRenderPass renderPass = nullptr;
    uint32_t subpass = 0;
};

class LvePipeline
{
public:
    LvePipeline(LveDevice& device,
                const std::string& vertPath,
                const std::string& fragPath,
                const PipelineConfigInfo& configInfo);
    
    ~LvePipeline();
    
    LvePipeline(const LvePipeline&) = delete;
    LvePipeline& operator=(const LvePipeline&) = delete;
    
    void bind(VkCommandBuffer commandBuffer);
    
public:
    static PipelineConfigInfo defaultPipelineConfigInfo(uint32_t width,uint32_t height);
    
private:
    static std::vector<char> readFile(const std::string& filePath);
    void createGraphicsPipeline(const std::string& vertPath,
                                const std::string& fragPath,
                                const PipelineConfigInfo& configInfo);
    
    void createShaderModule(const std::vector<char>& code,VkShaderModule* shaderModule);
    
private:
    LveDevice& _device;
    VkPipeline _graphicsPipeline;
    VkShaderModule _vertShaderModule;
    VkShaderModule _fragShaderModule;
};
}
