#include "draw.h"
#include "config.h"
#include "physics.h"
#include "material.h"
#include <cstdio>

sf::String ru(const std::string& s)
{
    return sf::String::fromUtf8(s.begin(), s.end());
}

std::string num(float v)
{
    char buf[32];
    std::snprintf(buf, sizeof(buf), "%.2f", v);
    return buf;
}

void drawScene(sf::RenderWindow& window)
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
}

void drawItem(sf::RenderWindow& window, const Item& it)
{
    const Material& mt = MATERIALS[it.mat];
    if (mt.box)
    {
        sf::RectangleShape box(sf::Vector2f(2 * it.r * SCALE, 2 * it.r * SCALE));
        box.setPosition((it.x - it.r) * SCALE, (it.y - it.r) * SCALE);
        box.setFillColor(mt.color);
        window.draw(box);
    }
    else
    {
        sf::CircleShape ball(it.r * SCALE);
        ball.setPosition((it.x - it.r) * SCALE, (it.y - it.r) * SCALE);
        ball.setFillColor(mt.color);
        window.draw(ball);
    }
}

void drawTrail(sf::RenderWindow& window, const std::vector<sf::Vector2f>& trail)
{
    for (const sf::Vector2f& p : trail)
    {
        sf::CircleShape dot(2);
        dot.setPosition(p.x * SCALE - 2, p.y * SCALE - 2);
        dot.setFillColor(sf::Color(200, 200, 200));
        window.draw(dot);
    }
}

void drawInfo(sf::RenderWindow& window, const sf::Font& font, int mat, float size, float beltV, bool drag, const std::vector<Item>& items, const std::string& testText)
{
    const Material& mt = MATERIALS[mat];
    Item preview = makeItem(mat, size);

    std::string air = "выкл";
    if (drag)
        air = "вкл";

    std::string last = "нет";
    std::string accel = "нет";
    if (!items.empty())
    {
        const Item& it = items.back();
        float tTh = theoryAccelTime(beltV, it.vRest, it.mu);
        if (it.tSync >= 0)
            accel = num(it.tSync - it.tBelt) + " с, формула " + num(tTh) + " с";
        else if (it.vLaunch >= 0)
            accel = "не догнал ленту";
        else
            accel = "идёт";
        if (it.landX > 0)
        {
            last = num(it.landX) + " м, ";
            int b = binIndex(it.landX);
            if (b >= 0)
                last += "корзина " + std::to_string(b + 1);
            else
                last += "мимо корзин";
        }
        else
            last = "ещё не упал";
    }

    sf::Text text;
    text.setFont(font);
    text.setCharacterSize(18);
    text.setPosition(20, 15);
    text.setString(ru("Материал: " + mt.name + ", размер " + num(size) + " м\n"
        + "m = " + num(preview.m) + " кг,  mu = " + num(mt.mu) + ",  e = " + num(mt.e) + ",  k = " + num(preview.k) + " кг/с\n"
        + "Скорость ленты: " + num(beltV) + " м/с,  воздух: " + air + "\n"
        + "Последний предмет: " + last + "\n"
        + "Разгон на ленте: " + accel + "\n"
        + "1/2/3 - материал, +/- - размер, пробел - бросить, R - очистить\n"
        + "Вверх/вниз - скорость ленты, D - воздух, T - тест шага"));
    window.draw(text);

    sf::Text test;
    test.setFont(font);
    test.setCharacterSize(16);
    test.setPosition(780, 15);
    test.setString(ru(testText));
    window.draw(test);
}
