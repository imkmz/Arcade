/*
** EPITECH PROJECT, 2025
** arcade
** File description:
** Sdl2
*/

#include "Sdl2.hpp"

Sdl2::Sdl2() : window(SDL_CreateWindow("arcade_SDL2", SDL_WINDOWPOS_UNDEFINED, SDL_WINDOWPOS_UNDEFINED, 800, 800, SDL_WINDOW_ALLOW_HIGHDPI))
{
}

Sdl2::~Sdl2()
{
    stop();
}

void Sdl2::init()
{
    SDL_Init(SDL_INIT_VIDEO);
    TTF_Init();
    render = SDL_CreateRenderer(window, -1, SDL_RENDERER_ACCELERATED);
    fps = 1000 / 60;
}

void Sdl2::stop()
{
    SDL_DestroyWindow(window);
    SDL_Quit();
}

void Sdl2::clear()
{
    SDL_SetRenderDrawColor(render, 0, 0, 0, 255);
    SDL_RenderClear(render);
}

void Sdl2::display()
{
    SDL_RenderPresent(render);
}

std::string Sdl2::getName() const
{
    return "SDL2";
}

void Sdl2::drawPixel(const Pixel &pixel)
{
    SDL_Rect rect;

    rect.x = pixel.x * 10;
    rect.y = pixel.y * 10;
    rect.w = 10;
    rect.h = 10;
    SDL_SetRenderDrawColor(render, pixel.r, pixel.g, pixel.b, 255);
    SDL_RenderFillRect(render, &rect);

}

void Sdl2::drawText(const std::string &text, int x, int y, int r, int g, int b)
{
    static TTF_Font* font = nullptr;

    if (!font) {
        font = TTF_OpenFont("font.ttf", 24);
        if (!font) {
            std::cerr << "Failed to load font" << std::endl;
            return;
        }
    }
    SDL_Color color = { Uint8(r), Uint8(g), Uint8(b), 255 };
    SDL_Surface* surface = TTF_RenderText_Blended(font, text.c_str(), color);
    if (!surface) {
        std::cerr << "Failed to render text surface" << std::endl;
        return;
    }
    SDL_Texture* texture = SDL_CreateTextureFromSurface(render, surface);
    if (!texture) {
        std::cerr << "Failed to create text texture" << std::endl;
        SDL_FreeSurface(surface);
        return;
    }
    SDL_Rect dstRect = {x * 10, y * 20, surface->w, surface->h};
    SDL_RenderCopy(render, texture, nullptr, &dstRect);
    SDL_FreeSurface(surface);
    SDL_DestroyTexture(texture);
}

std::pair<int, int> Sdl2::getWindowSize() const
{
    int width = 0;
    int height = 0;

    SDL_GetWindowSize(window, &width, &height);
    return {width / 10, height / 19};
}

Event Sdl2::getEvent()
{
    SDL_Event windowEvent;

    while (SDL_PollEvent(&windowEvent)) {
        if (windowEvent.type == SDL_QUIT)
            return Event::QUIT;
        if (windowEvent.type == SDL_KEYDOWN) {
            switch (windowEvent.key.keysym.sym) {
                case SDLK_ESCAPE: return Event::QUIT;
                case SDLK_UP: return Event::UP;
                case SDLK_DOWN: return Event::DOWN;
                case SDLK_LEFT: return Event::LEFT;
                case SDLK_RIGHT: return Event::RIGHT;
                case SDLK_SPACE: return Event::ACTION;
                case SDLK_n: return Event::NEXT_GAME;
                case SDLK_p: return Event::PREV_GAME;
                case SDLK_l: return Event::NEXT_LIB;
                case SDLK_k: return Event::PREV_LIB;
                case SDLK_r: return Event::RESTART;
                case SDLK_m: return Event::MENU;
                default: return Event::NONE;
            }
        }
    }
    return Event::NONE;
}

extern "C" IGraphicLib *createGraphicLib()
{
    return new Sdl2();
}
