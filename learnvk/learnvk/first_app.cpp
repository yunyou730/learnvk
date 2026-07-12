#include "first_app.hpp"
#include <stdexcept>
#include <array>

// Windows:用来拿到 exe 自己的真实路径,绕过"工作目录"问题
#ifdef _WIN32
  #include <Windows.h>
  #include <filesystem>
#endif

namespace lve
{

#ifdef _WIN32
// 拿当前 exe 所在目录,跟 std::filesystem::current_path() (工作目录) 无关
static std::filesystem::path getExecutableDir()
{
    wchar_t buffer[MAX_PATH];
    DWORD len = GetModuleFileNameW(nullptr, buffer, MAX_PATH);
    return std::filesystem::path(std::wstring(buffer, len)).parent_path();
}
#endif

FirstApp::FirstApp()
{
    loadModels();
    createPipelineLayout();
    createPipeline();
    createCommandBuffers();
}

FirstApp::~FirstApp()
{
    vkDestroyPipelineLayout(_device.device(), _pipelineLayout, nullptr);
    
}


void FirstApp::loadModels()
{
    std::vector<LveModel::Vertex> vertices {
        {{ 0.0f,-0.5f},{1.0f,0.0f,0.0f}},
        {{ 0.5f, 0.5f},{0.0f,1.0f,0.0f}},
        {{-0.5f, 0.5f},{0.0f,0.0f,1.0f}},
    };
    
    _model = std::make_unique<LveModel>(_device,vertices);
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

    // 从 exe 所在目录拼 shader 路径,不依赖工作目录
    // .spv 应该放在 <exe_dir>/shaders/ 下 (PostBuildEvent 会自动拷贝)
#ifdef _WIN32
    auto shaderDir = getExecutableDir() / "shaders";
    auto vertPath = (shaderDir / "simple_vert.vert.spv").string();
    auto fragPath = (shaderDir / "simple_frag.frag.spv").string();
#else
    // Mac / Linux 保留原来的相对路径行为
//    std::string vertPath = "shaders/simple_vert.vert.spv";
//    std::string fragPath = "shaders/simple_frag.frag.spv";
    std::string vertPath = "shaders/simple_vert_v2.vert.spv";
    std::string fragPath = "shaders/simple_frag_v2.frag.spv";
#endif

    _pipeline = std::make_unique<LvePipeline>(_device, vertPath, fragPath, pipelineConfig);
}

void FirstApp::createCommandBuffers()
{
    _commandBuffers.resize(_swapChain.imageCount());
    
    VkCommandBufferAllocateInfo allocInfo {};
    allocInfo.sType = VK_STRUCTURE_TYPE_COMMAND_BUFFER_ALLOCATE_INFO;
    allocInfo.level = VK_COMMAND_BUFFER_LEVEL_PRIMARY;
    allocInfo.commandPool = _device.getCommandPool();
    allocInfo.commandBufferCount = static_cast<uint32_t>(_commandBuffers.size());
    
    if(vkAllocateCommandBuffers(_device.device(),&allocInfo,_commandBuffers.data()) != VK_SUCCESS)
    {
        throw std::runtime_error("failed to allocate command buffers!");
    }
    
    for(int i = 0;i < _commandBuffers.size();i++)
    {
        VkCommandBufferBeginInfo beginInfo {};
        beginInfo.sType = VK_STRUCTURE_TYPE_COMMAND_BUFFER_BEGIN_INFO;
        if(vkBeginCommandBuffer(_commandBuffers[i],&beginInfo) != VK_SUCCESS)
        {
            throw std::runtime_error("failed to begin recording command buffer");
        }
        
        VkRenderPassBeginInfo renderPassInfo {};
        renderPassInfo.sType = VK_STRUCTURE_TYPE_RENDER_PASS_BEGIN_INFO;
        renderPassInfo.renderPass = _swapChain.getRenderPass();
        renderPassInfo.framebuffer = _swapChain.getFrameBuffer(i);
        renderPassInfo.renderArea.offset = {0,0};
        renderPassInfo.renderArea.extent = _swapChain.getSwapChainExtent();
        
        std::array<VkClearValue,2> clearValues {};
        clearValues[0].color = {0.1f,0.1f,0.1f,1.0f};
        clearValues[1].depthStencil = {1.0f,0};
        renderPassInfo.clearValueCount = static_cast<uint32_t>(clearValues.size());
        renderPassInfo.pClearValues = clearValues.data();
        
        // 渲染指令
        vkCmdBeginRenderPass(_commandBuffers[i],&renderPassInfo, VK_SUBPASS_CONTENTS_INLINE);
        _pipeline->bind(_commandBuffers[i]);
        _model->bind(_commandBuffers[i]);    //bind model 的 command buffer
        _model->draw(_commandBuffers[i]);    //用 model 来绘制,而不是代码里写死的顶点数

//        vkCmdDraw(_commandBuffers[i], 3, 1, 0, 0);   真正的 drawcall. 3个顶点,1个索引,顶点从0开始,索引从0开始
        
        // 完成 cmdbuffer 录入
        vkCmdEndRenderPass(_commandBuffers[i]);
        if(vkEndCommandBuffer(_commandBuffers[i]) != VK_SUCCESS)
        {
            throw std::runtime_error("failed to recording command buffer!");
        }
        
    }
    
}

void FirstApp::drawFrame()
{
    uint32_t imageIndex;
    auto result = _swapChain.acquireNextImage(&imageIndex);
    
    if(result != VK_SUCCESS && result != VK_SUBOPTIMAL_KHR)
    {
        throw std::runtime_error("failed to acquire swap chain image!");
    }
    
    result = _swapChain.submitCommandBuffers(&_commandBuffers[imageIndex], &imageIndex);
    if(result != VK_SUCCESS)
    {
        throw std::runtime_error("failed to present swap chain image!");
    }
}

void FirstApp::run()
{
    while(!_window.shouldClose())
    {
        glfwPollEvents();
        drawFrame();
    }
    vkDeviceWaitIdle(_device.device());
}

}
