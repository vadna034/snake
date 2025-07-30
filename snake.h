#ifndef SNAKE_H
#define SNAKE_H

#include <vector>

struct Snake;

enum BOARD_ELEMENT{
    OPEN = 0,
    SNAKE = 1, 
    FOOD = 2
};

enum GAME_STATE {
    LOST = -1,
    PLAYING = 0,
    WON = 1,
};

void printBoard(const std::vector<std::vector<BOARD_ELEMENT>>& board);
int main();
void getChar(Snake& snake);
GAME_STATE updateBoard(std::vector<std::vector<BOARD_ELEMENT>>& board, Snake& snake);

#endif
