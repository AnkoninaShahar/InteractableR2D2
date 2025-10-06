#include "Animator.h"

/// <summary>
/// Constructor for the Animator class
/// </summary>
/// <param name="texture"> The sprite sheet being animated </param>
/// <param name="rows"> Number of rows in the sprite sheet </param>
/// <param name="col"> Number of columns in the sprite sheet </param>
/// <param name="speed"> Speed of the animation (higher = slower) </param>
/// <param name="endFrames"> Number of frames after the last frame </param>
Animator::Animator(sf::Texture texture, int rows, int col, int speed, int endFrames) {
	this->texture = texture;

	this->rows = rows;
	this->col = col;

	this->speed = speed;
	this->endFrames = endFrames;

	frame = 0;
	timer = 0;

	animationEnded = true;
}

/// <summary>
/// Sets up the frames from the sprite sheet
/// </summary>
/// <param name="animChoice"> Choice of the animation </param>
void Animator::SetUpFrames(int animChoice) {

	//General reset
	frames.clear();
	animationEnded = false;

	sf::Vector2i texSize = { static_cast<int>(texture.getSize().x), static_cast<int>(texture.getSize().y) }; // Size of the texture

	// Calculates the rectangles for the sprite sheet to create frames for the animation
	for (int i = 0; i < col; ++i)
		frames.push_back(sf::IntRect({ i * texSize.x / col, animChoice * texSize.y / rows }, { texSize.x / col, texSize.y / rows }));
}

/// <summary>
/// Animates the frames chosen
/// </summary>
void Animator::AnimateFrames() {
	if (timer <= 0) {
		if (frame < col + endFrames)
			frame++;
		else {
			frame = 0;
			animationEnded = true;
		}
		timer = speed;
	}
	timer--;
}
