#include "Level02.h"
#include "BioEnemyShip.h"
#include "EnemyShipLine.h"
#include "EnemyShipDiagonal.h"
#include "EnemyShipCircle.h"

void Level02::LoadContent(ResourceManager& resourceManager)
{
	SetDifficultyProgression(7, 15);

	// Setup enemy ships
	Texture* pTexture = resourceManager.Load<Texture>("Textures\\BioEnemyShip.png");
	SetBackground(resourceManager.Load<Texture>("Textures\\SpaceBackground02.png"));

	float delay = 5;
	for (int i = 0; i < 100; i++)
	{
		EnemySpawnWave(GetDifficultyForTime(delay), delay, pTexture, this);
	}

	Level::LoadContent(resourceManager);
}

