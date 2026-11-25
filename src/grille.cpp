#pragma once
#include <vector>
#include "position.cpp"

class Grille {
    int width {};
    int height {};
    std::vector <std::vector<char>> grille {};
    char const MUR = 'm';
    char const VIDE = '.';
    
    Grille(int width, int height) {
        this->width = width;
        this->height = height;
        //initialisation de la grille avec les murs.
        initialize_borders();
    }

    void initialize_borders () {
        for (size_t i {}; i < width; i++)
        {
            for (size_t j {}; j < height; j++)
            {
                if(i == 0 || j == 0 || i == width-1 || j == height-1) {
                    grille[i][j] = MUR;
                } else {
                   grille[i][j] = VIDE;
                }
            }
            
        }
        
    }

    public:
    bool there_is_a_wall(Position const position) {
        if(grille[position.x][position.y] == MUR) {
            return true;
        }
        else {
            return false;
        }
    }

    void draw () {
        
    }
};