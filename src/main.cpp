#include <chrono>
#include <iostream>
#include <thread>
#include <terminal_ctrl.hpp>

#include "Snake.hpp"
#include "grille.hpp"
#include "direction.hpp"
#include "position.hpp"

void key_touch(bool & running, Snake & snake) {
// Vide toutes les touches en attente sans bloquer la boucle de jeu
        while (std::optional<terminal_ctrl::KeyCode> const key { terminal_ctrl::get_key_non_blocking() }) {
            
            switch (*key)
            {
            case terminal_ctrl::KeyCode::KEY_ESCAPE:
                running = false;
                break;

            case terminal_ctrl::KeyCode::KEY_UP:
                snake.change_snake_direction(Direction::HAUT);
                break;

            case terminal_ctrl::KeyCode::KEY_DOWN:
                snake.change_snake_direction(Direction::BAS);
                break;

            case terminal_ctrl::KeyCode::KEY_LEFT:
                snake.change_snake_direction(Direction::DROITE);
                break;

            case terminal_ctrl::KeyCode::KEY_RIGHT:
                snake.change_snake_direction(Direction::GAUCHE);
                break;
            
            default:
                running = false;
                break;
            }
        }
}

int main() {
    // Active le mode "raw" du terminal sous Linux et MacOS pour lire les touches sans appuyer sur Entrée. Sous Windows, ne fait rien car _getch() lit déjà les touches directement
    // Ce mode raw est automatiquement désactivé à la fin du programme
    terminal_ctrl::RawModeGuard raw_mode {};
    terminal_ctrl::save_default_attributes();

    // Cache le curseur pour éviter les clignotements pendant le redessin.
    terminal_ctrl::set_cursor_visibility(false);

    bool running {true};

    //TODO faire l'ecran de choix de la taille du jeu

    //creation des objets
    Position position {10,10};
    Snake snake (position, 3);
    Grille grille (20, 20);

    while (running) {
        // Efface l'écran et replace le curseur en haut à gauche
        terminal_ctrl::clear_screen();
        terminal_ctrl::set_cursor_position(1, 1);

        std::cout << "Appuyez sur Echap pour quitter\n";

        grille.draw();

        //verification de collision
        if(snake.is_biting_its_tail()) {

        }

        key_touch(running, snake);

        // Simule une frame avec une pause: ajustez la durée pour changer la vitesse du jeu
        std::this_thread::sleep_for(std::chrono::milliseconds(100));
    }

    terminal_ctrl::restore_default_attributes();
    // Restaure le curseur et efface l'écran avant de quitter
    terminal_ctrl::set_cursor_visibility(true);
    terminal_ctrl::clear_screen();
}