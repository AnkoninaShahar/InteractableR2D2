#pragma once

#include "Object.h"
#include "PhysicsObject.h"

/// <summary>
/// Represents an object is stationary
/// </summary>
class StaticObject : public Object<PhysicsObject>
{
public:
	// Constructors of the Static Object class
	using Object::Object;

	void Act(sf::RenderWindow& screen) override {}
	void Collision(PhysicsObject* other) override {}

protected:
	void CollideWithBoundaries(sf::RenderWindow& screen) override {}
};

