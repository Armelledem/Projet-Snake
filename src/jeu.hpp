#pragma once
#include "plateau.hpp"
#include "snake.hpp"


void afficher_score(snake const& s, plateau const& p);
bool mouvement_snake(snake& s, plateau const& p, position& n);
void changer_direction(snake& s, bool& running);

