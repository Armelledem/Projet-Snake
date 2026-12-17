#include "jeu.hpp"
#include <cstdlib>
#include <optional>
#include <terminal_ctrl.hpp>


void afficher_score(snake const& s, plateau const& p)
{
    terminal_ctrl::set_cursor_position(1, p.height + 2);
    std::cout << "Score : " << s.score << "   " << std::flush;
}

    
bool mouvement_snake(snake& s, plateau const& p, position& n)
//actualise la nouvelle position du snake et vérifie que le jeu n'est pas perdu
{
    position const ancienne_tete = s.tete;

    if (s.direction == directions::right) s.tete.x += 1;
    if (s.direction == directions::left)  s.tete.x -= 1;
    if (s.direction == directions::top)   s.tete.y -= 1;
    if (s.direction == directions::down)  s.tete.y += 1;

    bool const mange = (s.tete.x == n.x && s.tete.y == n.y);

    if (mange)
    {
        s.body.push_back(ancienne_tete);
        s.score += 1;
        n = nourriture_aleatoire(p, s);
        afficher_nourriture(n);
    }
    else
    {
        position const queue = s.body.empty() ? ancienne_tete : s.body[0];
        terminal_ctrl::set_cursor_position(queue.x + offset_x, queue.y + offset_y);
        std::cout << " ";

        if (!s.body.empty())
        {
            for (size_t i = 0; i + 1 < s.body.size(); i++)
                s.body[i] = s.body[i + 1];
            s.body.back() = ancienne_tete;
        }
    }
    return snake_ne_se_heurte_pas(s) && sur_le_plateau(p, s.tete);
}


void changer_direction(snake& s, bool& running)
{
    directions const actuelle = s.direction;

    while (std::optional<terminal_ctrl::KeyCode> const key { terminal_ctrl::get_key_non_blocking() })
    {
        switch (*key)
        {
            case terminal_ctrl::KeyCode::KEY_ESCAPE: running = false; break;
            case terminal_ctrl::KeyCode::KEY_UP:
                if (actuelle != directions::down)  s.direction = directions::top;   break;
            case terminal_ctrl::KeyCode::KEY_DOWN:
                if (actuelle != directions::top)   s.direction = directions::down;  break;
            case terminal_ctrl::KeyCode::KEY_LEFT:
                if (actuelle != directions::right) s.direction = directions::left;  break;
            case terminal_ctrl::KeyCode::KEY_RIGHT:
                if (actuelle != directions::left)  s.direction = directions::right; break;
            default: break;
        }
    }
}