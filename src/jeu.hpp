
#pragma once

#include "Snake.hpp"
#include "grille.hpp"

struct Jeu {
    Snake snake {};
    Grille plateau {};
    bool running {true};
        
    void key_touch();

    void draw();
    //boucle de jeu
    void play();

    void initialize_game(int width, int height);
};