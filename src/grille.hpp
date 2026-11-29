#pragma once
#include <vector>
#include "position.hpp"

struct Grille {
    int width {};
    int height {};
    std::vector <std::vector<char>> grille {};
    char const MUR = 'm';
    char const VIDE = '.';
    
    void initialize_borders ();
    bool there_is_a_wall(Position const position);
};