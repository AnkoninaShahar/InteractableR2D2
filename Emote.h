#pragma once

#include "StaticObject.h"
#include "Animator.h"

#include <cmath>

/// <summary>
/// Represents an icon that appears above a physics object that acts as an emote
/// </summary>
class Emote : public StaticObject
{
public:
	Emote(std::string spriteName, int numRows, int numCols, int speed, int endFrames, sf::Vector2f scale, PhysicsObject* target);
	~Emote();

	void SelectEmote(const int choice);

	void Render(sf::RenderWindow& screen, sf::Vector2f posOffset = { 0, 0 });

	const bool getAnimationStatus() {
		return animator->getAnimationStatus();
	}

private:
	Animator* animator; // Controls the animation

	PhysicsObject* target; // The physics object thats emoting

};