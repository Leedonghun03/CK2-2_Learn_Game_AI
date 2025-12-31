#include <SFML/Graphics.hpp>
#include "Boid.h"

#define WIDTH 800
#define HEIGHT 800

int main()
{
    srand(time(NULL));
    sf::RenderWindow window(sf::VideoMode({ WIDTH, HEIGHT }), "SFML works!");
    window.setFramerateLimit(60);

    std::vector<Boid> flock;
    for (int i = 0; i < 150; ++i)
    {
        flock.emplace_back(rand() % WIDTH, rand() % HEIGHT);
    }

    while (window.isOpen())
    {
        sf::Event event;
        while (window.pollEvent(event))
        {
            if (event.type == sf::Event::Closed)
                window.close();
        }

        window.clear(sf::Color(51, 51, 51));

        for (Boid& b : flock)
        {
            b.flock(flock);
            b.update();
            b.borders(800, 800);
            b.draw(window);
        }

        window.display();
    }
    return 0;
}