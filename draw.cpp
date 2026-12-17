#include "draw.h"
#include "config.h"

sf::String ru(const std::string& s)
{
    return sf::String::fromUtf8(s.begin(), s.end());
}

void drawScene(sf::RenderWindow& window, const Item& it)
{
    sf::RectangleShape floor(sf::Vector2f(WIN_W, WIN_H - FLOOR_Y * SCALE));
    floor.setPosition(0, FLOOR_Y * SCALE);
    floor.setFillColor(sf::Color(90, 90, 90));
    window.draw(floor);

    sf::RectangleShape belt(sf::Vector2f((BELT_X1 - BELT_X0) * SCALE, 20));
    belt.setPosition(BELT_X0 * SCALE, BELT_Y * SCALE);
    belt.setFillColor(sf::Color(30, 30, 30));
    window.draw(belt);

    sf::CircleShape ball(it.r * SCALE);
    ball.setPosition((it.x - it.r) * SCALE, (it.y - it.r) * SCALE);
    ball.setFillColor(sf::Color(230, 120, 40));
    window.draw(ball);
}

void drawInfo(sf::RenderWindow& window, const sf::Font& font, const Item& it, float beltV)
{
    sf::Text text;
    text.setFont(font);
    text.setCharacterSize(20);
    text.setPosition(20, 20);
    text.setString(ru("Скорость ленты: " + std::to_string(beltV) + " м/с\n"
        + "Скорость предмета: " + std::to_string(it.vx) + " м/с\n"
        + "Вверх/вниз - скорость ленты, пробел - заново"));
    window.draw(text);
}
