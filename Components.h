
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

constexpr int16_t GridCols = 12;
constexpr int16_t GridRows = 20;

constexpr uint16_t TetrominoShapes[7][4] = {
  {0x0F00, 0x2222, 0x00F0, 0x4444},   // I
  {0x6600, 0x6600, 0x6600, 0x6600},   // O
  {0x4E00, 0x4640, 0x0E40, 0x4C40 },  // T
  {0x6C00, 0x4620, 0x06C0, 0x8C40 },  // S
  {0xC600, 0x2640, 0x0C60, 0x4C80 },  // Z
  {0x8E00, 0x6440, 0x0E20, 0x44C0 },  // J
  {0x4460, 0x0E80, 0xC440, 0x2E00 }   // L
};

constexpr SDL_Color TetrominoColours[7] = {
  { 0, 240, 240, 255},
  { 240, 240, 0, 255},
  { 240, 0 ,240, 255},
  { 0, 240, 0, 255},
  { 120, 6, 6 , 255},
  { 17, 17, 132, 255},
  {240, 165, 0, 255}
};

namespace Components {

enum TetrominoType {  // index into TetrominoShapes / TetrominoColours
  I,
  O,
  T,
  S,
  Z,
  J,
  L,
};

enum EInputAction : uint8_t {
  Left = 1 << 0,
  Right = 1 << 1,
  Down = 1 << 2,
  Rotate = 1 << 3,
  Drop = 1 << 4,
  Pause = 1 << 5, 
};

struct DropTimerComp
{
  float elapsed = 0.0f;
  float interval = 0.8f;
};

struct RendererComp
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
  char* playerName;
  int8_t playerid; // Check who scored in the game.
  int32_t score;
};

struct GridComponent {
  int16_t x, y;                  // Dimension of grid.
  int16_t GridWidth, GridHeight; // for dividing grid.
  int16_t ColoumnN, RowsN;       // for number of the grid.
};

struct TetrisBoardComponent
{
  std::array<std::array<uint8_t, GridCols>, GridRows> grid{};
};

struct WindowSizeComp
{
  int16_t x, y;
};

struct ActivePiece
{
  TetrominoType type;
  uint8_t rotation;
  int16_t x, y;
};

struct ReservePiece
{
  TetrominoType type;
  uint8_t rotation;
  int16_t x, y;
};

struct ReservePieces
{
  std::array<TetrominoType, 7> orders;
  uint8_t next = 7;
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
struct KeyboardTyping {};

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
