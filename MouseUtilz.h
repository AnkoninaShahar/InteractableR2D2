#pragma once

#include <iostream>
#include <SFML/Graphics.hpp>

/// <summary>
/// Namespace that assists with mouse controls
/// </summary>
namespace MouseUtilz
{
	enum class State {
		none,
		click,
		hold
	};

	void UpdateMouse(sf::RenderWindow& screen);

	const State GetMouseState();

	const sf::Vector2i GetMousePosition();
	const sf::Vector2i GetMousePrevPosition();

	const sf::Vector2f GetMousePositionFloat();
	const sf::Vector2f GetMousePrevPositionFloat();
};

