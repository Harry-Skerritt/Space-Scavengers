#include <iostream>
#include <SFML/Graphics.hpp>
#include "Game.h"
#include "UI/UIColourPalette.h"


int main()
{
    std::cout << "You should see a window that opens as well as this writing to console..."
        << std::endl;

    // create window and set up
    sf::RenderWindow window(sf::VideoMode(1280, 720), "Space Scavenger");
    window.setFramerateLimit(60);
    window.requestFocus();

    //initialise an instance of the game class
    Game game(window);

    //run the init function of the game class and check it all initialises ok
    if (!game.init())
    {
        return 0;
    }

    // A Clock starts counting as soon as it's created
    sf::Clock clock;

    // Game loop: run the program as long as the window is open
    while (window.isOpen())
    {
        // check all the window's events that were triggered since the last iteration of the loop
        sf::Event event;

        //calculate delta time
        sf::Time time = clock.restart();
        float dt = time.asSeconds();

        //'process inputs' element of the game loop
        while (window.pollEvent(event))
        {
            // "close requested" event: we close the window
            if (event.type == sf::Event::Closed)
                window.close();

            else if (event.type == sf::Event::Resized) {
                auto new_width  = static_cast<float>(event.size.width);
                auto new_height = static_cast<float>(event.size.height);
                game.handleResize(new_width, new_height);
            }

            else if (event.type == sf::Event::KeyPressed) {
                game.handleKey(event.key.code, dt);
            }

            // Mouse Events
            else if (
                event.type == sf::Event::MouseButtonPressed ||
                event.type == sf::Event::MouseButtonReleased
            ) {
                game.handleMouseButtons(event);
            }

            else if (event.type == sf::Event::MouseMoved) {
                game.handleMouseMove(event.mouseMove.x, event.mouseMove.y);
            }

            else if (event.type == sf::Event::MouseWheelScrolled) {
                game.handleMouseScrolled(event.mouseWheelScroll.delta);
            }
        }

        //'update' element of the game loop
        game.update(dt);       
        

        //'render' element of the game loop
        window.clear(UIPalette::space_colour);
        game.render();
        window.display();
    }

    return 0;
}
