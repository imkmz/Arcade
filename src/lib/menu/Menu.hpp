/*
** EPITECH PROJECT, 2025
** arcade
** File description:
** Menu
*/

#ifndef MENU_HPP_
#define MENU_HPP_
#pragma once
#include "../include/IGame.hpp"
#include "../include/IGraphicLib.hpp"
#include <vector>
#include <string>

class Menu : public IGame {
public:
    Menu();
    void init() override;
    void update(Event event) override;
    void render(IGraphicLib &lib) override;
    bool isGameOver() const override;
    int getScore() const override;
    std::string getName() const override;
    std::vector<Score> getHighScores() const override;
    void setPlayerName(const std::string &name) override;
    void setLib(const std::vector<std::string> &graphicLibs, const std::vector<std::string> &gameLibs) override;
    void setSelections(size_t graphicLibIndex, size_t gameLibIndex) override;
    size_t selectedGame() const override;
    size_t selectedGraphicLib() const override;
    bool getStartGame() const override;
    bool getSwitchGraphicLib() const override;

private:
    std::vector<std::string> graphicLibs;
    std::vector<std::string> gameLibs;
    std::string playerName;
    size_t currentGraphicLib;
    size_t currentGame;
    bool startGame;
    bool switchGraphicLib;
};

#endif /* !MENU_HPP_ */
