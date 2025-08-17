#include <iostream>
#include <conio.h>
#include <windows.h>
#include <vector>
using namespace std;

const int width = 20, height = 20;
int x, y, foodX, foodY, score;
bool gameOver;
vector<pair<int, int>> snake;
enum Direction { STOP = 0, LEFT, RIGHT, UP, DOWN };
Direction dir;

void generateFood() {
    foodX = rand() % width;
    foodY = rand() % height;
}

void setup() {
    gameOver = false;
    dir = STOP;
    x = width / 2;
    y = height / 2;
    generateFood();
    score = 0;
    snake.clear();
    snake.push_back({x, y});
}

void draw() {
    COORD cursorPos;
    cursorPos.X = 0;
    cursorPos.Y = 0;
    SetConsoleCursorPosition(GetStdHandle(STD_OUTPUT_HANDLE), cursorPos);

    for (int i = 0; i < width + 2; i++) cout << "#";
    cout << endl;

    for (int i = 0; i < height; i++) {
        for (int j = 0; j < width; j++) {
            if (j == 0) cout << "#";
            if (i == y && j == x) cout << "O";
            else if (i == foodY && j == foodX) cout << "*";
            else {
                bool isBody = false;
                for (int k = 1; k < snake.size(); k++) {
                    if (snake[k].first == j && snake[k].second == i) {
                        cout << "o";
                        isBody = true;
                        break;
                    }
                }
                if (!isBody) cout << " ";
            }
            if (j == width - 1) cout << "#";
        }
        cout << endl;
    }

    for (int i = 0; i < width + 2; i++) cout << "#";
    cout << endl;
    cout << "Score: " << score << endl;
}

void input() {
    if (_kbhit()) {
        switch (_getch()) {
            case 'a': dir = LEFT; break;
            case 'd': dir = RIGHT; break;
            case 'w': dir = UP; break;
            case 's': dir = DOWN; break;
            case 'x': gameOver = true; break;
        }
    }
}

void logic() {
    int prevX = snake[0].first, prevY = snake[0].second;
    int prev2X, prev2Y;

    switch (dir) {
        case LEFT:  x--; break;
        case RIGHT: x++; break;
        case UP:    y--; break;
        case DOWN:  y++; break;
        default: break;
    }

    if (x < 0 || x >= width || y < 0 || y >= height) gameOver = true;

    for (int i = 1; i < snake.size(); i++) {
        prev2X = snake[i].first;
        prev2Y = snake[i].second;
        snake[i].first = prevX;
        snake[i].second = prevY;
        prevX = prev2X;
        prevY = prev2Y;
    }
    snake[0] = {x, y};

    for (int i = 1; i < snake.size(); i++)
        if (snake[i].first == x && snake[i].second == y)
            gameOver = true;

    if (x == foodX && y == foodY) {
        score += 10;
        generateFood();
        snake.push_back({-1, -1});
    }
}

int main() {
    setup();
    HANDLE hOut = GetStdHandle(STD_OUTPUT_HANDLE);
    CONSOLE_CURSOR_INFO cursorInfo;
    GetConsoleCursorInfo(hOut, &cursorInfo);
    cursorInfo.bVisible = false;
    SetConsoleCursorInfo(hOut, &cursorInfo);

    while (!gameOver) {
        draw();
        input();
        logic();
        Sleep(100);
    }

    cout << "\nGame Over! Final Score: " << score << endl;
    return 0;
}
