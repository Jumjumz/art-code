#include "artboard_settings.hpp"
#include "nav_items.hpp"

const std::array<std::string, 2> BUTTONS = {"Create", "Open"};

ArtboardSettings::ArtboardSettings() {
    this->file_dialog.SetTitle("Create Custom Project");
};

// TODO:when opening the .rcd sln file it should also open another program which is the
// text editor, store the default text editor somewhere in the program to load it right away
void ArtboardSettings::render() {
    this->viewport  = ImGui::GetMainViewport();
    this->work_size = this->viewport->WorkSize;
    this->work_pos  = this->viewport->WorkPos;

    // uses 30% of the window width and 60% of window height
    const float width  = this->work_size.x * 0.3f;
    const float height = this->work_size.y * 0.6f;
    const float pos_x  = this->work_size.x - width;
    const float pos_y  = this->work_pos.y;

    ImGui::SetNextWindowSize(ImVec2{width, height});
    ImGui::SetNextWindowPos(ImVec2{pos_x, pos_y});

    // init values
    static float ab_width = 1920.0f, ab_height = 1080.0f;

    // removes padding
    ImGui::PushStyleVar(ImGuiStyleVar_WindowPadding, ImVec2{20.0f, 20.0f});

    ImGui::Begin("##custom-dimentions", nullptr,
                 ImGuiWindowFlags_NoMove | ImGuiWindowFlags_NoResize |
                     ImGuiWindowFlags_NoTitleBar | ImGuiWindowFlags_NoScrollbar |
                     ImGuiWindowFlags_NoScrollWithMouse);
    ImGui::Text("Custom Dimensions");
    ImGui::DragFloat("Width", &ab_width, 1.0f, 10.0f, 5000.0f, "%.0f");
    ImGui::DragFloat("Height", &ab_height, 1.0f, 10.0f, 5000.0f, "%.0f");

    for (const auto& button : BUTTONS) {
        if (ImGui::Button(button.c_str(), ImVec2{60, 20})) {
            if (button == "Create") {
                // reinitialize file browser
                ImGui::FileBrowser file(ImGuiFileBrowserFlags_CreateNewDir |
                                            ImGuiFileBrowserFlags_SelectDirectory,
                                        this->home);

                this->file_dialog = file;
                this->file_dialog.SetTitle("Create Custom Project");
                this->file_dialog.Open();

                this->open_selected = false;
            }

            if (button == "Open") {
                // reset file_dialog for button open
                ImGui::FileBrowser file(ImGuiFileBrowserFlags_CloseOnEsc |
                                            ImGuiFileBrowserFlags_MultipleSelection,
                                        this->home);

                this->file_dialog = file;
                this->file_dialog.SetTitle("Open Custom Project");
                this->file_dialog.Open();

                this->open_selected = true;
            }
        }
        ImGui::SameLine();
    }
    ImGui::End();
    ImGui::PopStyleVar();

    // TODO:when displaying the dialog, have a way where only the solution extension is displayed
    //  this avoids users to click random or incorrect files
    //  display file modal browser
    this->file_dialog.Display();

    if (!this->open_selected) {
        create_new_project(glm::vec3{ab_width, ab_height, 72.0f});
    } else {
        get_artboard_solution();
    }
};

void ArtboardSettings::create_new_project(const glm::vec3& dimensions) {
    if (this->file_dialog.HasSelected()) {
        if (this->build.set_project_directory(this->file_dialog.GetSelected(), dimensions)) {
            // pass path to global project path
            ProjectPath::set_project_path(this->file_dialog.GetSelected());
            this->file_dialog.ClearSelected();

            set_artboard_dimensions(dimensions);
            get_solution_file(ProjectPath::get_project_path());
        } else {
            this->file_dialog.ClearSelected();
            this->file_dialog.Close();
        }
    }
};

void ArtboardSettings::set_artboard_dimensions(const glm::vec3& dimensions) {
    this->artboard_size  = dimensions;
    this->has_dimensions = true;
};
