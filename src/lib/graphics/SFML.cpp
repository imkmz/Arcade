/*
** EPITECH PROJECT, 10210
** arcade
** File description:
** SFML
*/

#include "SFML.hpp"

SFML::SFML() : window(sf::VideoMode(800, 800), "arcade_SFML")
{
}

SFML::~SFML()
{
    stop();
}

void SFML::init()
{
    window.setFramerateLimit(60);
}

void SFML::stop()
{
    window.close();
}

void SFML::clear()
{
    window.clear(sf::Color::Black);
}

void SFML::display()
{
    window.display();
}

std::string SFML::getName() const
{
    return "SFML";
}

void SFML::drawPixel(const Pixel &pixel)
{
    sf::RectangleShape rect(sf::Vector2f(10, 10));
    rect.setPosition(pixel.x * 10, pixel.y * 10);
    rect.setFillColor(sf::Color(pixel.r, pixel.g, pixel.b));
    window.draw(rect);
}

void SFML::drawText(const std::string &text, int x, int y, int r, int g, int b)
{
    static sf::Font font;

    if (!font.loadFromFile("font.ttf")) {
        std::cerr << "Failed to load font!" << std::endl;
        return;
    }
    sf::Text sfText;
    sfText.setFont(font);
    sfText.setString(text);
    sfText.setCharacterSize(20);
    sfText.setFillColor(sf::Color(r, g, b));
    sfText.setPosition(x * 10, y * 20);
    window.draw(sfText);
}

std::pair<int, int> SFML::getWindowSize() const
{
    return {window.getSize().x / 10, window.getSize().y / 19};
}

Event SFML::getEvent()
{
    sf::Event event;
    while (window.pollEvent(event)) {
        if (event.type == sf::Event::Closed)
            return Event::QUIT;
        if (event.type == sf::Event::KeyPressed) {
            switch (event.key.code) {
                case sf::Keyboard::Escape: return Event::QUIT;
                case sf::Keyboard::Up: return Event::UP;
                case sf::Keyboard::Down: return Event::DOWN;
                case sf::Keyboard::Left: return Event::LEFT;
                case sf::Keyboard::Right: return Event::RIGHT;
                case sf::Keyboard::Space: return Event::ACTION;
                case sf::Keyboard::N: return Event::NEXT_GAME;
                case sf::Keyboard::P: return Event::PREV_GAME;
                case sf::Keyboard::L: return Event::NEXT_LIB;
                case sf::Keyboard::K: return Event::PREV_LIB;
                case sf::Keyboard::R: return Event::RESTART;
                case sf::Keyboard::M: return Event::MENU;
                default: return Event::NONE;
            }
        }
    }
    return Event::NONE;
}

extern "C" IGraphicLib *createGraphicLib()
{
    return new SFML();
}