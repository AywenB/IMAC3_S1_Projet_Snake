#pragma once
#include <vector>
#include "position.hpp"

class Grille {
    int width {};
    int height {};
    std::vector <std::vector<char>> grille {};
    char const MUR = 'm';
    char const VIDE = '.';
    
    void initialize_borders ();
    public:
    Grille(int width, int height);
    bool there_is_a_wall(Position const position);
    void draw ();
};