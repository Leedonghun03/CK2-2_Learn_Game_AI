#include <SFML/Graphics.hpp>
#include <queue>
#include <map>

#include "init.h"
#include "Grid.h"
#include "PathFinding.h"

using namespace std;

int main()
{
    sf::RenderWindow window(sf::VideoMode({ SCREEN_WIDTH, SCREEN_HEIGHT }), "Pathfinding");

    Grid GameMap;

    bool Searching = false;
    bool PathFound = false;
    enum class Algorithm { None, BFS };
    Algorithm CurrentAlgorithm = Algorithm::None;

    queue<Point> BFSFrontier;
    map<Point, Point> CameFrom;

    while (window.isOpen())
    {
        sf::Event event;
        while (window.pollEvent(event))
        {
            if (event.type == sf::Event::Closed)
                window.close();

            if (sf::Mouse::isButtonPressed(sf::Mouse::Left) || sf::Mouse::isButtonPressed(sf::Mouse::Right))
            {
                sf::Vector2i mousePos = sf::Mouse::getPosition(window);
                int x = mousePos.x / CELL_SIZE;
                int y = mousePos.y / CELL_SIZE;
                Point p = { x, y };

                if (GameMap.isValid(p))
                {
                    if (sf::Mouse::isButtonPressed(sf::Mouse::Left))
                    {
                        GameMap.Cells[y][x].State = CellState::Wall;
                    }
                    else if (sf::Mouse::isButtonPressed(sf::Mouse::Right))
                    {
                        if (sf::Keyboard::isKeyPressed(sf::Keyboard::S))
                        {
                            if (GameMap.StartPoint.x != -1)
                            {
                                int sx = GameMap.StartPoint.x;
                                int sy = GameMap.StartPoint.y;

                                GameMap.Cells[sy][sx].State = CellState::Empty;
                            }

                            GameMap.StartPoint = p;
                            GameMap.Cells[y][x].State = CellState::Start;
                        }
                        else if (sf::Keyboard::isKeyPressed(sf::Keyboard::E))
                        {
                            if (GameMap.EndPoint.x != -1)
                            {
                                int ex = GameMap.EndPoint.x;
                                int ey = GameMap.EndPoint.y;

                                GameMap.Cells[ey][ex].State = CellState::Empty;
                            }

                            GameMap.EndPoint = p;
                            GameMap.Cells[y][x].State = CellState::End;
                        }
                    }
                }
            }

            if (event.type == sf::Event::KeyPressed)
            {
                if (event.key.code == sf::Keyboard::B && !Searching && GameMap.StartPoint.x != -1)
                {
                    CurrentAlgorithm = Algorithm::BFS;
                    Searching = true;
                    PathFound = false;
                    GameMap.ResetSearch();
                    CameFrom.clear();

                    while (!BFSFrontier.empty()) 
                        BFSFrontier.pop();

                    BFSFrontier.push(GameMap.StartPoint);
                    CameFrom[GameMap.StartPoint] = GameMap.StartPoint;
                    GameMap.Cells[GameMap.StartPoint.y][GameMap.StartPoint.x].State = CellState::Start;
                }
                if (event.key.code == sf::Keyboard::R)
                {
                    Searching = false;
                    PathFound = false;
                    CurrentAlgorithm = Algorithm::None;
                    GameMap.ResetSearch();
                }
                if (event.key.code == sf::Keyboard::C)
                {
                    Searching = false;
                    PathFound = false;
                    CurrentAlgorithm = Algorithm::None;
                    GameMap.ClearAll();
                }
            }
        }

        if (Searching && !PathFound) {
            if (CurrentAlgorithm == Algorithm::BFS) {
                PathFound = PathFinding::BFS(GameMap, GameMap.StartPoint, GameMap.EndPoint, CameFrom, BFSFrontier);
            }
        }

        window.clear();
        GameMap.Draw(window);
        window.display();
    }
    return 0;
}