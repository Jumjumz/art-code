#pragma once

#include "build.hpp"
#include "imgui.h"
#include "json.hpp"
#include "nav_items.hpp"

#include <cstdlib>
#include <fstream>
#include <glm/glm.hpp>
#include <imfilebrowser.h>
#include <iostream>

class StartScreen {
  public:
    virtual ~StartScreen() = default;

    virtual void render() = 0;

    virtual glm::vec3 get_artboard_size() const { return this->artboard_size; };

    virtual bool dimensions_acquired() const { return this->has_dimensions; };

  protected:
    ImGuiViewport* viewport = nullptr;

    ImVec2 work_size = {10.0f, 10.0f};
    ImVec2 work_pos  = {10.0f, 10.0f};

    glm::vec3 artboard_size = {100.0f, 100.0f, 72.0f};

    bool has_dimensions = false;
    bool open_selected  = false; // for open button

    Build build;

// TODO:update this
#ifdef _WIN32
    const char* home = getenv("USERPROFILE");
#else
    const char* home = getenv("HOME");
#endif

    ImGui::FileBrowser file_dialog = ImGui::FileBrowser(
        ImGuiFileBrowserFlags_CreateNewDir | ImGuiFileBrowserFlags_SelectDirectory,
        this->home);

    virtual void set_artboard_dimensions(const glm::vec3& dimensions) {
        this->artboard_size  = dimensions;
        this->has_dimensions = false;
    };

    virtual void create_new_project(const glm::vec3& dimensions) {
        this->artboard_size  = dimensions;
        this->has_dimensions = false;
    };

    // implementation is the same for derived classes
    // used for opening existing projects
    virtual void get_artboard_solution() {
        if (this->file_dialog.HasSelected()) {
            nlohmann::json js;
            const auto&    solution = this->file_dialog.GetSelected();

            if (solution.extension() == this->build.sln_ext) {
                // read and parse solution file
                std::ifstream read(solution);
                js            = nlohmann::json::parse(read);
                auto art_size = js["artboard_size"];

                // set the project path for text editor
                ProjectPath::set_project_path(js["project_path"]);

                // set solution file
                ProjectPath::set_solution_file(solution);

                // get width and height
                const auto& dimensions =
                    glm::vec3{art_size["width"], art_size["height"], art_size["ppi"]};

                read.close();

                set_artboard_dimensions(dimensions);
            } else {
                // FIXME:should have its own pop error and not just a console error
                std::cerr
                    << "File not readable for this program, please select a .rcd file"
                    << std::endl;
            }
            this->file_dialog.ClearSelected();
        }
    };

    // implementation is the same for derived classes
    // used for creating new projects
    virtual void get_solution_file(const fs::path& project_dir) {
        const auto itr =
            std::find_if(fs::directory_iterator(project_dir), fs::directory_iterator{},
                         [this](const auto& file) -> bool {
                             return file.path().extension() == this->build.sln_ext;
                         });

        // check if itr reach with out finding the .rcd file
        if (itr == fs::directory_iterator{}) {
            // TODO:should have its own error and not just a console error
            std::cerr << "Solution fle not found!" << std::endl;
        } else {
            ProjectPath::set_solution_file(itr->path());
        }
    };

  private:
};
