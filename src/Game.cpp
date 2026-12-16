#include "Game.hpp"

/**
 * Initialise le plateau de jeu
 * int choice
 */
void Game::initialize_game(int choice) {
    switch (choice)
    {
    case 1:
        plateau.height = 15;
        plateau.width = 15;
        break;
    case 2:
        plateau.height = 20;
        plateau.width = 20;
        break;

    case 3:
        plateau.height = 20;
        plateau.width = 30;
        break;
    
    default:
        break;
    }
    plateau.initialize_borders(choice);
}

/**
 * Si une des touches zqsd est touchées, la direction est changée.
 */
void Game::key_touch()
{
    // Vide toutes les touches en attente sans bloquer la boucle de Game
    while (std::optional<terminal_ctrl::KeyCode> const key{terminal_ctrl::get_key_non_blocking()})
    {

        switch (*key)
        {
        case terminal_ctrl::KeyCode::KEY_ESCAPE:
            running = false;
            break;

        case terminal_ctrl::KeyCode::KEY_z:
            new_direction = Direction::UP;
            break;

        case terminal_ctrl::KeyCode::KEY_s:
            new_direction = Direction::DOWN;
            break;
        case terminal_ctrl::KeyCode::KEY_q:
            new_direction = Direction::LEFT;
            break;

        case terminal_ctrl::KeyCode::KEY_d:
            new_direction = Direction::RIGHT;
            break;

        default:
            break;
        }
    }
};

/**
 * Dessin du jeu dans le terminal
 */
void Game::draw()
{
    for (size_t ligne{}; ligne < plateau.height; ligne++)
    {
        for (size_t colonne{}; colonne < plateau.width; colonne++)
        {

            bool there_is_the_snake_body {false};

            for (size_t k{1}; k < snake.body.size(); k++)
            {
                if (snake.body[k].x == colonne && snake.body[k].y == ligne)
                {
                    there_is_the_snake_body = true;
                    break;
                }
            }

            if(snake.body[0].x == colonne && snake.body[0].y == ligne) {
                std::cout << snake.HEAD;
            }
            else if(there_is_the_snake_body) {
                std::cout << snake.BODY;
            } else if (enemy.position.x == colonne && enemy.position.y == ligne) {
                std::cout << enemy.CORPS;
            } else {
                std::cout << plateau.grid[ligne][colonne];
            }
        }
        std::cout << std::endl;
    }
};

/**
 * Boucle de jeu
 */
void Game::play()
{
    spawn_food();
    while (running)
    {
        // Efface l'écran et replace le curseur en haut à gauche
        terminal_ctrl::clear_screen();
        terminal_ctrl::set_cursor_position(1, 1);

        std::cout << "Appuyez sur Echap pour quitter\n";
        std::cout << "Déplacez-vous avec les touches ZQSD\n";

        key_touch();
        snake.change_direction(new_direction);
        snake.move();
        enemy.move(plateau.width, plateau.height);
        // verification des collisions
        if (snake.is_biting_its_tail())
        {
            std::cout << "Le serpent s'est mordu la queue !\n";
            running = false;
        }
        if (plateau.there_is_a_wall(snake.body[0]))
        {
            std::cout << "Le serpent a percuté un mur !\n";
            
            running = false;
        }
        if (enemy.is_touching_snake(snake.body))
        {
            std::cout << "L'ennemie a touché le serpent !\n";
            
            running = false;
        }

        //verification de la nourriture
        if(snake.body[0].x == nourriture.x && snake.body[0].y == nourriture.y) {
            snake.grow();
            spawn_food();
        }
        // affichage de tout
        draw();

        // Simule une frame avec une pause: ajustez la durée pour changer la vitesse du Game
        std::this_thread::sleep_for(std::chrono::milliseconds(350));
    }
};

/**
 * Définis la position de la nourriture dans la grille
 */
void Game::spawn_food() {
    bool on_peut_placer_la_nourriture {};
    Position position_aleatoire {};
    do {
        on_peut_placer_la_nourriture = true;
        //generation d'une position aleatoire
        position_aleatoire = {rand()%(plateau.width-1),rand()%(plateau.height-1)};

        //verification de si la nourriture est dans un mur
        if(plateau.there_is_a_wall(position_aleatoire)) {
            on_peut_placer_la_nourriture = false;
        }

        //verification de si la nourriture est dans le serpent
        if(on_peut_placer_la_nourriture) {
            for (size_t i = 0; i < snake.body.size(); i++)
            {
                if(snake.body[i].x == position_aleatoire.x && snake.body[i].y == position_aleatoire.y) {
                    on_peut_placer_la_nourriture = false;
                    break;
                }
            }
        }        
    } while(!on_peut_placer_la_nourriture);

    //on place la nourriture dans la grille
    if(nourriture.x != 0 && nourriture.y != 0) {
        plateau.grid[nourriture.y][nourriture.x] = '.';
    }
    plateau.grid[position_aleatoire.y][position_aleatoire.x] = NOURRITURE;
    nourriture = position_aleatoire;
}