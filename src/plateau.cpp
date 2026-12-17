#include <iostream>
#include "plateau.hpp"
#include "position.hpp"
#include "snake.hpp"
#include "jeu.hpp"

void init_plateau(plateau const& p)
{
    for (int i = 0; i < p.width; i++)
        std::cout << "#";
    std::cout << "\n";

    for (int j = 1; j < p.height - 1; j++)
    {
        std::cout << "#";
        for (int i = 1; i < p.width - 1; i++)
            std::cout << " ";
        std::cout << "#" << std::endl;
    }

    for (int i = 0; i < p.width; i++)
        std::cout << "#";
    std::cout << "\n" << std::flush;
}

bool sur_le_plateau(plateau const& p, position pos)
{
    return !(pos.x <= 0 || pos.x >= p.width - 1 || pos.y <= 0 || pos.y >= p.height - 1);
}


position nourriture_aleatoire(plateau const& p, snake const& s)
{
    while (true)
    {
        position n {
            1 + std::rand() % (p.width - 2),
            1 + std::rand() % (p.height - 2)
        };

        bool libre = !(n.x == s.tete.x && n.y == s.tete.y);
        for (position const& b : s.body)
        {
            if (b.x == n.x && b.y == n.y)
                libre = false;
        }

        if (libre)
            return n;
    }
}



