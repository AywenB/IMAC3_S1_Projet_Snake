#include "Snake.hpp"

/**
 * Bouge la position de chaque partie du corps du serpent
 */
void Snake::move () {
    Position chair{};
    Position footprint{};
    for (size_t i{}; i < body.size(); i++)
    {

        if (i == 0) // si c'est la tête
        {
            footprint = body[i];
            switch (direction)
            {
            case Direction::RIGHT:
                body[i] = {body[i].x + 1, body[i].y};
                break;
            case Direction::LEFT:
                body[i] = {body[i].x  - 1, body[i].y};
                break;
            case Direction::UP:
                body[i] = {body[i].x, body[i].y - 1};
                break;
            case Direction::DOWN:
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
            body[i] = footprint;
            footprint = chair;
        }
    }
};

/**
 * Change la direction du serpent
 * Direction const nouvelle direction
 */
void Snake::change_direction (Direction const new_direction) {
    switch (new_direction)
    {
    case Direction::UP:
        if(direction != Direction::DOWN) {
            direction = new_direction;
        }
        break;

    case Direction::DOWN:
        if(direction != Direction::UP) {
            direction = new_direction;
        }
        break;

    case Direction::LEFT:
        if(direction != Direction::RIGHT) {
            direction = new_direction;
        }
        break;

    case Direction::RIGHT:
        if(direction != Direction::LEFT) {
            direction = new_direction;
        }
        break;
    
    default:
        break;
    }
};

/**
 * Regarde si le serpent se mord la queue
 */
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

/**
 * fais grandir le serpent
 */
void Snake::grow() {
    body.push_back({body[body.size()-1].x,body[body.size()-1].y});
    score+=10;
};