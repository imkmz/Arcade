/*
** EPITECH PROJECT, 2025
** arcade
** File description:
** Minesweeper
*/

#ifndef INCLUDED_MINESWEEPER_HPP
    #define INCLUDED_MINESWEEPER_HPP

#include "../include/IGame.hpp"
#include "../include/IGraphicLib.hpp"
#include <iostream>

class Minesweeper : public IGame
{
    public:
        Minesweeper();
        ~Minesweeper() = default;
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
        void generateMines();
        void revealCell(int x, int y);
        void flagCell(int x, int y);
        void checkWinCondition();
        void resetGame();
        void drawBorders(IGraphicLib &lib);
        int rows;
        int cols;
        int mines;
        std::vector<std::vector<int>> grid;
        std::vector<std::vector<bool>> revealed;
        std::vector<std::vector<bool>> flagged;
        int cursorX;
        int cursorY;
        bool gameOver;
        bool gameWon;
        int score;
        int ofsX;
        int ofsY;
        int mapW;
        int mapH;
        std::string playerName;
};


#endif
