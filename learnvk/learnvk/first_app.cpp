#include "first_app.h"
#include <stdexcept>

namespace lve
{

FirstApp::FirstApp()
{
    createPipelineLayout();
    createPipeline();
    createCommandBuffers();
}

FirstApp::~FirstApp()
{
    vkDestroyPipelineLayout(_device.device(), _pipelineLayout, nullptr);
    
}

void FirstApp::createPipelineLayout()
{
    VkPipelineLayoutCreateInfo pipelineLayoutInfo {};
    pipelineLayoutInfo.sType = VK_STRUCTURE_TYPE_PIPELINE_LAYOUT_CREATE_INFO;
    pipelineLayoutInfo.setLayoutCount = 0;
    pipelineLayoutInfo.pSetLayouts = nullptr;
    pipelineLayoutInfo.pushConstantRangeCount = 0;
    pipelineLayoutInfo.pPushConstantRanges = nullptr;
    
    if(vkCreatePipelineLayout(_device.device(),&pipelineLayoutInfo,nullptr,&_pipelineLayout) != VK_SUCCESS)
    {
        throw std::runtime_error("failed to create pipeline layout!");
    }
}

void FirstApp::createPipeline()
{
    auto pipelineConfig = LvePipeline::defaultPipelineConfigInfo(_swapChain.width(),_swapChain.height());
    pipelineConfig.renderPass = _swapChain.getRenderPass();
    pipelineConfig.pipelineLayout = _pipelineLayout;
    _pipeline = std::make_unique<LvePipeline>(_device, "simple_vert.vert.spv", "simple_frag.frag.spv", pipelineConfig);
}

void FirstApp::createCommandBuffers()
{
    
}

void FirstApp::drawFrame()
{
    
}

void FirstApp::run()
{
    while(!_window.shouldClose())
    {
        glfwPollEvents();
    }
}

}
