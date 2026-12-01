#include "Jeu.hpp"
#include <terminal_ctrl.hpp>
#include <thread>
#include <chrono>
#include <iostream>

void Jeu::initialize_game(int choix) {
    switch (choix)
    {
    case 1:
        plateau.height = 15;
        plateau.width = 15;
        break;
    case 2:
        plateau.height = 20;
        plateau.width = 20;
        break;

    case 3:
        plateau.height = 20;
        plateau.width = 30;
        break;
    
    default:
        break;
    }
    plateau.initialize_borders(choix);
}

void Jeu::key_touch()
{
    // Vide toutes les touches en attente sans bloquer la boucle de jeu
    while (std::optional<terminal_ctrl::KeyCode> const key{terminal_ctrl::get_key_non_blocking()})
    {

        //FIXME lorsqu'on met plusieurs case pour 1 action, les touches ne marchent plus
        switch (*key)
        {
        case terminal_ctrl::KeyCode::KEY_ESCAPE:
            running = false;
            break;

        case terminal_ctrl::KeyCode::KEY_z:
            new_direction = Direction::HAUT;
            break;

        case terminal_ctrl::KeyCode::KEY_s:
            new_direction = Direction::BAS;
            break;
        case terminal_ctrl::KeyCode::KEY_q:
            new_direction = Direction::GAUCHE;
            break;

        case terminal_ctrl::KeyCode::KEY_d:
            new_direction = Direction::DROITE;
            break;

        default:
            break;
        }
    }
};

void Jeu::draw()
{
    for (size_t ligne{}; ligne < plateau.height; ligne++)
    {
        for (size_t colonne{}; colonne < plateau.width; colonne++)
        {

            bool there_is_the_snake_body {false};

            for (size_t k{1}; k < snake.body.size(); k++)
            {
                if (snake.body[k].x == colonne && snake.body[k].y == ligne)
                {
                    there_is_the_snake_body = true;
                    break;
                }
            }

            if(snake.body[0].x == colonne && snake.body[0].y == ligne) {
                std::cout << snake.TETE_SERPENT;
            }
            else if(there_is_the_snake_body) {
                std::cout << snake.CORPS_SERPENT;
            } else if (Enemy.position.x == colonne && Enemy.position.y == ligne) {
                std::cout << Enemy.CORPS;
            } else {
                std::cout << plateau.grille[ligne][colonne];
            }
        }
        std::cout << std::endl;
    }
};

// boucle de jeu
void Jeu::play()
{
    spawn_food();
    while (running)
    {
        // Efface l'écran et replace le curseur en haut à gauche
        terminal_ctrl::clear_screen();
        terminal_ctrl::set_cursor_position(1, 1);

        std::cout << "Appuyez sur Echap pour quitter\n";

        // affichage de tout
        draw();
        key_touch();
        snake.change_direction(new_direction);
        snake.move();
        Enemy.move(plateau.width, plateau.height);
        // verification des collisions
        if (snake.is_biting_its_tail() || plateau.there_is_a_wall(snake.body[0]) || Enemy.is_touching_snake(snake.body))
        {
            running = false;
        }

        //verification de la nourriture
        if(snake.body[0].x == nourriture.x && snake.body[0].y == nourriture.y) {
            snake.grow();
            spawn_food();
        }

        // Simule une frame avec une pause: ajustez la durée pour changer la vitesse du jeu
        std::this_thread::sleep_for(std::chrono::milliseconds(250));
    }
};


void Jeu::spawn_food() {
    bool on_peut_placer_la_nourriture {};
    Position position_aleatoire {};
    do {
        on_peut_placer_la_nourriture = true;
        //generation d'une position aleatoire
        position_aleatoire = {rand()%plateau.height,rand()%plateau.width};
        if(plateau.there_is_a_wall(position_aleatoire)) {
            on_peut_placer_la_nourriture = false;
        }

        if(on_peut_placer_la_nourriture) {
            for (size_t i = 0; i < snake.body.size(); i++)
            {
                if(snake.body[i].x == position_aleatoire.x && snake.body[i].y == position_aleatoire.y) {
                    on_peut_placer_la_nourriture = false;
                    break;
                }
            }
        }        
    } while(!on_peut_placer_la_nourriture);

    //on place la nourriture dans la grille
    plateau.grille[nourriture.y][nourriture.x] = '.';
    plateau.grille[position_aleatoire.y][position_aleatoire.x] = NOURRITURE;
    nourriture = position_aleatoire;
}