#pragma once
#include "item.h"

Item startItem();
void touch(Item& it, float surfY, float surfV);
void step(Item& it, float beltV);
