#pragma once

#define GLFW_INCLUDE_VULKAN
#include <GLFW/glfw3.h>

//#include <iostream>
#include <string>

namespace lve
{
class LveWindow
{
    
public:
    LveWindow(int w,int h,const std::string& name);
    ~LveWindow();
    
    LveWindow(const LveWindow&) = delete;
    LveWindow& operator=(const LveWindow&) = delete;
    
    bool shouldClose();
    VkExtent2D getExtent() { return {static_cast<uint32_t>(_width),static_cast<uint32_t>(_height)};}
    void createWindowSurface(VkInstance instance, VkSurfaceKHR* surface);
    
private:
    void initWindow();
    
private:
    GLFWwindow* _window;
    
private:
    int _width;
    int _height;
    
    std::string _windowName;
    
};
}
