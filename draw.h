#pragma once
#include <SFML/Graphics.hpp>
#include <string>
#include <vector>
#include "item.h"

sf::String ru(const std::string& s);
std::string num(float v);
void drawScene(sf::RenderWindow& window);
void drawItem(sf::RenderWindow& window, const Item& it);
void drawTrail(sf::RenderWindow& window, const std::vector<sf::Vector2f>& trail);
void drawInfo(sf::RenderWindow& window, const sf::Font& font, int mat, float size, float beltV, bool drag, const std::vector<Item>& items, const std::string& testText);
