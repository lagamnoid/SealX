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
#include <string>
#include <vector>
#include <ncursesw/curses.h>
#include "table.hpp"
#include <fstream>


int main(int argc, char* argv[]) {
    init();

    int ch;
    refresh();

    Table table;
    if (argc == 2) {
        std::string filename(argv[1]);
        std::vector<std::string> args = {"lohmanoid", filename};
        table.load(args);
    }
    clear();
    table.updateBefore();
    table.renderAll();
    refresh();
    // while ((ch = getch()) != 27) {
    while (1) {
        ch = getch();
        table.updateBefore();
        table.readInput(ch);
        table.updateAfter();
        table.render();
        refresh();
    }
    exit();
    return 0;
}
