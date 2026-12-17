#include <chrono>
#include <iostream>
#include <thread>
#include <cstdlib>
#include <ctime>

#include <terminal_ctrl.hpp>
#include "structures.cpp"

void init_snake (snake s)
{
    terminal_ctrl::set_cursor_position(s.tete.x + offset_x, s.tete.y + offset_y);
    std::cout << "O";
    for (int i = 0; i < size(s.body); i++)
    {
        terminal_ctrl::set_cursor_position(s.body[i].x + offset_x, s.body[i].y + offset_y);
        std::cout << "o"; 
    }
    std::cout << std::flush;
}

void init_plateau (plateau p)
{
    // ligne du haut
    for (int i = 0; i < p.width-1; i++)
    {
        std::cout << "#";
    }
    std::cout << "#" << std::endl;

    // milieu du plateau
    for (int j = 1; j < p.height-1; j++)
        {
            std::cout << "#";
            for (int i = 1; i < p.width-1; i++)
            {
                std::cout << " ";
            }
            std::cout << "#" << std::endl;
        }

    //ligne du bas
    for (int i = 0; i < p.width-1; i++)
        {
            std::cout << "#";
        }
    std::cout << "#" << std::endl;
}


bool snake_ne_se_heurte_pas (snake s, plateau p)
{
    for (int i {0}; i < size(s.body); i++)
    {
        if ( s.tete.x == s.body[i].x && s.tete.y == s.body[i].y){
            return false;
        }
    }
    return true;
}

bool sur_le_plateau (plateau p, position pos)
{
    if (pos.x <= 0 || pos.x >= p.width - 1 || pos.y <= 0 || pos.y >= p.height - 1)
    {
        return false;
    }
    else{
        return true;
    }
}


position nourriture_aleatoire(plateau const& p, snake const& s)
{
    while (true)
    {
        position f {
            1 + std::rand() % (p.width - 2),    // x entre 1 et width-2
            1 + std::rand() % (p.height - 2)    // y entre 1 et height-2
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
    std::cout << "." << std::flush;
}


bool mouvement_snake(snake& s, plateau const& p, position& n)
{
    position const ancienne_tete = s.tete;

    // Déplace la tête
    if (s.direction == directions::right) s.tete.x += 1;
    if (s.direction == directions::left)  s.tete.x -= 1;
    if (s.direction == directions::top)   s.tete.y -= 1;
    if (s.direction == directions::down)  s.tete.y += 1;

    bool const mange = (s.tete.x == n.x && s.tete.y == n.y);

    if (mange)
    {
        // Le serpent grandit : la queue reste, le corps gagne une case
        s.body.push_back(ancienne_tete);
        s.score += 1;

        // Nouvelle nourriture (après la mise à jour du corps, pour ne pas tomber dessus)
        n = nourriture_aleatoire(p, s);
        afficher_nourriture(n);
    }
    else
    {
        // Efface la queue à l'écran
        position const queue = s.body.empty() ? ancienne_tete : s.body[0];
        terminal_ctrl::set_cursor_position(queue.x + offset_x, queue.y + offset_y);
        std::cout << " ";

        // Le corps suit la tête
        if (!s.body.empty())
        {
            for (size_t i = 0; i + 1 < s.body.size(); i++)
                s.body[i] = s.body[i + 1];
            s.body.back() = ancienne_tete;
        }
    }

    return snake_ne_se_heurte_pas(s, p) && sur_le_plateau(p, s.tete);
}


void changer_direction(snake& s)
{
    while (auto key = terminal_ctrl::get_key_non_blocking())
    {
        switch (*key)
        {
            case terminal_ctrl::KeyCode::KEY_UP:
                if (s.direction != directions::down)
                    s.direction = directions::top;
                break;

            case terminal_ctrl::KeyCode::KEY_DOWN:
                if (s.direction != directions::top)
                    s.direction = directions::down;
                break;

            case terminal_ctrl::KeyCode::KEY_LEFT:
                if (s.direction != directions::right)
                    s.direction = directions::left;
                break;

            case terminal_ctrl::KeyCode::KEY_RIGHT:
                if (s.direction != directions::left)
                    s.direction = directions::right;
                break;

            default:
                break;
        }
    }
}

int main() {
    std::srand(static_cast<unsigned>(std::time(nullptr)));
    // Active le mode "raw" du terminal sous Linux et MacOS pour lire les touches sans appuyer sur Entrée. Sous Windows, ne fait rien car _getch() lit déjà les touches directement
    // Ce mode raw est automatiquement désactivé à la fin du programme
    terminal_ctrl::RawModeGuard raw_mode {};
    terminal_ctrl::save_default_attributes();

    // Cache le curseur pour éviter les clignotements pendant le redessin.
    terminal_ctrl::set_cursor_visibility(false);

    bool running {true};

    plateau p;
    p.width = 15;
    p.height = 15;

    snake s;
    init_snake (s);

    position n = nourriture_aleatoire(p, s);
    afficher_nourriture (n);

    // Efface l'écran et replace le curseur en haut à gauche
    terminal_ctrl::clear_screen();
    terminal_ctrl::set_cursor_position(1, 1);

    //std::cout << "Snake template\n";
    //std::cout << "Appuyez sur Echap pour quitter\n";
    //std::cout << "Bienvenue dans le jeu du Snake\n";
    //std::cout << "Choisissez la taille du plateau :\n";
    //std::cout << "1. Petit (15x15)\n";
    //std::cout << "2. Moyen (20x20)\n";
    //std::cout << "3. Grand (30x20)\n";

    init_plateau (p);
    
    while (running) {
    
        init_snake (s);
        changer_direction(s);
        if (!mouvement_snake(s, p, n))
            {
                running = false;
            }

        afficher_nourriture(n);
            
        

        // Vide toutes les touches en attente sans bloquer la boucle de jeu
        while (std::optional<terminal_ctrl::KeyCode> const key { terminal_ctrl::get_key_non_blocking() }) {
            if (*key == terminal_ctrl::KeyCode::KEY_ESCAPE) {
                running = false;
            }
        }

        // Simule une frame avec une pause: ajustez la durée pour changer la vitesse du jeu
        std::this_thread::sleep_for(std::chrono::milliseconds(500));
    }

    terminal_ctrl::restore_default_attributes();
    // Restaure le curseur et efface l'écran avant de quitter
    terminal_ctrl::set_cursor_visibility(true);
    terminal_ctrl::clear_screen();
}