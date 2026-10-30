
////////////////////////////////////////
///
/// Components.h
/// Component struct contains pure data
/// 
//////////////////////////////////////// 


#pragma once 
#include <cstdint>

namespace Components
{
	enum TetriminosType
	{
		None		= 0,
		Straight	= 1 << 0, 
		Square		= 1 << 1,
		T			= 1 << 2, 
		L			= 1 << 4, 
		Skew		= 1 << 8, 
	};

	struct Position
	{
		int16_t x, y; 
	};

	struct Velocity
	{
		int16_t x, y; 
	};

	struct Health
	{
		int16_t h; 
	};

	struct Gravity
	{
		double g; 
	};

	struct BlockLayout
	{
		int16_t x, y; 
	};

	struct Player	// work as player and player controller both (for now) 
	{
		SDL_Joystick* Joystick = NULL;
		char playerid; 
		int32_t score; 
	};

	struct TilemapSize
	{
		int16_t x, y; 
	};

	struct CanvasSize
	{
		int16_t x, y; 
	};

	struct Tetriomino	// Determine size of the tetriomino and collision. 
	{
		TetriminosType Type; 
		char fit; 
		char reversable; 
		char rotateable; 
	};

	struct SpawnPoint
	{
		int16_t x, y;
	}; 

	struct TetriominoPos
	{
		int16_t axis_xpos;
		int16_t axis_ypos; 	
	};

	struct GameOver{};
	struct InGame{};
	struct Paused{};
	struct Landed{};
	struct Matched{};
	struct Fit{};

	// Screens 
	struct ActiveScreen{};
	struct ScreenRoot {};

	struct InGameScreen{};
	struct MenuScreen{};
	struct GameOverScreen{};


}