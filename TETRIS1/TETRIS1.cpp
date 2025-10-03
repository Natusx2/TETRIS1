#include <iostream>
#include <vector>
#include <conio.h>
#include <windows.h>
#include <ctime>
#include <fstream>   // бібліотека для роботи з файлами
using namespace std;

// Розміри ігрового поля
const int WIDTH = 10;
const int HEIGHT = 20;

// Кольори (Windows Console)
enum Colors {
    BLACK = 0, BLUE = 1, GREEN = 2, CYAN = 3,
    RED = 4, MAGENTA = 5, YELLOW = 6, WHITE = 7,
    GRAY = 8, LIGHTBLUE = 9, LIGHTGREEN = 10,
    LIGHTCYAN = 11, LIGHTRED = 12, LIGHTMAGENTA = 13,
    LIGHTYELLOW = 14, BRIGHTWHITE = 15
};

// Робота з консоллю
HANDLE hConsole = GetStdHandle(STD_OUTPUT_HANDLE);

// Функція переміщення курсора у консоль
void setCursor(int x, int y) {
    COORD coord;
    coord.X = x;
    coord.Y = y;
    SetConsoleCursorPosition(hConsole, coord);
}

// Координати точки (для фігур)
struct Point {
    int x, y;
};

// Опис усіх 7 фігур Тетрісу
vector<vector<Point>> tetromino = {
    {{0,0},{1,0},{0,1},{1,1}},       // O
    {{0,0},{-1,0},{1,0},{2,0}},      // I
    {{0,0},{-1,0},{1,0},{0,1}},      // T
    {{0,0},{1,0},{0,1},{-1,1}},      // Z
    {{0,0},{-1,0},{0,1},{1,1}},      // S
    {{0,0},{-1,0},{1,0},{-1,1}},     // L
    {{0,0},{-1,0},{1,0},{1,1}}       // J
};

// Кольори для кожної фігури
int colors[7] = { YELLOW, CYAN, MAGENTA, GREEN, RED, LIGHTBLUE, LIGHTMAGENTA };

// Клас фігури
struct Shape {
    vector<Point> blocks; // координати блоків відносно центру
    int color;            // колір фігури
    Point pos;            // позиція на полі

    // Конструктор (створює випадкову фігуру)
    Shape() {
        int id = rand() % tetromino.size();
        blocks = tetromino[id];
        color = colors[id];
        pos = { WIDTH / 2, 0 }; // старт по центру
    }

    // Поворот фігури (90°)
    void rotate() {
        for (auto& b : blocks) {
            int tmp = b.x;
            b.x = -b.y;
            b.y = tmp;
        }
    }
};

// Основний клас гри
struct Game {
    int board[HEIGHT][WIDTH]; // поле (клітинки з кольором або BLACK)
    Shape current;            // поточна фігура
    bool gameOver = false;    // чи закінчилась гра
    int score = 0;            // рахунок

    // Конструктор (очищає поле)
    Game() {
        for (int i = 0;i < HEIGHT;i++)
            for (int j = 0;j < WIDTH;j++)
                board[i][j] = BLACK;
        current = Shape();
    }

    // Перевірка зіткнень фігури з межами чи іншими блоками
    bool checkCollision(Shape s) {
        for (auto b : s.blocks) {
            int nx = s.pos.x + b.x;
            int ny = s.pos.y + b.y;
            if (nx < 0 || nx >= WIDTH || ny >= HEIGHT) return true; // вихід за межі
            if (ny >= 0 && board[ny][nx] != BLACK) return true;     // блок зайнятий
        }
        return false;
    }

    // Додає фігуру у поле (фіксує її)
    void mergeShape() {
        for (auto b : current.blocks) {
            int x = current.pos.x + b.x;
            int y = current.pos.y + b.y;
            if (y >= 0) board[y][x] = current.color;
        }
    }

    // Видаляє заповнені лінії та додає бали
    void clearLines() {
        for (int i = HEIGHT - 1;i >= 0;i--) {
            bool full = true;
            for (int j = 0;j < WIDTH;j++)
                if (board[i][j] == BLACK) full = false;
            if (full) {
                // Зсуваємо рядки вниз
                for (int k = i;k > 0;k--)
                    for (int j = 0;j < WIDTH;j++)
                        board[k][j] = board[k - 1][j];
                // Верхній рядок очищаємо
                for (int j = 0;j < WIDTH;j++) board[0][j] = BLACK;
                score += 100;
                i++; // перевіряємо ряд знову
            }
        }
    }

    // Створює нову фігуру
    void spawn() {
        current = Shape();
        if (checkCollision(current)) gameOver = true;
    }

    // Керування рухом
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
            mergeShape();   // фіксуємо фігуру
            clearLines();   // перевіряємо лінії
            spawn();        // нова фігура
        }
    }
    void rotate() {
        Shape tmp = current;
        tmp.rotate();
        if (!checkCollision(tmp)) current = tmp;
    }

    // Малювання поля у консоль
    void draw() {
        setCursor(0, 0);
        cout << "=== TETRIS ===   Score: " << score << "\n";
        cout << "Controls: A=Left D=Right W=Rotate S=Down Q=Quit K=Save L=Load\n\n";

        for (int i = 0;i < HEIGHT;i++) {
            cout << "|";
            for (int j = 0;j < WIDTH;j++) {
                int cell = board[i][j];
                // малюємо поточну фігуру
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
                    cout << "[]"; // блок
                    SetConsoleTextAttribute(hConsole, WHITE);
                }
                else {
                    cout << " ."; // порожнє місце
                }
            }
            cout << "|\n";
        }
        // нижня межа
        for (int j = 0;j < WIDTH * 2 + 2;j++) cout << "-";
        cout << "\n";
    }

    // ======= ЗБЕРЕЖЕННЯ ГРИ У ФАЙЛ =======
    void saveToFile(string filename) {
        ofstream fout(filename);
        if (!fout) return;

        fout << score << "\n"; // зберігаємо рахунок

        // поле
        for (int i = 0; i < HEIGHT; i++) {
            for (int j = 0; j < WIDTH; j++) {
                fout << board[i][j] << " ";
            }
            fout << "\n";
        }

        // поточна фігура
        fout << current.pos.x << " " << current.pos.y << " " << current.color << "\n";
        for (auto b : current.blocks) {
            fout << b.x << " " << b.y << "\n";
        }
        fout.close();
    }

    // ======= ЗАВАНТАЖЕННЯ ГРИ З ФАЙЛА =======
    void loadFromFile(string filename) {
        ifstream fin(filename);
        if (!fin) return;

        fin >> score;

        // поле
        for (int i = 0; i < HEIGHT; i++)
            for (int j = 0; j < WIDTH; j++)
                fin >> board[i][j];

        // поточна фігура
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

    // Ховаємо курсор у консолі
    CONSOLE_CURSOR_INFO cursorInfo;
    GetConsoleCursorInfo(hConsole, &cursorInfo);
    cursorInfo.bVisible = false;
    SetConsoleCursorInfo(hConsole, &cursorInfo);

    // Основний цикл гри
    while (!game.gameOver) {
        game.draw();

        // Керування клавішами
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

        Sleep(50); // затримка
        tick++;
        if (tick % 6 == 0) { // автоматичне падіння фігури
            game.moveDown();
        }
    }

    setCursor(0, HEIGHT + 5);
    cout << "=== GAME OVER ===\n";
    cout << "Your Score: " << game.score << "\n";
    return 0;
}
