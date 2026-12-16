#include "Menu.hpp"

/**
 * Montre les choix pour la grille
 */
void Menu::show_choices() {
    std::cout << "Veuillez choisir une taille de grille:\n";
    std::cout << "1. Petit (15x15)\n";
    std::cout << "2. Moyen (20x20)\n";
    std::cout << "3. Grand (30x20)\n";
}

/**
 * Affiche le menu
 */
void Menu::show_menu() {
    std::cout << "Bienvenue dans le jeu du Snake !\n";
    show_choices();
    std::cin >> choice;
    while (std::cin.fail() || choice < 1 || choice > 3)
    {
        std::cout << "Erreur : veuillez rentrer un nombre entre 1 et 3 pour sélectionner une taille de grille." << std::endl;
        std::cin.clear();
        std::cin.ignore(999999, '\n');
        show_choices();
        std::cin >> choice;
    };
}