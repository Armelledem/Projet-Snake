#include <chrono>
#include <cstdlib>
#include <ctime>
#include <iostream>
#include <thread>

#include <terminal_ctrl.hpp>
#include "position.hpp"
#include "snake.hpp"
#include "plateau.hpp"
#include "jeu.hpp"

#include <iostream>
#include <limits>



plateau choisir_plateau()
{
    std::cout << "Bienvenue dans le jeu du Snake\n";
    std::cout << "Choisissez la taille du plateau :\n";
    std::cout << "1. Petit (15x15)\n";
    std::cout << "2. Moyen (20x20)\n";
    std::cout << "3. Grand (30x20)\n";

    int choix = 0;
    while (choix < 1 || choix > 3)
    {
        std::cout << "Votre choix (1, 2 ou 3) : " << std::flush;
        if (!(std::cin >> choix))
        {
            if (std::cin.eof())      // entrée fermée : on évite la boucle infinie
                return plateau { 15, 15 };
            std::cin.clear();
            choix = 0;
        }
        // Dans tous les cas, on jette le reste de la ligne (ex. "2abc")
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    }

    switch (choix)
    {
        case 1:  return plateau { 15, 15 };
        case 2:  return plateau { 20, 20 };
        default: return plateau { 30, 20 };
    }
}



int main()
{
    std::srand(std::time(nullptr));

    plateau p = choisir_plateau(); 

    terminal_ctrl::RawModeGuard raw_mode {};
    terminal_ctrl::save_default_attributes();
    terminal_ctrl::set_cursor_visibility(false); 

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