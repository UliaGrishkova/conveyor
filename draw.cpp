#include "draw.h"
#include "config.h"
#include "physics.h"

sf::String ru(const std::string& s)
{
    return sf::String::fromUtf8(s.begin(), s.end());
}

void drawScene(sf::RenderWindow& window, const Item& it, const std::vector<sf::Vector2f>& trail)
{
    sf::RectangleShape floor(sf::Vector2f(WIN_W, WIN_H - FLOOR_Y * SCALE));
    floor.setPosition(0, FLOOR_Y * SCALE);
    floor.setFillColor(sf::Color(90, 90, 90));
    window.draw(floor);

    sf::RectangleShape belt(sf::Vector2f((BELT_X1 - BELT_X0) * SCALE, 20));
    belt.setPosition(BELT_X0 * SCALE, BELT_Y * SCALE);
    belt.setFillColor(sf::Color(30, 30, 30));
    window.draw(belt);

    for (int i = 0; i <= BIN_COUNT; i++)
    {
        sf::RectangleShape wall(sf::Vector2f(6, BIN_H * SCALE));
        wall.setPosition(BIN_WALLS[i] * SCALE - 3, (FLOOR_Y - BIN_H) * SCALE);
        wall.setFillColor(sf::Color(60, 140, 200));
        window.draw(wall);
    }

    for (const sf::Vector2f& p : trail)
    {
        sf::CircleShape dot(2);
        dot.setPosition(p.x * SCALE - 2, p.y * SCALE - 2);
        dot.setFillColor(sf::Color(200, 200, 200));
        window.draw(dot);
    }

    sf::CircleShape ball(it.r * SCALE);
    ball.setPosition((it.x - it.r) * SCALE, (it.y - it.r) * SCALE);
    ball.setFillColor(sf::Color(230, 120, 40));
    window.draw(ball);
}

void drawInfo(sf::RenderWindow& window, const sf::Font& font, const Item& it, float beltV, bool drag, float landX)
{
    std::string land = "ещё не упал";
    if (landX > 0)
    {
        land = std::to_string(landX) + " м, ";
        int b = binIndex(landX);
        if (b >= 0)
            land += "корзина " + std::to_string(b + 1);
        else
            land += "мимо корзин";
    }

    std::string air = "выкл";
    if (drag)
        air = "вкл";

    sf::Text text;
    text.setFont(font);
    text.setCharacterSize(20);
    text.setPosition(20, 20);
    text.setString(ru("Скорость ленты: " + std::to_string(beltV) + " м/с\n"
        + "Скорость предмета: " + std::to_string(it.vx) + " м/с\n"
        + "Сопротивление воздуха: " + air + "\n"
        + "Точка падения: " + land + "\n"
        + "Вверх/вниз - скорость ленты, D - воздух, пробел - заново"));
    window.draw(text);
}
