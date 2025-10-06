#include "Button.h"

/// <summary>
/// Button Constructor
/// </summary>
/// <param name="x"> x-coordinate of the position </param>
/// <param name="y"> y-coordinate of the position </param>
/// <param name="radius"> Radius of the button </param>
/// <param name="fill"> Fill color for the button </param>
/// <param name="pressed"> Fill color for the button when it's pressed </param>
/// <param name="outline"> Outline color of the button </param>
/// <param name="outlineThickness"> Thickness of the outline of the button </param>
Button::Button(float x, float y, float radius, sf::Color fill, sf::Color pressed, sf::Color outline, float outlineThickness) {
	this->x = x;
	this->y = y;

	this->radius = radius;

	fillCol = fill;
	pressedCol = pressed;
	outlineCol = outline;

	thickness = outlineThickness;

	this->pressed = false;
}

/// <summary>
/// Checks if the button is pressed
/// </summary>
/// <param name="coords"> Coordinates of what is supposed to press it </param>
/// <returns> True if the button is pressed : false if the button is not pressed </returns>
bool Button::ButtonPressed(const sf::Vector2f coords) {
	sf::FloatRect rectBounds({ x - radius, y - radius }, { radius * 2, radius * 2 });
	return rectBounds.contains(coords); // returns true if the coordinates fall on the button
}

/// <summary>
/// Renders the button
/// </summary>
/// <param name="screen"> The window that is drawn on </param>
void Button::Render(sf::RenderWindow& screen) {
	
	// Calculates and draws the button
	//____________________________________________________________________
	sf::CircleShape circle(radius);
	circle.setPosition({ x - radius, y - radius });

	// Changes colors of the button depending on its pressed state
	if (pressed)
		circle.setFillColor(pressedCol);
	else
		circle.setFillColor(fillCol); 

	circle.setOutlineColor(outlineCol); 
	circle.setOutlineThickness(thickness);

	UpdateBounds(circle.getGlobalBounds());

	screen.draw(circle);

	// Calculates and draws the text on the button
	//____________________________________________________________________
	sf::Text text(tp.font, tp.text);
	text.setCharacterSize(tp.fontSize);
	text.setFillColor(tp.fill);
	text.setOutlineColor(tp.outline);
	text.setOutlineThickness(tp.thickness);

	float length = static_cast<float>(tp.text.size() * tp.fontSize);
	float height = static_cast<float>(tp.fontSize);
	text.setPosition({ x - length / 3, y - height / 2 });

	screen.draw(text);
}
