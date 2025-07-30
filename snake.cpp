#include "snake.h"

#include <iostream>
#include <vector>
#include <utility>

const std::pair<int,int> startPos = {5, 5};
const std::pair<int,int> foodPos = {15, 15};

enum {
    OPEN = 0,
    SNAKE = 1, 
    FOOD = 2
};

struct Snake {
    std::pair<int,int> pos;
    char dir;
};

int main(){
    std::vector<std::vector<int>> board(20, std::vector<int>(20, 0));
    board[startPos.first][startPos.second] = SNAKE;
}

void printBoard(const std::vector<std::vector<int>>& board){
    for(auto row : board){
        for(auto cell : row){
            std::cout << cell << "  ";
        }
        std::cout << std::endl;
    }
}
