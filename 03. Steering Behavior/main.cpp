#include <SFML/Graphics.hpp>
#include "Agent.h"

enum class Behavior { SEEK, FLEE, Arrive };

int main()
{
    sf::RenderWindow window(sf::VideoMode({ 800, 600 }), "Steering Behaviors");
    window.setFramerateLimit(60);

    Agent agent(400, 300);
    Behavior cur_behavior = Behavior::SEEK;

    while (window.isOpen())
    {
        sf::Event event;
        while (window.pollEvent(event))
        {
            if (event.type == sf::Event::Closed)
                window.close();

            // 키보드 이벤트 처리
            if (event.type == sf::Event::KeyPressed)
            {
                if (event.key.code == sf::Keyboard::S) cur_behavior = Behavior::SEEK;
                if (event.key.code == sf::Keyboard::F) cur_behavior = Behavior::FLEE;
                if (event.key.code == sf::Keyboard::A) cur_behavior = Behavior::Arrive;
            }
        }

        sf::Vector2f target = static_cast<sf::Vector2f>(sf::Mouse::getPosition(window));
        
        if ((target.x >= 0 && target.x <= 800) && (target.y >= 0 && target.y <= 600))
        {
            switch (cur_behavior)
            {
            case Behavior::SEEK:
                agent.Seek(target);
                break;

            case Behavior::FLEE:
                agent.Flee(target);
                break;

            case Behavior::Arrive:
                agent.Arrive(target);
                break;
            }
        }
        agent.update();

        window.clear();
        agent.draw(window);
        window.display();
    }
    return 0;
}
