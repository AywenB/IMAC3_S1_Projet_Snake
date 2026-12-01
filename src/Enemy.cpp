#include "Enemy.hpp"
#include <cstdlib>
#include <iostream>
#include <vector>

std::vector<Direction> definition_proba_direction(Position const position, int const width, int const height) {
    int proba_haut {4};
    int proba_bas {4};
    int proba_gauche {4};
    int proba_droite {4};

    if(position.x > width/2) {
        proba_droite = 4;
        proba_gauche = 5;
    } else {
        proba_droite = 5;
        proba_gauche = 4;
    }
    
    if(position.y > height/2) {
        proba_haut = 5;
        proba_bas = 4;
    } else {
        proba_haut = 4;
        proba_bas = 5;
    }

    std::vector<Direction> tableau;

    //remplissage du tableau avec les probabilités

    for (int i {}; i < proba_bas; i++)
    {
        tableau.push_back(Direction::BAS);
    }
    
    for (int i {}; i < proba_haut; i++)
    {
        tableau.push_back(Direction::HAUT);
    }
    
    for (int i {}; i < proba_gauche; i++)
    {
        tableau.push_back(Direction::GAUCHE);
    }
    
    for (int i {}; i < proba_droite; i++)
    {
        tableau.push_back(Direction::DROITE);
    }
    
    
    return tableau;
}

void change_direction(Direction & direction, Position const position, int const width, int const height) {

    std::vector<Direction> tableau_probabilitees_direction = definition_proba_direction(position, width, height);

    int random = rand() %tableau_probabilitees_direction.size();

    //changement de la probabilite de deplcaement
    //en fonction de la position de l'ennemie
    //pour éviter qu'il se bloque contre un mur

    //changement de direction aleatoire
    switch (tableau_probabilitees_direction[random])
    {
    case Direction::HAUT:
        if(position.y-1 > 0) {
            direction = Direction::HAUT;
        } else {
            direction = Direction::BAS;
        }
        break;
    case Direction::GAUCHE:
        if(position.x-1 > 0) {
            direction = Direction::GAUCHE;
        } else {
            direction = Direction::DROITE;
        }
        break;

    case Direction::DROITE:
        if(position.x+1 < width-1) {
            direction = Direction::DROITE;
        } else {
            direction = Direction::GAUCHE;
        }
        break;
    
    default:
        if(position.y+1 < height-1) {
            direction = Direction::BAS;
        } else {
            direction = Direction::HAUT;
        }
        break;
    }
};

void Enemy::move(int const width, int const height) {

    change_direction(direction, position, width, height);

    switch (direction)
    {
    case Direction::DROITE:
        position = {position.x + 1, position.y};
        break;
    case Direction::GAUCHE:
        position = {position.x  - 1, position.y};
        break;
    case Direction::HAUT:
        position = {position.x, position.y - 1};
        break;
    case Direction::BAS:
        position = {position.x, position.y  + 1};
        break;

    default:
        position = {position.x, position.y};
        break;
    }
};

bool Enemy::is_touching_snake(std::vector<Position> const snake_body) {
    for (size_t i {}; i < snake_body.size(); i++)
    {
        if(position.x == snake_body[i].x && position.y == snake_body[i].y) {
            return true;
        }
    }

    return false;
}