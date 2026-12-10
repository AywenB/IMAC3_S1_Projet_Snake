#pragma once
#include <vector>
#include <iostream>
#include "Position.hpp"

//grille[ligne (height)][colonne (width)]
struct Grid {
    int width {};
    int height {};
    std::vector <std::vector<char>> grid {};
    char const WALL = 'm';
    char const VOID = '.';
    
    void initialize_borders (int choice);
    bool there_is_a_wall(Position const position);
};