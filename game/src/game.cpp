#include "game.h"
#include <iostream>
using namespace utils;

#pragma region gameFunctions

// Load textures and initialize other resources here.
void Start()
{
	//Initialising compponents
	InitImage();
	InitText();
	InitialisePlayer();
	InitialiseProjectile();
	InitialiseBunker();
	InitialiseInvaders();
}

// Draw your game objects here.
void Draw()
{
	ClearBackground(0.f, 0.f, 0.f); // Clear the background with a default color
	//Drawing the GameElements 
	DrawPlayer();
	DrawInvaders();
	DrawBunker();
	DrawScoreText();
	//Check if it's possible to launch a projectile
	if (g_Player.playerProjectile.isActive)
	{
		DrawProjectile();
	}
}

// Handle gameplay, movement and collisions here.
void Update(float elapsedSec)
{
	//Updating the projectile position
	UpdateProjectle(elapsedSec);
	BunkerCollision();
	InvaderCollision(arrInvaderSquid);
	InvaderCollision(arrInvaderCrab);
	InvaderCollision(arrInvaderOctopus);
	UpdateInvaders();
}

// Delete textures and free other resources here.
void End()
{
	//Removing images
	DeleteImage();
}

#pragma endregion gameFunctions

#pragma region inputHandling

// Called once when a key is pressed.
void OnKeyDownEvent(SDL_Keycode key)
{
	//Makes the player go left
	if (key == SDLK_a || key == SDLK_q || key == SDLK_LEFT)
	{
		if (g_Player.pos.x > g_BeginBorder)
		{
			g_Player.pos.x -= g_Player.movementSpeed;
		}
	}
	//Makes the Player go right
	else if (key == SDLK_d || key == SDLK_RIGHT)
	{
		if (g_Player.pos.x < g_EndBorder)
		{
			g_Player.pos.x += g_Player.movementSpeed;
		}
	}
	//Makes the player shoot
	if (key == SDLK_SPACE && !g_Player.playerProjectile.isActive)
	{
		g_Player.playerProjectile.isActive = true;

		InitialiseProjectile();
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
	const float scaleInvaders{ 32.f };
	const int spaceBetweenInvaders{ 44 };

	for (int i = 0; i < g_InvaderSize; i++) {

		arrInvaderSquid[i].scale = scaleInvaders;
		arrInvaderSquid[i].hitbox.left = spaceBetweenInvaders * i;
		arrInvaderSquid[i].hitbox.top;
		arrInvaderSquid[i].hitbox.width = arrInvaderSquid[i].scale;
		arrInvaderSquid[i].hitbox.height = arrInvaderSquid[i].scale;
		arrInvaderSquid[i].image = g_Squid;
		arrInvaderSquid[i].isActive = true;
		arrInvaderSquid[i].score = 40;

		arrInvaderCrab[i].scale = scaleInvaders;
		arrInvaderCrab[i].hitbox.left = spaceBetweenInvaders * i;
		arrInvaderCrab[i].hitbox.top = spaceBetweenInvaders * 2;
		arrInvaderCrab[i].hitbox.width = arrInvaderCrab[i].scale;
		arrInvaderCrab[i].hitbox.height = arrInvaderCrab[i].scale;
		arrInvaderCrab[i].image = g_Crab;
		arrInvaderCrab[i].isActive = true;
		arrInvaderCrab[i].score = 20;

		arrInvaderOctopus[i].scale = scaleInvaders;
		arrInvaderOctopus[i].hitbox.left = spaceBetweenInvaders * i;
		arrInvaderOctopus[i].hitbox.top = spaceBetweenInvaders * 4;
		arrInvaderOctopus[i].hitbox.width = arrInvaderOctopus[i].scale;
		arrInvaderOctopus[i].hitbox.height = arrInvaderOctopus[i].scale;
		arrInvaderOctopus[i].image = g_Octopus;
		arrInvaderOctopus[i].isActive = true;
		arrInvaderOctopus[i].score = 10;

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
	for (int i = 0; i < g_InvaderSize; i++)
	{
		if(arrInvaderSquid[i].isActive)
		{
			DrawTexture(arrInvaderSquid[i].image, arrInvaderSquid[i].hitbox);
		}
		if (arrInvaderCrab[i].isActive)
		{
			DrawTexture(arrInvaderCrab[i].image, arrInvaderCrab[i].hitbox);
		}
		if (arrInvaderOctopus[i].isActive)
		{
			DrawTexture(arrInvaderOctopus[i].image, arrInvaderOctopus[i].hitbox);
		}
	}

};

void UpdateInvaders() 
{
	bool hitEdge{ false };
	for (int i = 0; i < g_InvaderSize; i++)
	{
		arrInvaderSquid[i].hitbox.left += g_MovementSpeedInvaders;
		arrInvaderCrab[i].hitbox.left += g_MovementSpeedInvaders;
		arrInvaderOctopus[i].hitbox.left += g_MovementSpeedInvaders;

		if (arrInvaderSquid[i].hitbox.left + arrInvaderSquid[i].hitbox.width >= g_WindowWidth ||
			arrInvaderCrab[i].hitbox.left + arrInvaderCrab[i].hitbox.width >= g_WindowWidth ||
			arrInvaderOctopus[i].hitbox.left + arrInvaderOctopus[i].hitbox.width >= g_WindowWidth ||
			arrInvaderSquid[i].hitbox.left <= 0 ||
			arrInvaderCrab[i].hitbox.left <= 0 ||
			arrInvaderOctopus[i].hitbox.left <= 0)
		{
			hitEdge = true;
		}
	}
	if (hitEdge)
	{
		for (int i = 0; i < g_InvaderSize; i++)
		{
			arrInvaderSquid[i].hitbox.top += 22;
			arrInvaderCrab[i].hitbox.top += 22;
			arrInvaderOctopus[i].hitbox.top += 22;
		}
		g_MovementSpeedInvaders = -g_MovementSpeedInvaders;
	}
}
void InvaderCollision(Invaders arrinvader[])
{
	for (int i{ 0 }; i < g_InvaderSize; i++)
	{
		if (g_Player.playerProjectile.isActive && arrinvader[i].isActive
			&& g_Player.playerProjectile.size.left < arrinvader[i].hitbox.left + arrinvader[i].hitbox.width
			&& g_Player.playerProjectile.size.left + g_Player.playerProjectile.size.width > arrinvader[i].hitbox.left
			&& g_Player.playerProjectile.size.top < arrinvader[i].hitbox.top + arrinvader[i].hitbox.height
			&& g_Player.playerProjectile.size.top + g_Player.playerProjectile.size.height > arrinvader[i].hitbox.top)
		{
			g_GameScore += arrinvader[i].score;
			g_Player.playerProjectile.isActive = false;
			arrinvader[i].isActive = false;
			UpdateScoreText();
		}
	}

}

void InitialisePlayer()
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
	DrawTexture(g_Player.image, playerBounds);

}
void InitialiseProjectile()
{
	int xOffset{ 11 };
	int yOffset{ 18 };
	g_Player.playerProjectile.size = Rectf{g_Player.pos.x + xOffset, g_Player.pos.y - yOffset, 3, 20 };
	g_Player.playerProjectile.speed = 700;
	g_Player.playerProjectile.white = Color4f{ 1.f,1.f,1.f,1.f };
}
void DrawProjectile()
{
	SetColor(g_Player.playerProjectile.white);
	FillRect(g_Player.playerProjectile.size);
}

void UpdateProjectle(float elapsedSec)
{
	if (g_Player.playerProjectile.isActive)
	{
		g_Player.playerProjectile.size.top -=
			g_Player.playerProjectile.speed * elapsedSec;
	}

	if (g_Player.playerProjectile.size.top + g_Player.playerProjectile.size.height < g_UpperBorder)
	{
		g_Player.playerProjectile.isActive = false;
	}
}
void InitImage()
{
	bool imageLoaded{ TextureFromFile("Player.png", g_Player.image) };
	if (!imageLoaded)
	{
		std::cout << "Can not find the player texture \n";
	}
	imageLoaded = TextureFromFile("Bunker.png", g_imgBunker);
	if (!imageLoaded)
	{
		std::cout << "Can not find the Bunker texture \n";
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
	DeleteTexture(g_imgBunker);
	DeleteTexture(g_TextScore);
	DeleteTexture(g_NumberScore);
}

void InitText()
{
	bool textLoaded{ TextureFromString("SCORE<1>   HI-SCORE   SCORE<2> " ,"space-invaders-full-version.otf", 18, Color4f{1.f, 1.f, 1.f, 1.f }, g_TextScore) };
	if (!textLoaded)
	{
		std::cout << "Can not find the Space Invaders text font \n";
	}
	textLoaded = TextureFromString("0000", "space-invaders-full-version.otf", 18, Color4f{1.f, 1.f, 1.f, 1.f}, g_NumberScore);
	if (!textLoaded)
	{
		std::cout << "Can not find the Space Invaders text font \n";
	}
}
void DrawScoreText()
{
	DrawTexture(g_TextScore, Point2f{ g_WindowWidth / 12, 10.f });
	DrawTexture(g_NumberScore, Point2f{ g_WindowWidth / 12, 50.f });
}
void UpdateScoreText()
{
	DeleteTexture(g_NumberScore);
	if (g_GameScore < 10)
	{
		TextureFromString("000" + std::to_string(g_GameScore), "space-invaders-full-version.otf", 18, Color4f{1.f, 1.f, 1.f, 1.f}, g_NumberScore);
	}
	else if (g_GameScore < 100)
	{
		TextureFromString("00" + std::to_string(g_GameScore), "space-invaders-full-version.otf", 18, Color4f{ 1.f, 1.f, 1.f, 1.f }, g_NumberScore);
	}
	else if (g_GameScore < 1000)
	{
		TextureFromString("0" + std::to_string(g_GameScore), "space-invaders-full-version.otf", 18, Color4f{ 1.f, 1.f, 1.f, 1.f }, g_NumberScore);
	}
	else
	{
		TextureFromString(std::to_string(g_GameScore), "space-invaders-full-version.otf", 18, Color4f{ 1.f, 1.f, 1.f, 1.f }, g_NumberScore);
	}
	
}
void InitialiseBunker()
{
	Rectf bunkerSize{ 120 ,500,356,256 };
	float bunkerScale{ 0.4f };

	for (int i{ 0 }; i < g_BunkerAmount; i++)
	{
		g_arrBunker[i].image = g_imgBunker;
		g_arrBunker[i].size.left = bunkerSize.left * i + 100;
		g_arrBunker[i].size.top = bunkerSize.top;
		g_arrBunker[i].size.width  = bunkerSize.width / 6;
		g_arrBunker[i].size.height = bunkerSize.height / 6;
		g_arrBunker[i].isActive = true;
		g_arrBunker[i].Durability = 4;
	}
}
void DrawBunker()
{
	
	for (int i{ 0 }; i < g_BunkerAmount; i++)
	{
		if (g_arrBunker[i].isActive)
		{
			DrawTexture(g_arrBunker[i].image, g_arrBunker[i].size);
		}
	}
}
void BunkerCollision()
{
	for (int i{ 0 }; i < g_BunkerAmount; i++)
	{
		if (g_Player.playerProjectile.isActive && g_arrBunker[i].isActive
			&& g_Player.playerProjectile.size.left < g_arrBunker[i].size.left + g_arrBunker[i].size.width 
			&& g_Player.playerProjectile.size.left + g_Player.playerProjectile.size.width > g_arrBunker[i].size.left
			&& g_Player.playerProjectile.size.top < g_arrBunker[i].size.top + g_arrBunker[i].size.height 
			&& g_Player.playerProjectile.size.top + g_Player.playerProjectile.size.height > g_arrBunker[i].size.top)
		{
			g_Player.playerProjectile.isActive = false;
			g_arrBunker[i].Durability--;
			if (g_arrBunker[i].Durability <= 0)
			{
				g_arrBunker[i].isActive = false;
			}
		}
	}
	
}
#pragma endregion