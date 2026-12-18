#include "experiment.h"
#include "physics.h"
#include "material.h"
#include "config.h"
#include <fstream>
#include <cstdio>
#include <cmath>

void writeResult(const Item& it, float beltV, bool drag)
{
    std::ifstream check("results.csv");
    bool isNew = !check.good();
    check.close();

    std::ofstream f("results.csv", std::ios::app);
    if (isNew)
        f << "material;r;m;k;beltV;drag;vRest;tAccel;tAccelTheory;vLaunch;landX;landXTheory;error;bin\n";

    float tAccel = -1;
    if (it.tSync >= 0)
        tAccel = it.tSync - it.tBelt;
    float landTh = theoryLandX(it.vLaunch, it.k, it.m, drag);
    float err = (it.landX - landTh) / (landTh - BELT_X1) * 100;

    char buf[256];
    std::snprintf(buf, sizeof(buf), "%d;%.2f;%.3f;%.3f;%.2f;%d;%.3f;%.3f;%.3f;%.3f;%.3f;%.3f;%.2f;%d\n",
        it.mat + 1, it.r, it.m, it.k, beltV, drag ? 1 : 0, it.vRest, tAccel, theoryAccelTime(beltV, it.vRest, it.mu),
        it.vLaunch, it.landX, landTh, err, binIndex(it.landX) + 1);
    f << buf;
}

Item runOnce(int mat, float size, float beltV, bool drag, float dt)
{
    Item it = makeItem(mat, size);
    while (it.landX < 0 && it.t < 20)
        step(it, beltV, drag, dt);
    return it;
}

std::string dtTest(int mat, float size, float beltV, bool drag)
{
    const int N = 5;
    const int rates[N] = { 30, 60, 120, 240, 480 };

    std::ofstream f("dt_test.csv");
    f << "hz;dt;landX;landXTheory;error\n";

    std::string out = "Тест шага (" + MATERIALS[mat].name + "):\n";
    for (int i = 0; i < N; i++)
    {
        float dt = 1.0f / rates[i];
        Item it = runOnce(mat, size, beltV, drag, dt);
        float landTh = theoryLandX(it.vLaunch, it.k, it.m, drag);
        float err = (it.landX - landTh) / (landTh - BELT_X1) * 100;

        char buf[128];
        std::snprintf(buf, sizeof(buf), "%d;%.5f;%.4f;%.4f;%.2f\n", rates[i], dt, it.landX, landTh, err);
        f << buf;
        std::snprintf(buf, sizeof(buf), "  %d Гц: x = %.3f м, формула %.3f м, ошибка %.2f %%\n", rates[i], it.landX, landTh, err);
        out += buf;
    }
    return out;
}
