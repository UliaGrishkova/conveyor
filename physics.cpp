#include "physics.h"
#include "config.h"
#include "material.h"
#include <cmath>

Item makeItem(int mat, float r)
{
    const Material& mt = MATERIALS[mat];
    Item it;
    it.x = START_X;
    it.y = START_Y;
    it.vx = 0;
    it.vy = 0;
    it.r = r;
    it.e = mt.e;
    it.mu = mt.mu;

    float area = PI * r * r;
    if (mt.box)
        area = 4 * r * r;
    it.m = mt.density * area * DEPTH;
    it.k = mt.cAir * 2 * r;

    it.mat = mat;
    it.landX = -1;
    return it;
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

    if (it.landX < 0 && it.x > BELT_X1 && it.y + it.r >= FLOOR_Y - 0.001f)
        it.landX = it.x;
}

int binIndex(float x)
{
    for (int i = 0; i < BIN_COUNT; i++)
        if (x > BIN_WALLS[i] && x < BIN_WALLS[i + 1])
            return i;
    return -1;
}
