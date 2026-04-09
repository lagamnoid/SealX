//
//
//     _____            _  __   __
//    /  ___|          | | \ \ / /
//    \ `--.  ___  __ _| |  \ V / 
//     `--. \/ _ \/ _` | |  /   \ 
//    /\__/ /  __/ (_| | | / /^\ \
//    \____/ \___|\__,_|_| \/   \/
//                                
//
//       _____            __   _  __
//      / ___/___  ____ _/ /  | |/ /
//      \__ \/ _ \/ __ `/ /   |   / 
//     ___/ /  __/ /_/ / /   /   |  
//    /____/\___/\__,_/_/   /_/|_|  
//                                  
//
//      ____             _  __  __
//     / ___|  ___  __ _| | \ \/ /
//     \___ \ / _ \/ _` | |  \  / 
//      ___) |  __/ (_| | |  /  \ 
//     |____/ \___|\__,_|_| /_/\_\
//                                
// If you see '=' anywhere, RUN


#include <locale.h>
#include <ncursesw/curses.h>
#include "engine.hpp"


int main() {
    init();

    int ch;
    refresh();

    Table table;
    table.setCell(0, 0, "hhh");
    table.setCell(0, 1, "as");
    table.setCell(0, 2, "4545");
    table.setCell(0, 5, "frfrfrf");
    table.setCell(0, 10, "herdllo");
    table.setCell(1, 0, "123");
    table.setCell(1, 1, "eeeee");
    table.setCell(2, 1, "eeeee");
    table.setCell(3, 1, "eeeee");
    table.setCell(4, 1, "eeeee");
    table.setCell(5, 1, "eeeee");
    table.setCell(6, 1, "eeeee");
    table.setCell(7, 1, "eeeee");
    table.setCell(8, 1, "eeeee");
    table.setCell(9, 1, "eeeee");
    table.setCell(10, 1, "eeeee");
    table.setCell(11, 1, "eeeee");
    table.setCell(12, 1, "eeeee");
    table.setCell(13, 1, "eeeee");
    table.setCell(14, 1, "eeeee");
    clear();
    table.render();
    refresh();
    while ((ch = getch()) != 27) {
        table.prev_x = table.sel_x;
        table.prev_y = table.sel_y;
        if (ch == KEY_RIGHT) {
            table.sel_x++;
        } else if (ch == KEY_LEFT) {
            table.sel_x--;
            if (table.sel_x < 0) {
                table.sel_x = 0;
            }
        } else if (ch == KEY_DOWN) {
            table.sel_y++;
        } else if (ch == KEY_UP) {
            table.sel_y--;
            if (table.sel_y < 0) {
                table.sel_y = 0;
            }
        } else if (ch == KEY_BACKSPACE) {
            // board.erase();
        } else if (ch == 'f') {
            table.setCell(table.sel_y, table.sel_x, "qweqqweq");
        }
        // clear();
        table.derolok();
        refresh();
    }
    exit();
    return 0;
}
