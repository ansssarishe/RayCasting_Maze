#include <SFML/Graphics.hpp>
#include <SFML/Window.hpp>

#include "config.h"
#include "map.h"
#include "player.h"

int main() {
    /// --- Delta time ---
    sf::Clock deltaClock;

    // --- Window initialization ---
    sf::RenderWindow window(sf::VideoMode({Config::WIDTH, Config::HEIGHT}), "RayCasting");
    window.setFramerateLimit(Config::FPS);
    window.clear(sf::Color::Black);

    /// --- Camera Initialization in the center of the window ---
    Player player(Config::WIDTH / 2 + Config::CELL_SIZE / 2, Config::HEIGHT / 2 + Config::CELL_SIZE / 2);

    Map map;
    //map.generateMap();

    // --- Main loop ---
    while (window.isOpen()) {
        sf::Time deltaTime = deltaClock.restart();
        float dt = deltaTime.asSeconds();

        // --- Event polling ---
        while (const std::optional event = window.pollEvent()) {
            if (event->is<sf::Event::Closed>()) {
                window.close();
            }
            else if (const auto *keyPressed = event->getIf<sf::Event::KeyPressed>()) {
                if (keyPressed->scancode == sf::Keyboard::Scancode::Escape) {
                    window.close();
                }
            }
        }

        /// --- Drawing and updating here ---
        window.clear(sf::Color::Black);
        //map.draw_map(window);
        player.cast_rays(window, map);
        player.move(dt, map);
        player.update();
        map.draw_minimap(window, Config::minimapScale);
        player.draw(window);

        window.display();
    }
    return 0;
}
