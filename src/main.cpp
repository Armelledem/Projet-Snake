#include <chrono>
#include <cstdlib>
#include <ctime>
#include <iostream>
#include <optional>
#include <thread>

#include <terminal_ctrl.hpp>
#include "structures.cpp"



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
        std::cout << "#\n";
    }

    for (int i = 0; i < p.width; i++)
        std::cout << "#";
    std::cout << "\n" << std::flush;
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

bool sur_le_plateau(plateau const& p, position pos)
{
    return !(pos.x <= 0 || pos.x >= p.width - 1 || pos.y <= 0 || pos.y >= p.height - 1);
}

position nourriture_aleatoire(plateau const& p, snake const& s)
{
    while (true)
    {
        position f {
            1 + std::rand() % (p.width - 2),
            1 + std::rand() % (p.height - 2)
        };

        bool libre = !(f.x == s.tete.x && f.y == s.tete.y);
        for (position const& b : s.body)
        {
            if (b.x == f.x && b.y == f.y)
                libre = false;
        }

        if (libre)
            return f;
    }
}

void afficher_nourriture(position n)
{
    terminal_ctrl::set_cursor_position(n.x + offset_x, n.y + offset_y);
    std::cout << "*" << std::flush;
}

void afficher_score(snake const& s, plateau const& p)
{
    terminal_ctrl::set_cursor_position(1, p.height + 2);
    std::cout << "Score : " << s.score << "   " << std::flush;
}

bool mouvement_snake(snake& s, plateau const& p, position& n)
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
    // On compare à la direction du début de frame pour interdire le demi-tour
    directions const actuelle = s.direction;

    while (std::optional<terminal_ctrl::KeyCode> const key { terminal_ctrl::get_key_non_blocking() })
    {
        switch (*key)
        {
            case terminal_ctrl::KeyCode::KEY_ESCAPE:
                running = false;
                break;
            case terminal_ctrl::KeyCode::KEY_UP:
                if (actuelle != directions::down)  s.direction = directions::top;
                break;
            case terminal_ctrl::KeyCode::KEY_DOWN:
                if (actuelle != directions::top)   s.direction = directions::down;
                break;
            case terminal_ctrl::KeyCode::KEY_LEFT:
                if (actuelle != directions::right) s.direction = directions::left;
                break;
            case terminal_ctrl::KeyCode::KEY_RIGHT:
                if (actuelle != directions::left)  s.direction = directions::right;
                break;
            default:
                break;
        }
    }
}

int main()
{
    std::srand(static_cast<unsigned>(std::time(nullptr)));

    terminal_ctrl::RawModeGuard raw_mode {};
    terminal_ctrl::save_default_attributes();
    terminal_ctrl::set_cursor_visibility(false);

    plateau p;
    p.width = 15;
    p.height = 15;

    snake s;
    position n = nourriture_aleatoire(p, s);

    // Premier affichage (après le clear_screen)
    terminal_ctrl::clear_screen();
    terminal_ctrl::set_cursor_position(1, 1);
    init_plateau(p);
    init_snake(s);
    afficher_nourriture(n);
    afficher_score(s, p);
    terminal_ctrl::set_cursor_position(1, p.height + 3);
    std::cout << "Fleches pour bouger, Echap pour quitter" << std::flush;

    bool running {true};
    bool perdu {false};

    while (running)
    {
        changer_direction(s, running);

        if (running)
        {
            if (!mouvement_snake(s, p, n))
            {
                perdu = true;
                running = false;
            }
            else
            {
                init_snake(s);
                afficher_score(s, p);
            }
        }

        std::this_thread::sleep_for(std::chrono::milliseconds(200));
    }

    terminal_ctrl::restore_default_attributes();
    terminal_ctrl::set_cursor_visibility(true);

    // On ne efface pas l'écran, pour que le résultat reste visible
    terminal_ctrl::set_cursor_position(1, p.height + 5);
    if (perdu)
        std::cout << "Game Over ! Score final : " << s.score << std::endl;
}