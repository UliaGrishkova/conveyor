#pragma once
#include <SFML/Graphics.hpp>
#include <string>
#include "item.h"

sf::String ru(const std::string& s);
void drawScene(sf::RenderWindow& window, const Item& it);
void drawInfo(sf::RenderWindow& window, const sf::Font& font, const Item& it, float beltV);
