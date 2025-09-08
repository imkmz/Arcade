/*
** EPITECH PROJECT, 2025
** arcade
** File description:
** main
*/

#include <iostream>
#include "ArcadeCore.hpp"

int main(int argc, char **argv)
{
    if (argc != 2) {
        std::cerr << "Usage: " << argv[0] << " <graphic_library.so>" << std::endl;
        return 84;
    }
    try {
        ArcadeCore arcade(argv[1]);
        arcade.run();
    } catch (const std::exception &e) {
        std::cerr << "Error: " << e.what() << std::endl;
        return 84;
    }

    return 0;
}