#pragma once
#include <vector>
#include "Position.hpp"
#include "Direction.hpp"
#include <iostream>

struct Snake {
    std::vector<Position> body {{5,5}, {5,6}};
    Direction direction {Direction::UP};
    int score {};
    char const HEAD = 'X';
    char const BODY = 'x';

    void move ();
    void change_direction (Direction const new_direction);
    bool is_biting_its_tail ();
    void grow();
};