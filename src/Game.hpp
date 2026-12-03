
#pragma once

#include "Snake.hpp"
#include "Grid.hpp"
#include "Enemy.hpp"

#include <terminal_ctrl.hpp>
#include <thread>
#include <chrono>
#include <iostream>

struct Game {
    Snake snake {};
    Enemy Enemy {};
    Grid plateau {};
    Position nourriture {};
    Direction new_direction {};
    bool running {true};
    char const NOURRITURE = 'o';
        
    void key_touch();

    void draw();
    void play();

    void initialize_game(int choice);
    void spawn_food();
};