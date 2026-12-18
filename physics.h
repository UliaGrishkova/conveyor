#pragma once
#include "item.h"

Item makeItem(int mat, float r);
void touch(Item& it, float surfY, float surfV, float e, float dt);
void hitWall(Item& it, float wallX);
void step(Item& it, float beltV, bool drag, float dt);
int binIndex(float x);
float theoryAccelTime(float beltV, float vRest, float mu);
float theoryLandX(float v0, float k, float m, bool drag);
