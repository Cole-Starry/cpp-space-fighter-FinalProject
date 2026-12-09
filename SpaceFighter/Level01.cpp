#include "Level01.h"


void Level01::LoadContent(ResourceManager& resourceManager)
{
	SetDifficultyProgression(3, 25);
	// Setup enemy ships
	Texture* pTexture = resourceManager.Load<Texture>("Textures\\BioEnemyShip.png");
	SetBackground(resourceManager.Load<Texture>("Textures\\SpaceBackground01.png"));
	
	float delay = 0;
	for(int i = 0; i<100; i++)
	{
		EnemySpawnWave(GetDifficultyForTime(delay), delay, pTexture, this);
	}

	Level::LoadContent(resourceManager);
}
