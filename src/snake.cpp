#include <iostream>
#include <terminal_ctrl.hpp>
#include "snake.hpp"





void init_snake(snake const& s)
{
    terminal_ctrl::set_cursor_position(s.tete.x + offset_x, s.tete.y + offset_y);
    std::cout << "O";
    for (position const& b : s.body)
    {
        terminal_ctrl::set_cursor_position(b.x + offset_x, b.y + offset_y);
        std::cout << "o";
    }
    std::cout << std::flush;
}

bool snake_ne_se_heurte_pas(snake const& s)
{
    for (position const& b : s.body)
    {
        if (s.tete.x == b.x && s.tete.y == b.y)
            return false;
    }
    return true;
}

void afficher_nourriture(position n)
{
    terminal_ctrl::set_cursor_position(n.x + offset_x, n.y + offset_y);
    std::cout << "*" << std::flush;
}

