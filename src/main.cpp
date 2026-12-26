//
// Created by useless-branch on 26.12.26.
//

#include <SDL2/SDL.h>
#include <SDL_opengl.h>
#include "imgui.h"
#include "imgui_impl_sdl2.h"
#include "imgui_impl_opengl2.h"

#include "GuiWrapper.hpp"

int main() {
  GuiWrapper gui;
  gui.init();
  bool done = false;
  while (!done) {
    SDL_Event event;
    while (SDL_PollEvent(&event))
    {
      ImGui_ImplSDL2_ProcessEvent(&event);
      if (event.type == SDL_QUIT)
        done = true;
      if (event.type == SDL_WINDOWEVENT && event.window.event == SDL_WINDOWEVENT_CLOSE && event.window.windowID == SDL_GetWindowID(gui.window))
        done = true;
    }
    if (SDL_GetWindowFlags(gui.window) & SDL_WINDOW_MINIMIZED)
    {
      SDL_Delay(10);
      continue;
    }
    // Start the Dear ImGui frame
    ImGui_ImplOpenGL2_NewFrame();
    ImGui_ImplSDL2_NewFrame();
    ImGui::NewFrame();

    ImGui::Begin("Hello, world");

    ImGui::End();

    // Rendering
    gui.render();

  }
  gui.shutdown();

  return 0;
}