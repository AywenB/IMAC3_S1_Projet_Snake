#include "jeu.hpp"
#include <terminal_ctrl.hpp>
#include <thread>
#include <chrono>
#include <iostream>

void Jeu::initialize_game(int width, int height) {
    plateau.height = height;
    plateau.width = width;
    plateau.initialize_borders();
}

void Jeu::key_touch()
{
    // Vide toutes les touches en attente sans bloquer la boucle de jeu
    while (std::optional<terminal_ctrl::KeyCode> const key{terminal_ctrl::get_key_non_blocking()})
    {

        //FIXME les touches ne répondent pas
        switch (*key)
        {
        case terminal_ctrl::KeyCode::KEY_ESCAPE:
            running = false;
            break;

        case terminal_ctrl::KeyCode::KEY_TAB:
        case terminal_ctrl::KeyCode::KEY_z:
            snake.change_snake_direction(Direction::HAUT);
            break;

        case terminal_ctrl::KeyCode::KEY_s:
        case terminal_ctrl::KeyCode::KEY_DOWN:
            snake.change_snake_direction(Direction::BAS);
            break;
        case terminal_ctrl::KeyCode::KEY_q:
        case terminal_ctrl::KeyCode::KEY_BACKSPACE:
            snake.change_snake_direction(Direction::GAUCHE);
            break;

        case terminal_ctrl::KeyCode::KEY_d:
        // case terminal_ctrl::KeyCode::KEY_BACKSPACE:
            snake.change_snake_direction(Direction::DROITE);
            break;

        default:
                std::cout <<"HELLO\n";
            // running = false;
            break;
        }
    }
};

void Jeu::draw()
{
    for (size_t i{}; i < plateau.width; i++)
    {
        for (size_t j{}; j < plateau.height; j++)
        {

            bool there_is_the_snake_body {false};

            for (size_t k{1}; k < snake.body.size(); k++)
            {
                if (snake.body[k].x == i && snake.body[k].y == j)
                {
                    there_is_the_snake_body = true;
                    break;
                }
            }

            if(snake.body[0].x == i && snake.body[0].y == j) {
                std::cout << 'X';
            }
            else if(there_is_the_snake_body) {
                std::cout << 'x';
            } else {
                std::cout << plateau.grille[i][j];
            }
        }
        std::cout << std::endl;
    }
};

// boucle de jeu
void Jeu::play()
{
    while (running)
    {
        // Efface l'écran et replace le curseur en haut à gauche
        terminal_ctrl::clear_screen();
        terminal_ctrl::set_cursor_position(1, 1);

        std::cout << "Appuyez sur Echap pour quitter\n";
        key_touch();

        snake.move();

        // verification des collisions
        if (snake.is_biting_its_tail() || plateau.there_is_a_wall(snake.body[0]))
        {
            running = false;
        }


        // affichage de tout
        draw();
        // Simule une frame avec une pause: ajustez la durée pour changer la vitesse du jeu
        std::this_thread::sleep_for(std::chrono::milliseconds(500));
    }
};