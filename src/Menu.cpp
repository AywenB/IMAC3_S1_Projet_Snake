#include <iostream>
#include "Menu.hpp"

void Menu::afficherChoix() {
    std::cout << "Veuillez choisir une taille de grille:\n";
    std::cout << "1. Petit (15x15)\n";
    std::cout << "2. Moyen (20x20)\n";
    std::cout << "3. Grand (30x20)\n";
}

void Menu::afficherMenu() {
    std::cout << "Bienvenue dans le jeu du Snake !\n";
    afficherChoix();
    std::cin >> choix;
    while (std::cin.fail() || choix < 1 || choix > 3)
    {
        std::cout << "Erreur : veuillez rentrer un nombre entre 1 et 3 pour sélectionner une taille de grille." << std::endl;
        std::cin.clear();
        std::cin.ignore(999999, '\n');
        afficherChoix();
        std::cin >> choix;
    };
}