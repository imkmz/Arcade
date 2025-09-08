/*
** EPITECH PROJECT, 2025
** arcade
** File description:
** Ncurses
*/

#include "Ncurses.hpp"
#include <iostream>

Ncurses::Ncurses() : nextColorPair(1) {}

Ncurses::~Ncurses()
{
    stop();
}

static short ncursesColor(int rgb)
{
    int value = rgb * 1000 / 255;
    return value < 0 ? 0 : (value > 1000 ? 1000 : value);
}

void Ncurses::init()
{
    initscr();
    start_color();
    cbreak();
    noecho();
    keypad(stdscr, TRUE);
    nodelay(stdscr, TRUE);
    curs_set(0);
    init_pair(1, COLOR_WHITE, COLOR_BLACK);
}

void Ncurses::stop()
{
    endwin();
}

void Ncurses::clear()
{
    ::clear();
}

void Ncurses::display()
{
    refresh();
}

std::string Ncurses::getName() const
{
    return "NCurses";
}

int Ncurses::getColorPair(int r, int g, int b)
{
    int colorHash = (r << 16) | (g << 8) | b;

    if (colorPairs.find(colorHash) != colorPairs.end())
        return colorPairs[colorHash];
    int colorIndex = 8 + nextColorPair;
    init_color(colorIndex, ncursesColor(r), ncursesColor(g), ncursesColor(b));
    init_pair(nextColorPair, colorIndex, COLOR_BLACK);
    colorPairs[colorHash] = nextColorPair;
    return nextColorPair++;
}

void Ncurses::drawPixel(const Pixel &pixel)
{
    if (pixel.x < 0 || pixel.y < 0)
        return;
    int colorPair = getColorPair(pixel.r, pixel.g, pixel.b);
    attron(COLOR_PAIR(colorPair));
    mvaddch(pixel.y, pixel.x, pixel.symbol);
    attroff(COLOR_PAIR(colorPair));
}

void Ncurses::drawText(const std::string &text, int x, int y, int r, int g, int b)
{
    if (x < 0 || y < 0)
        return;
    int colorPair = getColorPair(r, g, b);
    attron(COLOR_PAIR(colorPair));
    mvprintw(y, x, "%s", text.c_str());
    attroff(COLOR_PAIR(colorPair));
}

std::pair<int, int> Ncurses::getWindowSize() const
{
    int maxY;
    int maxX;

    getmaxyx(stdscr, maxY, maxX);
    return std::make_pair(maxX, maxY);
}

Event Ncurses::getEvent()
{
    int ch = getch();

    switch (ch) {
        case ERR:
            return Event::NONE;
        case 27: // ESC
            return Event::QUIT;
        case KEY_UP:
            return Event::UP;
        case KEY_DOWN:
            return Event::DOWN;
        case KEY_LEFT:
            return Event::LEFT;
        case KEY_RIGHT:
            return Event::RIGHT;
        case ' ':
            return Event::ACTION;
        case 'n':
        case 'N':
            return Event::NEXT_GAME;
        case 'p':
        case 'P':
            return Event::PREV_GAME;
        case 'l':
        case 'L':
            return Event::NEXT_LIB;
        case 'k':
        case 'K':
            return Event::PREV_LIB;
        case 'r':
        case 'R':
            return Event::RESTART;
        case 'm':
        case 'M':
            return Event::MENU;
        default:
            return Event::NONE;
    }
}

extern "C" IGraphicLib *createGraphicLib()
{
    return new Ncurses();
}