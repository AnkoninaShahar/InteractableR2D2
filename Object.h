#pragma once

#include "AudioUtilz.h"
#include "MyException.h"

#include <cmath>
#include <vector>
#include <string>
#include <utility>
#include <iostream>
#include <SFML/Graphics.hpp>

using namespace AudioUtilz;

/// <summary>
/// Represents a blueprint for an entity that is able to act, be rendered, and interact with other objects
/// </summary>
/// <typeparam name="T"> Type used for when dealing with a collision </typeparam>
template <typename T>
class Object
{
public:
	// Constructors for an object
	Object() {
		SetUpValues();
	}
	Object(float x, float y) {
		SetUpValues(x, y);
	}
	Object(float x, float y, std::string spriteName) {
		SetUpValues(x, y, spriteName);
	}
	virtual ~Object() {};

	/// <summary>
	/// An objects regular actions per loop
	/// </summary>
	/// <param name="screen"> The window that is drawn on </param>
	virtual void Act(sf::RenderWindow& screen) = 0;

	/// <summary>
	/// Checks if two objects are colliding
	/// </summary>
	/// <param name="other"> The other object being checked </param>
	/// <returns> True if their bounding rectangles overlap : false otherwise </returns>
	const bool CollisionCheck(const Object* other) {

		// Gathers information of both bounding rectangles
		sf::FloatRect rect = rectBounds;
		sf::FloatRect otherRect = other->rectBounds;

		std::vector<float> rectPoints = { rect.position.x , rect.position.x + rect.size.x
										, rect.position.y , rect.position.y + rect.size.y };

		std::vector<float> otherRectPoints = { otherRect.position.x , otherRect.position.x + otherRect.size.x
											, otherRect.position.y , otherRect.position.y + otherRect.size.y };

		// Checks if either contain on of the others four corner points
		for (int i = 0; i < 2; ++i) {
			for (int j = 2; j < 4; ++j) {
				if (rect.contains({ otherRectPoints[i], otherRectPoints[j] }) ||
					otherRect.contains({ rectPoints[i], rectPoints[j] }))
					return true;
			}
		}

		return false;
	}

	/// <summary>
	/// Affects two objects that collide
	/// </summary>
	/// <param name="other"> The other object that is colliding </param>
	virtual void Collision(T* other) = 0;

	/// <summary>
	/// Moves object to a point (x, y) on the screen
	/// </summary>
	/// <param name="x"> x-coordinate of the new position </param>
	/// <param name="y"> y-coordinate of the new position </param>
	void MoveTo(float x, float y) {
		this->x = x;
		this->y = y;
	}

	/// <summary>
	/// Moves object by (x, y)
	/// </summary>
	/// <param name="x"> Distance moved in the x direction </param>
	/// <param name="y"> Distance moved in the y direction </param>
	void Move(float x, float y) {
		this->x += x;
		this->y += y;
	}

	/// <summary>
	/// Rotates object to a specified angle
	/// </summary>
	/// <param name="angle"> The angle the object is rotated to </param>
	void RotateTo(float angle) {
		degrees = angle;
	}

	/// <summary>
	/// Rotates the object
	/// </summary>
	/// <param name="angle"> The angle in degrees the object is rotated by </param>
	void Rotate(float angle) {
		degrees += angle;
	}

	/// <summary>
	/// Draws the object on screen
	/// </summary>
	/// <param name="screen"> The window that is drawn on </param>
	virtual void Render(sf::RenderWindow& screen) {

		// Sets up the sprite
		sf::Sprite sprite(texture);
		sprite.setOrigin(origin);
		sprite.setPosition({ x, y });
		sprite.setScale(scale);

		UpdateBounds(sprite.getGlobalBounds());

		// Sets the rotation of the object
		sprite.setRotation(sf::degrees(degrees));

		// Draws the object
		screen.draw(sprite);
	}

	bool operator== (const Object& obj) const {
		return typeid(*this) == typeid(obj);
	}

	void SetTexture(const sf::Texture tex) {
		texture = tex;
	}
	const sf::Vector2f GetPosition() {
		return sf::Vector2f{ x, y };
	}
	const sf::FloatRect GetRectBounds() {
		return rectBounds;
	}
	const sf::RectangleShape GetRectBoundsTransformed() {
		return rectBoundsTransformed;
	}

	/// <summary>
	/// Prints the info of the object and shows the bounding rectangle
	/// </summary>
	/// <param name="screen"> The window that is drawn on </param>
	const void Print(sf::RenderWindow& screen) {
		PrintInfo();
		ShowCollisionBox(screen);
	}

	/// <summary>
	/// Prints position and rotation of the object
	/// </summary>
	const void PrintInfo() {
		std::cout << "X-Coord: " << x << "\t\tY-Coord: " << y << "\t\tDegrees: " << degrees << std::endl;
	}

	/// <summary>
	/// Shows the bounding rectangle of the object
	/// </summary>
	/// <param name="screen"> The window that is drawn on </param>
	const void ShowCollisionBox(sf::RenderWindow& screen) {

		rectBoundsTransformed.setFillColor(sf::Color(0, 0, 0, 0));
		rectBoundsTransformed.setOutlineColor(sf::Color::Red);
		rectBoundsTransformed.setOutlineThickness(10);

		screen.draw(rectBoundsTransformed);
	}

protected:
	float x, y; // x and y coordinates of the object

	float degrees; // Degrees the sprite is rotated

	// Properties of the sprite
	std::string spriteName;
	sf::Texture texture;
	sf::Vector2f scale, origin;
	sf::FloatRect rectBounds;

	sf::RectangleShape rectBoundsTransformed;

	/// <summary>
	/// Adds collision with the walls of the screen
	/// </summary>
	/// <param name="screen"> The window that is drawn on </param>
	virtual void CollideWithBoundaries(sf::RenderWindow& screen) = 0;

	/// <summary>
	/// Sets up all the member variables
	/// </summary>
	/// <param name="x"> x-coordinate of the object </param>
	/// <param name="y"> y-coordinate of the object </param>
	/// <param name="spriteName"> Name of the sprite in the folder </param>
	void SetUpValues(float x = 0, float y = 0, std::string spriteName = "DefaultTexture.png") {
		
		// Sets the position
		this->x = x;
		this->y = y;

		this->spriteName = spriteName;

		degrees = 0;

		// Loads the sprites from the folder
		LoadTexture(spriteName);

		sf::Vector2f texSize = { static_cast<float>(texture.getSize().x), static_cast<float>(texture.getSize().y) };
		scale = { 60 / texSize.x, 60 / texSize.y };
		origin = { texSize.x / 2, texSize.y / 2 };
	}

	/// <summary>
	/// Updates the rectangle bounds of the object along with the version that retains all transformation
	/// </summary>
	/// <param name="rect"></param>
	void UpdateBounds(sf::FloatRect rect) {
		rectBounds = rect;
		rectBoundsTransformed = sf::RectangleShape({ rectBounds.size.x, rectBounds.size.y });
		rectBoundsTransformed.setOrigin({ rectBounds.size.x / 2, rectBounds.size.y / 2 });
		rectBoundsTransformed.setPosition({ rectBounds.position.x + rectBounds.size.x / 2, rectBounds.position.y + rectBounds.size.y / 2 });
		rectBoundsTransformed.setRotation(sf::degrees(degrees));
	}

private:
	void LoadTexture(std::string name) {
		try {
			if (!texture.loadFromFile("Sprites/" + name))
				throw MyException("FAILED TO LOAD Sprites/" + name);
		}
		catch (const MyException& e){
			std::cout << e.what() << std::endl;
		}
	}
};

