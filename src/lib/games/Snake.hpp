/*
** EPITECH PROJECT, 2025
** arcade
** File description:
** Snake
*/

#ifndef SNAKE_HPP_
    #define SNAKE_HPP_
    #pragma once
    #include "../include/IGame.hpp"
    #include "../include/IGraphicLib.hpp"
    #include <algorithm>
    #include <vector>
    #include <string>
    #include <deque>

class Snake : public IGame {
    public:
        Snake();
        void init() override;
        void update(Event evant) override;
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

    protected:
    private:
        void moveSnake();
        bool snakeCollision(std::pair<int, int> curHead);
        void newFruit();
        void drawBorders(IGraphicLib &lib);
        std::deque<std::pair<int, int>> snakeBody;
        std::pair<int, int> fruitPos;
        enum Direction{SUP, SDOWN, SRIGHT, SLEFT};
        int score;
        bool gameOver;
        Direction dir;
        std::string playerName;
        int mapW;
        int mapH;
        int ofsX;
        int ofsY;
};

#endif /* !SNAKE_HPP_ */
