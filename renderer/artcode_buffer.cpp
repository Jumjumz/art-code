#include "artcode_buffer.hpp"
#include "transition_image.hpp"
#include "vk_types.hpp"
#include <cstring>

ArtcodeBuffer::ArtcodeBuffer(
    const vk::raii::PhysicalDevice& phys_device, const vk::raii::Device& device,
    const vk::raii::Queue& graphics_queue, const vk::raii::CommandPool& command_pool,
    const vk::raii::DescriptorSetLayout&        artboard_set_layout,
    const std::vector<vk::raii::DescriptorSet>& artboard_descriptor_sets,
    const std::vector<vk::raii::DescriptorSet>& artcode_descriptor_sets,
    const vk::raii::Pipeline&                   artboard_pipeline,
    const vk::raii::PipelineLayout&             artboard_layout,
    const vk::raii::Pipeline&                   artcode_pipeline,
    const vk::raii::PipelineLayout&             artcode_layout)
    : phys_device(phys_device),
      device(device),
      graphics_queue(graphics_queue),
      command_pool(command_pool),
      artboard_set_layout(artboard_set_layout),
      artboard_descriptor_sets(artboard_descriptor_sets),
      artcode_descriptor_sets(artcode_descriptor_sets),
      artboard_pipeline(artboard_pipeline),
      artboard_layout(artboard_layout),
      artcode_pipeline(artcode_pipeline),
      artcode_layout(artcode_layout) {};

void ArtcodeBuffer::create_distort_ssbo_buffer() {
    // create buffer per instance
    std::vector<vk::DescriptorBufferInfo> ssbo_infos = {};
    std::vector<vk::WriteDescriptorSet>   writes     = {};

    // reserve size to avoid seg faults
    const auto dist_size = this->distort_data.size();
    ssbo_infos.reserve(dist_size);
    writes.reserve(dist_size);

    // creates ssbo buffer per shape instance, meaning every shape has an attached ssbo buffer
    for (size_t i = 0; i < dist_size; i++) {
        vk::BufferCreateInfo buffer_info{};
        buffer_info.size = sizeof(this->distort_data[i][0]) * this->distort_data[i].size();
        buffer_info.usage       = vk::BufferUsageFlagBits::eStorageBuffer;
        buffer_info.sharingMode = vk::SharingMode::eExclusive;

        this->distort_ssbo_buffers.push_back(
            vk::raii::Buffer{this->device, buffer_info, nullptr});

        vk::MemoryRequirements mem_req =
            this->distort_ssbo_buffers[i].getMemoryRequirements();

        vk::MemoryAllocateInfo mem_alloc_info{};
        mem_alloc_info.allocationSize  = mem_req.size;
        mem_alloc_info.memoryTypeIndex = find_memory_type(
            mem_req.memoryTypeBits, vk::MemoryPropertyFlagBits::eHostVisible |
                                        vk::MemoryPropertyFlagBits::eHostCoherent);

        this->distort_ssbo_memories.push_back(
            vk::raii::DeviceMemory{this->device, mem_alloc_info, nullptr});

        this->distort_ssbo_buffers[i].bindMemory(this->distort_ssbo_memories[i], 0);

        // map memory
        void* map_memory = this->distort_ssbo_memories[i].mapMemory(0, buffer_info.size);

        memcpy(map_memory, this->distort_data[i].data(), buffer_info.size);

        this->distort_ssbo_memories[i].unmapMemory();

        // write to the buffer per instance
        vk::DescriptorBufferInfo ssbo_info{};
        ssbo_info.buffer = *this->distort_ssbo_buffers[i];
        ssbo_info.offset = 0;
        ssbo_info.range  = buffer_info.size;

        ssbo_infos.push_back(ssbo_info);

        vk::WriteDescriptorSet write{};
        write.dstSet          = *this->artcode_descriptor_sets[i];
        write.dstBinding      = 1;
        write.dstArrayElement = 0;
        write.descriptorCount = 1;
        write.descriptorType  = vk::DescriptorType::eStorageBuffer;
        write.pBufferInfo     = &ssbo_infos[i];

        writes.push_back(write);
    }
    // update descriptor sets for entire writes
    this->device.updateDescriptorSets(writes, {});
};

void ArtcodeBuffer::create_pen_ssbo_buffer() {
    // create buffer per instance
    std::vector<vk::DescriptorBufferInfo> ssbo_infos = {};
    std::vector<vk::WriteDescriptorSet>   writes     = {};

    // reserve size to avoid seg faults
    const auto pen_size = this->pen_data.size();
    ssbo_infos.reserve(pen_size);
    writes.reserve(pen_size);

    // creates pen ssbo buffer
    for (size_t i = 0; i < pen_size; i++) {
        vk::BufferCreateInfo buffer_info{};
        buffer_info.size        = sizeof(this->pen_data[i][0]) * this->pen_data[i].size();
        buffer_info.usage       = vk::BufferUsageFlagBits::eStorageBuffer;
        buffer_info.sharingMode = vk::SharingMode::eExclusive;

        this->pen_ssbo_buffers.push_back(
            vk::raii::Buffer{this->device, buffer_info, nullptr});

        vk::MemoryRequirements mem_req = this->pen_ssbo_buffers[i].getMemoryRequirements();

        vk::MemoryAllocateInfo mem_alloc_info{};
        mem_alloc_info.allocationSize  = mem_req.size;
        mem_alloc_info.memoryTypeIndex = find_memory_type(
            mem_req.memoryTypeBits, vk::MemoryPropertyFlagBits::eHostVisible |
                                        vk::MemoryPropertyFlagBits::eHostCoherent);

        this->pen_ssbo_memories.push_back(
            vk::raii::DeviceMemory{this->device, mem_alloc_info, nullptr});

        this->pen_ssbo_buffers[i].bindMemory(this->pen_ssbo_memories[i], 0);

        // map memory
        void* map_memory = this->pen_ssbo_memories[i].mapMemory(0, buffer_info.size);

        memcpy(map_memory, this->pen_data[i].data(), buffer_info.size);

        this->pen_ssbo_memories[i].unmapMemory();

        // write to the buffer per instance
        vk::DescriptorBufferInfo ssbo_info{};
        ssbo_info.buffer = *this->pen_ssbo_buffers[i];
        ssbo_info.offset = 0;
        ssbo_info.range  = buffer_info.size;

        ssbo_infos.push_back(ssbo_info);

        vk::WriteDescriptorSet write{};
        write.dstSet          = *this->artcode_descriptor_sets[i];
        write.dstBinding      = 2;
        write.dstArrayElement = 0;
        write.descriptorCount = 1;
        write.descriptorType  = vk::DescriptorType::eStorageBuffer;
        write.pBufferInfo     = &ssbo_infos[i];

        writes.push_back(write);
    }
    // update descriptor sets for entire writes
    this->device.updateDescriptorSets(writes, {});
};

void ArtcodeBuffer::create_artboard_image() {
    vk::ImageCreateInfo image_info{};
    image_info.imageType     = vk::ImageType::e2D;
    image_info.format        = vk::Format::eR8G8B8A8Srgb;
    image_info.extent        = this->artboard_extent;
    image_info.mipLevels     = 1;
    image_info.arrayLayers   = 1;
    image_info.samples       = vk::SampleCountFlagBits::e1;
    image_info.tiling        = vk::ImageTiling::eOptimal;
    image_info.usage         = vk::ImageUsageFlagBits::eColorAttachment |
                               vk::ImageUsageFlagBits::eSampled |
                               vk::ImageUsageFlagBits::eTransferSrc;
    image_info.initialLayout = vk::ImageLayout::eUndefined;

    this->artboard_image = vk::raii::Image{this->device, image_info, nullptr};

    create_artboard_image_memory();
};

void ArtcodeBuffer::create_artboard_image_memory() {
    auto mem_req = this->artboard_image.getMemoryRequirements();

    vk::MemoryAllocateInfo alloc_info{};
    alloc_info.allocationSize = mem_req.size;
    alloc_info.memoryTypeIndex =
        find_memory_type(mem_req.memoryTypeBits, vk::MemoryPropertyFlagBits::eDeviceLocal);

    this->artboard_image_memory = vk::raii::DeviceMemory{this->device, alloc_info, nullptr};
    // destroy old memory
    this->artboard_image.bindMemory(this->artboard_image_memory, 0);
};

void ArtcodeBuffer::create_artboard_image_views() {
    const auto image_format = vk::Format::eR8G8B8A8Srgb;

    vk::ImageViewCreateInfo image_view_info{};
    image_view_info.format                          = image_format;
    image_view_info.image                           = *this->artboard_image;
    image_view_info.viewType                        = vk::ImageViewType::e2D;
    image_view_info.subresourceRange.aspectMask     = vk::ImageAspectFlagBits::eColor;
    image_view_info.subresourceRange.baseMipLevel   = 0;
    image_view_info.subresourceRange.levelCount     = 1;
    image_view_info.subresourceRange.baseArrayLayer = 0;
    image_view_info.subresourceRange.layerCount     = 1;

    this->artboard_image_views =
        vk::raii::ImageView{this->device, image_view_info, nullptr};
};

void ArtcodeBuffer::create_artboard_buffer() {
    vk::BufferCreateInfo buffer_info{};
    buffer_info.size        = sizeof(ArtboardBuffer);
    buffer_info.usage       = vk::BufferUsageFlagBits::eUniformBuffer;
    buffer_info.sharingMode = vk::SharingMode::eExclusive;

    this->artboard_uniform_buffer = vk::raii::Buffer{this->device, buffer_info, nullptr};

    // allocate memory to the uniform buffer
    vk::MemoryRequirements mem_requirements =
        this->artboard_uniform_buffer.getMemoryRequirements();

    vk::MemoryAllocateInfo mem_alloc_info{};
    mem_alloc_info.allocationSize  = mem_requirements.size;
    mem_alloc_info.memoryTypeIndex = find_memory_type(
        mem_requirements.memoryTypeBits, vk::MemoryPropertyFlagBits::eHostVisible |
                                             vk::MemoryPropertyFlagBits::eHostCoherent);

    this->artboard_uniform_buffer_memory =
        vk::raii::DeviceMemory{this->device, mem_alloc_info, nullptr};

    this->artboard_uniform_buffer.bindMemory(this->artboard_uniform_buffer_memory, 0);

    this->artboard_uniform_buffer_mapped =
        this->artboard_uniform_buffer_memory.mapMemory(0, sizeof(ArtboardBuffer));
};

void ArtcodeBuffer::export_image_descriptor_set() {
    // create descriptor pool first
    std::array<vk::DescriptorPoolSize, 1> pool_size = {
        vk::DescriptorPoolSize{vk::DescriptorType::eUniformBuffer, 1}};

    vk::DescriptorPoolCreateInfo pool_info{};
    pool_info.flags         = vk::DescriptorPoolCreateFlagBits::eFreeDescriptorSet;
    pool_info.maxSets       = 1;
    pool_info.poolSizeCount = static_cast<uint32_t>(pool_size.size());
    pool_info.pPoolSizes    = pool_size.data();

    this->export_image_descriptor_pool =
        vk::raii::DescriptorPool{this->device, pool_info, nullptr};

    // create descriptor set
    std::vector<vk::DescriptorSetLayout> layouts(1, *this->artboard_set_layout);

    vk::DescriptorSetAllocateInfo set_alloc_info{};
    set_alloc_info.descriptorPool     = *this->export_image_descriptor_pool;
    set_alloc_info.descriptorSetCount = static_cast<uint32_t>(layouts.size());
    set_alloc_info.pSetLayouts        = layouts.data();

    this->exported_image_descriptor_sets =
        this->device.allocateDescriptorSets(set_alloc_info);
};

// FIXME:this is wrong! should havve its own desctiptor set
void ArtcodeBuffer::buffer_update_descriptor() {
    vk::DescriptorBufferInfo buffer_info{};
    buffer_info.buffer = *this->artboard_uniform_buffer;
    buffer_info.offset = 0;
    buffer_info.range  = sizeof(ArtboardBuffer);

    vk::WriteDescriptorSet write_desc_set{};
    write_desc_set.dstSet          = this->exported_image_descriptor_sets[0];
    write_desc_set.dstBinding      = 0;
    write_desc_set.dstArrayElement = 0;
    write_desc_set.descriptorCount = 1;
    write_desc_set.descriptorType  = vk::DescriptorType::eUniformBuffer;
    write_desc_set.pBufferInfo     = &buffer_info;

    this->device.updateDescriptorSets(write_desc_set, {});
};

// FIXME:should use export image artcode own descriptor set
void ArtcodeBuffer::record_artboard_draw(const vk::raii::CommandBuffer& cmd) {
    transition_image_layout(this->artboard_image, cmd, vk::ImageLayout::eUndefined,
                            vk::ImageLayout::eColorAttachmentOptimal, {},
                            vk::AccessFlagBits2::eColorAttachmentWrite,
                            vk::PipelineStageFlagBits2::eColorAttachmentOutput,
                            vk::PipelineStageFlagBits2::eColorAttachmentOutput,
                            vk::ImageAspectFlagBits::eColor);

    // render artboard
    {
        vk::RenderingAttachmentInfo artboard_attachment_info{};
        artboard_attachment_info.imageView   = *this->artboard_image_views;
        artboard_attachment_info.imageLayout = vk::ImageLayout::eColorAttachmentOptimal;
        artboard_attachment_info.loadOp      = vk::AttachmentLoadOp::eClear;
        artboard_attachment_info.storeOp     = vk::AttachmentStoreOp::eDontCare;
        artboard_attachment_info.clearValue = vk::ClearColorValue{0.0f, 0.0f, 0.0f, 1.0f};

        vk::RenderingInfo artboard_rendering_info{};
        artboard_rendering_info.renderArea.offset = vk::Offset2D{0, 0};
        artboard_rendering_info.renderArea.extent =
            vk::Extent2D{this->artboard_extent.width, this->artboard_extent.height};
        artboard_rendering_info.layerCount           = 1;
        artboard_rendering_info.colorAttachmentCount = 1;
        artboard_rendering_info.pColorAttachments    = &artboard_attachment_info;

        cmd.beginRendering(artboard_rendering_info);

        cmd.bindPipeline(vk::PipelineBindPoint::eGraphics, this->artboard_pipeline);

        cmd.bindDescriptorSets(vk::PipelineBindPoint::eGraphics, this->artboard_layout, 0,
                               *this->artboard_descriptor_sets[0], nullptr);

        // only needs the first index..
        cmd.pushConstants<PushConstants>(*this->artboard_layout,
                                         vk::ShaderStageFlagBits::eFragment, 0,
                                         this->push_constants[0]);

        cmd.setViewport(
            0, vk::Viewport{0.0f, 0.0f, static_cast<float>(this->artboard_extent.width),
                            static_cast<float>(this->artboard_extent.height), 0.0f, 1.0f});
        cmd.setScissor(0, vk::Rect2D{vk::Offset2D{0, 0},
                                     vk::Extent2D{this->artboard_extent.width,
                                                  this->artboard_extent.height}});

        cmd.draw(4, 1, 0, 0);

        cmd.endRendering();
    }

    // render artcode shapes
    {
        vk::RenderingAttachmentInfo artcode_attachment_info{};
        artcode_attachment_info.imageView   = *this->artboard_image_views;
        artcode_attachment_info.imageLayout = vk::ImageLayout::eColorAttachmentOptimal;
        artcode_attachment_info.loadOp      = vk::AttachmentLoadOp::eLoad;
        artcode_attachment_info.storeOp     = vk::AttachmentStoreOp::eStore;

        vk::RenderingInfo artcode_rendering_info{};
        artcode_rendering_info.renderArea.offset = vk::Offset2D{0, 0};
        artcode_rendering_info.renderArea.extent =
            vk::Extent2D{this->artboard_extent.width, this->artboard_extent.height};
        artcode_rendering_info.layerCount           = 1;
        artcode_rendering_info.colorAttachmentCount = 1;
        artcode_rendering_info.pColorAttachments    = &artcode_attachment_info;

        cmd.beginRendering(artcode_rendering_info);

        cmd.setViewport(
            0, vk::Viewport{0.0f, 0.0f, static_cast<float>(this->artboard_extent.width),
                            static_cast<float>(this->artboard_extent.height), 0.0f, 1.0f});
        cmd.setScissor(0, vk::Rect2D{vk::Offset2D{0, 0},
                                     vk::Extent2D{this->artboard_extent.width,
                                                  this->artboard_extent.height}});

        for (size_t i = this->push_constants.size(); i > 0; i--) {
            const auto idx = i - 1;

            cmd.bindPipeline(vk::PipelineBindPoint::eGraphics, this->artcode_pipeline);

            cmd.bindDescriptorSets(vk::PipelineBindPoint::eGraphics, this->artcode_layout,
                                   0, *this->artcode_descriptor_sets[idx], nullptr);

            cmd.pushConstants<PushConstants>(*this->artcode_layout,
                                             vk::ShaderStageFlagBits::eVertex |
                                                 vk::ShaderStageFlagBits::eFragment,
                                             0, this->push_constants[idx]);

            cmd.draw(6, 1, 0, 0);
        }
        cmd.endRendering();
    }

    transition_image_layout(
        this->artboard_image, cmd, vk::ImageLayout::eColorAttachmentOptimal,
        vk::ImageLayout::eShaderReadOnlyOptimal,
        vk::AccessFlagBits2::eColorAttachmentWrite, vk::AccessFlagBits2::eShaderRead,
        vk::PipelineStageFlagBits2::eColorAttachmentOutput,
        vk::PipelineStageFlagBits2::eFragmentShader, vk::ImageAspectFlagBits::eColor);
};

// FIXME:the shapes looks smaller and doesnt match what artboard rendered
[[nodiscard]]
vk::raii::DeviceMemory
ArtcodeBuffer::create_export_image_buffer(const vk::DeviceSize image_size) {
    // wait for gpu to finish its current proccess
    this->device.waitIdle();

    vk::BufferCreateInfo buffer_info{};
    buffer_info.size        = image_size;
    buffer_info.usage       = vk::BufferUsageFlagBits::eTransferDst;
    buffer_info.sharingMode = vk::SharingMode::eExclusive;

    vk::raii::Buffer staging_buffer{this->device, buffer_info, nullptr};

    vk::MemoryRequirements mem_req = staging_buffer.getMemoryRequirements();

    vk::MemoryAllocateInfo mem_alloc_info{};
    mem_alloc_info.allocationSize  = mem_req.size;
    mem_alloc_info.memoryTypeIndex = find_memory_type(
        mem_req.memoryTypeBits, vk::MemoryPropertyFlagBits::eHostVisible |
                                    vk::MemoryPropertyFlagBits::eHostCoherent);

    vk::raii::DeviceMemory staging_memory{this->device, mem_alloc_info, nullptr};

    staging_buffer.bindMemory(staging_memory, 0);

    // create command buffer
    vk::CommandBufferAllocateInfo cmd_alloc_info{};
    cmd_alloc_info.commandPool        = this->command_pool;
    cmd_alloc_info.level              = vk::CommandBufferLevel::ePrimary;
    cmd_alloc_info.commandBufferCount = 1;

    vk::raii::CommandBuffer cmd =
        std::move(this->device.allocateCommandBuffers(cmd_alloc_info).front());

    // begin commands
    vk::CommandBufferBeginInfo cmd_begin_info{};
    cmd_begin_info.flags = vk::CommandBufferUsageFlagBits::eOneTimeSubmit;

    cmd.begin(cmd_begin_info);

    // record and draw the artboard and shapes
    record_artboard_draw(cmd);

    // transition artboard image
    vk::ImageMemoryBarrier barrier{};
    barrier.oldLayout                       = vk::ImageLayout::eShaderReadOnlyOptimal;
    barrier.newLayout                       = vk::ImageLayout::eTransferSrcOptimal;
    barrier.srcQueueFamilyIndex             = vk::QueueFamilyIgnored;
    barrier.dstQueueFamilyIndex             = vk::QueueFamilyIgnored;
    barrier.image                           = *this->artboard_image;
    barrier.subresourceRange.aspectMask     = vk::ImageAspectFlagBits::eColor;
    barrier.subresourceRange.baseMipLevel   = 0;
    barrier.subresourceRange.levelCount     = 1;
    barrier.subresourceRange.baseArrayLayer = 0;
    barrier.subresourceRange.layerCount     = 1;
    barrier.srcAccessMask                   = vk::AccessFlagBits::eShaderRead;
    barrier.dstAccessMask                   = vk::AccessFlagBits::eTransferRead;

    cmd.pipelineBarrier(vk::PipelineStageFlagBits::eFragmentShader,
                        vk::PipelineStageFlagBits::eTransfer, {}, {}, {}, barrier);

    // copy image to buffer
    vk::BufferImageCopy region{};
    region.bufferOffset                    = 0;
    region.bufferRowLength                 = 0;
    region.bufferImageHeight               = 0;
    region.imageSubresource.aspectMask     = vk::ImageAspectFlagBits::eColor;
    region.imageSubresource.mipLevel       = 0;
    region.imageSubresource.baseArrayLayer = 0;
    region.imageSubresource.layerCount     = 1;
    region.imageOffset                     = vk::Offset3D{0, 0, 0};
    region.imageExtent                     = this->artboard_extent;

    cmd.copyImageToBuffer(*this->artboard_image, vk::ImageLayout::eTransferSrcOptimal,
                          *staging_buffer, region);

    // transition again back to gpu
    barrier.image         = *this->artboard_image;
    barrier.oldLayout     = vk::ImageLayout::eTransferSrcOptimal;
    barrier.newLayout     = vk::ImageLayout::eShaderReadOnlyOptimal;
    barrier.srcAccessMask = vk::AccessFlagBits::eTransferRead;
    barrier.dstAccessMask = vk::AccessFlagBits::eShaderRead;

    cmd.pipelineBarrier(vk::PipelineStageFlagBits::eTransfer,
                        vk::PipelineStageFlagBits::eFragmentShader, {}, {}, {}, barrier);

    cmd.end();

    // submit from gpu to cpu
    vk::SubmitInfo submit_info{};
    submit_info.commandBufferCount = 1;
    submit_info.pCommandBuffers    = &*cmd;

    this->graphics_queue.submit(submit_info, nullptr);
    this->graphics_queue.waitIdle();

    return staging_memory;
};

uint32_t ArtcodeBuffer::find_memory_type(uint32_t                type_filter,
                                         vk::MemoryPropertyFlags properties) {
    vk::PhysicalDeviceMemoryProperties mem_properties =
        this->phys_device.getMemoryProperties();

    for (uint32_t i = 0; i < mem_properties.memoryTypeCount; i++) {
        if ((type_filter & (1 << i)) &&
            (mem_properties.memoryTypes[i].propertyFlags & properties) == properties)
            return i;
    }

    throw std::runtime_error("Failed to find suitable memory type!");
};
