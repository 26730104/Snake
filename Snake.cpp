#include <iostream>
#include <vector>
#include <cstdlib>
#include <ctime>
#include <windows.h>
#include <conio.h>

using namespace std;

const int WIDTH = 40;
const int HEIGHT = 20;

struct Point {
    int x, y;
    bool operator==(const Point& other) const {
        return x == other.x && y == other.y;
    }
};

enum Direction { STOP = 0, UP, DOWN, LEFT, RIGHT };

void setCursorPosition(int x, int y) {
    COORD coord;
    coord.X = static_cast<SHORT>(x);
    coord.Y = static_cast<SHORT>(y);
    SetConsoleCursorPosition(GetStdHandle(STD_OUTPUT_HANDLE), coord);
}

void hideCursor() {
    HANDLE consoleHandle = GetStdHandle(STD_OUTPUT_HANDLE);
    CONSOLE_CURSOR_INFO info;
    info.dwSize = 100;
    info.bVisible = FALSE;
    SetConsoleCursorInfo(consoleHandle, &info);
}

void drawBorder() {
    for (int i = 0; i <= WIDTH + 1; ++i) {
        setCursorPosition(i, 0);
        cout << '#';
        setCursorPosition(i, HEIGHT + 1);
        cout << '#';
    }
    for (int i = 0; i <= HEIGHT + 1; ++i) {
        setCursorPosition(0, i);
        cout << '#';
        setCursorPosition(WIDTH + 1, i);
        cout << '#';
    }
}

Point spawnFood(const vector<Point>& snake) {
    Point food;
    bool onSnake;
    do {
        onSnake = false;
        food.x = rand() % WIDTH + 1;
        food.y = rand() % HEIGHT + 1;
        for (const auto& segment : snake) {
            if (segment == food) {
                onSnake = true;
                break;
            }
        }
    } while (onSnake);
    return food;
}

int main() {
    srand(static_cast<unsigned int>(time(nullptr)));
    hideCursor();
    drawBorder();

    vector<Point> snake;
    snake.push_back({ WIDTH / 2, HEIGHT / 2 });
    snake.push_back({ WIDTH / 2 - 1, HEIGHT / 2 });
    snake.push_back({ WIDTH / 2 - 2, HEIGHT / 2 });

    Direction dir = RIGHT;
    Point food = spawnFood(snake);
    int score = 0;
    bool gameOver = false;

    setCursorPosition(food.x, food.y);
    cout << '@';

    while (!gameOver) {
        if (_kbhit()) {
            char key = _getch();
            if ((key == 'w' || key == 'W') && dir != DOWN) dir = UP;
            else if ((key == 's' || key == 'S') && dir != UP) dir = DOWN;
            else if ((key == 'a' || key == 'A') && dir != RIGHT) dir = LEFT;
            else if ((key == 'd' || key == 'D') && dir != LEFT) dir = RIGHT;
            else if (key == 'x' || key == 'X') gameOver = true;
        }

        Point nextHead = snake.front();
        if (dir == UP) nextHead.y--;
        else if (dir == DOWN) nextHead.y++;
        else if (dir == LEFT) nextHead.x--;
        else if (dir == RIGHT) nextHead.x++;

        if (nextHead.x <= 0 || nextHead.x > WIDTH || nextHead.y <= 0 || nextHead.y > HEIGHT) {
            gameOver = true;
            break;
        }

        bool ateFood = (nextHead == food);
        size_t checkLimit = ateFood ? snake.size() : snake.size() - 1;
        for (size_t i = 0; i < checkLimit; ++i) {
            if (snake[i] == nextHead) {
                gameOver = true;
                break;
            }
        }
        if (gameOver) break;

        Point oldTail = snake.back();
        snake.insert(snake.begin(), nextHead);

        setCursorPosition(nextHead.x, nextHead.y);
        cout << 'O';
        if (snake.size() > 1) {
            setCursorPosition(snake[1].x, snake[1].y);
            cout << 'o';
        }

        if (ateFood) {
            score += 10;
            food = spawnFood(snake);
            setCursorPosition(food.x, food.y);
            cout << '@';
        } else {
            snake.pop_back();
            setCursorPosition(oldTail.x, oldTail.y);
            cout << ' ';
        }

        setCursorPosition(0, HEIGHT + 3);
        cout << "Diem: " << score << " | Dieu khien: W A S D | Thoat: X   ";

        Sleep(110);
    }

    setCursorPosition(0, HEIGHT + 5);
    cout << "Game Over! Tong diem cua ban: " << score << endl;
    return 0;
}
