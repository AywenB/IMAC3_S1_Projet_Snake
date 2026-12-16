#include "Enemy.hpp"


/**
 * En fonction de la position de l'ennemie, la fonction modifie les chances de choisir une direction
 * int const hauteur terrain
 * int const largeur terrain
 * Position const position de l'ennemie
 * return un tableau contenant la probabilité que chaque direction se réalise
 */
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
        tableau.push_back(Direction::DOWN);
    }
    
    for (int i {}; i < proba_haut; i++)
    {
        tableau.push_back(Direction::UP);
    }
    
    for (int i {}; i < proba_gauche; i++)
    {
        tableau.push_back(Direction::LEFT);
    }
    
    for (int i {}; i < proba_droite; i++)
    {
        tableau.push_back(Direction::RIGHT);
    }
    
    
    return tableau;
}

/**
 * Change la direction de l'ennemie
 * Direction & direction actuelle de l'ennemie
 * Position const position actuelle de l'ennemie
 * int const largeur terrain
 * int const hauteur terrain
 */
void change_direction(Direction & direction, Position const position, int const width, int const height) {

    std::vector<Direction> tableau_probabilitees_direction = definition_proba_direction(position, width, height);

    int random = rand() %tableau_probabilitees_direction.size();

    //changement de la probabilite de deplacement
    //en fonction de la position de l'ennemie
    //pour éviter qu'il se bloque contre un mur

    //changement de direction aleatoire
    switch (tableau_probabilitees_direction[random])
    {
    case Direction::UP:
        if(position.y-1 > 0) {
            direction = Direction::UP;
        } else {
            direction = Direction::DOWN;
        }
        break;
    case Direction::LEFT:
        if(position.x-1 > 0) {
            direction = Direction::LEFT;
        } else {
            direction = Direction::RIGHT;
        }
        break;

    case Direction::RIGHT:
        if(position.x+1 < width-1) {
            direction = Direction::RIGHT;
        } else {
            direction = Direction::LEFT;
        }
        break;
    
    default:
        if(position.y+1 < height-1) {
            direction = Direction::DOWN;
        } else {
            direction = Direction::UP;
        }
        break;
    }
};

/**
 * Bouge l'ennemie dans la grille
 * int const largeur terrain
 * int const hauteur terrain
 */
void Enemy::move(int const width, int const height) {

    change_direction(direction, position, width, height);

    switch (direction)
    {
    case Direction::RIGHT:
        position = {position.x + 1, position.y};
        break;
    case Direction::LEFT:
        position = {position.x  - 1, position.y};
        break;
    case Direction::UP:
        position = {position.x, position.y - 1};
        break;
    case Direction::DOWN:
        position = {position.x, position.y  + 1};
        break;

    default:
        position = {position.x, position.y};
        break;
    }
};

/**
 * Regarde si le serpent touche l'ennemie
 * std::vector<Position> const snake_body
 * return true ou false
 */
bool Enemy::is_touching_snake(std::vector<Position> const snake_body) {
    for (size_t i {}; i < snake_body.size(); i++)
    {
        if(position.x == snake_body[i].x && position.y == snake_body[i].y) {
            return true;
        }
    }

    return false;
}