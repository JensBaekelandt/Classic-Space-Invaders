#pragma once
using namespace utils;
#include "engine/pch.h"

#pragma region gameInformation

std::string g_WindowTitle{ "DAE24 ctrl-J - Space invaders" };
float g_WindowWidth{ 616.f };
float g_WindowHeight{ 704.f };

#pragma endregion gameInformation

#pragma region myStructs
struct Projectile
{
	Rectf size;
	float speed;
	float scale;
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
	Texture image;
	Projectile InvaderProjectile;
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

const int g_Size{ 22 };
float g_MovementSpeedInvaders{0.5f};
Texture g_Octopus{};
Texture g_Crab{};
Texture g_Squid{};

Invaders arrInvaderOctopus[g_Size]{ };
Invaders arrInvaderCrab[g_Size]{ };
Invaders arrInvaderSquid[g_Size]{ };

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
void InitPlayer();
void InitImage();
void DrawImage();
void DeleteImage();
void DrawPlayer();

void InitialiseInvaders();
void DrawInvaders();
void UpdateInvaders();

#pragma endregion
