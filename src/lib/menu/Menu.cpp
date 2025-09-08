/*
** EPITECH PROJECT, 2025
** arcade
** File description:
** Menu
*/

#include "Menu.hpp"

Menu::Menu() : currentGraphicLib(0), currentGame(0), startGame(false), switchGraphicLib(false) {}

void Menu::init()
{
    startGame = false;
    switchGraphicLib = false;
}

void Menu::update(Event event)
{
    switch (event) {
        case Event::UP:    if (currentGame > 0) currentGame--; break;
        case Event::DOWN:  if (currentGame < gameLibs.size() - 1) currentGame++; break;
        case Event::LEFT:  if (currentGraphicLib > 0) currentGraphicLib--; break;
        case Event::RIGHT: if (currentGraphicLib < graphicLibs.size() - 1) currentGraphicLib++; break;
        case Event::ACTION: startGame = true; break;
        case Event::NEXT_LIB: switchGraphicLib = true; break;
        default: break;
    }
}

void Menu::render(IGraphicLib &lib)
{
    const int GREEN = 0x00FF00;
    const int YELLOW = 0xFFFF00;
    const int WHITE = 0xFFFFFF;
    auto [winWidth, winHeight] = lib.getWindowSize();
    int centerX = winWidth / 2;

    lib.drawText("ARCADE MENU", centerX - 6, 3, GREEN);
    lib.drawText("Player: " + playerName, centerX - (playerName.size() + 8) / 2, 5, WHITE);
    lib.drawText("GRAPHIC LIBS", centerX - 6, 8, GREEN);
    for (size_t i = 0; i < graphicLibs.size(); ++i) {
        std::string name = graphicLibs[i];
        size_t lastSlash = name.find_last_of("/\\");
        if (lastSlash != std::string::npos)
            name = name.substr(lastSlash + 1);
        int xPos = centerX - name.size() / 2 - 1;
        if (i == currentGraphicLib)
            lib.drawText("> " + name, xPos, 10 + i, YELLOW);
        else
            lib.drawText("  " + name, xPos, 10 + i, WHITE);
    }
    int gamesStartY = 12 + graphicLibs.size();
    lib.drawText("AVAILABLE GAMES", centerX - 7, gamesStartY, GREEN);
    for (size_t i = 0; i < gameLibs.size(); ++i) {
        std::string name = gameLibs[i];
        size_t lastSlash = name.find_last_of("/\\");
        if (lastSlash != std::string::npos)
            name = name.substr(lastSlash + 1);
        int xPos = centerX - name.size() / 2 - 1;
        if (i == currentGame)
            lib.drawText("> " + name, xPos, gamesStartY + 2 + i, YELLOW);
        else
            lib.drawText("  " + name, xPos, gamesStartY + 2 + i, WHITE);
    }
    int controlsY = gamesStartY + gameLibs.size() + 4;
    lib.drawText("--- CONTROLS ---", centerX - 7, controlsY, WHITE);
    lib.drawText("UP/DOWN: Navigate Games", centerX - 10, controlsY + 2, WHITE);
    lib.drawText("LEFT/RIGHT: Navigate Graphics", centerX - 13, controlsY + 3, WHITE);
    lib.drawText("Space: Start Game", centerX - 7, controlsY + 4, WHITE);
    lib.drawText("ESC: Exit", centerX - 3, controlsY + 5, WHITE);
}

void Menu::setLib(const std::vector<std::string> &graphicLibs, const std::vector<std::string> &gameLibs)
{
    this->graphicLibs = graphicLibs;
    this->gameLibs = gameLibs;
}

void Menu::setSelections(size_t graphicLibIndex, size_t gameLibIndex)
{
    currentGraphicLib = graphicLibIndex;
    currentGame = gameLibIndex;
}

size_t Menu::selectedGame() const
{
    return currentGame;
}

size_t Menu::selectedGraphicLib() const
{
    return currentGraphicLib;
}

bool Menu::getStartGame() const
{
    return startGame;
}

bool Menu::getSwitchGraphicLib() const
{
    return switchGraphicLib;
}

bool Menu::isGameOver() const { return false; }
int Menu::getScore() const { return 0; }
std::string Menu::getName() const { return "Menu"; }
std::vector<Score> Menu::getHighScores() const { return {}; }
void Menu::setPlayerName(const std::string &name) { playerName = name; }

extern "C" IGame *createGame() {
    return new Menu();
}