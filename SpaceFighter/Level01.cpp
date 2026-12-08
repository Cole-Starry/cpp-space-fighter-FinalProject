#include <iostream>
#include <random>


#include "Level01.h"
#include "BioEnemyShip.h"
#include "EnemyShipLine.h"
#include "EnemyShipDiagonal.h"
#include "EnemyShipCircle.h"

using namespace std;

random_device rd;
mt19937 gen(rd());
uniform_int_distribution<> dist(1, 4);


void Level01::LoadContent(ResourceManager& resourceManager)
{
	// Setup enemy ships
	Texture *pTexture = resourceManager.Load<Texture>("Textures\\BioEnemyShip.png");

	const int COUNT = 21;

	double xPositions[COUNT] =
	{
		0.25, 0.2, 0.3,
		0.75, 0.8, 0.7,
		0.3, 0.25, 0.35, 0.2, 0.4,
		0.7, 0.75, 0.65, 0.8, 0.6,
		0.5, 0.4, 0.6, 0.45, 0.55
	};
	
	double delays[COUNT] =
	{
		0.0, 0.25, 0.25,
		3.0, 0.25, 0.25,
		3.25, 0.25, 0.25, 0.25, 0.25,
		3.25, 0.25, 0.25, 0.25, 0.25,
		3.5, 0.3, 0.3, 0.3, 0.3
	};

	float delay = 3.0; // start delay
	Vector2 position;

	int rand;
	int time = 0;
	for (int i = 0; i < COUNT; i++)
	{
		if (time == 0)
		{
			rand = dist(gen);
			time = dist(gen);
		}
		rand = dist(gen);
		delay += delays[i];
		position.Set(xPositions[i] * Game::GetScreenWidth(), -pTexture->GetCenter().Y);
		EnemyShip* pEnemy = nullptr;
		if (rand==1)
		{
			EnemyShipLine* pLineEnemy = new EnemyShipLine();
			pLineEnemy->SetTexture(pTexture);
			pEnemy = pLineEnemy;
		}
		else if (rand==2)
		{
			EnemyShipDiagonal* pDiagonalEnemy = new EnemyShipDiagonal();
			pDiagonalEnemy->SetTexture(pTexture);
			pEnemy = pDiagonalEnemy;
		}
		else if (rand==3)
		{
			EnemyShipCircle* pCircleEnemy = new EnemyShipCircle();
			pCircleEnemy->SetTexture(pTexture);
			pEnemy = pCircleEnemy;
		}
		else
		{
			BioEnemyShip* pBioEnemy = new BioEnemyShip();
			pBioEnemy->SetTexture(pTexture);
			pEnemy = pBioEnemy;
		}
		
		pEnemy->SetCurrentLevel(this);
		pEnemy->Initialize(position, (float)delay);
		AddGameObject(pEnemy);
		time--;
	}

	// Setup background
	SetBackground(resourceManager.Load<Texture>("Textures\\SpaceBackground01.png"));

	Level::LoadContent(resourceManager);
}

