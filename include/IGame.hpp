/*
** EPITECH PROJECT, 2025
** arcade
** File description:
** IGame
*/

#ifndef IGAME_HPP_
#define IGAME_HPP_
#pragma once
#include <string>
#include <vector>

enum class Event;
class IGraphicLib;

struct Score {
    std::string playerName;
    int score;
};

class IGame {
    public:
        virtual ~IGame() = default;
        virtual void init() = 0;
        virtual void update(Event event) = 0;
        virtual void render(IGraphicLib &lib) = 0;
        virtual bool isGameOver() const = 0;
        virtual int getScore() const = 0;
        virtual std::string getName() const = 0;
        virtual std::vector<Score> getHighScores() const = 0;
        virtual void setPlayerName(const std::string &name) = 0;
        virtual void setLib(const std::vector<std::string> &graphicLibs, const std::vector<std::string> &gameLibs) = 0;
        virtual void setSelections(size_t graphicLibIndex, size_t gameLibIndex) = 0;
        virtual size_t selectedGame() const = 0;
        virtual size_t selectedGraphicLib() const = 0;
        virtual bool getStartGame() const = 0;
        virtual bool getSwitchGraphicLib() const = 0;
};

#endif /* !IGAME_HPP_ */
