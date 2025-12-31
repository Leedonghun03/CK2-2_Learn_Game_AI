#pragma once
#include <SFML/System/Vector2.hpp>
#include <cmath>

// 벡터 길이 계산
inline float VectorLenght(const sf::Vector2f& v)
{
	return std::sqrt(v.x * v.x + v.y * v.y);
}

// 벡터 정규화
inline sf::Vector2f normalize(const sf::Vector2f& v)
{
	float length = VectorLenght(v);

	if (length > 0)
		return v / length;

	return v;
}