#include "canvas.hpp"
#include "vk_types.hpp"

// NOTE:canvas as texture while it renders the artboard where
// the shapes are being rendered
void Canvas::render() {
    this->viewport  = ImGui::GetMainViewport();
    this->work_size = this->viewport->WorkSize;
    this->work_pos  = this->viewport->WorkPos;

    ImGui::SetNextWindowSize(ImVec2{this->work_size.x, this->work_size.y});
    ImGui::SetNextWindowPos(
        ImVec2{this->work_pos.x, 38.0f + this->work_pos.y}); // height of dev panel

    ImGui::PushStyleVar(ImGuiStyleVar_WindowPadding, ImVec2{0, 0});
    ImGui::Begin("##canvas_begin", nullptr,
                 ImGuiWindowFlags_NoMove | ImGuiWindowFlags_NoResize |
                     ImGuiWindowFlags_NoTitleBar | ImGuiWindowFlags_NoScrollbar |
                     ImGuiWindowFlags_NoScrollWithMouse);
    const ImVec2 size = ImGui::GetContentRegionAvail();

    // FIXME:doesnt work as intended
    // texture passed, update draw list to match what shaders has
    if (CanvasUtils::canvas_texture != VK_NULL_HANDLE) {
        ImGui::Image((ImTextureID)CanvasUtils::canvas_texture, size);
    }

    ImGui::End();
    ImGui::PopStyleVar();
};
