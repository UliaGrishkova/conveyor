#include <SFML/Graphics.hpp>
#include <vector>
#include "config.h"
#include "item.h"
#include "physics.h"
#include "draw.h"

int main()
{
    sf::RenderWindow window(sf::VideoMode(WIN_W, WIN_H), ru("Конвейер"));
    sf::Font font;
    font.loadFromFile("C:/Windows/Fonts/arial.ttf");

    Item it = startItem();
    float beltV = 2.0f;
    bool drag = true;
    std::vector<sf::Vector2f> trail;
    int stepNum = 0;
    float landX = -1;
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
                if (ev.key.code == sf::Keyboard::Space)
                {
                    it = startItem();
                    trail.clear();
                    landX = -1;
                }
                if (ev.key.code == sf::Keyboard::Up)
                    beltV += 0.5f;
                if (ev.key.code == sf::Keyboard::Down && beltV > 0.5f)
                    beltV -= 0.5f;
                if (ev.key.code == sf::Keyboard::D)
                    drag = !drag;
            }
        }

        acc += clock.restart().asSeconds();
        while (acc >= DT)
        {
            acc -= DT;
            step(it, beltV, drag);
            stepNum++;
            if (landX < 0 && it.x > BELT_X1 && it.y + it.r >= FLOOR_Y - 0.001f)
                landX = it.x;
            if (stepNum % 6 == 0)
                trail.push_back(sf::Vector2f(it.x, it.y));
        }

        window.clear(sf::Color(40, 40, 50));
        drawScene(window, it, trail);
        drawInfo(window, font, it, beltV, drag, landX);
        window.display();
    }
    return 0;
}
