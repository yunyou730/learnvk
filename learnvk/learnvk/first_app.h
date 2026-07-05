#pragma once

#include "lve_window.hpp"
#include "lve_pipeline.hpp"
#include "lve_device.hpp"
#include "lve_swap_chain.hpp"

#include <memory>
#include <vector>

namespace lve {
class FirstApp
{
public:
    static constexpr int WIDTH = 800;
    static constexpr int HEIGHT = 600;
    
    FirstApp();
    ~FirstApp();
    
    FirstApp(const FirstApp&) = delete;
    FirstApp operator=(const FirstApp&) = delete;
    
    void run();
    
private:
    void createPipelineLayout();
    void createPipeline();
    void createCommandBuffers();
    void drawFrame();
    
private:
    LveWindow _window { WIDTH,HEIGHT,"Hello Vulkan!"};
    
    LveDevice _device {_window};
    LveSwapChain _swapChain {_device,_window.getExtent()};
    
    std::unique_ptr<LvePipeline> _pipeline;
    VkPipelineLayout _pipelineLayout;
    std::vector<VkCommandBuffer> _commandBuffers;
//    LvePipeline _pipeline {_device,
//        "simple_vert.vert.spv",
//        "simple_frag.frag.spv",
//        LvePipeline::defaultPipelineConfigInfo(WIDTH,HEIGHT)};
};
}

