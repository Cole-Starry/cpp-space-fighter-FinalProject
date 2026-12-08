#include <iostream>
#include <random>

#include "Level02.h"
#include "BioEnemyShip.h"
#include "EnemyShipLine.h"
#include "EnemyShipDiagonal.h"
#include "EnemyShipCircle.h"

using namespace std;

random_device rd2;
mt19937 gen2(rd2());
uniform_int_distribution<> dist2(1, 4);

void Level02::LoadContent(ResourceManager& resourceManager)
{
	// Setup enemy ships
	Texture* pTexture = resourceManager.Load<Texture>("Textures\\BioEnemyShip.png");

	const int COUNT = 22;

	double xPositions[COUNT] =
	{
		0.25, 0.2, 0.3,
		0.75, 0.8, 0.7,
		0.3, 0.25, 0.35, 0.2, 0.4,
		0.7, 0.75, 0.65, 0.8, 0.6,
		0.5, 0.4, 0.6, 0.45, 0.55, .6
	};

	double delays[COUNT] =
	{
		0.0, 0.25, 0.25,
		3.0, 0.25, 0.25,
		3.25, 0.25, 0.25, 0.25, 0.25,
		3.25, 0.25, 0.25, 0.25, 0.25,
		3.5, 0.3, 0.3, 0.3, 0.3, 0.3
	};

	float delay = 3.0; // start delay
	Vector2 position;

	int rand;
	int time = 0;
	for (int i = 0; i < COUNT; i++)
	{
		if (time == 0)
		{
			rand = dist2(gen2);
			time = dist2(gen2);
		}
		delay += delays[i];
		position.Set(xPositions[i] * Game::GetScreenWidth(), -pTexture->GetCenter().Y);

		EnemyShip* pEnemy = nullptr;
		if (rand == 1)
		{
			EnemyShipLine* pLineEnemy = new EnemyShipLine();
			pLineEnemy->SetTexture(pTexture);
			pEnemy = pLineEnemy;
		}
		else if (rand == 2)
		{
			EnemyShipDiagonal* pDiagonalEnemy = new EnemyShipDiagonal();
			pDiagonalEnemy->SetTexture(pTexture);
			pEnemy = pDiagonalEnemy;
		}
		else if (rand == 3)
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

	Level::LoadContent(resourceManager);
}

