#include "texteditor_selector.hpp"

TextEditorSelector::TextEditorSelector() {
    this->file_dialog.SetTitle("Select Text Editor Application");
};
// TODO:add the text editor selector
// should be at the bottom of the artboard settings component
// add text editor definitions
void TextEditorSelector::render() {
    this->viewport  = ImGui::GetMainViewport();
    this->work_size = this->viewport->WorkSize;
    this->work_pos  = this->viewport->WorkPos;

    // below the artboarad settings
    const float width  = this->work_size.x * 0.3f;
    const float height = this->work_size.y * 0.4f;
    const float pos_x  = this->work_size.x - width;
    const float pos_y  = this->work_pos.y + height;

    ImGui::SetNextWindowSize(ImVec2{width, height});
    ImGui::SetNextWindowPos(ImVec2{pos_x, pos_y});

    ImGui::Begin("##texteditor-selector", nullptr,
                 ImGuiWindowFlags_NoMove | ImGuiWindowFlags_NoResize |
                     ImGuiWindowFlags_NoTitleBar | ImGuiWindowFlags_NoScrollbar |
                     ImGuiWindowFlags_NoScrollWithMouse);
    ImGui::Text("WHERE THE TEXT EDITOR SELECTOR IS!");
    ImGui::End();
};

// TODO:add methods for selecting text editor app and opening it when a project is selected
