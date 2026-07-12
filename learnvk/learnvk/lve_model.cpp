#include "lve_model.hpp"

#include <cassert>
#include <cstddef>

namespace lve
{
LveModel::LveModel(LveDevice& device,const std::vector<Vertex>& vertices)
    :_device(device)
{
    createVertexBuffers(vertices);
}

LveModel::~LveModel()
{
    vkDestroyBuffer(_device.device(),_vertexBuffer,nullptr);
    vkFreeMemory(_device.device(), _vertexBufferMemory,nullptr);
}


void LveModel::createVertexBuffers(const std::vector<Vertex>& vertices)
{
    _vertexCount = static_cast<uint32_t>(vertices.size());
    assert(_vertexCount >= 3 && "Vertex count must be at least 3");
    
    // 计算 buffer 所需要的 size
    VkDeviceSize bufferSize = sizeof(vertices[0]) * _vertexCount;
    
    // create buffer
    _device.createBuffer(bufferSize,
                         VK_BUFFER_USAGE_VERTEX_BUFFER_BIT,     // buffer
                         VK_MEMORY_PROPERTY_HOST_VISIBLE_BIT | VK_MEMORY_PROPERTY_HOST_COHERENT_BIT,    // buffer memory
                         _vertexBuffer,
                         _vertexBufferMemory);
    
    
    // 把 CPU内存数据 ,传输到 GPU 上
    void* data;
    vkMapMemory(_device.device(), _vertexBufferMemory, 0, bufferSize, 0, &data);
    memcpy(data,vertices.data(),static_cast<size_t>(bufferSize));
    vkUnmapMemory(_device.device(), _vertexBufferMemory);
    
}


void LveModel::bind(VkCommandBuffer commandBuffer)
{
    VkBuffer buffers[] = {_vertexBuffer};
    VkDeviceSize offsets[] = {0};
    // commandbuffer, 偏移 其实绑定的索引，  binding Count 是 绑定数量, 缓冲区数组指针VkBuffer handles, 每个缓冲区内存偏移量(bytes字节)
    // 一次绑定之后, 后续 vkCmdDraw 会沿用, 直刀重新绑定
    vkCmdBindVertexBuffers(commandBuffer, 0, 1, buffers, offsets);
}

void LveModel::draw(VkCommandBuffer commandBuffer)
{
    // parameters:
    // commandBuffer, vertex count, instance count, first vertex, first indice
    vkCmdDraw(commandBuffer,_vertexCount,1,0,0);
}



std::vector<VkVertexInputBindingDescription> LveModel::Vertex::getBindingDescriptions()
{
    std::vector<VkVertexInputBindingDescription> bindingDescriptions(1);
    
    bindingDescriptions[0].binding = 0;
    bindingDescriptions[0].stride = sizeof(Vertex);
    bindingDescriptions[0].inputRate = VK_VERTEX_INPUT_RATE_VERTEX;
    
    return bindingDescriptions;
}

std::vector<VkVertexInputAttributeDescription> LveModel::Vertex::getAttributeDescriptions()
{
    std::vector<VkVertexInputAttributeDescription> attributeDescriptions(2);
    
    attributeDescriptions[0].binding = 0;
    attributeDescriptions[0].location = 0;
    attributeDescriptions[0].format = VK_FORMAT_R32G32_SFLOAT;  // vec2
    attributeDescriptions[0].offset = offsetof(Vertex, position);

    attributeDescriptions[1].binding = 0;
    attributeDescriptions[1].location = 1;
    attributeDescriptions[1].format = VK_FORMAT_R32G32B32_SFLOAT;   // vec3
    attributeDescriptions[1].offset = offsetof(Vertex, color);
    
    return attributeDescriptions;
}

}





