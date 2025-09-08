/*
** EPITECH PROJECT, 2025
** arcade
** File description:
** ArcadeCore
*/

#include "ArcadeCore.hpp"

ArcadeCore::ArcadeCore(const std::string &initialLib)
    : isMenu(true), isRunning(true), game(nullptr), menu(nullptr),
      graphicLib(nullptr), currentGraphicLib(0), currentGame(0),
      playerName("Player")
{
    loadAvailableLibraries();
    if (!graphicLibs.empty()) {
        loadGraphicLib(initialLib);
        loadMenu();
    } else {
        std::cerr << "Error any lib found !" << std::endl;
        exit(84);
    }
}

void ArcadeCore::loadMenu()
{
    try {
        menuLoader = std::make_unique<DLLoader<IGame>>("./lib/arcade_menu.so");
        menu = menuLoader->getInstance("createGame");
        menu->init();
        menu->setLib(graphicLibs, gameLibs);
        menu->setPlayerName(playerName);
        menu->setSelections(currentGraphicLib, currentGame);
        game = nullptr;
        isMenu = true;
    } catch (const std::exception &e) {
        std::cerr << "Error loading menu: " << e.what() << std::endl;
        exit(84);
    }
}

bool ArcadeCore::checkLibraryType(const std::string &libPath, const std::string &symbol)
{
    void *handle = dlopen(libPath.c_str(), RTLD_LAZY);
    if (!handle)
        return false;
    void *sym = dlsym(handle, symbol.c_str());
    dlclose(handle);
    return sym != nullptr;
}

std::vector<std::string> ArcadeCore::findLibraries(const std::string &directory)
{
    std::vector<std::string> libraries;

    try {
        for (const auto &entry : std::filesystem::directory_iterator(directory)) {
            if (entry.is_regular_file() && entry.path().extension() == ".so")
                libraries.push_back(entry.path().string());
        }
    } catch (const std::exception &e) {
        std::cerr << "Error loading libraries from directory "
                  << directory << ": " << e.what() << std::endl;
    }
    return libraries;
}

void ArcadeCore::loadAvailableLibraries()
{
    graphicLibs.clear();
    gameLibs.clear();
    std::vector<std::string> allLibs = findLibraries("./lib");
    std::string menuLibPath;
    for (const auto &lib : allLibs) {
        if (lib.find("arcade_menu.so") != std::string::npos) {
            menuLibPath = lib;
            continue;
        }
        if (checkLibraryType(lib, "createGraphicLib"))
            graphicLibs.push_back(lib);
        else if (checkLibraryType(lib, "createGame"))
            gameLibs.push_back(lib);
    }
    if (!menuLibPath.empty())
        gameLibs.push_back(menuLibPath);
    if (graphicLibs.empty())
        std::cerr << "Warning: No graphic libraries found!" << std::endl;
    if (gameLibs.empty())
        std::cerr << "Warning: No game libraries found!" << std::endl;
}


void ArcadeCore::loadGraphicLib(const std::string &libPath)
{
    try {
        if (graphicLib) {
            graphicLib->stop();
            graphicLib = nullptr;
        }
        graphicLoader.reset();
        graphicLoader = std::make_unique<DLLoader<IGraphicLib>>(libPath);
        graphicLib = graphicLoader->getInstance("createGraphicLib");
        graphicLib->init();
        auto it = std::find(graphicLibs.begin(), graphicLibs.end(), libPath);
        if (it != graphicLibs.end())
            currentGraphicLib = std::distance(graphicLibs.begin(), it);
    } catch (const std::exception &e) {
        std::cerr << "Error: " << e.what() << std::endl;
        exit(84);
    }
}

void ArcadeCore::loadGame(const std::string &libPath)
{
    try {
        gameLoader = std::make_unique<DLLoader<IGame>>(libPath);
        game = gameLoader->getInstance("createGame");
        game->init();
        game->setPlayerName(playerName);
        auto it = std::find(gameLibs.begin(), gameLibs.end(), libPath);
        if (it != gameLibs.end())
            currentGame = std::distance(gameLibs.begin(), it);
        isMenu = false;
    } catch (const std::exception &e) {
        std::cerr << "Error: " << e.what() << std::endl;
    }
}

void ArcadeCore::nextGraphicLib()
{
    if (graphicLibs.empty())
        return;
    currentGraphicLib = (currentGraphicLib + 1) % graphicLibs.size();
    loadGraphicLib(graphicLibs[currentGraphicLib]);
}

void ArcadeCore::nextGame()
{
    if (gameLibs.empty())
        return;
    currentGame = (currentGame + 1) % gameLibs.size();
    loadGame(gameLibs[currentGame]);
}

void ArcadeCore::prevGraphicLib()
{
    if (graphicLibs.empty())
        return;
    currentGraphicLib = (currentGraphicLib + graphicLibs.size() - 1) % graphicLibs.size();
    loadGraphicLib(graphicLibs[currentGraphicLib]);
}

void ArcadeCore::prevGame()
{
    if (gameLibs.empty())
        return;
    currentGame = (currentGame + gameLibs.size() - 1) % gameLibs.size();
    loadGame(gameLibs[currentGame]);
}

void ArcadeCore::handleEvent(Event event)
{
    switch (event) {
        case Event::QUIT:
            isRunning = false;
            break;
        case Event::MENU:
            if (game && !isMenu) {
                delete game;
                game = nullptr;
                loadMenu();
            }
            break;
        case Event::RESTART:
            if (game && !isMenu && game->isGameOver()) {
                std::string currentGamePath = gameLibs[currentGame];
                delete game;
                loadGame(currentGamePath);
            }
            break;
        case Event::NEXT_GAME:
            if (!isMenu) {
                delete game;
                nextGame();
            }
            break;
        case Event::PREV_GAME:
            if (!isMenu) {
                delete game;
                prevGame();
            }
            break;
        case Event::NEXT_LIB:
            nextGraphicLib();
            break;
        case Event::PREV_LIB:
            prevGraphicLib();
            break;
        default:
            if (isMenu)
                menu->update(event);
            else if (game)
                game->update(event);
            break;
    }
}

void ArcadeCore::renderGame()
{
    game->render(*graphicLib);
    if (game->isGameOver()) {
        graphicLib->drawText("GAME OVER", 20, 10, 255, 0, 0);
        graphicLib->drawText("Score: " + std::to_string(game->getScore()), 20, 12);
        graphicLib->drawText("Press R to restart or M for menu", 20, 14);
    }
}

void ArcadeCore::run()
{
    lastFrameTime = std::chrono::steady_clock::now();
    while (isRunning && graphicLib) {
        auto currentTime = std::chrono::steady_clock::now();
        float deltaTime = std::chrono::duration<float>(currentTime - lastFrameTime).count();
        if (deltaTime < myFrameTime) {
            std::this_thread::sleep_for(
            std::chrono::duration<float>(myFrameTime - deltaTime));
            continue;
        }
        lastFrameTime = currentTime;
        graphicLib->clear();
        Event event = graphicLib->getEvent();
        handleEvent(event);
        if (isMenu) {
            menu->render(*graphicLib);
            if (menu->getStartGame()) {
                if (currentGraphicLib != menu->selectedGraphicLib())
                    loadGraphicLib(graphicLibs[menu->selectedGraphicLib()]);
                loadGame(gameLibs[menu->selectedGame()]);
                menu->init();
            } else if (menu->getSwitchGraphicLib()) {
                nextGraphicLib();
                menu->setSelections(currentGraphicLib, menu->selectedGame());
                menu->init();
            }
        } else if (game)
            renderGame();
        graphicLib->display();
    }
}
