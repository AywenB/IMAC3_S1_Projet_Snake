# IMAC3_S1_Projet_Snake
## Indications pour l'éxecution du programme

Le programme a été testé sur Windows 11 et ne comporte pas de librairies. Il peut être lancé directement sans rien installer de plus.

## Organisation du code

J'ai réalisé différents fichiers pour représenter les différents éléments :
- Pour les objets :
  - Le serpent
  - La grille
  - Le menu
  - Le jeu
  - (L'ennemi)
- Pour la gestion des déplacements :
  - Struct de position
  - Énumération des directions

### Main

le main.cpp réalise l'instanciation du menu et du jeu. Il fait également la passerelle entre le menu et le jeu afin de transmettre le choix réalisé pour initialiser le jeu.

### Menu

```cpp
struct Menu {
    int choice {};
    void show_menu();
    void show_choices();
};
```

Menu.cpp se charge du menu et de la gestion des erreurs de saisie.

### Game

```cpp
struct Game {
    //initialisation des objets
    Snake snake {};
    Enemy Enemy {};
    Grid plateau {};
    Position nourriture {};

    //stockage de variables pour la boucle de jeu 
    Direction new_direction {};
    bool running {true};
    char const NOURRITURE = 'o';

    //fonctions intermédiaires
    void initialize_game(int choice);
    void spawn_food();
    void key_touch();
    void draw();
    //Boucle principale de jeu
    void play();

};
```

Le fichier Game.cpp vient gérer la boucle de jeu, l'affichage et la gestion des touches. C'est elle aussi qui instancie les objets qui concernent le jeu (le serpent, la grille...). Le programme vient également se charger de la nourriture et de son placement.

### Grid

```cpp
struct Grid {
    int width {};
    int height {};
    std::vector <std::vector<char>> grid {};

    //instanciation de caractères pour la grille
    char const WALL = 'm';
    char const VOID = '.';

    void initialize_borders (int choice);
    bool there_is_a_wall(Position const position);
};
```

La grille elle se charge uniquement des murs. Le terrain (et donc le tableau prédéfini) est choisi en fonction du choix de l'utilisateur. Une fonction permet de déterminer si un point de la grille est un mur.

### Snake

```cpp
struct Snake {
    std::vector<Position> body {{5,5}, {5,6}};
    Direction direction {Direction::UP};
    int score {};

    //mise en place de caractères spécifiques
    char const HEAD = 'X';
    char const BODY = 'x';

    void move ();
    void change_direction (Direction const new_direction);
    bool is_biting_its_tail ();
    void grow();
};
```

Le fichier avec le serpent comporte que les données concernant le serpent plus le score du joueur. Une vérification est en place pour éviter que le serpent fasse demi tour. Lorsque le serpent grandit, la nouvelle partie se situe au même endroit que la fin de sa queue, et lorsque le serpent bouge, la nouvelle partie apparaît.

## Amélioration réalisée

J'ai décidé de créer un ennemi comme dans Pacman. Il se déplace de manière aléatoire dans la grille.

Pour éviter qu'il se colle au mur, j'ai mis en place un système de chance pour le choix de la direction. Les chances changent en fonction d'où se situe l'ennemi sur la map.

## Bilan général

J'ai eu certaines difficultés pour bouger le serpent dans la grille. En effet, comme la grille fonctionne comme ceci : grid[ligne][colonne] j'ai eu certains soucis d'affichage. Mais en échangeant les valeurs x et y dans la grille, ça a été réglé facilement.

J'avais également rencontré un souci par rapport au contrôle des touches : on ne pouvait pas mettre deux "case" pour un même résultat, et les touches des flèches ne fonctionnaient pas forcément. J'ai donc décidé de ne mettre qu'une touche pour chaque direction en utilisant les touches ZQSD.