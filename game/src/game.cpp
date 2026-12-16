#ifdef _WIN32
extern "C" {
	__declspec(dllexport) unsigned long NvOptimusEnablement = 1;
}
#endif
#include "game.h"
#include <iostream>
using namespace utils;

#pragma region gameFunctions

// Load textures and initialize other resources here.
void Start()
{
	//Initialising compponents
	InitImage();
	InitialisePlayer();
	InitText();
	InitialiseBunker();
	InitialiseInvaders();
	InitialiseUfo();
}

// Draw your game objects here.
void Draw()
{
	ClearBackground(0.f, 0.f, 0.f); // Clear the background with a default color
	//Drawing the GameElements 
	DrawPlayer();
	DrawInvaders();
	DrawUfo();
	DrawBunker();
	DrawScoreText();
	//Check if it's possible to launch a projectile
	if (g_Player.playerProjectile.isActive)
	{
		DrawProjectile(g_Player.playerProjectile);
	}
	for (int i = 0; i < g_InvaderSquidListSize; i++)
	{
		DrawProjectile(arrInvaderSquid[i].InvaderProjectile);
	}
	for (int i = 0; i < g_InvaderSize; i++)
	{
		DrawProjectile(arrInvaderCrab[i].InvaderProjectile);
		DrawProjectile(arrInvaderOctopus[i].InvaderProjectile);
	}
	DrawGreenBar();
	DrawLivesCounter();
	if (g_GameOver) 
	{
		DrawGameOverText();
	}
	DrawLevelCounter();
}

	


// Handle gameplay, movement and collisions here.
void Update(float elapsedSec)
{
	if (!g_GameOver)
	{
		//Updating the projectile position

		UpdateProjectle(elapsedSec, g_Player.playerProjectile, false);
		for (int i = 0; i < g_InvaderSquidListSize; i++)
		{
			UpdateProjectle(elapsedSec, arrInvaderSquid[i].InvaderProjectile, true);
		}
		for (int i = 0; i < g_InvaderSize; i++)
		{
			UpdateProjectle(elapsedSec, arrInvaderCrab[i].InvaderProjectile, true);
			UpdateProjectle(elapsedSec, arrInvaderOctopus[i].InvaderProjectile, true);
		}

		//checking collision
		BunkerCollision();
		InvaderCollision(arrInvaderSquid, g_InvaderSquidListSize);
		InvaderCollision(arrInvaderCrab, g_InvaderSize);
		InvaderCollision(arrInvaderOctopus, g_InvaderSize);

		PlayerCollision(arrInvaderSquid, g_InvaderSquidListSize);
		PlayerCollision(arrInvaderCrab, g_InvaderSize);
		PlayerCollision(arrInvaderOctopus, g_InvaderSize);

		UfoCollision();
		//Updating player's position
		UpdatePlayer();

		//Updating Invader's positions
		UpdateInvaders();
		//updating ufo's positions
		UpdateUfoSpawn(elapsedSec);
		if (g_Ufo.isActive)
		{
			UpdateUfoMovement();
		}
		//update Invader's projectilles
		InvaderShoot(elapsedSec);

		//checking if the player lost
		GameOver();
	}
	GameReset();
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
		g_InputSystem.keyleft = true;
	}

	//Makes the Player go right
	if (key == SDLK_d || key == SDLK_RIGHT)
	{
		g_InputSystem.keyright = true;
	}
	//Makes the player shoot
	if (key == SDLK_SPACE && !g_Player.playerProjectile.isActive)
	{
		g_Player.playerProjectile.isActive = true;

		InitialisePlayerProjectile();
	}
}

// Called once when a key is released.
void OnKeyUpEvent(SDL_Keycode key)
{
	if (key == SDLK_a || key == SDLK_q || key == SDLK_LEFT)
	{
		g_InputSystem.keyleft = false;
	}
	if (key == SDLK_d || key == SDLK_RIGHT)
	{
		g_InputSystem.keyright = false;
	}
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
	const int topStartInvaders{ 132 };

	for (int i = 0; i < g_InvaderSquidListSize; i++)
	{
		arrInvaderSquid[i].hitbox.left = spaceBetweenInvaders * i;
		arrInvaderSquid[i].hitbox.top = topStartInvaders;
		arrInvaderSquid[i].hitbox.width = scaleInvaders;
		arrInvaderSquid[i].hitbox.height = scaleInvaders;
		arrInvaderSquid[i].image = g_Squid;
		arrInvaderSquid[i].isActive = true;
		arrInvaderSquid[i].score = 40;
	}

	for (int i = 0; i < g_InvaderSize; i++) 
	{
		arrInvaderCrab[i].hitbox.left = spaceBetweenInvaders * i;
		arrInvaderCrab[i].hitbox.top = topStartInvaders + spaceBetweenInvaders;
		arrInvaderCrab[i].hitbox.width = scaleInvaders;
		arrInvaderCrab[i].hitbox.height = scaleInvaders;
		arrInvaderCrab[i].image = g_Crab;
		arrInvaderCrab[i].isActive = true;
		arrInvaderCrab[i].score = 20;

		arrInvaderOctopus[i].scale = scaleInvaders;
		arrInvaderOctopus[i].hitbox.left = spaceBetweenInvaders * i;
		arrInvaderOctopus[i].hitbox.top = topStartInvaders + spaceBetweenInvaders * 3;
		arrInvaderOctopus[i].hitbox.width = scaleInvaders;
		arrInvaderOctopus[i].hitbox.height = scaleInvaders;
		arrInvaderOctopus[i].image = g_Octopus;
		arrInvaderOctopus[i].isActive = true;
		arrInvaderOctopus[i].score = 10;

		if (i > 10)
		{

			arrInvaderCrab[i].hitbox.left -= spaceBetweenInvaders * 11;
			arrInvaderCrab[i].hitbox.top += spaceBetweenInvaders;

			arrInvaderOctopus[i].hitbox.left -= spaceBetweenInvaders * 11;
			arrInvaderOctopus[i].hitbox.top += spaceBetweenInvaders;

		}
	}
};

void DrawInvaders() 
{
	for (int i = 0; i < g_InvaderSquidListSize; i++)
	{
		if (arrInvaderSquid[i].isActive)
		{
			DrawTexture(arrInvaderSquid[i].image, arrInvaderSquid[i].hitbox);
		}
	}
	for (int i = 0; i < g_InvaderSize; i++)
	{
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

bool InvadersTouchesEdge(const Invaders& invaders)
{
	if (!invaders.isActive)
	{
		return false;
	}
	if (invaders.hitbox.left <= 0 ||
		invaders.hitbox.left + invaders.hitbox.width >= g_WindowWidth)
	{
		return true;
	}
	return false;
}

void UpdateInvaders()
{
	bool hitEdge{ false };

	for (int i = 0; i < g_InvaderSquidListSize; i++)
	{
		arrInvaderSquid[i].hitbox.left += g_MovementSpeedInvaders;

		if (InvadersTouchesEdge(arrInvaderSquid[i]))
		{
			hitEdge = true;
		}
	}
	for (int i = 0; i < g_InvaderSize; i++)
	{
		arrInvaderOctopus[i].hitbox.left += g_MovementSpeedInvaders;
		arrInvaderCrab[i].hitbox.left += g_MovementSpeedInvaders;

		if (InvadersTouchesEdge(arrInvaderCrab[i]) ||
			InvadersTouchesEdge(arrInvaderOctopus[i]))
		{
			hitEdge = true;
		}
	}
	if (hitEdge)
	{
		for (int i = 0; i < g_InvaderSquidListSize; i++)
		{
			arrInvaderSquid[i].hitbox.top += 22;
		}
		for (int i = 0; i < g_InvaderSize; i++)
		{
			arrInvaderCrab[i].hitbox.top += 22;
			arrInvaderOctopus[i].hitbox.top += 22;
		}
		g_MovementSpeedInvaders = -g_MovementSpeedInvaders;
	}
}
void InvaderCollision(Invaders arrinvader[], int size)
{
	float addedSpeed{  0.4f / 55 };
	for (int i{ 0 }; i < size; i++)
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
			if (g_MovementSpeedInvaders < 0)
			{
				g_MovementSpeedInvaders -= addedSpeed;
			}
			else
			{
				g_MovementSpeedInvaders += addedSpeed;
			}
		}
	}

}
void InvaderShoot(float elapsedSec)
{
	g_InvaderShootTimer += elapsedSec;
	if (g_InvaderShootTimer < g_InvaderShootInterval)
	{
		return;
	}
	g_InvaderShootTimer = 0.f;

	Invaders* pShooters[g_InvaderSquidListSize + 2 * g_InvaderSize]{};
	int count{ 0 };

	for (int i{ 0 }; i < g_InvaderSquidListSize; i++)
	{
		if (arrInvaderSquid[i].isActive && !arrInvaderSquid[i].InvaderProjectile.isActive)
			pShooters[count++] = &arrInvaderSquid[i];
	}
	for (int i{ 0 }; i < g_InvaderSize; i++)
	{
		if (arrInvaderCrab[i].isActive && !arrInvaderCrab[i].InvaderProjectile.isActive)
			pShooters[count++] = &arrInvaderCrab[i];
		if (arrInvaderOctopus[i].isActive && !arrInvaderOctopus[i].InvaderProjectile.isActive)
			pShooters[count++] = &arrInvaderOctopus[i];
	}

	if (count == 0)
	{
		return;
	}

	Invaders& shooter{ *pShooters[rand() % count] };
	shooter.InvaderProjectile.size = Rectf{ shooter.hitbox.left + shooter.hitbox.width / 2, shooter.hitbox.top + shooter.hitbox.height, 3, 20 };
	shooter.InvaderProjectile.speed = 700;
	shooter.InvaderProjectile.white = Color4f{ 1.f, 1.f, 1.f, 1.f };
	shooter.InvaderProjectile.isActive = true;
}

void InitialiseUfo()
{
	const float size{ 600.f };
	const int xPosition{ 0 };
	const int yPosition{ 66 };
	const int score{ 50 };
	g_Ufo.hitbox.left = xPosition;
	g_Ufo.hitbox.top = yPosition;
	g_Ufo.hitbox.width = size;
	g_Ufo.hitbox.height = size;
	g_Ufo.image = g_ImgUfo;
	g_Ufo.score = score;
	g_Ufo.scale = 0.08f;
}

void DrawUfo()
{
	if (g_Ufo.isActive)
	{
		Rectf ufoBounds{ g_Ufo.hitbox.left, g_Ufo.hitbox.top, g_Ufo.hitbox.width * g_Ufo.scale, g_Ufo.hitbox.height * g_Ufo.scale };
		SetColor(1.f, 0.f, 0.f);
		DrawTexture(g_Ufo.image, ufoBounds);
	}
}

void UpdateUfoSpawn(float elapsedSec)
{
	if (!g_Ufo.isActive)
	{
		g_UfoSpawnTimer += elapsedSec;
	}
	

	if (g_UfoSpawnTimer >= 20)
	{
		InitialiseUfo();
		g_Ufo.isActive = true;
		g_UfoSpawnTimer = 0;
	}
	
	if (g_Ufo.isActive && g_Ufo.hitbox.left + g_Ufo.hitbox.width * g_Ufo.scale >= g_WindowWidth)
	{
		g_Ufo.isActive = false;
		
	}

}
void UpdateUfoMovement()
{
	g_Ufo.hitbox.left++;
}

void UfoCollision()
{
	if (g_Player.playerProjectile.isActive && g_Ufo.isActive
		&& g_Player.playerProjectile.size.left < g_Ufo.hitbox.left + g_Ufo.hitbox.width * g_Ufo.scale
		&& g_Player.playerProjectile.size.left + g_Player.playerProjectile.size.width > g_Ufo.hitbox.left
		&& g_Player.playerProjectile.size.top < g_Ufo.hitbox.top + g_Ufo.hitbox.height * g_Ufo.scale
		&& g_Player.playerProjectile.size.top + g_Player.playerProjectile.size.height > g_Ufo.hitbox.top)
	{
		g_GameScore += g_Ufo.score;
		g_Player.playerProjectile.isActive = false;
		g_Ufo.isActive = false;
		UpdateScoreText();
	}
}
void InitialisePlayer()
{
	int playerOffset{ 100 };

	g_Player.lives = 3;
	g_Player.size.left = g_WindowWidth / 2;
	g_Player.size.top = g_WindowHeight - playerOffset;
	g_Player.movementSpeed = 1;
	g_Player.size.height = 257;
	g_Player.size.width = 415;
	g_Player.scale = 0.1f;
	
}
void DrawPlayer()
{
	Rectf playerBounds{ g_Player.size.left, g_Player.size.top, g_Player.size.width * g_Player.scale, g_Player.size.height * g_Player.scale };
	DrawTexture(g_Player.image, playerBounds);

}

void PlayerCollision(Invaders arrinvader[], int size)
{
	for (int i{ 0 }; i < size; i++)
	{
		if (arrinvader[i].InvaderProjectile.isActive
			&& arrinvader[i].InvaderProjectile.size.left < g_Player.size.left + g_Player.size.width * g_Player.scale
			&& arrinvader[i].InvaderProjectile.size.left + arrinvader[i].InvaderProjectile.size.width > g_Player.size.left
			&& arrinvader[i].InvaderProjectile.size.top < g_Player.size.top + g_Player.size.height * g_Player.scale
			&& arrinvader[i].InvaderProjectile.size.top + arrinvader[i].InvaderProjectile.size.height > g_Player.size.top)
		{
			--g_Player.lives;
			arrinvader[i].InvaderProjectile.isActive = false;
			UpdateLivesCounter();
		}
	}

}


void UpdatePlayer()
{
	if (g_InputSystem.keyleft)
	{
		if (g_Player.size.left > g_BeginBorder)
		{
			g_Player.size.left -= g_Player.movementSpeed;
		}
	}
	if (g_InputSystem.keyright)
	{
		if (g_Player.size.left < g_EndBorder)
		{
			g_Player.size.left += g_Player.movementSpeed;
		}
	}
}

void DrawLivesCounter()
{
	DrawTexture(g_PlayerLivesText, Point2f{ g_WindowWidth / 30, g_WindowHeight - 40 });
}
void UpdateLivesCounter()
{
	DeleteTexture(g_PlayerLivesText);
	TextureFromString(std::to_string(g_Player.lives), "space-invaders-full-version.otf", 18, Color4f{ 1.f, 1.f, 1.f, 1.f }, g_PlayerLivesText);
}
void InitialisePlayerProjectile()
{
	int xOffset{ 18 };
	int yOffset{ 22 };
	g_Player.playerProjectile.size = Rectf{g_Player.size.left + xOffset, g_Player.size.top - yOffset, 3, 20 };
	g_Player.playerProjectile.speed = 700;
	g_Player.playerProjectile.white = Color4f{ 1.f,1.f,1.f,1.f };

}
void DrawProjectile(Projectile& projectile)
{
	if (projectile.isActive)
	{
		SetColor(projectile.white);
		FillRect(projectile.size);
	}
}

void UpdateProjectle(float elapsedSec, Projectile& projectile, bool goesDown)
{
	if (projectile.isActive)
	{
		if (goesDown)
		{
			projectile.size.top += projectile.speed * elapsedSec;
		}
		else
		{
			projectile.size.top -= projectile.speed * elapsedSec;
		}
	}
	if (projectile.size.top + projectile.size.height < g_UpperBorder || projectile.size.top > g_WindowHeight)
	{
		projectile.isActive = false;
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
	imageLoaded = TextureFromFile("Ufo.png", g_ImgUfo);
	if (!imageLoaded)
	{
		std::cout << "Can not find the InvaderOctopus texture \n";
	}
}

void DeleteImage()
{
	DeleteTexture(g_Player.image);
	DeleteTexture(g_imgBunker);
	DeleteTexture(g_Octopus);
	DeleteTexture(g_Crab);
	DeleteTexture(g_Squid);
	DeleteTexture(g_ImgUfo);
	DeleteTexture(g_TextScore);
	DeleteTexture(g_NumberScore);
	DeleteTexture(g_GameOverText);
	DeleteTexture(g_PlayerLivesText);
	DeleteTexture(g_TextLevel);
	DeleteTexture(g_Octopus);
	DeleteTexture(g_Crab);
	DeleteTexture(g_Squid);
}

void InitText()
{
	//score text
	bool textLoaded{ TextureFromString("SCORE<1>   HI-SCORE   SCORE<2> " ,"space-invaders-full-version.otf", 18, Color4f{1.f, 1.f, 1.f, 1.f }, g_TextScore) };
	if (!textLoaded)
	{
		std::cout << "Can not find the Space Invaders text font \n";
	}
	//score number
	textLoaded = TextureFromString("0000", "space-invaders-full-version.otf", 18, Color4f{1.f, 1.f, 1.f, 1.f}, g_NumberScore);
	if (!textLoaded)
	{
		std::cout << "Can not find the Space Invaders text font \n";
	}
	//game over
	textLoaded = TextureFromString("GAME OVER", "space-invaders-full-version.otf", 18, Color4f{ 1.f, 1.f, 1.f, 1.f }, g_GameOverText);
	if (!textLoaded)
	{
		std::cout << "Can not find the Space Invaders text font \n";
	}
	//player lives
	textLoaded = TextureFromString(std::to_string(g_Player.lives), "space-invaders-full-version.otf", 18, Color4f{ 1.f, 1.f, 1.f, 1.f }, g_PlayerLivesText);
	if (!textLoaded)
	{
		std::cout << "Can not find the Space Invaders text font \n";
	}
	//level
	textLoaded = TextureFromString("Level " + std::to_string(g_GameLevel), "space-invaders-full-version.otf", 18, Color4f{1.f, 1.f, 1.f, 1.f}, g_TextLevel);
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
		g_arrBunker[i].Durability = 8;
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
void CheckBunkerHit(Projectile& projectile)
{
	for (int i{ 0 }; i < g_BunkerAmount; i++)
	{
		if (projectile.isActive && g_arrBunker[i].isActive
			&& projectile.size.left < g_arrBunker[i].size.left + g_arrBunker[i].size.width
			&& projectile.size.left + projectile.size.width > g_arrBunker[i].size.left
			&& projectile.size.top < g_arrBunker[i].size.top + g_arrBunker[i].size.height
			&& projectile.size.top + projectile.size.height > g_arrBunker[i].size.top)
		{
			projectile.isActive = false;
			g_arrBunker[i].Durability--;
			if (g_arrBunker[i].Durability <= 0)
			{
				g_arrBunker[i].isActive = false;
			}
		}
	}
}

void BunkerCollision()
{
	CheckBunkerHit(g_Player.playerProjectile);

	for (int i{ 0 }; i < g_InvaderSquidListSize; i++)
	{
		CheckBunkerHit(arrInvaderSquid[i].InvaderProjectile);
	}
	for (int i{ 0 }; i < g_InvaderSize; i++)
	{
		CheckBunkerHit(arrInvaderCrab[i].InvaderProjectile);
		CheckBunkerHit(arrInvaderOctopus[i].InvaderProjectile);
	}
}

void DrawGameOverText()
{
	DrawTexture(g_GameOverText, Point2f{ g_WindowWidth / 3, 120.f });
}
void GameOver()
{
	for (int i{}; i < g_InvaderSize; i++)
	{
		if(arrInvaderSquid[i].isActive && arrInvaderSquid[i].hitbox.top >= g_Player.size.top - g_Player.size.height * g_Player.scale 
			|| arrInvaderOctopus[i].isActive && arrInvaderOctopus[i].hitbox.top >= g_Player.size.top - g_Player.size.height * g_Player.scale
			|| arrInvaderCrab[i].isActive && arrInvaderCrab[i].hitbox.top >= g_Player.size.top - g_Player.size.height * g_Player.scale)
		{
			g_GameOver = true;
		}
	}

	if (g_Player.lives <= 0)
	{
		g_GameOver = true;
	}

}

void DrawGreenBar()
{
	SetColor(0.f, 1.f, 0.f);
	FillRect(0, g_LowerBorder, g_WindowWidth, 2);
}
void GameReset()
{
	int winnerPoints{ 100 };
	float removedMovementspeed{ 0.4f };
	float increasedMovementspeed{ 0.1f };

	for (int i{ 0 }; i < g_InvaderSquidListSize; i++)
	{
		if (arrInvaderSquid[i].isActive)
		{
			return;
		}

	}
	for (int i{ 0 }; i < g_InvaderSize; i++)
	{
		if (arrInvaderSquid[i].isActive ||
			arrInvaderCrab[i].isActive)
		{
			return;
		}
		
	}
	g_MovementSpeedInvaders = abs(g_MovementSpeedInvaders);
	g_GameScore += winnerPoints;
	g_MovementSpeedInvaders -= removedMovementspeed;
	g_MovementSpeedInvaders += increasedMovementspeed;
	InitialiseInvaders();

	++g_GameLevel;
	UpdateLevelCounter();

		
}

void DrawLevelCounter()
{
	DrawTexture(g_TextLevel, Point2f{ g_WindowWidth / 1.33f, g_WindowHeight - 40 });
}
void UpdateLevelCounter()
{
	DeleteTexture(g_TextLevel);
	TextureFromString("Level " + std::to_string(g_GameLevel), "space-invaders-full-version.otf", 18, Color4f{1.f, 1.f, 1.f, 1.f}, g_TextLevel);
}
#pragma endregion