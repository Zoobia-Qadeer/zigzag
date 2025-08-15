#include <iostream>
#include <conio.h>
#include <windows.h>
using namespace std;

const int WIDTH = 20;
const int HEIGHT = 10;

enum Direction { LEFT_DOWN, RIGHT_DOWN, LEFT, RIGHT, UP, DOWN };

struct Point {
    int x, y;
};

class ZigZagGame {
private:
    bool gameOver;
    int score;
    Point ball;
    Direction dir;
    bool manualControl; // true if player is moving manually

public:
    void setup() {
        gameOver = false;
        score = 0;
        ball.x = WIDTH / 2;
        ball.y = 0;
        dir = RIGHT_DOWN;
        manualControl = false;
    }

    void draw() {
        system("cls");

        // Top border
        for (int i = 0; i < WIDTH + 2; i++) cout << "#";
        cout << endl;

        // Game board
        for (int i = 0; i < HEIGHT; i++) {
            cout << "#";
            for (int j = 0; j < WIDTH; j++) {
                if (i == ball.y && j == ball.x)
                    cout << "O";
                else
                    cout << " ";
            }
            cout << "#" << endl;
        }

        // Bottom border
        for (int i = 0; i < WIDTH + 2; i++) cout << "#";
        cout << endl;

        cout << "Score: " << score << endl;
        cout << "Controls: W=Up | S=Down | A=Left | D=Right | X=Exit" << endl;
    }

    void input() {
        if (_kbhit()) {
            char key = _getch();
            switch (tolower(key)) {
                case 'a': dir = LEFT; manualControl = true; break;
                case 'd': dir = RIGHT; manualControl = true; break;
                case 'w': dir = UP; manualControl = true; break;
                case 's': dir = DOWN; manualControl = true; break;
                case 'x': gameOver = true; break;
            }
        }
    }

    void logic() {
        if (manualControl) {
            // Manual movement
            switch (dir) {
                case LEFT:  ball.x--; break;
                case RIGHT: ball.x++; break;
                case UP:    ball.y--; break;
                case DOWN:  ball.y++; break;
                default: break;
            }
            manualControl = false; // reset to automatic next loop
        }
        else {
            // Automatic zigzag movement
            if (dir == RIGHT_DOWN || dir == RIGHT) {
                ball.x++;
                ball.y++;
                if (ball.x >= WIDTH - 1) dir = LEFT_DOWN;
            }
            else if (dir == LEFT_DOWN || dir == LEFT) {
                ball.x--;
                ball.y++;
                if (ball.x <= 0) dir = RIGHT_DOWN;
            }
        }

        // Collision with walls (manual)
        if (ball.x < 0) ball.x = 0;
        if (ball.x >= WIDTH) ball.x = WIDTH - 1;
        if (ball.y < 0) ball.y = 0;

        // End game when reaching bottom
        if (ball.y >= HEIGHT) gameOver = true;

        score++;
    }

    void run() {
        setup();
        while (!gameOver) {
            draw();
            input();
            logic();
            Sleep(150);
        }
        cout << "Game Over!" << endl;
    }
};

int main() {
    ZigZagGame game;
    char choice;
    do {
        game.run();
        cout << "Do you want to play again? (y/n): ";
        cin >> choice;
    } while (choice == 'y' || choice == 'Y');

    cout << "Thanks for playing!" << endl;
    return 0;
}

