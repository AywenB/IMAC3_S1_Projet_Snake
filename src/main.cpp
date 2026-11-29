#include "jeu.hpp"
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
while(true) {

        //creation des objets
    Jeu jeu {};

    jeu.initialize_game(10,10);

    //TODO faire l'ecran de choix de la taille du jeu

    jeu.play();

}

    terminal_ctrl::restore_default_attributes();
    // Restaure le curseur et efface l'écran avant de quitter
    terminal_ctrl::set_cursor_visibility(true);
    terminal_ctrl::clear_screen();

    return 0;
}