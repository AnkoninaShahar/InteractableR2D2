#pragma once

#include "Button.h"

#include <typeinfo>

/// <summary>
/// Represents a button that spawns an object in
/// </summary>
/// <typeparam name="T"> The type of object spawned in </typeparam>
template <typename T = PhysicsObject>
class SpawnButton : public Button
{
public:
	// Constructors of the Spawn Button class
	using Button::Button;
	SpawnButton(float x, float y, std::string iconName, T obj) {
		this->obj = obj;
		SetUpValues(x, y, iconName);
	}

	void Render(sf::RenderWindow& screen) override {
		Button::Render(screen);
		Object::Render(screen);
	}

	PhysicsObject* GetObj() override {
		return new T(obj);
	}

private:
	T obj;
};

