#include "Game.hpp"
#include "Menu.hpp"
#include <terminal_ctrl.hpp>
#include <thread>
#include <chrono>
#include <iostream>

int main() {
    // Active le mode "raw" du terminal sous Linux et MacOS pour lire les touches sans appuyer sur Entrée. Sous Windows, ne fait rien car _getch() lit déjà les touches directement
    // Ce mode raw est automatiquement désactivé à la fin du programme
    terminal_ctrl::RawModeGuard raw_mode {};
    terminal_ctrl::save_default_attributes();

    // Cache le curseur pour éviter les clignotements pendant le redessin.
    terminal_ctrl::set_cursor_visibility(false);

    std::srand(std::time(nullptr));

    //creation des objets
    Game game {};
    Menu menu {};

    //affichage du menu
    menu.show_menu();

    //mise en place du jeu
    game.initialize_game(menu.choice);

    game.play();

    std::cout << "Vous avez fini avec " << game.snake.score << " points !\n";
    std::this_thread::sleep_for(std::chrono::milliseconds(4000));
    terminal_ctrl::restore_default_attributes();
    // Restaure le curseur et efface l'écran avant de quitter
    terminal_ctrl::set_cursor_visibility(true);
    terminal_ctrl::clear_screen();

    return 0;
}