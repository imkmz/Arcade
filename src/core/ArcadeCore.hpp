/*
** EPITECH PROJECT, 2025
** arcade
** File description:
** ArcadeCore
*/

#ifndef ARCADECORE_HPP_
#define ARCADECORE_HPP_
#pragma once
#include <vector>
#include <string>
#include <stdexcept>
#include <iostream>
#include <algorithm>
#include <filesystem>
#include "DLLoader.hpp"
#include "IGraphicLib.hpp"
#include "IGame.hpp"
#include <chrono>
#include <thread>

class ArcadeCore {
    public:
        ArcadeCore(const std::string &initGraphicLib);
        void loadGraphicLib(const std::string &libPath);
        void loadGame(const std::string &libPath);
        void loadMenu();
        void run();

    private:
        bool isMenu;
        bool isRunning;
        IGame *game;
        IGame *menu;
        IGraphicLib *graphicLib;
        size_t currentGraphicLib;
        size_t currentGame;
        std::string playerName;
        void prevGraphicLib();
        void prevGame();
        void handleEvent(Event event);
        void nextGraphicLib();
        void nextGame();
        void renderGame();
        std::unique_ptr<DLLoader<IGraphicLib>> graphicLoader;
        std::unique_ptr<DLLoader<IGame>> gameLoader;
        std::unique_ptr<DLLoader<IGame>> menuLoader;
        std::vector<std::string> graphicLibs;
        std::vector<std::string> gameLibs;
        void loadAvailableLibraries();
        bool checkLibraryType(const std::string &libPath, const std::string &symbol);
        std::chrono::time_point<std::chrono::steady_clock> lastFrameTime;
        const float myFrameTime = 1.0f / 6.0f;
        std::vector<std::string> findLibraries(const std::string &type);
};

#endif /* !ARCADECORE_HPP_ */
