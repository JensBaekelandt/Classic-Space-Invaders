#pragma once
using namespace utils;
#include "engine/pch.h"

#pragma region gameInformation

std::string g_WindowTitle{ "DAE24 ctrl-J - Space invaders" };
float g_WindowWidth{ 616.f };
float g_WindowHeight{ 704.f };

#pragma endregion gameInformation

#pragma region myStructs
struct Bunker
{
	Texture image;
	Rectf size;
	bool isActive;
};
struct Projectile
{
	Rectf size;
	Color4f white;
	float speed;
	float scale;
	bool isActive;
};
struct Player
{
	Texture image;
	Point2f pos;
	Projectile playerProjectile;
	float movementSpeed;
	float width;
	float height;
	float scale;
	int lives;
};
struct Invaders
{
	Rectf hitbox;
	int speed;
	float scale;
	int desendingTime;
};

#pragma endregion

#pragma region myVariables
Player g_Player{};
float g_BeginBorder{ 100.f };
float g_EndBorder{ 500.f };

const int g_BunkerAmount{ 4 };
Bunker g_arrBunker[g_BunkerAmount]{};
Texture g_imgBunker{};
const int size{ 22 };
Invaders arrInvaderOctopus[size]{ };
Invaders arrInvaderCrab[size]{ };
Invaders arrInvaderSquid[size]{ };

float g_UpperBorder{ 0.f };
#pragma endregion

#pragma region gameFunctions
void Start();
void Draw();
void Update(float elapsedSec);
void End();
#pragma endregion gameFunctions

#pragma region inputHandling
void OnKeyDownEvent(SDL_Keycode key);
void OnKeyUpEvent(SDL_Keycode key);
void OnMouseMotionEvent(const SDL_MouseMotionEvent& e);
void OnMouseDownEvent(const SDL_MouseButtonEvent& e);
void OnMouseUpEvent(const SDL_MouseButtonEvent& e);
#pragma endregion inputHandling

#pragma region myFunctionDeclarations
//player functions
void InitPlayer();
void InitImage();
void DrawPlayer();

//image functions
void DrawImage();
void DeleteImage();
void DrawPlayer();

//invader functions
void InitialiseInvaders();
void DrawInvaders();


//projectle functions 
void InitProjectile();
void DrawProjectile();
void UpdateProjectle(float elapsedSec);

//bunker funtions 
void InitialiseBunker();
void DrawBunker();
#pragma endregion
