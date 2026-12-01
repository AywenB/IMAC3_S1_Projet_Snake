#pragma once
#include <vector>
#include "Position.hpp"
#include "Direction.hpp"

struct Snake {
    std::vector<Position> body {{5,5}, {5,6}};
    Direction direction {Direction::HAUT};
    int score {};
    char const TETE_SERPENT = 'X';
    char const CORPS_SERPENT = 'x';

    void move ();
    void change_direction (Direction const new_direction);
    bool is_biting_its_tail ();
    void grow();
};