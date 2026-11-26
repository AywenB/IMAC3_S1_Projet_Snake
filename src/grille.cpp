#include <iostream>
#include "grille.hpp"

Grille::Grille(int width, int height)
{
    this->width = width;
    this->height = height;
    // initialisation de la grille avec les murs.
    initialize_borders();
}

void Grille::initialize_borders()
{
    for (size_t i{}; i < width; i++)
    {
        for (size_t j{}; j < height; j++)
        {
            if (i == 0 || j == 0 || i == width - 1 || j == height - 1)
            {
                grille[i][j] = MUR;
            }
            else
            {
                grille[i][j] = VIDE;
            }
        }
    }
}

bool Grille::there_is_a_wall(Position const position)
{
    if (grille[position.x][position.y] == MUR)
    {
        return true;
    }
    else
    {
        return false;
    }
}

void Grille::draw()
{
    for (size_t i{}; i < width; i++)
    {
        for (size_t j{}; j < height; j++)
        {
            std::cout << grille[i][j];
        }
        std::cout << std::endl;
    }
}