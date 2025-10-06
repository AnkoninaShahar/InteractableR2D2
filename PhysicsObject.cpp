#include "PhysicsObject.h"

/// <summary>
/// Constructor for the Physics Object class
/// </summary>
/// <param name="x"> x-coordinate of the object </param>
/// <param name="y"> y-coordinate of the object </param>
/// <param name="spriteName"> Name of the sprite in the folder </param>
/// <param name="lockRotation"> Locks the rotation of an object </param>
PhysicsObject::PhysicsObject(float x, float y, std::string spriteName, bool lockRotation) {
	this->lockRotation = lockRotation;
	SetUpValues(x, y, spriteName);
}

/// <summary>
/// Accelerates an object
/// </summary>
/// <param name="vx"> Change in velocity in the x direction </param>
/// <param name="vy"> Change in velocity in the y direction </param>
void PhysicsObject::Accelerate(float vx, float vy) {
	this->vx += vx;
	this->vy += vy;
}

/// <summary>
/// Slows down an object accounting for forces such as friction and drag in a simple manner
/// </summary>
void PhysicsObject::Decelerate() {
	vx -= (static_cast<int>(vy) == 0) ? vx * 0.3f : vx * 0.07f;
	vy -= vy * 0.07f;
}

void PhysicsObject::Collision(PhysicsObject* other)  {

	// Deals with the collision between the objects
	//-------------------------------------------------------------
	float fvx = 0, fvy = 0;

	sf::Vector2f center = { x + rectBounds.size.x / 2, y + rectBounds.size.y / 2 };
	sf::Vector2f centerOther = { other->x + other->rectBounds.size.x / 2, other->y + other->rectBounds.size.y / 2 };

	float deltaX = 1.5f * abs(center.x - centerOther.x), deltaY =  abs(center.y - centerOther.y);
	if (deltaY > deltaX) {
		if (center.y < centerOther.y) {
			fvy = fminf(-2.f * vy, -GRAVITY);
			if (fvy == -GRAVITY)
				MoveTo(x, y - (rectBounds.position.y + rectBounds.size.y - other->rectBounds.position.y));
		}
	}
	else
		fvx = (abs(other->vx) > 10 && static_cast<int>(vx) == 0 && static_cast<int>(other->vx) != 0) ? 0.75f * other->vx : 0.05f * (center.x - centerOther.x);

	Accelerate(fvx, fvy);

	// Plays colliding sounds
	//-------------------------------------------------------------
	if (std::find(collisionList.begin(), collisionList.end(), other) == collisionList.end())
		PlaySound(spriteName.substr(0, spriteName.find('.')));
}

void PhysicsObject::CollideWithBoundaries(sf::RenderWindow& screen) {
	bool floorCollision = rectBounds.position.y + rectBounds.size.y >= screen.getSize().y - 35;
	bool leftWallCollision = rectBounds.position.x <= -5;
	bool rightWallCollision = rectBounds.position.x + rectBounds.size.x >= screen.getSize().x + 5;

	// Checks collisions with the floor of the screen
	if (floorCollision)
		BoundaryCollision(vy, fminf(-1.2f * abs(vy), -GRAVITY), static_cast<int>(rectBounds.position.y + rectBounds.size.y - (screen.getSize().y - 35)), ground);

	// Checks collisions with the left wall of the screen
	if (leftWallCollision)
		BoundaryCollision(vx, 1.2f * abs(vx), static_cast<int>(rectBounds.position.x + 5), leftWall);

	// Checks collisions with the right wall of the screen
	if (rightWallCollision)
		BoundaryCollision(vx, -1.2f * abs(vx), static_cast<int>(rectBounds.position.x + rectBounds.size.x - (screen.getSize().x + 5)), rightWall);

	// Checks if none are being collided with
	if (!floorCollision && !leftWallCollision && !rightWallCollision)
		lastCollided = none;
}

/// <summary>
/// Performs the collision done by the boundary
/// </summary>
/// <param name="finalVelocity"> The velocity of the object post collision </param>
/// <param name="velocity"> The new velocity of the object </param>
/// <param name="distFromBounds"> The distance between the object and the boundary it collided with </param>
/// <param name="boundName"> Name of the boundary the object collided with </param>
void PhysicsObject::BoundaryCollision(float& finalVelocity, float velocity, int distFromBounds, bounds boundName) {
	finalVelocity = velocity - distFromBounds / 100.f;
	if (lastCollided != boundName) {
		PlaySound(spriteName.substr(0, spriteName.find('.')));
		lastCollided = boundName;
	}
}

/// <summary>
/// Tips the object over to achieve stability
/// </summary>
void PhysicsObject::TipOver() {
	int limitedDegrees = (static_cast<int>(degrees) % 360 + 360) % 360;

	bool negTurn = (limitedDegrees > 5 && limitedDegrees <= 45) || (limitedDegrees > 95 && limitedDegrees <= 135)
		|| (limitedDegrees > 185 && limitedDegrees <= 225) || (limitedDegrees > 275 && limitedDegrees <= 315);
	bool posTurn = (limitedDegrees > 45 && limitedDegrees < 85) || (limitedDegrees > 135 && limitedDegrees < 175)
		|| (limitedDegrees > 225 && limitedDegrees < 265) || (limitedDegrees > 315 && limitedDegrees < 355);

	if (posTurn)
		tippingVelocity += 0.01f;
	else if (negTurn)
		tippingVelocity -= 0.01f;
	else {
		tippingVelocity = 0;
		tippingAcceleration = 0;
	}
	tippingAcceleration += tippingVelocity;

	Rotate(tippingAcceleration);
	MoveTo(x + tippingAcceleration, y);
}

/// <summary>
/// Adds a physics object to the list of every physics object this object is colliding with
/// </summary>
/// <param name="p"> The other physics object </param>
void PhysicsObject::AddToCollisions(PhysicsObject* p) {
	if (std::find(collisionList.begin(), collisionList.end(), p) == collisionList.end())
		collisionList.push_back(p);
}

/// <summary>
/// Removes a physics objects from the list of every physics object this object is colliding with
/// </summary>
/// <param name="p"> The other physics object </param>
void PhysicsObject::RemoveFromCollisions(PhysicsObject* p) {
	if (std::find(collisionList.begin(), collisionList.end(), p) != collisionList.end())
		collisionList.erase(std::find(collisionList.begin(), collisionList.end(), p));
}


