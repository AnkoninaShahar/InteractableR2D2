#include "MouseUtilz.h"

static MouseUtilz::State status = MouseUtilz::State::none; // Tracks the state of the mouse
static bool mouseClicked = false;

// Tracks the position and a close position the mouse was previously
static sf::Vector2i pos = { 0, 0 };
static sf::Vector2i prevPos = { 0, 0 };

static int timer = 0; // timer when to update the position

/// <summary>
/// Updates the mouse position and the mouse state
/// </summary>
/// <param name="screen"> The window that is drawn on </param>
void MouseUtilz::UpdateMouse(sf::RenderWindow& screen) {

	// Updates the mouse position
	//---------------------------------------------------------------------
	pos = sf::Mouse::getPosition(screen);

	if ((timer <= 0 && status == State::hold) || status == State::click) {
		prevPos = pos;
		timer = 10;
	}
	timer--;

	// Updates the mouse state
	//---------------------------------------------------------------------
	if (sf::Mouse::isButtonPressed(sf::Mouse::Button::Left) && !mouseClicked) {
		mouseClicked = true;
		status = State::click;
	}
	else if (sf::Mouse::isButtonPressed(sf::Mouse::Button::Left) && mouseClicked) {
		status = State::hold;
	}
	else if (!sf::Mouse::isButtonPressed(sf::Mouse::Button::Left)) {
		status = State::none;
		mouseClicked = false;
	}
}

const MouseUtilz::State MouseUtilz::GetMouseState() {
	return status;
}

const sf::Vector2i MouseUtilz::GetMousePosition() {
	return pos;
}
const sf::Vector2i MouseUtilz::GetMousePrevPosition() {
	return prevPos;
}

const sf::Vector2f MouseUtilz::GetMousePositionFloat() {
	return sf::Vector2f{ static_cast<float>(pos.x), static_cast<float>(pos.y) };
}
const sf::Vector2f MouseUtilz::GetMousePrevPositionFloat() {
	return sf::Vector2f{ static_cast<float>(prevPos.x), static_cast<float>(prevPos.y) };
}