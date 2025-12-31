#include <SFML/Graphics.hpp>

int main()
{
    sf::RenderWindow window(sf::VideoMode({ 800, 600 }), "SFML works!");
    sf::CircleShape shape(100.f);
    shape.setFillColor(sf::Color::Green);

    // 사각형
    sf::RectangleShape rect1(sf::Vector2f(200.f, 100.f));
    rect1.setFillColor(sf::Color::Red);
    rect1.setPosition(100.f, 100.f);
    rect1.setOutlineColor(sf::Color::White);
    rect1.setOutlineThickness(3.f);
    rect1.setOrigin(rect1.getSize().x / 2, rect1.getSize().y / 2);

    // 정삼각형
    sf::CircleShape triangle1(50.f, 3);
    triangle1.setPosition(300.f, 300.f);
    triangle1.setFillColor(sf::Color::Blue);
    triangle1.setOutlineColor(sf::Color::White);
    triangle1.setOutlineThickness(3.f);
    triangle1.setOrigin(triangle1.getRadius() / 2, triangle1.getRadius() / 2);

    //다각형
    sf::ConvexShape triangle2;
    triangle2.setPointCount(3);
    triangle2.setPoint(0, sf::Vector2f(500.f, 400.f));
    triangle2.setPoint(1, sf::Vector2f(600.f, 450.f));
    triangle2.setPoint(2, sf::Vector2f(550.f, 300.f));
    triangle2.setFillColor(sf::Color::Yellow);
    triangle2.setPosition(500.f, 400.f);
    triangle2.setOrigin(550.f, 350.f);

    //이미지 로딩
    sf::Texture texture;
    texture.loadFromFile("monster1.bmp");

    sf::Sprite monster;
    monster.setTexture(texture);
    monster.setPosition(300.f, 400.f);
    monster.setOrigin(monster.getTextureRect().width / 2, monster.getTextureRect().height / 2);

    while (window.isOpen())
    {
        sf::Event event;
        while (window.pollEvent(event))
        {
            if (event.type == sf::Event::Closed)
                window.close();
        }
        //update
        rect1.rotate(0.1f);
        triangle1.rotate(-0.01f);
        triangle2.rotate(0.1f);
        monster.rotate(-0.2f);

        //draw call
        window.clear();
        window.draw(shape);
        window.draw(rect1);
        window.draw(triangle1);
        window.draw(triangle2);
        window.draw(monster);
        window.display();
    }
    return 0;
}