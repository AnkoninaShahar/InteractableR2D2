#pragma once

#include "Object.h"

#include <cmath>
#include <vector>
#include <string>
#include <iostream>
#include <SFML/Graphics.hpp>

#define GRAVITY 3.f

/// <summary>
/// Represents an object that respects the laws of physics
/// </summary>
class PhysicsObject : public Object<PhysicsObject>
{
public: 
	using Object::Object;
	PhysicsObject(float x, float y, std::string spriteName, bool lockRotation);

	void Accelerate(float vx, float vy);

	void Act(sf::RenderWindow& screen) override {
		CollideWithBoundaries(screen); // Collides with the screen bounds

		Accelerate(0, GRAVITY); // Applys gravity
		Decelerate();

		// Moves the object based on its velocity
		float deltaX = x + vx, deltaY = y + vy;
		MoveTo(deltaX, deltaY);

		// Rotates object based on its velocity in the x direction if rotation isn't locked
		if (!lockRotation && static_cast<int>(vy) != 0)
			Rotate(vx);

		if (static_cast<int>(vx) == 0 && static_cast<int>(vy) == 0)
			TipOver();
	}

	virtual void Collision(PhysicsObject* other) override;

	void SetVelocity(float vx, float vy) {
		this->vx = vx;
		this->vy = vy;
	}
	const std::vector<float> GetVelocity() {
		return std::vector<float>(2) = { vx, vy };
	}
	
	void AddToCollisions(PhysicsObject* p);
	void RemoveFromCollisions(PhysicsObject* p);

protected:
	float vx = 0, vy = 0; // Velocity of the physics object
	bool lockRotation = false;

	std::vector<PhysicsObject*> collisionList = { nullptr }; // Every physics object colliding with this object

	float tippingVelocity = 0, tippingAcceleration = 0;

	// The bound of the screen the object is colliding with
	enum bounds {
		leftWall,
		rightWall,
		ground,
		none
	};
	bounds lastCollided = none;

	void CollideWithBoundaries(sf::RenderWindow& screen) override;

private:
	void Decelerate();

	void BoundaryCollision(float& finalVelocity, float velocity, int distFromBounds, bounds boundName);

	void TipOver();
};

