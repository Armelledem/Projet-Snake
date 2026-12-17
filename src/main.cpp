#include <chrono>
#include <cstdlib>
#include <ctime>
#include <iostream>
#include <optional>
#include <thread>

#include <terminal_ctrl.hpp>
#include "position.hpp"
#include "snake.hpp"
#include "plateau.hpp"
#include "jeu.hpp"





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