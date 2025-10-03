#include <iostream>
#include <vector>
#include <conio.h>
#include <windows.h>
#include <ctime>
#include <fstream>
using namespace std;

const int WIDTH = 10;
const int HEIGHT = 20;

// Color definitions for console output
enum Colors {
    BLACK = 0, BLUE = 1, GREEN = 2, CYAN = 3,
    RED = 4, MAGENTA = 5, YELLOW = 6, WHITE = 7,
    GRAY = 8, LIGHTBLUE = 9, LIGHTGREEN = 10,
    LIGHTCYAN = 11, LIGHTRED = 12, LIGHTMAGENTA = 13,
    LIGHTYELLOW = 14, BRIGHTWHITE = 15
};

HANDLE hConsole = GetStdHandle(STD_OUTPUT_HANDLE);

// Function to move the console cursor to a given position
void setCursor(int x, int y) {
    COORD coord;
    coord.X = x;
    coord.Y = y;
    SetConsoleCursorPosition(hConsole, coord);
}

// Simple point class representing coordinates on the board
class Point {
public:
    int x, y;
};

// Tetromino block definitions (shapes)
vector<vector<Point>> tetromino = {
    {{0,0},{1,0},{0,1},{1,1}},       // O
    {{0,0},{-1,0},{1,0},{2,0}},      // I
    {{0,0},{-1,0},{1,0},{0,1}},      // T
    {{0,0},{1,0},{0,1},{-1,1}},      // Z
    {{0,0},{-1,0},{0,1},{1,1}},      // S
    {{0,0},{-1,0},{1,0},{-1,1}},     // L
    {{0,0},{-1,0},{1,0},{1,1}}       // J
};

// Each shape has its own color
int colors[7] = { YELLOW, CYAN, MAGENTA, GREEN, RED, LIGHTBLUE, LIGHTMAGENTA };

// Shape class represents a falling tetromino
class Shape {
public:
    vector<Point> blocks; // relative block positions
    int color;            // shape color
    Point pos;            // current position on board

    Shape() {
        int id = rand() % tetromino.size();
        blocks = tetromino[id];
        color = colors[id];
        pos = { WIDTH / 2, 0 }; // spawn in the middle top
    }

    // Rotate shape clockwise
    void rotate() {
        for (auto& b : blocks) {
            int tmp = b.x;
            b.x = -b.y;
            b.y = tmp;
        }
    }
};

// Main Game class
tclass Game {
private:
    int board[HEIGHT][WIDTH]; // 2D array representing the game board

public:
    Shape current;            // current falling shape
    bool gameOver = false;
    int score = 0;

    Game() {
        // Initialize empty board
        for (int i = 0; i < HEIGHT; i++)
            for (int j = 0; j < WIDTH; j++)
                board[i][j] = BLACK;
        current = Shape();
    }

    // Check if shape collides with borders or other blocks
    bool checkCollision(Shape s) {
        for (auto b : s.blocks) {
            int nx = s.pos.x + b.x;
            int ny = s.pos.y + b.y;
            if (nx < 0 || nx >= WIDTH || ny >= HEIGHT) return true;
            if (ny >= 0 && board[ny][nx] != BLACK) return true;
        }
        return false;
    }

    // Merge the current shape into the board
    void mergeShape() {
        for (auto b : current.blocks) {
            int x = current.pos.x + b.x;
            int y = current.pos.y + b.y;
            if (y >= 0) board[y][x] = current.color;
        }
    }

    // Clear completed lines and shift the board
    void clearLines() {
        for (int i = HEIGHT - 1; i >= 0; i--) {
            bool full = true;
            for (int j = 0; j < WIDTH; j++)
                if (board[i][j] == BLACK) full = false;
            if (full) {
                for (int k = i; k > 0; k--)
                    for (int j = 0; j < WIDTH; j++)
                        board[k][j] = board[k - 1][j];
                for (int j = 0; j < WIDTH; j++) board[0][j] = BLACK;
                score += 100;
                i++; // re-check same line after clearing
            }
        }
    }

    // Spawn a new random shape
    void spawn() {
        current = Shape();
        if (checkCollision(current)) gameOver = true;
    }

    // Movement methods
    void moveLeft() {
        Shape tmp = current;
        tmp.pos.x--;
        if (!checkCollision(tmp)) current = tmp;
    }
    void moveRight() {
        Shape tmp = current;
        tmp.pos.x++;
        if (!checkCollision(tmp)) current = tmp;
    }
    void moveDown() {
        Shape tmp = current;
        tmp.pos.y++;
        if (!checkCollision(tmp)) current = tmp;
        else {
            mergeShape();
            clearLines();
            spawn();
        }
    }
    void rotate() {
        Shape tmp = current;
        tmp.rotate();
        if (!checkCollision(tmp)) current = tmp;
    }

    // Draw board and current state
    void draw() {
        setCursor(0, 0);
        cout << "=== TETRIS ===   Score: " << score << "\n";
        cout << "Controls: A=Left D=Right W=Rotate S=Down Q=Quit K=Save L=Load\n\n";

        for (int i = 0; i < HEIGHT; i++) {
            cout << "|";
            for (int j = 0; j < WIDTH; j++) {
                int cell = board[i][j];
                // Check if current shape occupies this cell
                for (auto b : current.blocks) {
                    int x = current.pos.x + b.x;
                    int y = current.pos.y + b.y;
                    if (x == j && y == i) {
                        cell = current.color;
                        break;
                    }
                }
                if (cell != BLACK) {
                    SetConsoleTextAttribute(hConsole, cell);
                    cout << "[]";
                    SetConsoleTextAttribute(hConsole, WHITE);
                }
                else {
                    cout << " .";
                }
            }
            cout << "|\n";
        }

        for (int j = 0; j < WIDTH * 2 + 2; j++) cout << "-";
        cout << "\n";
    }

    // Save current game state to file
    void saveToFile(string filename) {
        ofstream fout(filename);
        if (!fout) return;

        fout << score << "\n";

        for (int i = 0; i < HEIGHT; i++) {
            for (int j = 0; j < WIDTH; j++) {
                fout << board[i][j] << " ";
            }
            fout << "\n";
        }

        fout << current.pos.x << " " << current.pos.y << " " << current.color << "\n";
        for (auto b : current.blocks) {
            fout << b.x << " " << b.y << "\n";
        }
        fout.close();
    }

    // Load game state from file
    void loadFromFile(string filename) {
        ifstream fin(filename);
        if (!fin) return;

        fin >> score;

        for (int i = 0; i < HEIGHT; i++)
            for (int j = 0; j < WIDTH; j++)
                fin >> board[i][j];

        fin >> current.pos.x >> current.pos.y >> current.color;
        current.blocks.clear();
        for (int k = 0; k < 4; k++) {
            Point b;
            fin >> b.x >> b.y;
            current.blocks.push_back(b);
        }
        fin.close();
    }
};

int main() {
    srand(time(0));
    Game game;
    int tick = 0;

    // Hide console cursor for cleaner look
    CONSOLE_CURSOR_INFO cursorInfo;
    GetConsoleCursorInfo(hConsole, &cursorInfo);
    cursorInfo.bVisible = false;
    SetConsoleCursorInfo(hConsole, &cursorInfo);

    // Main game loop
    while (!game.gameOver) {
        game.draw();

        // Handle keyboard input
        if (_kbhit()) {
            char cmd = _getch();
            if (cmd == 'a' || cmd == 'A') game.moveLeft();
            else if (cmd == 'd' || cmd == 'D') game.moveRight();
            else if (cmd == 's' || cmd == 'S') game.moveDown();
            else if (cmd == 'w' || cmd == 'W') game.rotate();
            else if (cmd == 'k' || cmd == 'K') game.saveToFile("save.txt");
            else if (cmd == 'l' || cmd == 'L') game.loadFromFile("save.txt");
            else if (cmd == 'q' || cmd == 'Q') break;
        }

        Sleep(50);
        tick++;
        if (tick % 6 == 0) {
            game.moveDown();
        }
    }

    // End of game message
    setCursor(0, HEIGHT + 5);
    cout << "=== GAME OVER ===\n";
    cout << "Your Score: " << game.score << "\n";
    return 0;
}
