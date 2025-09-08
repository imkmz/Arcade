/*
** EPITECH PROJECT, 2025
** arcade
** File description:
** Snake
*/

#include "Snake.hpp"

Snake::Snake() : score(0), gameOver(false), dir(Direction::SUP), mapW(30), mapH(25)
{
    init();
}

void Snake::init()
{
    ofsX = 0;
    ofsY = 0;

    snakeBody.clear();
    int centerX = mapW / 2;
    int centerY = mapH / 2;
    snakeBody.push_back({centerX, centerY});
    snakeBody.push_back({centerX, centerY + 1});
    snakeBody.push_back({centerX, centerY + 2});
    snakeBody.push_back({centerX, centerY + 3});
    newFruit();
}

void Snake::update(Event event)
{
    switch (event) {
        case Event::UP: if (dir != Direction::SDOWN) dir = Direction::SUP; break;
        case Event::DOWN: if (dir != Direction::SUP) dir = Direction::SDOWN; break;
        case Event::LEFT: if (dir != Direction::SRIGHT) dir = Direction::SLEFT; break;
        case Event::RIGHT: if (dir != Direction::SLEFT) dir = Direction::SRIGHT; break;
        default: break;
    }
    moveSnake();
}

void Snake::drawBorders(IGraphicLib &lib)
{
    for (int x = -1; x <= mapW; x++) {
        lib.drawText("#", ofsX + x, ofsY - 1, 255, 255, 0);
        lib.drawText("#", ofsX + x, ofsY + mapH, 255, 255, 0);
    }
    for (int y = 0; y < mapH; y++) {
        lib.drawText("#", ofsX - 1, ofsY + y, 255, 255, 0);
        lib.drawText("#", ofsX + mapW, ofsY + y, 255, 255, 0);
    }
}

void Snake::render(IGraphicLib &lib)
{
    auto [winWidth, winHeight] = lib.getWindowSize();
    ofsX = (winWidth - mapW) / 2;
    ofsY = (winHeight - mapH) / 2;

    drawBorders(lib);
    lib.drawText("Score: " + std::to_string(score), ofsX + 11, ofsY - 3);
    for (auto &segment : snakeBody)
        lib.drawText("O", ofsX + segment.first, ofsY + segment.second, 0, 255, 0);
    lib.drawText("X", ofsX + fruitPos.first, ofsY + fruitPos.second, 255, 0, 0);
}

bool Snake::isGameOver() const
{
    return gameOver;
}

int Snake::getScore() const
{
    return score;
}

std::string Snake::getName() const
{
    return "Snake";
}

void Snake::setPlayerName(const std::string &name)
{
    playerName = name;
}

extern "C" IGame *createGame()
{
    return new Snake();
}

void Snake::moveSnake()
{
    std::pair<int, int> curHead = snakeBody.front();

    switch (dir) {
        case Direction::SUP: curHead.second--; break;
        case Direction::SDOWN: curHead.second++; break;
        case Direction::SLEFT: curHead.first--; break;
        case Direction::SRIGHT: curHead.first++; break;
    }
    if (snakeCollision(curHead) == true)
        return;
    snakeBody.push_front(curHead);
    if (curHead == fruitPos) {
        score += 10;
        newFruit();
    } else
        snakeBody.pop_back();
}

bool Snake::snakeCollision(std::pair<int, int> Head)
{
    if (Head.first < 0 || Head.second < 0 ||
        Head.first >= mapW || Head.second >= mapH) {
        gameOver = true;
        return gameOver;
    }
    for (auto segment = snakeBody.begin(); segment != snakeBody.end(); ++segment) {
        if (*segment == Head) {
            gameOver = true;
            return gameOver;
        }
    }
    return gameOver;
}

void Snake::newFruit()
{
    fruitPos = {rand() % mapW, rand() % mapH};

    bool onSnake = true;
    while (onSnake) {
        onSnake = false;
        for (auto &segment : snakeBody) {
            if (segment == fruitPos) {
                fruitPos = {rand() % mapW, rand() % mapH};
                onSnake = true;
                break;
            }
        }
    }
}

std::vector<Score> Snake::getHighScores() const
{
    return {};
}

void Snake::setLib(const std::vector<std::string> &gs, const std::vector<std::string> &gas)
{
    (void)gs;
    (void)gas;
}

void Snake::setSelections(size_t gx, size_t gax)
{
    (void)gx;
    (void)gax;
}

size_t Snake::selectedGame() const
{
    return 0;
}

size_t Snake::selectedGraphicLib() const
{
    return 0;
}

bool Snake::getStartGame() const
{
    return false;
}

bool Snake::getSwitchGraphicLib() const
{
    return false;
}