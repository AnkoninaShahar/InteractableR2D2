#pragma once

#include "StaticObject.h"
#include "MouseUtilz.h"
#include "Animator.h"

using namespace MouseUtilz;

/// <summary>
/// Simulates an explosion at the location of the mouse
/// </summary>
class Explosion : public StaticObject
{
public:
	Explosion(std::string spriteName, int numRows, int numCols, int speed, int endFrames, sf::Vector2f scale);
	~Explosion();

	void Explode(int animChoice);

	void Collision(PhysicsObject* other) override;

	void Render(sf::RenderWindow& screen, sf::Vector2f posOffset = { 0, 0 });

	const bool GetExplosionStatus() {
		return hasExploded;
	}

private:
	Animator* animator;

	bool hasExploded; // Tracks when the explosion is still occuring
};

