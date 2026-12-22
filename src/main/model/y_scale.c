#include "Dolphin/mtx.h"
#include "main/graphics/screen_size.h"

const Mtx yScale15Over14Mtx = {
    { 1.0f, 0.0f, 0.0f, 0.0f },
    { 0.0f, 480.0f / GAME_SCREEN_HEIGHT, 0.0f, 0.0f },
    { 0.0f, 0.0f, 1.0f, 0.0f },
};
const Mtx yScale14Over15Mtx = {
    { 1.0f, 0.0f, 0.0f, 0.0f },
    { 0.0f, GAME_SCREEN_HEIGHT / 480.0f, 0.0f, 0.0f },
    { 0.0f, 0.0f, 1.0f, 0.0f },
};
