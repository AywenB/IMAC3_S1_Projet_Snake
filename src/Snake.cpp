#pragma once
#include <vector>
#include "position.cpp"
#include "direction.cpp"

class Snake {
    std::vector<Position> body = {};
    Direction actual_direction {};

    int score {};

    Snake(Position const position_initiale, int const taille_initiale) {

        //initialisation de la position du serpent
        for (size_t i {}; i < taille_initiale; i++)
        {
            body[i] = {position_initiale.x+i, position_initiale.y};
        }
    }

    public:
    void move_snake () {
        Position chair {};
        Position empreinte {};
        for (size_t i {}; i < body.size(); i++)
        {

            if (i == 0) //si c'est la tête
            {
                empreinte = body[i];
                switch (actual_direction)
                {
                case Direction::HAUT:
                    body[i] = {body[i].x, body[i].y+1};
                    break;
                case Direction::BAS:
                    body[i] = {body[i].x, body[i].y-1};
                    break;
                case Direction::GAUCHE:
                    body[i] = {body[i].x, body[i].y-1};
                    break;
                case Direction::DROITE:
                    body[i] = {body[i].x, body[i].y+1};
                    break;
                
                default:
                    body[i] = {body[i].x, body[i].y};
                    break;
                }
            } else {
                //on echange la position du corps du serpent avec son empreinte laissé derrière lui
                chair = body[i];
                body[i] = empreinte;
                empreinte = chair;
            }
        }
        
    }

    void change_snake_direction (Direction const new_direction) {
        actual_direction = new_direction;
    }

    bool snake_is_biting_its_tail () {
        
        for (size_t i{}; i < body.size(); i++)
        {
            for (size_t j {}; j < body.size(); i++)
            {
                if(body[i].x == body[j].x && body[i].y == body[j].y) {
                    return true;
                }
            }
        }
        return false;
    }

    //TODO faire fonction où il grandi
    void make_snake_grow() {

    }
};