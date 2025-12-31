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
    enum class Algorithm { None, BFS, Dijkstra };
    Algorithm CurrentAlgorithm = Algorithm::None;

    // BFS용 자료구조
    queue<Point> BFSFrontier;

    // 우선순위 큐 : 다익스트라용 자료구조
    priority_queue<Node, vector<Node>, greater<Node>> DijkstraFrontier;

    map<Point, Point> CameFrom;

    // 다익스트라용 : 시작노드에서 현재노드까지의 비용 관리
    map<Point, int> CostSoFar;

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
                if (event.key.code == sf::Keyboard::D && !Searching && GameMap.StartPoint.x != -1)
                {
                    CurrentAlgorithm = Algorithm::Dijkstra;
                    Searching = true;
                    PathFound = false;
                    GameMap.ResetSearch();
                    CameFrom.clear();
                    CostSoFar.clear();

                    while (!DijkstraFrontier.empty()) DijkstraFrontier.pop();

                    DijkstraFrontier.push({ GameMap.StartPoint, 0 });
                    CameFrom[GameMap.StartPoint] = GameMap.StartPoint;
                    CostSoFar[GameMap.StartPoint] = 0;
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

        if (Searching && !PathFound) 
        {
            switch (CurrentAlgorithm)
            {
            case Algorithm::BFS:
                PathFound = PathFinding::BFS(GameMap, GameMap.StartPoint, GameMap.EndPoint, CameFrom, BFSFrontier);
                break;

            case Algorithm::Dijkstra:
                PathFound = PathFinding::Dijkstra(GameMap, GameMap.StartPoint, GameMap.EndPoint,
                                                  CameFrom, CostSoFar, DijkstraFrontier);
            }
        }

        window.clear();
        GameMap.Draw(window);
        window.display();
    }
    return 0;
}