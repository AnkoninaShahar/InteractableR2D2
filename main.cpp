/*
Author: SHAHAR ANKONINA
Date: 09/22/2025
*/

#include "GameManager.h"
#include <SFML/Graphics.hpp>

int main()
{
    sf::RenderWindow window(sf::VideoMode({ 768, 480 }), "R2D2!");
    window.setFramerateLimit(60);
    window.setVerticalSyncEnabled(true);
    GameManager* gm = new GameManager();

    while (window.isOpen())
    {
        while (const std::optional event = window.pollEvent())
        {
            if (event->is<sf::Event::Closed>())
                window.close();

            if (const auto* resized = event->getIf<sf::Event::Resized>()) {
                sf::FloatRect visibleArea({ 0, 0 }, sf::Vector2f{ resized->size });
                window.setView(sf::View(visibleArea));
            }
        }

        window.clear();
        gm->DrawScreen(window); // Draws the screen
        window.display();
    }

    delete gm;
}