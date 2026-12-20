#pragma once

#include "start_screen.hpp"

class TextEditorSelector : public StartScreen {
  public:
    TextEditorSelector();

    void render() override;

  private:
    void select_editor();
};
