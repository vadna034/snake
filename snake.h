#ifndef SNAKE_H
#define SNAKE_H

#include <vector>

struct Snake;

void printBoard(const std::vector<std::vector<int>>& board);
int main();
void getChar(Snake& snake);
void updateBoard(std::vector<std::vector<int>>& board, Snake& snake);

#endif
