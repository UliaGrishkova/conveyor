#pragma once

const float SCALE = 100.0f;
const float DT = 1.0f / 240.0f;
const float G = 9.8f;
const float STOP_V = 0.1f;
const float PI = 3.14159265f;

const float FLOOR_Y = 6.5f;
const float BELT_X0 = 1.0f;
const float BELT_X1 = 6.0f;
const float BELT_Y = 3.5f;

const float START_X = 1.5f;
const float START_Y = 3.0f;
const float DEPTH = 0.05f;

const int BIN_COUNT = 3;
const float BIN_WALLS[BIN_COUNT + 1] = { 6.4f, 7.15f, 7.85f, 9.6f };
const float BIN_H = 0.8f;
const float BIN_FLOOR_E = 0.3f;

const int WIN_W = 1280;
const int WIN_H = 720;
