#include "Explosion.h"

// Constructor for the Explosion class
Explosion::Explosion(std::string spriteName, int numRows, int numCols, int speed, int endFrames, sf::Vector2f scale) {
	srand(static_cast<unsigned int>(time(0))); // Sets a random seed

	SetUpValues(0, 0, spriteName);
	this->scale = scale;

	animator = new Animator(texture, numRows, numCols, speed, endFrames);

	hasExploded = false;
}

// Deletes the animator
Explosion::~Explosion() {
	delete animator;
}

/// <summary>
/// Causes the explosion
/// </summary>
/// <param name="animChoice"> Selects the explosion animation </param>
void Explosion::Explode(int animChoice) {
	if (animator->getAnimationStatus()) {
		MoveTo(GetMousePositionFloat().x, GetMousePositionFloat().y);
		animator->SetUpFrames(animChoice);
		PlaySound((rand() % 3) + 20, true);
	}
}

/// <summary>
/// Collides with objects near the explosion
/// </summary>
/// <param name="other"> An object in the scene </param>
void Explosion::Collision(PhysicsObject* other) {
	float deltaX = other->GetPosition().x - x;
	float deltaY = other->GetPosition().y - y;

	float dist = fmaxf(sqrtf(powf(deltaX, 2) + powf(deltaY, 2)), 0.0001f);

	other->Accelerate(75 * deltaX / dist, 75 * deltaY / dist);
}

/// <summary>
/// Renders the explosion
/// </summary>
/// <param name="screen"> The window that is drawn on </param>
/// <param name="posOffset"> The offset for the x & y coordinates so the explosion is centered on the mouse </param>
void Explosion::Render(sf::RenderWindow& screen, sf::Vector2f posOffset) {

	if (!animator->getAnimationStatus()) {
		sf::Sprite sprite(texture);

		sprite.setTextureRect(animator->getCurrentFrame());
		sprite.setPosition({ x + posOffset.x, y + posOffset.y });
		sprite.setScale(scale);
		sprite.setRotation(sf::degrees(degrees));

		if (hasExploded == false) {
			rectBounds = sprite.getGlobalBounds();
			UpdateBounds(rectBounds);
			hasExploded = true;
		}
		else {
			rectBounds = sf::FloatRect({ 0, 0 }, { 0, 0 });
			UpdateBounds(rectBounds);
		}

		screen.draw(sprite);
		animator->AnimateFrames();
	}
	else
		hasExploded = false;
}
