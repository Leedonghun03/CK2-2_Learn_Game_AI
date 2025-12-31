#include <SFML/Graphics.hpp>
#include "Agent.h"

int main()
{
    sf::RenderWindow window(sf::VideoMode({ 800, 800 }), "Sensing");
    window.setFramerateLimit(60);

    Agent agent(400, 400);

    // 장애물
    std::vector<sf::RectangleShape> obstacles;
    sf::RectangleShape obs1({ 100, 100 });
    obs1.setPosition(200, 150);
    obs1.setFillColor(sf::Color(100, 100, 100));
    obstacles.push_back(obs1);

    sf::RectangleShape obs2({ 100, 100 });
    obs2.setPosition(500, 350);
    obs2.setFillColor(sf::Color(100, 100, 100));
    obstacles.push_back(obs2);

    while (window.isOpen())
    {
        sf::Event event;
        while (window.pollEvent(event))
        {
            if (event.type == sf::Event::Closed)
                window.close();
        }

        agent.update(); // agent update

        // Player의 위치
        sf::Vector2f player_pos = static_cast<sf::Vector2f>(sf::Mouse::getPosition(window));

        // 감지 결과에 따라 에이전트 색상 변경
        if (agent.canSee(player_pos, obstacles))
            agent.setColor(sf::Color::Red); // 시야에 들어 옴
        else
            agent.setColor(sf::Color::White); // 시야를 벗어 났거나 벽으로 막혀 있음

        window.clear(sf::Color::Black);
        for (const auto& obs : obstacles)
            window.draw(obs);
        agent.draw(window);
        window.display();
    }

    return 0;
}