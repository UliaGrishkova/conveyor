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
    it.t = 0;
    it.tBelt = -1;
    it.tSync = -1;
    it.vRest = 0;
    it.vLaunch = -1;
    it.logged = false;
    return it;
}

void touch(Item& it, float surfY, float surfV, float e, float dt)
{
    it.y = surfY - it.r;
    if (it.vy > 0)
    {
        it.vy = -it.vy * e;
        if (std::abs(it.vy) < STOP_V)
            it.vy = 0;
    }

    float dv = surfV - it.vx;
    float dvMax = it.mu * G * dt;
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

void step(Item& it, float beltV, bool drag, float dt)
{
    it.t += dt;
    it.vy += G * dt;
    if (drag)
    {
        it.vx -= it.k / it.m * it.vx * dt;
        it.vy -= it.k / it.m * it.vy * dt;
    }
    it.x += it.vx * dt;
    it.y += it.vy * dt;

    if (it.x > BELT_X0 && it.x < BELT_X1 && it.y + it.r > BELT_Y && it.y < BELT_Y)
    {
        touch(it, BELT_Y, beltV, it.e, dt);
        if (it.tBelt < 0 && it.vy == 0)
        {
            it.tBelt = it.t;
            it.vRest = it.vx;
        }
        if (it.tBelt >= 0 && it.tSync < 0 && it.vx == beltV)
            it.tSync = it.t;
    }

    if (it.y + it.r > FLOOR_Y)
    {
        float e = it.e;
        if (it.x > BIN_WALLS[0] && it.x < BIN_WALLS[BIN_COUNT])
            e = it.e * BIN_FLOOR_E;
        touch(it, FLOOR_Y, 0.0f, e, dt);
    }
    for (int i = 0; i <= BIN_COUNT; i++)
        hitWall(it, BIN_WALLS[i]);

    if (it.vLaunch < 0 && it.x > BELT_X1)
        it.vLaunch = it.vx;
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

float theoryAccelTime(float beltV, float vRest, float mu)
{
    return (beltV - vRest) / (mu * G);
}

float theoryLandX(float v0, float k, float m, bool drag)
{
    float h = FLOOR_Y - BELT_Y;
    if (!drag || k == 0)
        return BELT_X1 + v0 * std::sqrt(2 * h / G);

    float b = k / m;
    float lo = 0, hi = 10;
    for (int i = 0; i < 60; i++)
    {
        float t = (lo + hi) / 2;
        float y = G / b * t - G / (b * b) * (1 - std::exp(-b * t));
        if (y < h)
            lo = t;
        else
            hi = t;
    }
    float t = (lo + hi) / 2;
    return BELT_X1 + v0 / b * (1 - std::exp(-b * t));
}
