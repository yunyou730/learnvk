#pragma once
#include <string>
#include <vector>
#include "lve_device.hpp"

namespace lve
{

struct PipelineConfigInfo {};


class LvePipeline
{
public:
    LvePipeline(LveDevice& device,
                const std::string& vertPath,
                const std::string& fragPath,
                const PipelineConfigInfo& configInfo);
    
    ~LvePipeline();
    
    LvePipeline(const LvePipeline&) = delete;
    void operator=(const LvePipeline&) = delete;
    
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
