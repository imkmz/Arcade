/*
** EPITECH PROJECT, 2025
** arcade
** File description:
** SFML
*/

#ifndef SFML_HPP_
    #define SFML_HPP_
    #pragma once
    #include "IGraphicLib.hpp"
    #include <SFML/Graphics.hpp>
    #include <iostream>
    #include <map>

class SFML : public IGraphicLib {
    public:
        SFML();
        ~SFML();
        void init() override;
        void stop() override;
        void clear() override;
        void display() override;
        std::string getName() const override;
        void drawPixel(const Pixel &pixel) override;
        void drawText(const std::string &text, int x, int y, int r = 255, int g = 255, int b = 255) override;
        std::pair<int, int> getWindowSize() const override;
        Event getEvent() override;

    protected:
    private:
        sf::RenderWindow window;
        sf::Clock clock;
};

#endif /* !SFML_HPP_ */
