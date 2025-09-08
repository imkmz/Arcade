/*
** EPITECH PROJECT, 2025
** arcade
** File description:
** IGraphicLib
*/

#ifndef IGRAPHICLIB_HPP_
#define IGRAPHICLIB_HPP_
#include "IGame.hpp"
#include <string>

enum class Event {
    NONE,
    UP,
    DOWN,
    LEFT,
    RIGHT,
    ACTION,
    QUIT,
    NEXT_GAME,
    PREV_GAME,
    NEXT_LIB,
    PREV_LIB,
    RESTART,
    MENU
};

class Pixel {
    public:
        int x;
        int y;
        int r;
        int g;
        int b;
        char symbol;
        Pixel(int x = 0, int y = 0, int r = 255, int g = 255, int b = 255, char symbol = ' ')
            : x(x), y(y), r(r), g(g), b(b), symbol(symbol) {}
};

class IGraphicLib {
    public:
        virtual ~IGraphicLib() = default;
        virtual void init() = 0;
        virtual void stop() = 0;
        virtual void clear() = 0;
        virtual void display() = 0;
        virtual Event getEvent() = 0;
        virtual std::string getName() const = 0;
        virtual void drawPixel(const Pixel &pixel) = 0;
        virtual std::pair<int, int> getWindowSize() const = 0;
        virtual void drawText(const std::string &text, int x, int y, int r = 255, int g = 255, int b = 255) = 0;
};

#endif /* !IGRAPHICLIB_HPP_ */
