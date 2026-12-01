#include "Snake.hpp"
#include <iostream>

//TODO optimiser
void Snake::move () {
    Position chair{};
    Position empreinte{};
    for (size_t i{}; i < body.size(); i++)
    {

        if (i == 0) // si c'est la tête
        {
            empreinte = body[i];
            switch (direction)
            {
            case Direction::DROITE:
                body[i] = {body[i].x + 1, body[i].y};
                break;
            case Direction::GAUCHE:
                body[i] = {body[i].x  - 1, body[i].y};
                break;
            case Direction::HAUT:
                body[i] = {body[i].x, body[i].y - 1};
                break;
            case Direction::BAS:
                body[i] = {body[i].x, body[i].y  + 1};
                break;

            default:
                body[i] = {body[i].x, body[i].y};
                break;
            }
        }
        else
        {
            // on echange la position du corps du serpent avec son empreinte laissé derrière lui
            chair = body[i];
            body[i] = empreinte;
            empreinte = chair;
        }
    }
};

void Snake::change_direction (Direction const new_direction) {
    switch (new_direction)
    {
    case Direction::HAUT:
        if(direction != Direction::BAS) {
            direction = new_direction;
        }
        break;

    case Direction::BAS:
        if(direction != Direction::HAUT) {
            direction = new_direction;
        }
        break;

    case Direction::GAUCHE:
        if(direction != Direction::DROITE) {
            direction = new_direction;
        }
        break;

    case Direction::DROITE:
        if(direction != Direction::GAUCHE) {
            direction = new_direction;
        }
        break;
    
    default:
        break;
    }
};

bool Snake::is_biting_its_tail () {
    for (size_t i{}; i < body.size(); i++)
    {
        for (size_t j{i+1}; j < body.size(); j++)
        {
            if (body[i].x == body[j].x && body[i].y == body[j].y)
            {
                return true;
            }
        }
    }
    return false;
};

void Snake::grow() {
    body.push_back({body[body.size()-1].x,body[body.size()-1].y});
    score+=10;
};