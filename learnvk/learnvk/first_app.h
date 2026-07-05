#pragma once

#include "lve_window.hpp"
#include "lve_pipeline.hpp"
#include "lve_device.hpp"

namespace lve {
class FirstApp
{
public:
    static constexpr int WIDTH = 800;
    static constexpr int HEIGHT = 600;
    
    void run();
private:
    LveWindow _window { WIDTH,HEIGHT,"Hello Vulkan!"};
    
    LveDevice _device {_window};
    LvePipeline _pipeline {_device,
        "simple_vert.vert.spv",
        "simple_frag.frag.spv",
        LvePipeline::defaultPipelineConfigInfo(WIDTH,HEIGHT)};
//    LvePipeline::defaultPipelineConfigInfo(WIDTH,HEIGHT);
//    LvePipeline _pipeline {};
};
}

