#include "material.h"

const Material MATERIALS[MAT_COUNT] =
{
    { "банка (металл)", 0.3f, 0.4f, 37.5f, 0.03f, true, sf::Color(170, 180, 190) },
    { "бумага", 0.6f, 0.1f, 3.2f, 0.15f, false, sf::Color(240, 240, 220) },
    { "мяч (резина)", 0.8f, 0.8f, 64.0f, 0.02f, false, sf::Color(230, 120, 40) }
};
