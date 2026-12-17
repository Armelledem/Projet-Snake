#include <iostream>
#include <math.h>
#include <terminal_ctrl.hpp>
#include "amelioration.hpp"


// Version 1 : déplacement aléatoire d'un ennemi
void deplacer_ennemi_aleatoire(position& e, plateau const& p, position const& n)
{
    terminal_ctrl::set_cursor_position(e.x + 1, e.y + 1);
    std::cout << " ";
    position const voisines[4] {
        {e.x + 1, e.y}, {e.x - 1, e.y},
        {e.x, e.y + 1}, {e.x, e.y - 1}
    };

    std::vector<position> candidats;
    for (position const& v : voisines)
    {
        if (sur_le_plateau(p, v) && v.x != n.x && v.y != n.y)
            candidats.push_back(v);
    }

    if (!candidats.empty())
        e = candidats[std::rand() % candidats.size()];
}

// Version 2 : poursuite de la tête du serpent
float distance(position a, position b){
    return (std::sqrt((a.x-b.x)*(a.x-b.x) + (a.y-b.y)*(a.y-b.y)));
}

void deplacer_ennemi_poursuite (position& e, snake const& s, position const& n)
{
    terminal_ctrl::set_cursor_position(e.x + 1, e.y + 1);
    std::cout << " ";
    position const voisines[4] {
        {e.x + 1, e.y}, {e.x - 1, e.y},
        {e.x, e.y + 1}, {e.x, e.y - 1}
    };
    float min_distance = MAXFLOAT;
    int indice = 0;
    std::vector<position> candidats;
    for (position const& v : voisines)
    {
        if (v.x != n.x && v.y != n.y)
            candidats.push_back(v);
    }
    //std::cout << "tete : (" <<  s.tete.x << ", " << s.tete.y << ")" << std::endl;
    for (int i = 0; i < 4; i++)
    {
        //std::cout << "candidat " << i << " : (" <<  candidats[i].x << ", " << candidats[i].y << ")" << std::endl;
        if (distance(s.tete, candidats[i]) < min_distance)
        {
            min_distance = distance(s.tete, candidats[i]);
            indice = i;
        } 
    }
    e = candidats[indice];
}


void afficher_ennemi(position& e){
    terminal_ctrl::set_cursor_position(e.x + 1, e.y + 1);
    std::cout << "A";
}