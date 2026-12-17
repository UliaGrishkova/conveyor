#include "physics.h"
#include "config.h"
#include <cmath>

Item startItem()
{
    return { 1.5f, 2.0f, 0.0f, 0.0f, 0.2f, 0.6f, 0.3f };
}

void touch(Item& it, float surfY, float surfV)
{
    it.y = surfY - it.r;
    if (it.vy > 0)
    {
        it.vy = -it.vy * it.e;
        if (std::abs(it.vy) < STOP_V)
            it.vy = 0;
    }

    float dv = surfV - it.vx;
    float dvMax = it.mu * G * DT;
    if (std::abs(dv) <= dvMax)
        it.vx = surfV;
    else if (dv > 0)
        it.vx += dvMax;
    else
        it.vx -= dvMax;
}

void step(Item& it, float beltV)
{
    it.vy += G * DT;
    it.x += it.vx * DT;
    it.y += it.vy * DT;

    if (it.x > BELT_X0 && it.x < BELT_X1 && it.y + it.r > BELT_Y && it.y < BELT_Y)
        touch(it, BELT_Y, beltV);
    if (it.y + it.r > FLOOR_Y)
        touch(it, FLOOR_Y, 0.0f);
}
