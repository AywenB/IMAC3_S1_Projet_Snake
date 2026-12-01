#pragma once
#include <vector>
#include "Position.hpp"

//grille[ligne (height)][colonne (width)]
struct Grille {
    int width {};
    int height {};
    std::vector <std::vector<char>> grille {};
    char const MUR = 'm';
    char const VIDE = '.';
    
    void initialize_borders (int choix);
    bool there_is_a_wall(Position const position);
};