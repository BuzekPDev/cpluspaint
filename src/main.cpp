#include "actions/action.h"
#include "graphics/renderer.hpp"
#include "helpers.h"
#include "input/input.h"
#include "state/state.h"
#include "canvas/canvas.h"
#include "tools/default-tools.h"
#include "tools/tool.h"
#include <SDL2/SDL.h>
#include <SDL2/SDL_events.h>
#include <SDL2/SDL_pixels.h>
#include <SDL2/SDL_rect.h>
#include <SDL2/SDL_render.h>
#include <SDL2/SDL_video.h>
#include <cstdio>
#include <iostream>


void DrawThickLine(SDL_Renderer *renderer, float x1, float y1, float x2,
                   float y2, float thickness, SDL_Color color) {
  float dx = x2 - x1;
  float dy = y2 - y1;
  float length = sqrtf(dx * dx + dy * dy);
  if (length == 0.0f)
    return;

  // Perpendicular unit vector scaled by half thickness
  float nx = (-dy / length) * (thickness * 0.5f);
  float ny = (dx / length) * (thickness * 0.5f);

  // Define the 4 corners of the thick line segment
  SDL_Vertex verts[4] = {{{x1 + nx, y1 + ny}, color, {0, 0}},
                         {{x1 - nx, y1 - ny}, color, {0, 0}},
                         {{x2 - nx, y2 - ny}, color, {0, 0}},
                         {{x2 + nx, y2 + ny}, color, {0, 0}}};

  // Two triangles forming the quad
  int indices[6] = {0, 1, 2, 2, 3, 0};

  SDL_RenderGeometry(renderer, NULL, verts, 4, indices, 6);
}

void DrawThickRect(SDL_Renderer *renderer, SDL_FRect rect, float thickness,
                   SDL_Color color) {
  // Prevent inner edges from crossing if thickness is too large
  if (thickness * 2.0f >= rect.w || thickness * 2.0f >= rect.h) {
    SDL_SetRenderDrawColor(renderer, color.r, color.g, color.b, color.a);
    SDL_RenderFillRectF(renderer, &rect);
    return;
  }

  float x1 = rect.x;
  float y1 = rect.y;
  float x2 = rect.x + rect.w;
  float y2 = rect.y + rect.h;

  float ix1 = x1 + thickness;
  float iy1 = y1 + thickness;
  float ix2 = x2 - thickness;
  float iy2 = y2 - thickness;

  // 8 vertices: 0-3 are the outer corners, 4-7 are the inner corners
  SDL_Vertex verts[8] = {
      // Outer corners (Top-Left, Top-Right, Bottom-Right, Bottom-Left)
      {{x1, y1}, color, {0, 0}}, // 0
      {{x2, y1}, color, {0, 0}}, // 1
      {{x2, y2}, color, {0, 0}}, // 2
      {{x1, y2}, color, {0, 0}}, // 3

      // Inner corners (Top-Left, Top-Right, Bottom-Right, Bottom-Left)
      {{ix1, iy1}, color, {0, 0}}, // 4
      {{ix2, iy1}, color, {0, 0}}, // 5
      {{ix2, iy2}, color, {0, 0}}, // 6
      {{ix1, iy2}, color, {0, 0}}  // 7
  };

  // 8 triangles (2 per side) forming the hollow frame
  int indices[24] = {
      0, 1, 5, 5, 4, 0, // Top edge
      1, 2, 6, 6, 5, 1, // Right edge
      2, 3, 7, 7, 6, 2, // Bottom edge
      3, 0, 4, 4, 7, 3  // Left edge
  };

  SDL_RenderGeometry(renderer, NULL, verts, 8, indices, 24);
}

int main() {
  if (SDL_Init(SDL_INIT_VIDEO) < 0) {
    std::cerr << "SDL could not initialize! SDL_Error: " << SDL_GetError()
              << "\n";
    return 1;
  }

  SDL_Window *window =
      SDL_CreateWindow("WSL C++ Window", SDL_WINDOWPOS_CENTERED,
                       SDL_WINDOWPOS_CENTERED, 800, 600, SDL_WINDOW_SHOWN);

  if (!window) {
    std::cerr << "Window could not be created! SDL_Error: " << SDL_GetError()
              << "\n";
    SDL_Quit();
    return 1;
  }

  SDL_Renderer *renderer = init_renderer(window);

  // Define rectangles (x, y, width, height)
  // SDL_Rect filledBox = {150, 150, 200, 150};
  // SDL_Rect outlineBox = {450, 150, 200, 150};

  // Rect *filled_box = new Rect(renderer, 150, 150, 200, 150);
  // Rect *outline_box = new Rect(renderer, 450, 150, 200, 150);
  // std::vector<Pixel> vec;
  // Canvas *canvas = new Canvas(800, 600, actions);

  Toolbelt *toolbelt = new Toolbelt();

  BrushTool *brush_tool = new BrushTool();
  toolbelt->register_tool(brush_tool);
  toolbelt->set_active_tool(0);

  Canvas *canvas = new Canvas(800, 600);
  // Event loop to keep the window open until closed
  State state = {
      .is_running = true,
      .is_pressed = false,
  };

  Input *input = new Input(&state, canvas, toolbelt);

  SDL_Texture *texture = SDL_CreateTexture(
      renderer,
      SDL_PIXELFORMAT_RGBA32,
      SDL_TEXTUREACCESS_STREAMING,
      800,
      600
  );

  Layer *layer = canvas->get_active_layer();//compose();

  // if (layer != NULL) {
  //     printf("Not null, size: %ld", layer->buffer().capacity());
  // } else {
  //     printf("its null");
  // }

  while (state.is_running) {
    input->poll();

    // Clear screen with dark gray background
    SDL_SetRenderDrawColor(renderer, 30, 30, 35, 255);
    SDL_RenderClear(renderer);

    // // filled_box->fill(220, 60, 60);
    // // filled_box->border(60, 220, 100);
    // // Draw a white diagonal line across the bottom
    // // SDL_SetRenderDrawColor(renderer, 255, 255, 255, 255);
    // // SDL_RenderDrawLine(renderer, 150, 450, 650, 450);

    DrawThickLine(renderer, 150, 450, 600, 250, 5.5, {255, 255, 255, 255});
    DrawThickRect(renderer, {150, 350, 600, 250}, 5.5, {255, 255, 255, 255});

    SDL_SetRenderDrawColor(renderer, 255, 0, 0, 255);

    FrameBuffer buffer = canvas->compose();


    SDL_UpdateTexture(
        texture,
        nullptr,
        buffer.data(),
        800*4
    );

    SDL_RenderCopy(renderer, texture, NULL, NULL);
    // for (int i = 0; i < act_vec->size(); i++) {
    //   Action action = act_vec->at(i);


    //   for (int j = 0; j < canvas->compose().size(); j++) {
    //     Pixel px = action.data.at(j);
    //     SDL_RenderDrawPoint(renderer, px.x, px.y);
    //   }
    // }

    // Present everything drawn to the screen
    SDL_RenderPresent(renderer);

    SDL_Delay(16); // ~60 FPS cap to avoid 100% CPU usage
  }

  delete toolbelt;
  delete canvas;
  delete input;

  SDL_DestroyWindow(window);
  SDL_Quit();
  return 0;
}
