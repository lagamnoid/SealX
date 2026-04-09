#pragma once
#include <locale.h>
#include <ncursesw/curses.h>
#include <stdlib.h>
#include <string>
#include <vector>
#include <cmath>
#include <numeric>


const char FILL_CHAR = ' ';
const int MIN_WIDTH = 5;
const int cell_width = 10;
const auto COLOR_NORMAL = COLOR_PAIR(1);
const auto COLOR_SELECT = COLOR_PAIR(2);
const auto COLOR_ERROR = COLOR_PAIR(3);
const auto COLOR_MESSAGE = COLOR_PAIR(4);


class Table {
private:
    std::vector<std::vector<std::string>> data = {{""}};
public:
    int rows, cols;
    int sel_y = 0;
    int sel_x = 0;
    int prev_x = 0;
    int prev_y = 0;
    Table() {getmaxyx(stdscr, rows, cols);}

    std::string getCell(int y, int x) {
        return data[y][x];
    }

    std::string pad_right(const std::string& s, const int& len) {
        return s + std::string(len - s.length(), FILL_CHAR);
    }

    std::string repeatChar(const char& c, const int& times) {
        if (times < 0) return std::string(1, '=');
        return std::string(times, c);
    }

    std::string repeatString(const std::string& s, const int& n) {
        std::string s1 = s;      
        for (int i = 1; i < n; i++)
            s1 += s;
        return s1;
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

    std::string cellView(int y, int x) {
        if (y >= data.size() || x > data[y].size()) {
            return repeatChar('+', cell_width);
        }
        if (data[y][x].length() > cell_width) {
            return repeatChar('.', cell_width);
        }
        return pad_right(data[y][x], cell_width);
    }

    void render() {
        clear();
        for (int y = 0; y < data.size(); y++) {
            int fits = std::floor(cols / (cell_width));
            // addstr("\n");

            for (int x = 0; x < data[y].size(); x++) {
                if (x >= fits) break;
                if (x == sel_x && y == sel_y) {
                    attron(COLOR_SELECT);
                }
                addstr(cellView(y, x).c_str());
                if (x == sel_x && y == sel_y) {
                    attron(COLOR_PAIR(1));
                }
            }
            addstr("\n");
            // int val = (fits - 1 - row.size());
            // if (!((fits * (cell_width + 1)) == cols)) val++;
            // for (int i = 0; i < val; i++) {
            //     addstr(repeatChar(FILL_CHAR, cell_width).c_str());
            //     addstr("│");
            // }
            // if (row.size() <= fits) {
            //     addstr(repeatChar(FILL_CHAR, cols - fits * (cell_width + 1) - 1).c_str());
            // } else {
            //     addstr(pad_right(row[fits], cell_width).substr(0, cols - fits * (cell_width + 1) - 1).c_str());
            // }
            // addstr("┼");
            // for (int i = 0; i < fits; i++) {
            //     addstr(repeatString("─", cell_width).c_str());
            //     addstr("┼");
            // }
            // addstr("\n");
        }
        // std::string seg = repeatString("─", cell_width);
        // int fits = std::floor(cols / (cell_width + 1));
        // addstr("└");
        // for (int i = 0; i < fits; i++) {
        //     addstr(seg.c_str());
        //     addstr("┴");
        // }
        // addstr(repeatString("─", cols - fits * (cell_width + 1) - 1).c_str());
    }

    // void derolok() {
    //     std::string s = "";
    //     int fits = std::floor(cols / (cell_width + 1));
    //     int i = 0;
    //     for (const auto& cell: data[sel_y]) {
    //         if (i >= fits) break;
    //         if (i == sel_x) {
    //             // s += 
    //         }
    //         s += pad_right(cell, cell_width);
    //         i++;
    //     }
    //     int val = (fits - 1 - data[sel_y].size());
    //     if (!((fits * (cell_width + 1)) == cols)) val++;
    //     for (int i = 0; i < val; i++) {
    //         s += repeatChar(FILL_CHAR, cell_width);
    //     }
    //     if (data[sel_y].size() <= fits) {
    //         s += repeatChar(FILL_CHAR, cols - fits * (cell_width + 1) - 1);
    //     } else {
    //         s += pad_right(data[sel_y][fits], cell_width).substr(0, cols - fits * (cell_width + 1) - 1);
    //     }
    //     s += "\n";

    //     mvprintw(sel_y, 0, "%s", s.c_str());
    // }

    void derolok() {
        renderCell(sel_y, sel_x);
        renderCell(prev_y, prev_x);
        // int fits = std::floor(cols / (cell_width + 1));
        // for (int x = 0; x < data[sel_y].size(); x++) {
        //     if (x >= fits) break;
        //     if (x == sel_x) {
        //         attron(COLOR_SELECT);
        //     }
        //     addstr(cellView(sel_y, x).c_str());
        //     if (x == sel_x) {
        //         attron(COLOR_NORMAL);
        //     }
        // }
        // addstr("\n");
    }

    void renderCell(int y, int x) {
        if (x == sel_x && y == sel_y) {
            attron(COLOR_SELECT);
        }
        mvprintw(y, x*cell_width, "%s", cellView(y, x).c_str());
        if (x == sel_x && y == sel_y) {
            attroff(COLOR_SELECT);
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
    curs_set(0);
    set_escdelay(10);
    init_pair(1, COLOR_WHITE, -1);
    // init_pair(2, COLOR_BLACK, COLOR_WHITE);
    init_pair(2, COLOR_BLACK, COLOR_BLUE);
    init_pair(3, COLOR_BLACK, COLOR_RED);
    init_pair(4, COLOR_BLACK, COLOR_MAGENTA);
    refresh();
}


void exit() {
    clear();
    endwin();
    std::exit(0);
}