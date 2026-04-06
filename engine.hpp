#pragma once
#include <locale.h>
#include <ncursesw/curses.h>
#include <stdlib.h>
#include <string>
#include <vector>


class Table {
private:
    std::vector<std::vector<std::string>> data = {{""}};
public:
    Table() {}

    std::string getCell(int y, int x) {
        return data[y][x];
    }

    void setCell(int y, int x, std::string value) {
        while (y >= data.size()) {
            data.push_back(std::vector<std::string> {});
        }
        while (x >= data[y].size()) {
            data[y].push_back("");
        }
        data[y][x] = value;
    }

    void render() {
        for (const auto& row: data) {
            for (const auto& cell: row) {
                addstr(cell.c_str());
                addstr(" | ");
            }
            addstr("\n");
        }
    }

};




void init() {
    setlocale(LC_ALL, "");
    initscr();
    use_default_colors();
    start_color();
    cbreak();
    noecho();
    keypad(stdscr, TRUE);
    curs_set(2);
    set_escdelay(10); 
    refresh();
}


void exit() {
    clear();
    endwin();
    std::exit(0);
}