#pragma once
#include <string>
#include "item.h"

void writeResult(const Item& it, float beltV, bool drag);
Item runOnce(int mat, float size, float beltV, bool drag, float dt);
std::string dtTest(int mat, float size, float beltV, bool drag);
