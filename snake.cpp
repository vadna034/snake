#include "snake.h"

#include <vector>
#include <utility>
#include <map>
#include <thread>
#include <functional>
#include <chrono>
#include <stdio.h>
#include <fcntl.h>
#include <unistd.h>
#include <termios.h>
#include <list>

#define KEY_UP 72
#define KEY_LEFT 75
#define KEY_RIGHT 77
#define KEY_DOWN 80

const std::pair<int,int> startPos = {5, 5};
const std::pair<int,int> foodPos = {15, 15};

const int BOARD_SIZE = 20;

enum {
    OPEN = 0,
    SNAKE = 1, 
    FOOD = 2
};

enum {
    UP = 'u',
    DOWN = 'd',
    LEFT = 'l',
    RIGHT = 'r',
};

const std::map<char, std::pair<int,int>> directionsToModifiers = {
    {UP, {-1,0}},
    {DOWN, {1,0}},
    {LEFT, {0,-1}},
    {RIGHT, {0,1}},
};

struct Snake {
    
    std::list<std::pair<int,int>> pos;
    char dir;
};

int main(){
    std::vector<std::vector<int>> board(BOARD_SIZE, std::vector<int>(BOARD_SIZE, 0));
    board[startPos.first][startPos.second] = SNAKE;
    Snake snake = {{startPos}, RIGHT};

    std::thread first (getChar, std::ref(snake));

    while(true){
        printBoard(board);
        updateBoard(board, snake);

        std::this_thread::sleep_for(std::chrono::milliseconds(300));
    }

    first.join();
}

void printBoard(const std::vector<std::vector<int>>& board){
    for(auto row : board){
        for(auto cell : row){
            printf("%d  ", cell);
        }
        printf("\n");
    }
}

void updateBoard(std::vector<std::vector<int>>& board, Snake& snake){

    auto mod = directionsToModifiers.at(snake.dir);
    auto front = snake.pos.front();
    snake.pos.push_front( {((front.first + mod.first) + BOARD_SIZE) % BOARD_SIZE, 
         ((front.second + mod.second) + BOARD_SIZE) % BOARD_SIZE, });

    auto newFront = snake.pos.front();
    auto back = snake.pos.back();

    board[newFront.first][newFront.second] = SNAKE;
    board[back.first][back.second] = OPEN;

    snake.pos.pop_back();
}

void getChar(Snake& snake){
       char c = 0;

    // Set terminal to raw mode
    struct termios oldt, newt;
    tcgetattr(STDIN_FILENO, &oldt);           // Save old settings
    newt = oldt;
    newt.c_lflag &= ~(ICANON | ECHO);         // Disable canonical mode and echo
    tcsetattr(STDIN_FILENO, TCSANOW, &newt);  // Apply new settings

    // Set stdin to non-blocking
    int old_flags = fcntl(STDIN_FILENO, F_GETFL, 0);
    fcntl(STDIN_FILENO, F_SETFL, old_flags | O_NONBLOCK);

    while(true){
        while(read(STDIN_FILENO, &c, 1) > 0) {
            switch(c){
                case 'w':
                case 'W':
                    snake.dir = UP; 
                    break;
                case 's':
                case 'S':
                    snake.dir = DOWN;
                    break;
                case 'a':
                case 'A':
                    snake.dir = LEFT;
                    break;
                case 'd':
                case 'D':
                    snake.dir = RIGHT;
                    break;
                default:
                    break;
            }
        } 
        std::this_thread::sleep_for(std::chrono::milliseconds(10));
    }
}


