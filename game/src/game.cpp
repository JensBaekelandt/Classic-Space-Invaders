#include "game.h"
#include <iostream>
using namespace utils;

#pragma region gameFunctions

// Load textures and initialize other resources here.
void Start()
{
	
	InitImage();
	InitPlayer();
	
	InitialiseInvaders();
}

// Draw your game objects here.
void Draw()
{
	ClearBackground(0.f, 0.f, 0.f); // Clear the background with a default color
	DrawPlayer();
	DrawInvaders();
}

// Handle gameplay, movement and collisions here.
void Update(float elapsedSec)
{
	UpdateInvaders();
}

// Delete textures and free other resources here.
void End()
{
	DeleteImage();
}

#pragma endregion gameFunctions

#pragma region inputHandling

// Called once when a key is pressed.
void OnKeyDownEvent(SDL_Keycode key)
{

	if (key == SDLK_a || key == SDLK_q || key == SDLK_LEFT)
	{
		if (g_Player.pos.x > g_BeginBorder)
		{
			g_Player.pos.x -= g_Player.movementSpeed;
		}
	}
	else if (key == SDLK_d || key == SDLK_RIGHT)
	{
		if (g_Player.pos.x < g_EndBorder)
		{
			g_Player.pos.x += g_Player.movementSpeed;
		}
	}
	

}

// Called once when a key is released.
void OnKeyUpEvent(SDL_Keycode key)
{
}

// Called whenever the mouse moves.
void OnMouseMotionEvent(const SDL_MouseMotionEvent& e)
{
}

// Called once when a mouse button is pressed.
void OnMouseDownEvent(const SDL_MouseButtonEvent& e)
{
}

// Called once when a mouse button is released.
void OnMouseUpEvent(const SDL_MouseButtonEvent& e)
{
}

#pragma endregion inputHandling

#pragma region myFunctionDefinitions
void InitialiseInvaders()
{
	const float scaleInvaders{ 22.f };
	const int spaceBetweenInvaders{ 44 };

	for (int i = 0; i < g_Size; i++) {

		arrInvaderSquid[i].scale = scaleInvaders;
		arrInvaderSquid[i].hitbox.left = spaceBetweenInvaders * i;
		arrInvaderSquid[i].hitbox.top;
		arrInvaderSquid[i].hitbox.width = arrInvaderSquid[i].scale;
		arrInvaderSquid[i].hitbox.height = arrInvaderSquid[i].scale;
		arrInvaderSquid[i].image = g_Squid;

		arrInvaderCrab[i].scale = scaleInvaders;
		arrInvaderCrab[i].hitbox.left = spaceBetweenInvaders * i;
		arrInvaderCrab[i].hitbox.top = spaceBetweenInvaders * 2;
		arrInvaderCrab[i].hitbox.width = arrInvaderCrab[i].scale;
		arrInvaderCrab[i].hitbox.height = arrInvaderCrab[i].scale;
		arrInvaderCrab[i].image = g_Crab;

		arrInvaderOctopus[i].scale = scaleInvaders;
		arrInvaderOctopus[i].hitbox.left = spaceBetweenInvaders * i;
		arrInvaderOctopus[i].hitbox.top = spaceBetweenInvaders * 4;
		arrInvaderOctopus[i].hitbox.width = arrInvaderOctopus[i].scale;
		arrInvaderOctopus[i].hitbox.height = arrInvaderOctopus[i].scale;
		arrInvaderOctopus[i].image = g_Octopus;

		if (i > 10)
		{
			arrInvaderOctopus[i].hitbox.left -= spaceBetweenInvaders * 11;
			arrInvaderOctopus[i].hitbox.top += spaceBetweenInvaders;

			arrInvaderCrab[i].hitbox.left -= spaceBetweenInvaders * 11;
			arrInvaderCrab[i].hitbox.top += spaceBetweenInvaders;

			arrInvaderSquid[i].hitbox.left -= spaceBetweenInvaders * 11;
			arrInvaderSquid[i].hitbox.top += spaceBetweenInvaders;
		}
	}
};

void DrawInvaders() 
{
	for (int i = 0; i < g_Size; i++) 
	{
		DrawTexture(arrInvaderSquid[i].image, arrInvaderSquid[i].hitbox);
		DrawTexture(arrInvaderCrab[i].image, arrInvaderCrab[i].hitbox);
		DrawTexture(arrInvaderOctopus[i].image, arrInvaderOctopus[i].hitbox);
	}

};

void UpdateInvaders() 
{
	bool hitEdge{ false };
	for (int i = 0; i < g_Size; i++)
	{
		arrInvaderSquid[i].hitbox.left += g_MovementSpeedInvaders;
		arrInvaderCrab[i].hitbox.left += g_MovementSpeedInvaders;
		arrInvaderOctopus[i].hitbox.left += g_MovementSpeedInvaders;

		if (arrInvaderSquid[i].hitbox.left + arrInvaderSquid[i].hitbox.width == g_WindowWidth ||
			arrInvaderCrab[i].hitbox.left + arrInvaderCrab[i].hitbox.width == g_WindowWidth ||
			arrInvaderOctopus[i].hitbox.left + arrInvaderOctopus[i].hitbox.width == g_WindowWidth ||
			arrInvaderSquid[i].hitbox.left == 0 ||
			arrInvaderCrab[i].hitbox.left == 0 ||
			arrInvaderOctopus[i].hitbox.left == 0)
		{
			hitEdge = true;
		}
	}
	if (hitEdge)
	{
		for (int i = 0; i < g_Size; i++)
		{
			arrInvaderSquid[i].hitbox.top += 22;
			arrInvaderCrab[i].hitbox.top += 22;
			arrInvaderOctopus[i].hitbox.top += 22;
		}
		g_MovementSpeedInvaders = -g_MovementSpeedInvaders;
	}
}

void InitPlayer()
{
	int playerOffset{ 100 };

	g_Player.lives = 3;
	g_Player.pos.x = g_WindowWidth / 2;
	g_Player.pos.y = g_WindowHeight - playerOffset;
	g_Player.movementSpeed = 5;
	g_Player.height = 50;
	g_Player.width = 50;
	g_Player.scale = 0.5f;
	
}
void DrawPlayer()
{
	Rectf playerBounds{ g_Player.pos.x, g_Player.pos.y, g_Player.width * g_Player.scale, g_Player.height * g_Player.scale };
	//DrawTexture(g_Player.image, g_Player.pos, Point2f{ g_Player.width, g_Player.height });
	DrawTexture(g_Player.image, playerBounds);

}
void InitImage()
{
	bool imageLoaded{ TextureFromFile("Player.png", g_Player.image) };
	if (!imageLoaded)
	{
		std::cout << "Can not find the player texture \n";
	}

	imageLoaded = TextureFromFile("Octopus.png", g_Octopus);
	if (!imageLoaded)
	{
		std::cout << "Can not find the InvaderOctopus texture \n";
	}

	imageLoaded = TextureFromFile("Crab.png", g_Crab);
	if (!imageLoaded)
	{
		std::cout << "Can not find the InvaderOctopus texture \n";
	}

	imageLoaded = TextureFromFile("Squid.png", g_Squid);
	if (!imageLoaded)
	{
		std::cout << "Can not find the InvaderOctopus texture \n";
	}
}
void DrawImage()
{

}
void DeleteImage()
{
	DeleteTexture(g_Player.image);
}
#pragma endregion