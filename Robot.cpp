#include "Robot.h"

// Constructors for the Robot class
Robot::Robot() {
	SetUpValues();
}
Robot::Robot(float x, float y) {
	SetUpValues(x, y);
}
Robot::Robot(float x, float y, std::string spriteName) {
	SetUpValues(x, y, spriteName);
}
Robot::Robot(float x, float y, std::string spriteName, bool lockRotation) {
	this->lockRotation = lockRotation;
	SetUpValues(x, y, spriteName);
}
Robot::Robot(const Robot& other) {
	lockRotation = other.lockRotation;
	SetUpValues(other.x, other.y, other.spriteName);
}

void Robot::SetUpValues(float x, float y, std::string spriteName) {
	srand(static_cast<unsigned int>(time(0))); // Sets a random seed

	// Sets up the two sprites for a robot (looking left and right) 
	sf::Vector2i texSize = { static_cast<int>(texture.getSize().x), static_cast<int>(texture.getSize().y) };
	dir[0] = sf::IntRect({ 0, 0 }, { texSize.x / 2, texSize.y });
	dir[1] = sf::IntRect({ texSize.x / 2, 0 }, { texSize.x, texSize.y });

	Object::SetUpValues(x, y, spriteName);
	
	// Sets default values
	face = left;
	emote = none;

	// Setting the properties of the sprite
	spriteSize = { static_cast<float>(dir[face].size.x - dir[face].position.x), static_cast<float>(dir[face].size.y) };
	scale = { 100 / spriteSize.x, 200 / spriteSize.y };
	origin = { spriteSize.x / 2, spriteSize.y / 4 };

	// Setting up the emote functionality
	e = new Emote("ThoughtsSpriteSheet.png", 4, 8, 10, 10, { 3, 3}, this);
}

void Robot::Render(sf::RenderWindow& screen) {

	// Renders the emotes
	if (emote != none) {
		e->Render(screen, {350, 35});
		if (e->getAnimationStatus())
			emote = none;
	}

	// Draws the proper sprite
	sf::Sprite sprite(texture);

	sprite.setTextureRect(dir[face]);
	sprite.setOrigin(origin);
	sprite.setPosition({ x, y });
	sprite.setScale(scale);
	sprite.setRotation(sf::degrees(degrees));

	UpdateBounds(sf::FloatRect(sprite.getGlobalBounds().position, { spriteSize.x * scale.x, spriteSize.y * scale.y / 1.5f }));

	screen.draw(sprite);
}


