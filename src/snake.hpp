#pragma once
#include <vector>
#include "position.hpp"

struct snake
{
    std::vector<position> body {{.x = 1, .y = 1},{.x = 2, .y = 1}};
    directions direction {directions::right};
    int score {0};
    position tete {
        .x = 3,
        .y = 1,
    };
}; 

void init_snake(snake const& s);
bool snake_ne_se_heurte_pas(snake const& s);
void afficher_nourriture(position n);