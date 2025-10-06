#pragma once

#include "PhysicsObject.h"
#include "Object.h"
#include "Robot.h"
#include "StaticObject.h"
#include "Button.h"
#include "SpawnButton.h"
#include "Explosion.h"
#include "MouseUtilz.h"
#include "AudioUtilz.h"

#include <iostream>
#include <vector>
#include <typeinfo>
#include <SFML/Graphics.hpp>

using namespace MouseUtilz;
using namespace AudioUtilz;

/// <summary>
/// Manages the game loop and draws the screen
/// </summary>
class GameManager
{
public:
	GameManager();
	~GameManager();

	void DrawScreen(sf::RenderWindow& screen);

	void AddObject(PhysicsObject* obj);

private:
	std::vector<PhysicsObject*> objects; // List of all the objects on the screen
	int objNumSelected = -1;

	StaticObject trash;
	Explosion* explosion;
	Button* buttons[4];

	void MouseControls(sf::RenderWindow& screen);

	void DrawBackground(sf::RenderWindow& screen);
	void DrawButtons(sf::RenderWindow& screen);
	void DrawObjects(sf::RenderWindow& screen);
	void DrawInstructions(sf::RenderWindow& screen);
		
	void DeleteObject(const int index);
};

