#include "GameManager.h"

/// <summary>
/// Constructor for the Game Manager
/// </summary>
GameManager::GameManager() {

	// Initializes starting objects
	//-----------------------------------------------------------------
	PhysicsObject* crate1 = new PhysicsObject(100, 420, "Crate.png");
	PhysicsObject* crate2 = new PhysicsObject(125, 360, "Crate.png");
	PhysicsObject* crate3 = new PhysicsObject(170, 422, "Crate.png");
	PhysicsObject* r2d2 = new Robot(600, 360, "R2D2.png", true);

	AddObject(crate1);
	AddObject(crate2);
	AddObject(crate3);
	AddObject(r2d2);

	// Initializes UI elements
	//-----------------------------------------------------------------
	trash = StaticObject(30, 50, "Trash.png");
	explosion = new Explosion("Explosion.png", 1, 12, 4, 0, { 5, 5 });

	PhysicsObject crateSpawn(384, 240, "Crate.png");
	Robot r2d2Spawn(384, 240, "R2D2.png", true);
	Robot pinkR2d2Spawn(384, 240, "R2D2.Pink.png", true);

	buttons[0] = new SpawnButton<PhysicsObject>(0, 0, "Crate.png", crateSpawn);
	buttons[1] = new SpawnButton<Robot>(0, 0, "R2D2Icon.png", r2d2Spawn);
	buttons[2] = new SpawnButton<Robot>(0, 0, "PinkR2D2Icon.png", pinkR2d2Spawn);
	buttons[3] = new Button();

	sf::Font font;
	if (font.openFromFile("Fonts/Maketa.ttf"))
		buttons[3]->SetText("CLEAR", sf::Font(font), 25u, sf::Color(36, 5, 0), sf::Color(255, 255, 255), 3);

	std::pair<sf::Color, sf::Color> buttonColors[4] = { {sf::Color(52, 168, 83), sf::Color(22, 71, 35)},
														{sf::Color(54, 141, 207), sf::Color(19, 52, 77)},
														{sf::Color(240, 156, 219), sf::Color(99, 65, 91)},
														{sf::Color(171, 54, 46) , sf::Color(87, 27, 23)} };

	for (int i = 0; i < sizeof(buttons) / sizeof(buttons[0]); ++i) {
		buttons[i]->SetColors(buttonColors[i].first, buttonColors[i].second, sf::Color(43, 43, 43));
		buttons[i]->SetOutlineThickness(7);
		buttons[i]->SetRadius(48);
	}

	// Initializes the audio
	//-----------------------------------------------------------------
	std::string sounds[26];
	for (int i = 0; i < 16; ++i)
		sounds[i] = "R2D2Sounds/R2D2Sound" + std::to_string(i + 1) + ".mp3";
	for (int i = 16; i < 20; ++i)
		sounds[i] = "CrateSounds/CrateSound" + std::to_string(i - 15) + ".mp3";
	for (int i = 20; i < 24; ++i)
		sounds[i] = "ExplosionSounds/Explosion" + std::to_string(i - 19) + ".mp3";
	sounds[24] = "ButtonPress.mp3";
	sounds[25] = "TrashCanRattle.mp3";

	std::string music[1] = { "StarwarsJazz.mp3" };

	LoadAudio(sounds, 26, 25, music, 1, 15);
	PlayMusic(0, true);
}

/// <summary>
/// Deconstructor for the GameManager
/// </summary>
GameManager::~GameManager() {
	// Deletes pointers to the objects
	for (PhysicsObject* obj : objects)
		delete obj;

	// Deletes pointers to the buttons
	for (Button* b : buttons)
		delete b;

	delete explosion;

	DeleteMusic(); // Deletes music pointers
}

/// <summary>
/// Adds objects to the scene
/// </summary>
/// <param name="obj"> The object being added </param>
void GameManager::AddObject(PhysicsObject* obj) {
	objects.push_back(obj);
}

/// <summary>
/// Removes objects from the scene
/// </summary>
/// <param name="index"> Index of the object within the list of objects </param>
void GameManager::DeleteObject(const int index) {
	delete objects[index];
	objects.erase(objects.begin() + index);
	PlaySound(25);
}

/// <summary>
/// The loop that draws everything on the screen
/// </summary>
/// <param name="screen"> The window that is drawn on </param>
void GameManager::DrawScreen(sf::RenderWindow& screen) {
	UpdateMouse(screen);

	DrawBackground(screen);

	trash.Render(screen);
	DrawButtons(screen);

	DrawObjects(screen);
	explosion->Render(screen, { -240, -240 });
	DrawInstructions(screen);

	MouseControls(screen);
}

/// <summary>
/// Scales and draws the background of the window
/// </summary>
/// <param name="screen"> The window that is drawn on </param>
void GameManager::DrawBackground(sf::RenderWindow& screen) {
	sf::Texture texture;
	if (!texture.loadFromFile("Sprites/Background.png"))
		screen.close();

	sf::Sprite background(texture);

	sf::Vector2f texSize = { static_cast<float>(texture.getSize().x), static_cast<float>(texture.getSize().y) };
	sf::Vector2f screenSize = { static_cast<float>(screen.getSize().x), static_cast<float>(screen.getSize().y) };
	sf::Vector2f scale = { screenSize.x / texSize.x, screenSize.y / texSize.y};
	background.scale(scale);

	screen.draw(background);
}

/// <summary>
/// Draws the buttons
/// </summary>
/// <param name="screen"> The window that is drawn on </param>
void GameManager::DrawButtons(sf::RenderWindow& screen) {
	for (int i = 0; i < 3; ++i) {
		buttons[i]->MoveTo(static_cast<float>(screen.getSize().x) - 280 + (i * 110), 70);
		buttons[i]->Render(screen);
	}

	buttons[3]->MoveTo(static_cast<float>(screen.getSize().x) / 4, 70);
	buttons[3]->Render(screen);
}

/// <summary>
/// Draws all the objects and moves them to the right positions (after checking collisions and mouse movement)
/// </summary>
/// <param name="screen"> The window that is drawn on </param>
void GameManager::DrawObjects(sf::RenderWindow& screen) {
	if (objects.size() > 0) {

		// Acts, renders, removes objects when appropriate
		for (int i = 0; i < objects.size(); ++i) {
			if (i != objNumSelected) {
				objects[i]->Act(screen);
				if (explosion->CollisionCheck(objects[i]))
					explosion->Collision(objects[i]);
			}
			else {
				if (trash.CollisionCheck(objects[i])) {
					objects[i]->ShowCollisionBox(screen);
					if (GetMouseState() == State::none) {
						DeleteObject(i);
						continue;
					}
				}
			}
			objects[i]->Render(screen);
		}

		// Checks for collisions and collides objects if appropriate
		for (int i = 0; i < objects.size(); ++i) {
			for (int j = 0; j < objects.size(); ++j) {
				std::string objType1 = typeid(*objects[i]).name();

				if (objects[i]->CollisionCheck(objects[j]) && i != objNumSelected && j != objNumSelected &&
					!(objType1.find("Robot") != std::string::npos && (*objects[i]) == (*objects[j]))) {
	
					objects[i]->Collision(objects[j]);
					objects[i]->AddToCollisions(objects[j]);
				}
				else if (!objects[i]->CollisionCheck(objects[j]))
					objects[i]->RemoveFromCollisions(objects[j]);
			}
		}

	}
}

/// <summary>
/// Draws the instruction text on the screen
/// </summary>
/// <param name="screen"> The window that is drawn on </param>
void GameManager::DrawInstructions(sf::RenderWindow& screen) {

	// Loads the font
	sf::Font font;
	if (!font.openFromFile("Fonts/YES!.ttf"))
		screen.close();

	// Creates the text
	std::string str = "PRESS \'SPACE\' TO EXPLODE!";
	sf::Text text(font, str);

	// Sets the text properties
	text.setCharacterSize(15);
	text.setOutlineColor(sf::Color::White);
	text.setOutlineThickness(3);
	text.setFillColor(sf::Color::Black);
	text.setPosition({ static_cast<float>(screen.getSize().x / 2 - (str.size() * text.getCharacterSize()) / 3), static_cast<float>(screen.getSize().y - 30) });

	// draws the text
	screen.draw(text);
}

/// <summary>
/// Checks mouse interaction with the scene
/// </summary>
/// <param name="screen"> The window that is drawn on </param>
void GameManager::MouseControls(sf::RenderWindow& screen) {
	sf::Vector2f mousePos = GetMousePositionFloat();
	sf::Vector2f mousePrePos = GetMousePrevPositionFloat();

	if (GetMouseState() == State::none) {

		// Action when the mouse is not clicked
		if (objNumSelected != -1) {
			objects[objNumSelected]->Accelerate((mousePos.x - mousePrePos.x) * 0.065f, (mousePos.y - mousePrePos.y) * 0.065f);
			objNumSelected = -1;
		}

		// Resets buttons when the mouse is not clicked
		for (Button* b : buttons) {
			if (b->GetClickedState())
				b->SetClickedState(false);
		}
	}
	if (GetMouseState() == State::click) {

		// Checks if the mouse clicked on an object
		for (int i = objects.size() - 1; i >= 0; --i) {
			if (objects[i]->GetRectBounds().contains(sf::Vector2f(mousePos.x, mousePos.y))) {
				objects[i]->SetVelocity(0, 0);
				objNumSelected = i;
				break;
			}
		}

		// Checks if the mouse clicked on a button
		for (Button* b : buttons) {
			if (b->ButtonPressed(mousePos)) {
				std::string name = typeid(*b).name();
				if (name.find("SpawnButton") != std::string::npos) {
					PhysicsObject* obj = b->GetObj();
					obj->MoveTo(static_cast<float>(screen.getSize().x) / 2.f, static_cast<float>(screen.getSize().y) / 2.f);
					AddObject(obj);
				}
				else {
					for (int i = static_cast<int>(objects.size() - 1); i >= 0; --i)
						DeleteObject(i);
				}

				b->SetClickedState(true);

				PlaySound(24, true);
			}
		}
	}

	// Moves the held object to the mouse position
	if (objNumSelected != -1)
		objects[objNumSelected]->MoveTo(mousePos.x, mousePos.y);

	// Explodes when space bar is pressed
	if (!explosion->GetExplosionStatus() && sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Space))
		explosion->Explode(0);
}
