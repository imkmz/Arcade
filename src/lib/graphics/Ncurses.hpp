/*
** EPITECH PROJECT, 2025
** arcade
** File description:
** Ncurses
*/

#ifndef NCURSES_HPP_
#define NCURSES_HPP_
#pragma once
#include "IGraphicLib.hpp"
#include <ncurses.h>
#include <map>

class Ncurses : public IGraphicLib {
    public:
        Ncurses();
        ~Ncurses();
        void init() override;
        void stop() override;
        void clear() override;
        void display() override;
        std::string getName() const override;
        void drawPixel(const Pixel &pixel) override;
        void drawText(const std::string &text, int x, int y, int r = 255, int g = 255, int b = 255) override;
        std::pair<int, int> getWindowSize() const override;
        Event getEvent() override;
    private:
        std::map<int, int> colorPairs;
        int nextColorPair;
        int getColorPair(int r, int g, int b);
};

#endif /* !NCURSES_HPP_ */
