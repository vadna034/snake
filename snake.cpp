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
#include <stdlib.h>
#include <string>
#include <iostream>
#include <atomic>

#define KEY_UP 72
#define KEY_LEFT 75
#define KEY_RIGHT 77
#define KEY_DOWN 80

const std::pair<int,int> startPos = {5, 5};
const std::pair<int,int> foodPos = {15, 15};

const int BOARD_SIZE = 20;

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
    char prevMove;
    std::atomic<bool> gameOver;
};

int main(){
    srand(time(NULL));

    std::vector<std::vector<BOARD_ELEMENT>> board(BOARD_SIZE, std::vector<BOARD_ELEMENT>(BOARD_SIZE, OPEN));
    board[startPos.first][startPos.second] = SNAKE;
    board[foodPos.first][foodPos.second] = FOOD;
    Snake snake = {{startPos}, RIGHT, 'r', false};

    std::thread first (getChar, std::ref(snake));
    GAME_STATE state = PLAYING;

    while(state == PLAYING){
        printBoard(board);
        state = updateBoard(board, snake);

        if(state == 0){
            std::this_thread::sleep_for(std::chrono::milliseconds(100));
        } else {
            printf("\n\n\n");
            std::string wonOrLost = state == LOST ? "LOST" : "WON";
            std::cout << "YOU " + wonOrLost + ": final score " << snake.pos.size();
            snake.gameOver = true;
        }
    }

    first.join();

    return 0;
}

void printBoard(const std::vector<std::vector<BOARD_ELEMENT>>& board){
    for(int i=0; i<50; i++){
        printf("\n");
    }

    for(auto row : board){
        for(auto cell : row){
            printf("%d  ", cell);
        }
        printf("\n");
    }
}

GAME_STATE updateBoard(std::vector<std::vector<BOARD_ELEMENT>>& board, Snake& snake){

    auto mod = directionsToModifiers.at(snake.dir);
    auto front = snake.pos.front();
    snake.pos.push_front( {((front.first + mod.first) + BOARD_SIZE) % BOARD_SIZE, 
         ((front.second + mod.second) + BOARD_SIZE) % BOARD_SIZE, });
    snake.prevMove = snake.dir;

    auto newFront = snake.pos.front();
    bool ateFood = board[newFront.first][newFront.second] == FOOD;
    bool collideWithSnake = board[newFront.first][newFront.second] == SNAKE;
    bool collideWithTail = newFront.first == snake.pos.back().first && newFront.second == snake.pos.back().second;

    if(collideWithSnake && !collideWithTail){
        return LOST;
    }

    board[newFront.first][newFront.second] = SNAKE;
    
    if(ateFood){
        std::vector<std::pair<int,int>> memo;
        int openSquares = BOARD_SIZE * BOARD_SIZE - snake.pos.size();
        if(openSquares == 0) return WON;
        int foodIndex = rand() % openSquares;
        int countFound = -1;

        for(unsigned int i=0; i<board.size() && countFound != foodIndex; i++){
            for(unsigned int j=0; j<board[i].size() && countFound != foodIndex; j++){
                countFound += board[i][j] == OPEN; 
                if(countFound == foodIndex) board[i][j] = FOOD;
            }
        }
    }
    else { 
        auto back = snake.pos.back();
        board[back.first][back.second] = OPEN;
        snake.pos.pop_back();
    }

    return PLAYING;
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

    while(!snake.gameOver){
        while(read(STDIN_FILENO, &c, 1) > 0) {
            switch(c){
                case 'w':
                case 'W':
                    if(snake.prevMove != DOWN) snake.dir = UP; 
                    break;
                case 's':
                case 'S':
                    if(snake.prevMove != UP) snake.dir = DOWN;
                    break;
                case 'a':
                case 'A':
                    if(snake.prevMove != RIGHT) snake.dir = LEFT;
                    break;
                case 'd':
                case 'D':
                    if(snake.prevMove != LEFT) snake.dir = RIGHT;
                    break;
                default:
                    break;
            }
        } 
        std::this_thread::sleep_for(std::chrono::milliseconds(10));
    }

    tcsetattr(STDIN_FILENO, TCSANOW, &oldt);  // Apply new settings
}


