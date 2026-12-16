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
	int Durability;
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
	Rectf size;
	Projectile playerProjectile;
	float movementSpeed;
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
	bool isActive;
	int score;
};

struct InputSystem
{
	bool keydown;
	bool keyup;
	bool keyleft;
	bool keyright;
};
#pragma endregion

#pragma region myVariables
//inputsystem variable
InputSystem g_InputSystem{};

//player variables
Player g_Player{};
float g_BeginBorder{ 50.f };
float g_EndBorder{ 540.f };
Texture g_PlayerLivesText{};
//bunker variables
const int g_BunkerAmount{ 4 };
Bunker g_arrBunker[g_BunkerAmount]{};
Texture g_imgBunker{};
//invaders variables
const int g_InvaderSize{ 22 };
const int g_InvaderSquidListSize{ 11 };
float g_MovementSpeedInvaders{ 0.1f };
float g_RemovedMovementspeed{ 0.2f };
Texture g_Octopus{};
Texture g_Crab{};
Texture g_Squid{};
Texture g_ImgUfo{};
Invaders arrInvaderSquid[g_InvaderSquidListSize]{ };
Invaders arrInvaderCrab[g_InvaderSize]{ };
Invaders arrInvaderOctopus[g_InvaderSize]{ };
//ufo variables
Invaders g_Ufo{};
float g_UfoSpawnTimer{};
//invader shooting
float g_InvaderShootTimer{ 0.f };
const float g_InvaderShootInterval{ 1.f };
//projectiles
float g_UpperBorder{ 0.f };
float g_LowerBorder{ g_WindowHeight -50 };
//score
int g_GameScore{ 0 };
Texture g_TextScore{};
Texture g_NumberScore{};
//level
int g_GameLevel{ 1 };
Texture g_TextLevel{};

//game-over
Texture g_GameOverText{};
bool g_GameOver{false};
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
void InitialisePlayer();
void DrawPlayer();
void UpdatePlayer();
void DrawGreenBar();
void DrawLivesCounter();
void UpdateLivesCounter();
void PlayerCollision(Invaders arrinvader[], int size);
//image functions
void InitImage();
void DeleteImage();

//text functions
void InitText();
void DrawScoreText();
void UpdateScoreText();

//invader functions
void InitialiseInvaders();
void DrawInvaders();
bool InvadersTouchesEdge(const Invaders& invaders);
void UpdateInvaders();
void InvaderCollision(Invaders arrinvader[], int size);
void InvaderShoot(float elapsedSec);

void InitialiseUfo();
void DrawUfo();
void UpdateUfoSpawn(float elapsedSec);
void UpdateUfoMovement();
void UfoCollision();
//projectle functions 
void InitialisePlayerProjectile();
void DrawProjectile(Projectile& projectile);
void UpdateProjectle(float elapsedSec, Projectile& projectile, bool goesDown);

//bunker funtions 
void InitialiseBunker();
void DrawBunker();
void BunkerCollision();
void CheckBunkerHit(Projectile& projectile);

// Game-Over functions
void GameOver();
void InitGameOverText();
void DrawGameOverText();

//Game reset function
void GameReset();

//Level
void DrawLevelCounter();
void UpdateLevelCounter();

#pragma endregion
