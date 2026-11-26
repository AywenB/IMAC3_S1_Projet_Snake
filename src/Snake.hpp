#pragma once
#include <vector>
#include "position.hpp"
#include "direction.hpp"

class Snake {
    std::vector<Position> body = {};
    Direction actual_direction {};
    int score {};

    public:
    Snake(Position const position_initiale, int const taille_initiale);
    void move_snake ();
    void change_snake_direction (Direction const new_direction);
    bool is_biting_its_tail ();
    void make_snake_grow();
};