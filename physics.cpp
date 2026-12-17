#include "physics.h"
#include "config.h"
#include <cmath>

Item startItem()
{
    return { 1.5f, 3.0f, 0.0f, 0.0f, 0.2f, 0.6f, 0.3f, 0.3f, 0.05f };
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

void hitWall(Item& it, float wallX)
{
    if (it.y < FLOOR_Y - BIN_H)
        return;
    if (std::abs(it.x - wallX) >= it.r)
        return;

    if (it.x < wallX)
    {
        it.x = wallX - it.r;
        if (it.vx > 0)
            it.vx = -it.vx * it.e;
    }
    else
    {
        it.x = wallX + it.r;
        if (it.vx < 0)
            it.vx = -it.vx * it.e;
    }
}

void step(Item& it, float beltV, bool drag)
{
    it.vy += G * DT;
    if (drag)
    {
        it.vx -= it.k / it.m * it.vx * DT;
        it.vy -= it.k / it.m * it.vy * DT;
    }
    it.x += it.vx * DT;
    it.y += it.vy * DT;

    if (it.x > BELT_X0 && it.x < BELT_X1 && it.y + it.r > BELT_Y && it.y < BELT_Y)
        touch(it, BELT_Y, beltV);
    if (it.y + it.r > FLOOR_Y)
        touch(it, FLOOR_Y, 0.0f);
    for (int i = 0; i <= BIN_COUNT; i++)
        hitWall(it, BIN_WALLS[i]);
}

int binIndex(float x)
{
    for (int i = 0; i < BIN_COUNT; i++)
        if (x > BIN_WALLS[i] && x < BIN_WALLS[i + 1])
            return i;
    return -1;
}
