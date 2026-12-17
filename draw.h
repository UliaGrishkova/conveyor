#pragma once
#include <SFML/Graphics.hpp>
#include <string>
#include <vector>
#include "item.h"

sf::String ru(const std::string& s);
void drawScene(sf::RenderWindow& window, const Item& it, const std::vector<sf::Vector2f>& trail);
void drawInfo(sf::RenderWindow& window, const sf::Font& font, const Item& it, float beltV, bool drag, float landX);
