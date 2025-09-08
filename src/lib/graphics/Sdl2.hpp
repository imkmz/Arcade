/*
** EPITECH PROJECT, 2025
** arcade
** File description:
** Sdl2
*/

#ifndef SDL2_HPP_
    #define SDL2_HPP_
    #pragma once
    #include "IGraphicLib.hpp"
    #include <iostream>
    #include <map>
    #include <SDL2/SDL.h>
    #include <SDL2/SDL_ttf.h>

class Sdl2 : public IGraphicLib {
    public:
        Sdl2();
        ~Sdl2();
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
        SDL_Window *window;
        SDL_Renderer *render;
        Uint32 fps = 16;
};

#endif /* !SDL2_HPP_ */
