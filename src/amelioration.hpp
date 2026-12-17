#pragma once
#include <iostream>
#include "plateau.hpp"
#include "snake.hpp"
#include "position.hpp"

void deplacer_ennemi_aleatoire(position& e, plateau const& p, position const& n);
float distance(position a, position b);
void deplacer_ennemi_poursuite(position& e, snake const& s, position const& n);
void afficher_ennemi(position& e);