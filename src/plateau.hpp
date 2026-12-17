#pragma once
#include "position.hpp"
#include "snake.hpp"

struct plateau
{
    int width;
    int height;
};

void init_plateau(plateau const& p);
bool sur_le_plateau(plateau const& p, position pos);
position nourriture_aleatoire(plateau const& p, snake const& s);
