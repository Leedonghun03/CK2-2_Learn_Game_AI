#include <SFML/Graphics.hpp>

int main()
{
	sf::RenderWindow window(sf::VideoMode({ 800, 600 }), "My First AI Agent");

	// 에이전트(원) 생성 및 설정
	sf::CircleShape agent(20.f);
	agent.setFillColor(sf::Color::Green);
	agent.setPosition(400.f, 300.f); // 중앙에서 시작

	srand(time(NULL)); // 랜덤 시드 초기화

	// Game Logic
	while (window.isOpen())
	{
		// --- 이벤트 처리 ---
		sf::Event event;
		while (window.pollEvent(event))
		{
			if (event.type == sf::Event::Closed)
				window.close();
		}

		// 로직 업데이트: 매 프레임마다 랜덤한 방향으로 이동
		float moveX = (rand() % 11) - 5;
		float moveY = (rand() % 11) - 5;
		agent.move(moveX, moveY);

		// --- 렌더링 ---
		window.clear(sf::Color::White);
		window.draw(agent); // 에이전트를 그린다
		window.display();
	}
	return 0;
}