#pragma once

#include "artcode_instance.hpp"
#include <glm/glm.hpp>
#include <vector>
#include <vulkan/vulkan_raii.hpp>

class ArtcodeBuffer {
  public:
    ArtcodeBuffer(const vk::raii::PhysicalDevice& phys_device,
                  const vk::raii::Device& device, const vk::raii::Queue& graphics_queue,
                  const vk::raii::CommandPool&                command_pool,
                  const vk::raii::DescriptorSetLayout&        artboard_set_layout,
                  const std::vector<vk::raii::DescriptorSet>& artboard_descriptor_sets,
                  const std::vector<vk::raii::DescriptorSet>& artcode_descriptor_sets,
                  const vk::raii::Pipeline&                   artboard_pipeline,
                  const vk::raii::PipelineLayout&             artboard_layout,
                  const vk::raii::Pipeline&                   artcode_pipeline,
                  const vk::raii::PipelineLayout&             artcode_layout);

    std::vector<vk::raii::Buffer>       distort_ssbo_buffers  = {};
    std::vector<vk::raii::DeviceMemory> distort_ssbo_memories = {};

    std::vector<vk::raii::Buffer>       pen_ssbo_buffers  = {};
    std::vector<vk::raii::DeviceMemory> pen_ssbo_memories = {};

    std::vector<std::vector<DistortPos>> distort_data   = {};
    std::vector<std::vector<PHandle>>    pen_data       = {};
    std::vector<PushConstants>           push_constants = {};

    vk::raii::Image        artboard_image                 = nullptr;
    vk::raii::DeviceMemory artboard_image_memory          = nullptr;
    vk::raii::ImageView    artboard_image_views           = nullptr;
    vk::raii::DeviceMemory artboard_uniform_buffer_memory = nullptr;
    vk::raii::Buffer       artboard_uniform_buffer        = nullptr;

    void* artboard_uniform_buffer_mapped = nullptr;

    vk::Extent3D artboard_extent = {0, 0, 1};

    void create_distort_ssbo_buffer();

    void create_pen_ssbo_buffer();

    void create_artboard_image();

    void create_artboard_image_views();

    void create_artboard_buffer();

    void export_image_descriptor_set();

    void buffer_update_descriptor();

    [[nodiscard]]
    vk::raii::DeviceMemory create_export_image_buffer(const vk::DeviceSize image_size);

  private:
    const vk::raii::PhysicalDevice& phys_device;
    const vk::raii::Device&         device;
    const vk::raii::Queue&          graphics_queue;
    const vk::raii::CommandPool&    command_pool;

    const vk::raii::DescriptorSetLayout&        artboard_set_layout;
    const std::vector<vk::raii::DescriptorSet>& artboard_descriptor_sets;
    const std::vector<vk::raii::DescriptorSet>& artcode_descriptor_sets;
    const vk::raii::Pipeline&                   artboard_pipeline;
    const vk::raii::PipelineLayout&             artboard_layout;
    const vk::raii::Pipeline&                   artcode_pipeline;
    const vk::raii::PipelineLayout&             artcode_layout;

    vk::raii::DescriptorPool export_image_descriptor_pool = nullptr;

    std::vector<vk::raii::DescriptorSet> exported_image_descriptor_sets = {};

    void create_artboard_image_memory();

    void record_artboard_draw(const vk::raii::CommandBuffer& cmd);

    uint32_t find_memory_type(uint32_t type_filter, vk::MemoryPropertyFlags properties);
};
