#include <SFML/Graphics.hpp>

#include "Graph.h"
#include "AStar.h"
#include "Agent.h"

using namespace std;

int main()
{
	sf::RenderWindow window(sf::VideoMode(1280, 720), "Waypoint Pathfinding");
	sf::Clock clock;
	
	// 1. 그래프 생성 및 설정 코드
	Graph graph;

	// 맵 레이아웃에 맞게 웨이포인트 추가
	graph.AddWaypoint({ 100, 100 }); // 0
	graph.AddWaypoint({ 300, 100 }); // 1
	graph.AddWaypoint({ 100, 300 }); // 2
	graph.AddWaypoint({ 300, 400 }); // 3
	graph.AddWaypoint({ 500, 200 }); // 4
	graph.AddWaypoint({ 700, 150 }); // 5
	graph.AddWaypoint({ 600, 500 }); // 6
	graph.AddWaypoint({ 800, 600 }); // 7
	graph.AddWaypoint({ 1000, 400 });// 8
	graph.AddWaypoint({ 1100, 100 });// 9

	// 웨이포인트 연결
	graph.AddConnection(0, 1);
	graph.AddConnection(0, 2);
	graph.AddConnection(1, 3);
	graph.AddConnection(1, 4);
	graph.AddConnection(2, 3);
	graph.AddConnection(3, 4);
	graph.AddConnection(3, 6);
	graph.AddConnection(4, 5);
	graph.AddConnection(5, 7);
	graph.AddConnection(5, 9);
	graph.AddConnection(6, 7);
	graph.AddConnection(7, 8);
	graph.AddConnection(8, 9);

	// 2. A* 및 에이전트 생성 코드
	AStar astar;
	Agent agent({ 120, 120 }, 200.f); // 시작 위치, 속도

	sf::CircleShape targetMarker(10.f);
	targetMarker.setOrigin(10.f, 10.f);
	targetMarker.setFillColor(sf::Color::Red);
	bool targetSet = false;

	// Game Logic
	while (window.isOpen())
	{
		sf::Time elapsed = clock.restart();
		float dt = elapsed.asSeconds();

		// 3. 이벤트 처리 코드
		sf::Event event;
		while (window.pollEvent(event))
		{
			if (event.type == sf::Event::Closed)
				window.close();

			if (event.type == sf::Event::MouseButtonPressed)
			{
				// 마우스 클릭으로 목표 설정
				if (event.mouseButton.button == sf::Mouse::Left)
				{
					sf::Vector2f mousePos = window.mapPixelToCoords({ event.mouseButton.x, event.mouseButton.y });
					targetMarker.setPosition(mousePos);
					targetSet = true;

					// 3-1 길찾기 시작 코드
					int startNode = graph.GetClosestWaypoint(agent.getPosition());
					int endNode = graph.GetClosestWaypoint(mousePos);
					if (startNode != -1 && endNode != -1)
					{
						std::vector<int> path_indices = astar.FindPath(graph, startNode, endNode);

						// 경로 인덱스를 실제 좌표로 변환
						std::vector<sf::Vector2f> final_path;

						if (!path_indices.empty())
						{
							// 에이전트의 현재 위치를 경로의 시작점으로 추가
							final_path.push_back(agent.getPosition());

							for (int idx : path_indices)
							{
								final_path.push_back(graph.m_Waypoints[idx].Position);
							}

							// 최종 목표 지점을 경로의 끝으로 추가
							final_path.push_back(mousePos);
						}
						agent.setPath(final_path);
					}
				}
			}
		}

		// 4. 업데이트
		agent.update(dt);

		// 5. 그리기 코드
		window.clear(sf::Color(50, 50, 50));
		graph.Draw(window);
		agent.draw(window);
		if (targetSet) window.draw(targetMarker);
		window.display();
	}

	return 0;
}