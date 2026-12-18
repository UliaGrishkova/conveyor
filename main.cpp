#include <SFML/Graphics.hpp>
#include <vector>
#include "config.h"
#include "item.h"
#include "physics.h"
#include "draw.h"
#include "experiment.h"

int main()
{
    sf::RenderWindow window(sf::VideoMode(WIN_W, WIN_H), ru("Конвейер"));
    sf::Font font;
    font.loadFromFile("C:/Windows/Fonts/arial.ttf");

    std::vector<Item> items;
    int mat = 0;
    float size = 0.2f;
    float beltV = 2.0f;
    bool drag = true;
    std::string testText;
    std::vector<sf::Vector2f> trail;
    int stepNum = 0;
    sf::Clock clock;
    float acc = 0;

    while (window.isOpen())
    {
        sf::Event ev;
        while (window.pollEvent(ev))
        {
            if (ev.type == sf::Event::Closed)
                window.close();
            if (ev.type == sf::Event::KeyPressed)
            {
                if (ev.key.code == sf::Keyboard::Num1)
                    mat = 0;
                if (ev.key.code == sf::Keyboard::Num2)
                    mat = 1;
                if (ev.key.code == sf::Keyboard::Num3)
                    mat = 2;
                if (ev.key.code == sf::Keyboard::Equal && size < 0.3f)
                    size += 0.05f;
                if (ev.key.code == sf::Keyboard::Hyphen && size > 0.11f)
                    size -= 0.05f;
                if (ev.key.code == sf::Keyboard::Space)
                {
                    items.push_back(makeItem(mat, size));
                    trail.clear();
                }
                if (ev.key.code == sf::Keyboard::R)
                {
                    items.clear();
                    trail.clear();
                }
                if (ev.key.code == sf::Keyboard::Up)
                    beltV += 0.5f;
                if (ev.key.code == sf::Keyboard::Down && beltV > 0.5f)
                    beltV -= 0.5f;
                if (ev.key.code == sf::Keyboard::D)
                    drag = !drag;
                if (ev.key.code == sf::Keyboard::T)
                    testText = dtTest(mat, size, beltV, drag);
            }
        }

        acc += clock.restart().asSeconds();
        while (acc >= DT)
        {
            acc -= DT;
            for (Item& it : items)
            {
                step(it, beltV, drag, DT);
                if (it.landX > 0 && !it.logged)
                {
                    writeResult(it, beltV, drag);
                    it.logged = true;
                }
            }
            stepNum++;
            if (!items.empty() && stepNum % 6 == 0)
                trail.push_back(sf::Vector2f(items.back().x, items.back().y));
        }

        window.clear(sf::Color(40, 40, 50));
        drawScene(window);
        drawTrail(window, trail);
        for (const Item& it : items)
            drawItem(window, it);
        drawInfo(window, font, mat, size, beltV, drag, items, testText);
        window.display();
    }
    return 0;
}
