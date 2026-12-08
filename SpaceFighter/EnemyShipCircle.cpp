#include "EnemyShipCircle.h"
#include "Level.h"


EnemyShipCircle::EnemyShipCircle()
{
	SetSpeed(150);
	SetMaxHitPoints(1);
	SetCollisionRadius(20);
}


void EnemyShipCircle::Update(const GameTime& gameTime)
{
	if (IsActive())
	{
		float angle = gameTime.GetTotalTime() * Math::PI + GetIndex();
		float distance = GetSpeed() * gameTime.GetElapsedTime();
		TranslatePosition(cos(angle) * distance,(sin(angle) * distance)+(GetSpeed() * gameTime.GetElapsedTime()));

		if (!IsOnScreen()) Deactivate();
	}

	EnemyShip::Update(gameTime);
}


void EnemyShipCircle::Draw(SpriteBatch& spriteBatch)
{
	if (IsActive())
	{
		const float alpha = GetCurrentLevel()->GetAlpha();
		spriteBatch.Draw(m_pTexture, GetPosition(), Color::WHITE * alpha, m_pTexture->GetCenter(), Vector2::ONE, Math::PI, 1);
	}
}
