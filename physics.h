#pragma once
#include "item.h"

Item startItem();
void touch(Item& it, float surfY, float surfV);
void hitWall(Item& it, float wallX);
void step(Item& it, float beltV, bool drag);
int binIndex(float x);
