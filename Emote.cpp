#include "Emote.h"

/// <summary>
/// Constructor for the Emote class
/// </summary>
/// <param name="spriteName"> A sprite sheet containing the emotes </param>
/// <param name="numRows"> Number of rows in the sprite sheet </param>
/// <param name="numCols"> Number of columns in the sprite sheet </param>
/// <param name="speed"> Speed that the animation plays at </param>
/// <param name="endframes"> Number of frames after the last frame </param>
/// <param name="scale"> Scale of the emotes </param>
/// <param name="target"> Physics object that is emoting </param>
Emote::Emote(std::string spriteName, int numRows, int numCols, int speed, int endFrames, sf::Vector2f scale, PhysicsObject* target) {
	
	this->target = target;

	SetUpValues(0, 0, spriteName);
	this->scale = scale;

	animator = new Animator(texture, numRows, numCols, speed, endFrames);
}

/// <summary>
/// Deconstructor for the Emote class
/// </summary>
Emote::~Emote() {
	// Deletes the pointers
	delete target;
	delete animator;
}

/// <summary>
/// Selects an emote
/// </summary>
/// <param name="choice"> The new emote chosen </param>
void Emote::SelectEmote(const int choice) {
	animator->SetUpFrames(choice);
}

/// <summary>
/// Renders the emote above the target
/// </summary>
/// <param name="screen"> The window that is drawn on </param>
/// <param name="posOffset"> Offset in the position to properly place the emote relative to the target </param>
void Emote::Render(sf::RenderWindow& screen, sf::Vector2f posOffset) {
	if (!animator->getAnimationStatus()) {
		animator->AnimateFrames();

		sf::Sprite sprite(texture);

		sprite.setTextureRect(animator->getCurrentFrame());
		sprite.setOrigin(origin);
		sprite.setPosition({ target->GetPosition().x + posOffset.x, target->GetPosition().y + posOffset.y });
		sprite.setScale(scale);
		sprite.setRotation(sf::degrees(degrees));

		UpdateBounds(sprite.getGlobalBounds());

		screen.draw(sprite);
	}
}