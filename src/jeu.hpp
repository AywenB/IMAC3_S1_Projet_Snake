
#pragma once

#include "Snake.hpp"
#include "Grille.hpp"
#include "Enemy.hpp"

struct Jeu {
    Snake snake {};
    Enemy Enemy {};
    Grille plateau {};
    Position nourriture {};
    Direction new_direction {};
    bool running {true};
    char const NOURRITURE = 'o';
        
    void key_touch();

    void draw();
    void play();

    void initialize_game(int choix);
    void spawn_food();
};