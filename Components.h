
////////////////////////////////////////
///
/// Components.h
/// Component struct contains pure data
///
////////////////////////////////////////

#pragma once
#ifndef COMPONENTS_H
#define COMPONENTS_H
#include <SDL3/SDL.h>
#include <array>
#include <cstdint>
#include <string>

namespace Components {
enum TetrominoType : uint16_t {
  None = 0,
  Straight = 1 << 0,
  Square = 1 << 1,
  T = 1 << 2,
  L = 1 << 4,
  Skew = 1 << 8,
};

enum TetrominoColour {
  Cyan,
  Tangerine,
  Gold,
  Emerald,
  Crimson,
  Orchid,
};

enum EInputAction : uint8_t {
  Left = 1 << 0,
  Right = 1 << 1,
  Down = 1 << 2,
  Rotate = 1 << 3,
  Drop = 1 << 4,
};

struct RendererComp // may muitiple renderer for the single game instance - for
                    // simple project only one renderer is enough.
{
  SDL_Renderer *renderer;
};

struct WindowsComp {
  SDL_Window *window;
  std::string windowName;
  uint16_t x, y;
};

struct InputModificationComp {
  uint8_t held;
  uint8_t pressed;
};

struct InputComponent {
  EInputAction action;
  float value;
  float time;
};

struct Position {
  float x, y;
};

struct Velocity {
  float x, y;
};

struct Gravity {
  double g;
};

struct BlockLayout {
  int16_t x, y;
};

struct PlayerComp // work as player and player controller both (for now)
{
  SDL_Joystick *Joystick = NULL;
  int8_t playerid;
  int32_t score;
};

struct GridComponent {
  int16_t x, y;                  // Dimension of grid.
  int16_t GridWidth, GridHeight; // for dividing grid.
  int16_t ColoumnN, RowsN;       // for number of the grid.
};

struct WindowSizeComp {
  int16_t x, y; // Window size to SDL.
};

struct TetrominoShape {
  std::array<uint8_t, 4> cells; // 4x4 array. 1 for filled, 0 for empty
  char fit;
  char CanRotate;
};

struct ColourComp {
  uint8_t r, g, b, a;
};

struct SpawnPoint {
  int16_t x, y;
};

struct TetriominoPos {
  int16_t axis_xpos;
  int16_t axis_ypos;
};

struct UIButton {
  float x, y;
  bool OnCursor;
};

struct TextRendering {
  char *Font;
  uint8_t Size;
  std::string Text;
};

// UI Tags
struct Pressed {};
struct OnCursor {};
struct OffCursor {};
struct Interactable {};

// GameState
struct GameOver {};
struct InGame {};
struct Paused {};

// Scene Tags
struct ActiveScreen {};
struct ScreenRoot {};
struct InGameScreen {};
struct MenuScreen {};
struct GameOverScreen {};

// Tetromino Tags.
struct TetrominoCell {};
struct Active {};
struct NeedToRedraw {};
struct NextPiece {};
struct Landed {};
struct Matched {};
struct Fit {};

} // namespace Components

#endif
