#pragma once
#include <SFML/Graphics.hpp>
#include <string>

struct Material
{
    std::string name;
    float mu;
    float e;
    float density;
    float cAir;
    bool box;
    sf::Color color;
};

const int MAT_COUNT = 3;
extern const Material MATERIALS[MAT_COUNT];
