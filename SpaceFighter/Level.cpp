#include "Level.h"
#include "EnemyShip.h"
#include "Blaster.h"
#include "GameplayScreen.h"
#include "SpaceFighter.h"
#include "BioEnemyShip.h"
#include "EnemyShipLine.h"
#include "EnemyShipDiagonal.h"
#include "EnemyShipCircle.h"

using namespace std;

vector<Explosion*> Level::s_explosions;

random_device rd;
mt19937 gen(rd());

bool InputUpgrade(Upgrade& upgrade, array<Upgrade, UpgradeSize>& upgrades, PlayerShip* pPlayerShip,
	vector<Projectile*>& projectiles);
string AllCap(string s);

// Collision Callback Functions

/** brief Callback function for when the player shoots an enemy. */
void PlayerShootsEnemy(GameObject* pObject1, GameObject* pObject2)
{
	bool m = pObject1->HasMask(CollisionType::Enemy);
	EnemyShip* pEnemyShip = (EnemyShip*)((m) ? pObject1 : pObject2);
	Projectile* pPlayerProjectile = (Projectile*)((!m) ? pObject1 : pObject2);
	pEnemyShip->Hit(pPlayerProjectile->GetDamage());
	pPlayerProjectile->Deactivate();
}

/** brief Callback function for when the player collides with an enemy. */
void PlayerCollidesWithEnemy(GameObject* pObject1, GameObject* pObject2)
{
	bool m = pObject1->HasMask(CollisionType::Player);
	PlayerShip* pPlayerShip = (PlayerShip*)((m) ? pObject1 : pObject2);
	EnemyShip* pEnemyShip = (EnemyShip*)((!m) ? pObject1 : pObject2);
	pPlayerShip->Hit(pEnemyShip->GetHitPoints());
	pEnemyShip->Hit(std::numeric_limits<float>::max());
}


Level::Level()
{
	m_sectorSize.X = 64;
	m_sectorSize.Y = 64;

	m_sectorCount.X = (float)((Game::GetScreenWidth() / (int)m_sectorSize.X) + 1);
	m_sectorCount.Y = (float)((Game::GetScreenHeight() / (int)m_sectorSize.Y) + 1);

	m_totalSectorCount = m_sectorCount.X * m_sectorCount.Y;

	m_pSectors = new std::vector<GameObject*>[m_totalSectorCount];
	m_pCollisionManager = new CollisionManager();

	GameObject::SetCurrentLevel(this);

	// Setup player ship
	m_pPlayerShip = new PlayerShip();
	Blaster* pBlaster = new Blaster("Main Blaster");
	pBlaster->SetProjectilePool(&m_projectiles);
	m_pPlayerShip->AttachItem(pBlaster, Vector2::UNIT_Y * -20);

	for (int i = 0; i < 100; i++)
	{
		Projectile* pProjectile = new Projectile();
		m_projectiles.push_back(pProjectile);
		AddGameObject(pProjectile);
	}

	m_pPlayerShip->Activate();
	AddGameObject(m_pPlayerShip);

	// Setup collision types
	CollisionManager* pC = GetCollisionManager();

	CollisionType playerShip = (CollisionType::Player | CollisionType::Ship);
	CollisionType playerProjectile = (CollisionType::Player | CollisionType::Projectile);
	CollisionType enemyShip = (CollisionType::Enemy | CollisionType::Ship);
	cout << "Test";
	pC->AddNonCollisionType(playerShip, playerProjectile);
	pC->AddCollisionType(playerProjectile, enemyShip, PlayerShootsEnemy);
	pC->AddCollisionType(playerShip, enemyShip, PlayerCollidesWithEnemy);

}

Level::~Level()
{
	delete[] m_pSectors;
	delete m_pCollisionManager;

	m_gameObjectIt = m_gameObjects.begin();
	for (; m_gameObjectIt != m_gameObjects.end(); m_gameObjectIt++)
	{
		delete (*m_gameObjectIt);
	}
}


void Level::LoadContent(ResourceManager& resourceManager)
{
	m_pResourceManager = &resourceManager;
	m_pPlayerShip->LoadContent(resourceManager);
	Font::SetLoadSize(20, true);

	// Setup explosions if they haven't been already
	Explosion* pExplosion;
	if (s_explosions.size() == 0) {
		AudioSample* pExplosionSound = resourceManager.Load<AudioSample>("Audio\\Effects\\Explosion.ogg");
		Animation* pAnimation = resourceManager.Load<Animation>("Animations\\Explosion.anim");
		pAnimation->Stop();

		for (int i = 0; i < 10; i++)
		{
			pExplosion = new Explosion();
			pExplosion->SetAnimation((Animation*)pAnimation->Clone());
			pExplosion->SetSound(pExplosionSound);
			s_explosions.push_back(pExplosion);
		}
	}

}


void Level::HandleInput(const InputState& input)
{
	if (input.IsNewKeyPress(Key::Q))
	{
		Console(m_upgrades);
		return;
	}
	m_pPlayerShip->HandleInput(input);
}


void Level::Update(const GameTime& gameTime)
{
	m_elapsedTime += gameTime.GetElapsedTime();
	m_difficulty = GetDifficultyForTime(m_elapsedTime);

	for (unsigned int i = 0; i < m_totalSectorCount; i++)
	{
		m_pSectors[i].clear();
	}

	m_gameObjectIt = m_gameObjects.begin();
	for (; m_gameObjectIt != m_gameObjects.end(); m_gameObjectIt++)
	{
		GameObject* pGameObject = (*m_gameObjectIt);
		pGameObject->Update(gameTime);
	}

	for (unsigned int i = 0; i < m_totalSectorCount; i++)
	{
		if (m_pSectors[i].size() > 1)
		{
			CheckCollisions(m_pSectors[i]);
		}
	}

	for (Explosion* pExplosion : s_explosions) pExplosion->Update(gameTime);

	if (!m_pPlayerShip->IsActive()) GetGameplayScreen()->Exit();
}

void Level::Console(array<Upgrade, UpgradeSize>& Upgrades)
{
	/*array<Upgrade, UpgradeSize> Upgrades =
	{ {
		{"Ship Speed", 5, 3,"SS"},
		{"Ship Health",3,99,"SH"},
		{"Fire Rate",8,3,"FR"},
		{"Bullet Speed",3,3,"BS"},
		{"Bullet Damage",8,2,"BD"},
		{"Upgrade Discount",2,5,"UD"}
		{"Max Heal",2,99,"MH"}
	} };*/
	string AfterMessage = "";
	bool continues = true;
	while (continues)
	{
		system("cls");
		cout << AfterMessage;
		AfterMessage = "";
		cout << "To Buy an Upgrade Please Input the Upgrades Name or it's Acronym(ie: Ship Health -> SH)\nTo Exit Please Input Exit\n";
		cout << "Gold: " << to_string(gold) << "\nShip Upgrades: \n";
		for (Upgrade& upgrade : Upgrades)
		{
			if (upgrade.max > 0)
			{
				cout << "	" << upgrade.Description << " | Cost: " << upgrade.cost << "\n";
			}
		}
		string input; 
		getline(cin >> ws, input);
		input = AllCap(input);
		if (input==("EXIT"))
		{
			continues = false;
		}
		if (input == "G")gold = 999;
		else
		{
			for (Upgrade& upgrade : Upgrades)
				if (input == AllCap(upgrade.Description) || input == AllCap(upgrade.acronym))
				{
					if (gold >= upgrade.cost)
					{
						if (upgrade.max > 0)
						{
							if (InputUpgrade(upgrade, Upgrades, m_pPlayerShip, m_projectiles)) AfterMessage = "Purchase Successful: " + upgrade.Description + "\n\n";
							else AfterMessage = "Purchase Failed: ????????\n\n";
						}
						else
						{
							AfterMessage = "Purchase Failed: " + upgrade.Description + " Maxed\n\n";
						}
					}
					else
					{
						AfterMessage = "Purchase Failed: Insufficient Funds for " + upgrade.Description + "\n\n";
					}
					break;
				}
			if (AfterMessage == "")
			{
				AfterMessage = "Purchase Failed: Upgrade Not Found \n\n";
			}
		}
	}
	system("cls");
}

bool InputUpgrade(Upgrade& upgrade, array<Upgrade, UpgradeSize>& upgrades, PlayerShip* pPlayerShip,
	std::vector<Projectile*>& projectiles)
{
	/*array<Upgrade, UpgradeSize> Upgrades =
	{ {
		{"Ship Speed", 5, 3,"SS"},   [0]
		{"Ship Health",3,99,"SH"},   [1]
		{"Fire Rate",8,3,"FR"},      [2]
		{"Bullet Speed",2,4,"BS"},   [3]
		{"Bullet Damage",8,2,"BD"},  [4]
		{"Upgrade Discount",5,2,"UD"}[5]
		{"Max Heal",2,99,"MH"}       [6]
	} };*/
	auto* blaster = dynamic_cast<Blaster*>(pPlayerShip->GetAttachment("Main Blaster"));
	gold -= upgrade.cost;
	for (Upgrade& upgradeA : upgrades)
	{
		if (upgrade.acronym == upgradeA.acronym) upgradeA.max--;
	}
	if (upgrade.acronym == "SS")
	{
		float speed = pPlayerShip->GetSpeed() + 150;
		if (speed > 750) speed = 750;
		pPlayerShip->SetSpeed(speed);
	}
	else if (upgrade.acronym == "SH")
	{
		upgrade.cost += pPlayerShip->GetMaxHitPoints()/5;
		pPlayerShip->SetMaxHitPoints(pPlayerShip->GetMaxHitPoints() + 1);
		pPlayerShip->SetHitPoints(pPlayerShip->GetHitPoints() + 1);
	}
	else if (upgrade.acronym == "FR")
	{
		upgrade.cost +=6;
		blaster->SetCooldownSeconds(blaster->GetCooldownSeconds() - (0.0875));
		if (blaster->GetCooldownSeconds() < 0.0875)
		{
			blaster->SetCooldownSeconds(0.0875);
		}
	}
	else if (upgrade.acronym == "BS")
	{
		for (Projectile* projectile : projectiles)
		{
			if (projectile) projectile->SetSpeed(projectile->GetSpeed() + 250);
		}
	}
	else if (upgrade.acronym == "BD")
	{
		for (Projectile* projectile : projectiles)
		{
			if (projectile) projectile->SetDamage(projectile->GetDamage() + 1);
		}
	}
	else if (upgrade.acronym == "UD")
	{
		for (Upgrade& UpgradeA : upgrades)
		{
			if (UpgradeA.acronym != "UD" && UpgradeA.cost > 1) { UpgradeA.cost -= 1; }
		}

	}
	else if (upgrade.acronym == "MH")
	{
		pPlayerShip->SetHitPoints(pPlayerShip->GetMaxHitPoints());
	}
	else
	{
		return false;
	}
	return true;
}

string AllCap(string s)
{
	string done = "";
	for each(char c in s)
	{
		if (c != ' ')done += toupper(c);
	}
	return done;
}


void Level::UpdateSectorPosition(GameObject* pGameObject)
{
	Vector2 position = pGameObject->GetPosition();
	//Vector2 previousPosition = pGameObject->GetPreviousPosition();
	Vector2 halfDimensions = pGameObject->GetHalfDimensions();

	int minX = (int)(position.X - halfDimensions.X - 0.5f);
	int maxX = (int)(position.X + halfDimensions.X + 0.5f);
	int minY = (int)(position.Y - halfDimensions.Y - 0.5f);
	int maxY = (int)(position.Y + halfDimensions.Y + 0.5f);

	//// Expand to contain the previous positions
	//minX = Math::Min(minX, (int)(previousPosition.X - halfDimensions.X - 0.5f));
	//maxX = Math::Max(maxX, (int)(previousPosition.X + halfDimensions.X + 0.5f));
	//minY = Math::Min(minY, (int)(previousPosition.Y - halfDimensions.Y - 0.5f));
	//maxY = Math::Max(maxY, (int)(previousPosition.Y + halfDimensions.Y + 0.5f));

	minX = Math::Clamp<int>(0, m_sectorCount.X - 1, minX / (int)m_sectorSize.X);
	maxX = Math::Clamp<int>(0, m_sectorCount.X - 1, maxX / (int)m_sectorSize.X);
	minY = Math::Clamp<int>(0, m_sectorCount.Y - 1, minY / (int)m_sectorSize.Y);
	maxY = Math::Clamp<int>(0, m_sectorCount.Y - 1, maxY / (int)m_sectorSize.Y);


	for (int x = minX; x <= maxX; x++)
	{
		for (int y = minY; y <= maxY; y++)
		{
			int index = y * (int)m_sectorCount.X + x;

			m_pSectors[index].push_back(pGameObject);
		}
	}
}


void Level::SpawnExplosion(GameObject* pExplodingObject)
{
	Explosion* pExplosion = nullptr;

	for (unsigned int i = 0; i < s_explosions.size(); i++)
	{
		if (!s_explosions[i]->IsActive())
		{
			pExplosion = s_explosions[i];
			break;
		}
	}

	if (!pExplosion) return;

	const float aproximateTextureRadius = 120;
	const float objectRadius = pExplodingObject->GetCollisionRadius();
	const float scaleToObjectSize = (1 / aproximateTextureRadius) * objectRadius * 2;
	const float dramaticEffect = 2.2f;
	const float scale = scaleToObjectSize * dramaticEffect;
	pExplosion->Activate(pExplodingObject->GetPosition(), scale);
}


float Level::GetAlpha() const
{
	return GetGameplayScreen()->GetAlpha();
}


void Level::CheckCollisions(std::vector<GameObject*>& gameObjects)
{
	const unsigned int objectCount = (unsigned int)gameObjects.size();

	GameObject* pFirst, * pSecond;

	for (unsigned int i = 0; i < objectCount - 1; i++)
	{
		pFirst = gameObjects[i];
		if (pFirst->IsActive())
		{
			for (unsigned int j = i + 1; j < objectCount; j++)
			{
				if (!pFirst->IsActive()) continue;

				pSecond = gameObjects[j];
				if (pSecond->IsActive())
				{
					m_pCollisionManager->CheckCollision(pFirst, pSecond);
				}
			}
		}
	}
}

void Level::Draw(SpriteBatch& spriteBatch)
{
	
	spriteBatch.Begin();

	const float alpha = GetGameplayScreen()->GetAlpha();

	if (m_pBackground) spriteBatch.Draw(m_pBackground, Vector2::ZERO, Color::WHITE * alpha);

	m_gameObjectIt = m_gameObjects.begin();
	for (; m_gameObjectIt != m_gameObjects.end(); m_gameObjectIt++)
	{
		GameObject* pGameObject = (*m_gameObjectIt);
		pGameObject->Draw(spriteBatch);
	}
	
	Font* pFont = m_pResourceManager->Load<Font>("Fonts\\arial.ttf");
	string goldText = "Gold: " + to_string(gold);
	string HealthText = "Health: " + to_string((int)m_pPlayerShip->GetHitPoints())+"/"+ to_string((int)m_pPlayerShip->GetMaxHitPoints());
	string ShopText = "Press 'Q' to Start the Shop in the Console";
	string Difficulty = "Difficulty: " + to_string(m_difficulty);

	spriteBatch.DrawString(pFont, &goldText,Vector2((float)Game::GetScreenWidth() - 20, 20), Color::YELLOW, TextAlign::Right);
	spriteBatch.DrawString(pFont, &HealthText,Vector2((float)20, 40), Color::RED, TextAlign::Left);
	spriteBatch.DrawString(pFont, &ShopText, Vector2((float)Game::GetScreenWidth()/2, 20), Color::BLUE, TextAlign::Center);
	spriteBatch.DrawString(pFont, &Difficulty, Vector2((float)20, 70), Color::PURPLE, TextAlign::Left);

	spriteBatch.End();

	// Explosions use additive blending so they need to be drawn after the main sprite batch
	spriteBatch.Begin(SpriteSortMode::Deferred, BlendState::Additive);
	for (Explosion* pExplosion : s_explosions) pExplosion->Draw(spriteBatch);
	spriteBatch.End();
}

void Level::EnemySpawnWave(int Diffuclty,float& delay, Texture* pTexture, Level* CurrentLevel)
{
	uniform_int_distribution<> Delay(2, max(4, 30 / Diffuclty));
	uniform_int_distribution<> Health(max(1, Diffuclty / 2), Diffuclty);
	uniform_int_distribution<> Enemynum(max(1,Diffuclty / 2), Diffuclty*2.5);
	uniform_int_distribution<> Type(0,4);
	uniform_int_distribution<> Screen(5, 95);
	Vector2 position;
	delay += Delay(gen);
	int type = Type(gen);
	int EnemyNum = Enemynum(gen);
	for (int i = 0; i < EnemyNum; i++)
	{
		int distance = Screen(gen);
		if (type == 1) distance = 50;
		position.Set((distance/100.0)*Game::GetScreenWidth(), -pTexture->GetCenter().Y);
		EnemyShip* pEnemy = nullptr;
		if ((type == 1) && (type != 4 || Type(gen) >= 3))
		{
			EnemyShipLine* pLineEnemy = new EnemyShipLine();
			pLineEnemy->SetTexture(pTexture);
			pEnemy = pLineEnemy;
		}
		else if ((type == 2) && (type != 4 || Type(gen) >= 3))
		{
			EnemyShipDiagonal* pDiagonalEnemy = new EnemyShipDiagonal();
			pDiagonalEnemy->SetTexture(pTexture);
			pEnemy = pDiagonalEnemy;
		}
		else if ((type == 3) && (type != 4 || Type(gen) >= 3))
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
		pEnemy->SetMaxHitPoints(Health(gen));
		pEnemy->SetHitPoints(pEnemy->GetMaxHitPoints());
		pEnemy->SetCurrentLevel(CurrentLevel);
		pEnemy->Initialize(position, (float)delay);
		CurrentLevel->AddGameObject(pEnemy);
	}
}