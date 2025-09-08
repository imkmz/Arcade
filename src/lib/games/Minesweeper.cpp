/*
** EPITECH PROJECT, 2025
** arcade
** File description:
** Minesweeper
*/

#include "Minesweeper.hpp"


Minesweeper::Minesweeper() : rows(20), cols(20), mines(10), cursorX(0), cursorY(0), gameOver(false),
      gameWon(false), score(0), mapW(20), mapH(20), playerName("Player")
{
    srand(time(nullptr));
    init();
}

void Minesweeper::init()
{
    ofsX = 0;
    ofsY = 0;
    gameOver = false;
    gameWon = false;
    score = 0;
    grid.resize(rows, std::vector<int>(cols, 0));
    revealed.resize(rows, std::vector<bool>(cols, false));
    flagged.resize(rows, std::vector<bool>(cols, false));
    cursorX = cols / 2;
    cursorY = rows / 2;
    generateMines();
}

void Minesweeper::update(Event event)
{
    if (gameOver || gameWon)
        return;

    switch (event) {
        case Event::UP:
            if (cursorY > 0) cursorY--;
            break;
        case Event::DOWN:
            if (cursorY < rows - 1) cursorY++;
            break;
        case Event::LEFT:
            if (cursorX > 0) cursorX--;
            break;
        case Event::RIGHT:
            if (cursorX < cols - 1) cursorX++;
            break;
        case Event::ACTION:
            revealCell(cursorX, cursorY);
            checkWinCondition();
            break;
        default:
            break;
    }
}

void Minesweeper::drawBorders(IGraphicLib &lib)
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

void Minesweeper::render(IGraphicLib &lib)
{
    auto [winWidth, winHeight] = lib.getWindowSize();
    ofsX = (winWidth - mapW) / 2;
    ofsY = (winHeight - mapH) / 2;

    drawBorders(lib);
    lib.drawText("Score: " + std::to_string(score), ofsX + 5, ofsY - 2);
    for (int y = 0; y < rows; y++) {
        for (int x = 0; x < cols; x++) {
            int cellX = ofsX + x;
            int cellY = ofsY + y;
            bool isCursor = (x == cursorX && y == cursorY);
            if (flagged[y][x]) {
                if (isCursor)
                    lib.drawText("F", cellX, cellY, 255, 255, 255);
                else
                    lib.drawText("F", cellX, cellY, 255, 0, 0);
            } else if (!revealed[y][x]) {
                if (isCursor)
                    lib.drawText("?", cellX, cellY, 255, 255, 255);
                else
                    lib.drawText(".", cellX, cellY, 128, 128, 128);
            } else {
                if (grid[y][x] == -1) {
                    lib.drawText("*", cellX, cellY, 255, 0, 0);
                } else if (grid[y][x] == 0) {
                    if (isCursor)
                        lib.drawText("_", cellX, cellY, 255, 255, 255);
                    else
                        lib.drawText(" ", cellX, cellY);
                } else {
                    int num = grid[y][x];
                    int r = 0, g = 0, b = 255;
                    if (num == 1) { r = 0; g = 0; b = 255; }
                    else if (num == 2) { r = 0; g = 255; b = 0; }
                    else if (num == 3) { r = 255; g = 0; b = 0; }
                    else if (num == 4) { r = 128; g = 0; b = 128; }
                    else if (num >= 5) { r = 255; g = 165; b = 0; }
                    if (isCursor)
                        lib.drawText(std::to_string(num), cellX, cellY, 255, 255, 255);
                    else
                        lib.drawText(std::to_string(num), cellX, cellY, r, g, b);
                }
            }
        }
    }
    if (gameWon) {
        lib.drawText("YOU WIN!", ofsX, ofsY + mapH + 2, 0, 255, 0);
        lib.drawText("Press R to restart or M for menu", ofsX, ofsY + mapH + 3);
    }
}

bool Minesweeper::isGameOver() const
{
    return gameOver;
}

int Minesweeper::getScore() const
{
    return score;
}

std::string Minesweeper::getName() const
{
    return "Minesweeper";
}

std::vector<Score> Minesweeper::getHighScores() const
{
    return std::vector<Score>{{playerName, score}};
}

void Minesweeper::setPlayerName(const std::string &name)
{
    playerName = name;
}

void Minesweeper::setLib(const std::vector<std::string> &gs, const std::vector<std::string> &gas)
{
    (void)gs;
    (void)gas;
}

void Minesweeper::setSelections(size_t gx, size_t gax)
{
    (void)gx;
    (void)gax;
}

size_t Minesweeper::selectedGame() const
{
    return 0;
}

size_t Minesweeper::selectedGraphicLib() const
{
    return 0;
}

bool Minesweeper::getStartGame() const
{
    return false;
}

bool Minesweeper::getSwitchGraphicLib() const
{
    return false;
}

void Minesweeper::generateMines()
{
    int placedMines = 0;

    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++)
            grid[i][j] = 0;
    }
    while (placedMines < mines) {
        int x = rand() % rows;
        int y = rand() % cols;
        if (grid[x][y] != -1) {
            grid[x][y] = -1;
            placedMines++;
            for (int i = -1; i <= 1; i++) {
                for (int j = -1; j <= 1; j++) {
                    if (x + i >= 0 && x + i < rows && y + j >= 0 && y + j < cols && grid[x + i][y + j] != -1)
                        grid[x + i][y + j]++;
                }
            }
        }
    }
}

void Minesweeper::revealCell(int x, int y)
{
    if (x < 0 || x >= cols || y < 0 || y >= rows || revealed[y][x] || flagged[y][x])
        return;
    revealed[y][x] = true;
    if (grid[y][x] == -1) {
        gameOver = true;
        for (int i = 0; i < rows; i++) {
            for (int j = 0; j < cols; j++) {
                if (grid[i][j] == -1)
                    revealed[i][j] = true;
            }
        }
        return;
    }
    score += 10;
    if (grid[y][x] == 0) {
        for (int i = -1; i <= 1; i++) {
            for (int j = -1; j <= 1; j++) {
                if (!(i == 0 && j == 0))
                    revealCell(x + j, y + i);
            }
        }
    }
}

void Minesweeper::flagCell(int x, int y)
{
    if (x < 0 || x >= cols || y < 0 || y >= rows || revealed[y][x])
        return;
    flagged[y][x] = !flagged[y][x];
}

void Minesweeper::checkWinCondition()
{
    int hiddenCount = 0;
    for (int y = 0; y < rows; y++) {
        for (int x = 0; x < cols; x++) {
            if (!revealed[y][x] && grid[y][x] != -1)
                hiddenCount++;
        }
    }
    if (hiddenCount == 0) {
        gameWon = true;
        score += 100;
    }
}

void Minesweeper::resetGame()
{
    grid.clear();
    revealed.clear();
    flagged.clear();
    gameOver = false;
    gameWon = false;
    score = 0;
    init();
}

extern "C" IGame *createGame()
{
    return new Minesweeper();
}
