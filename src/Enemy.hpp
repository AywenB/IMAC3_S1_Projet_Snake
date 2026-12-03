#pragma once
#include "Position.hpp"
#include "Direction.hpp"
#include <vector>
#include <cstdlib>
#include <iostream>

struct Enemy {
    Position position {7,7};
    Direction direction {};
    char const CORPS = 'A';

    void move(int const width, int const height);
    bool is_touching_snake(std::vector<Position> const snake_body);
};