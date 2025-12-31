#include <SFML/Graphics.hpp>

int main()
{
    sf::RenderWindow window(sf::VideoMode({ 800, 600 }), "Camera View Test");

    //Game Map load
    sf::Texture mapTexture;
    mapTexture.loadFromFile("gameMap.png");

    sf::Sprite gameMap;
    gameMap.setTexture(mapTexture);
    gameMap.setScale(2.f, 2.f);
    gameMap.setOrigin(gameMap.getTextureRect().width / 2, gameMap.getTextureRect().height / 2);

    //Player
    sf::CircleShape player(20.f);
    player.setFillColor(sf::Color::Red);
    player.setPosition(0.f, 0.f); //월드 좌표계
    player.setOrigin(20.f, 20.f);

    // View
    sf::View cameraView(sf::FloatRect(0.f, 0.f, 800.f, 600.f));

    //Player Move Speed
    float playerspeed = 150.f;
    sf::Clock clock;

    while (window.isOpen())
    {
        float deltaTime = clock.restart().asSeconds();
        sf::Event event;
        while (window.pollEvent(event))
        {
            if (event.type == sf::Event::Closed)
                window.close();
        }

        //키보드 이벤트 처리
        if (sf::Keyboard::isKeyPressed(sf::Keyboard::W))
        {
            player.move(0.f, -playerspeed * deltaTime);
        }
        else if (sf::Keyboard::isKeyPressed(sf::Keyboard::A))
        {
            player.move(-playerspeed * deltaTime, 0.f);
        }
        else if (sf::Keyboard::isKeyPressed(sf::Keyboard::S))
        {
            player.move(0.f, playerspeed * deltaTime);
        }
        else if (sf::Keyboard::isKeyPressed(sf::Keyboard::D))
        {
            player.move(playerspeed * deltaTime, 0.f);
        }

        cameraView.setCenter(player.getPosition());
        window.setView(cameraView);

        window.clear();
        window.draw(gameMap);
        window.draw(player);
        window.display();
    }

    return 0;
}