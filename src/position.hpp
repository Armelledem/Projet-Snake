#pragma once

const int offset_x = 1;
const int offset_y = 1;

struct position
{
    int x;
    int y;
};

enum class directions 
{
    top,
    down,
    right,
    left,
};