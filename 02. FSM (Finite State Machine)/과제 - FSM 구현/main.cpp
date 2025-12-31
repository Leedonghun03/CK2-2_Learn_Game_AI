#include <SFML/Graphics.hpp>
#include "Agent.h"
#include "PatrolState.h"

int main()
{
    sf::RenderWindow window(sf::VideoMode({ 800, 800 }), "SFML works!");
    window.setFramerateLimit(60);
    
    Agent agent(window);
    agent.changeState(new PatrolState());

    while (window.isOpen())
    {
        sf::Event event;
        while (window.pollEvent(event))
        {
            if (event.type == sf::Event::Closed)
                window.close();
        }
        agent.update();

        window.clear();
        agent.draw(window);
        window.display();
    }
    return 0;
}
