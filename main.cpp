// #include "engine.hpp"
// #include <unistd.h>
// #include <termios.h>
// #include <sys/ioctl.h>
// #include <cstdio>
// #include <cstdlib>

// termios oldt;
// std::string original_color;

// void start() {
//     tcgetattr(STDIN_FILENO, &oldt);
//     original_color = "\033[0m";
//     termios newt = oldt;
//     newt.c_lflag &= ~(ICANON | ECHO);
//     tcsetattr(STDIN_FILENO, TCSANOW, &newt);
// }


// void exit() {
//     tcsetattr(STDIN_FILENO, TCSANOW, &oldt);
//     std::cout << "\033[0m";
//     std::cout << "\033[2J\033[H";
//     std::system("clear");
//     std::cout.flush();
//     std::exit(0);
// }


// int main(int argc, char *argv[]) {
//     start();

//     char c;
//     std::cout << "\033[J\033[H";
//     while(1) {
//         c = getchar();
//         std::cout << c;
//         if (c == 27) {exit();}
//     }
    

//     exit();
//     return 0;
// }
#include <locale.h>
#include <ncursesw/curses.h>
#include "engine.hpp"


int main() {
    init();

    init_pair(1, COLOR_WHITE, -1);
    init_pair(2, COLOR_BLACK, COLOR_WHITE);
    init_pair(3, COLOR_BLACK, COLOR_GREEN);
    init_pair(4, COLOR_GREEN, -1);
    int ch;
    refresh();

    Table table;
    table.setCell(0, 0, "hhh");
    table.setCell(0, 1, "asdadasdasd");
    table.setCell(0, 2, "4545");
    table.setCell(0, 5, "frfrfrf");
    table.setCell(1, 0, "123");
    table.setCell(1, 1, "eeeee");
    while ((ch = getch()) != 27) {
        clear();
        if (ch == KEY_RIGHT) {
            // board.move(1);
        } else if (ch == KEY_LEFT) {
            // board.move(3);
        } else if (ch == KEY_DOWN) {
            // board.move(0);
        } else if (ch == KEY_UP) {
            // board.move(2);
        } else if (ch == KEY_BACKSPACE) {
            // board.erase();
        } else if (ch == 'd') {
            addstr("Hell");
        }
        table.render();
        refresh();
    }
    exit();
    return 0;
}
