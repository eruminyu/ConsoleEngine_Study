#pragma once

#include <Actor/Actor.h>

class EnemyBullet:public Craft::Actor
{
	TYPE_DECLARATIONS(EnemyBullet, Actor)

public:
	EnemyBullet(
		const Craft::Vector2& position,
		float moveSpeed = 15.0f
	);

private:
	// 이벤트 함수 오버라이드
	virtual void Tick(float deltaTime) override;

private:
	float moveSpeed = 0.0f;
	float yPosition = 0.0f;

};

