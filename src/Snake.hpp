#pragma once
#include <vector>
#include "position.hpp"
#include "direction.hpp"

struct Snake {
    std::vector<Position> body {{5,5}, {5,6}};
    Direction direction {Direction::HAUT};
    int score {};

    void move ();
    void change_snake_direction (Direction const new_direction);
    bool is_biting_its_tail ();
    void make_snake_grow();
};