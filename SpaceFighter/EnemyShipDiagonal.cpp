#include "EnemyShipDiagonal.h"
#include "Level.h"


EnemyShipDiagonal::EnemyShipDiagonal()
{
	SetSpeed(150);
	SetMaxHitPoints(1);
	SetCollisionRadius(20);
}


void EnemyShipDiagonal::Update(const GameTime& gameTime)
{
	if (IsActive())
	{
		int SpinY;
		float x = sin(gameTime.GetTotalTime() * Math::PI + GetIndex());
		x *= GetSpeed() * gameTime.GetElapsedTime() * 1.4f;
		double time = static_cast<int>(gameTime.GetTotalTime()) % 10;
		if (time < 5)
		{
			SpinY = 1;
		}
		else {
			SpinY = -1;
		}
		TranslatePosition(x, (SpinY*x)+(GetSpeed() * gameTime.GetElapsedTime()));
		if (!IsOnScreen()) Deactivate();
	}

	EnemyShip::Update(gameTime);
}


void EnemyShipDiagonal::Draw(SpriteBatch& spriteBatch)
{
	if (IsActive())
	{
		const float alpha = GetCurrentLevel()->GetAlpha();
		spriteBatch.Draw(m_pTexture, GetPosition(), Color::WHITE * alpha, m_pTexture->GetCenter(), Vector2::ONE, Math::PI, 1);
	}
}
