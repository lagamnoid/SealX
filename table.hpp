#pragma once
#include <locale.h>
#include <ncursesw/curses.h>
#include <stdlib.h>
#include <string>
#include <vector>
#include <cmath>
#include <numeric>
#include "utils.hpp"


const char FILL_CHAR = ' ';
const int MIN_WIDTH = 5;
const int cell_width = 10;
const auto COLOR_NORMAL = COLOR_PAIR(1);
const auto COLOR_SELECT = COLOR_PAIR(2);
const auto COLOR_ERROR = COLOR_PAIR(3);
const auto COLOR_MESSAGE = COLOR_PAIR(4);
const auto COLOR_ALT = COLOR_PAIR(5);
const auto COLOR_ALT_ALT = COLOR_PAIR(6);
const auto COLOR_INVERT = COLOR_PAIR(7);


class Table {
private:
    std::vector<std::vector<std::string>> data = {{""}};
public:
    int rows, cols;
    int sel_y = 0;
    int sel_x = 0;
    int prev_x = sel_x;
    int prev_y = sel_y;
    int offset_y = 3;
    int offset_x = 5;
    int scroll_y = 0;
    int scroll_x = 0;
    int fits = std::floor((cols - offset_x)/ cell_width) - 1;

    Table() {getmaxyx(stdscr, rows, cols);}

    std::string getCell(int y, int x) {
        return data[y][x];
    }

    std::string pad_right(const std::string& s, const int& len) {
        return s + std::string(len - s.length(), FILL_CHAR);
    }

    std::string pad_left(const std::string& s, const int& len) {
        return std::string(len - s.length(), FILL_CHAR) + s;
    }

    std::string pad_center(const std::string& s, int len) {
        int p_total = len - s.length();
        int p_left = p_total / 2;
        int p_right = p_total - p_left;
        return std::string(p_left, FILL_CHAR) + s + std::string(p_right, FILL_CHAR);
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
        if (y >= data.size() || x >= data[y].size()) {
            return repeatChar(' ', cell_width);
        }
        if (data[y][x].length() > cell_width) {
            return repeatChar('.', cell_width);
        }
        return pad_right(data[y][x], cell_width);
    }

    void update() {
        prev_x = sel_x;
        prev_y = sel_y;
        fits = std::floor((cols - offset_x)/ cell_width);
    }

    void readInput(int ch) {
        if (ch == KEY_RIGHT) {
            sel_x++;
            if (sel_x - scroll_x >= fits) {
                scroll_x++;
                renderAll();
            }
        } else if (ch == KEY_LEFT) {
            sel_x--;
            if (sel_x < 0) {
                sel_x = 0;
            }
            if (sel_x - scroll_x < 0) {
                scroll_x--;
                renderAll();
            }
        } else if (ch == KEY_DOWN) {
            sel_y++;
            if (sel_y - scroll_y >= rows - offset_y) {
                scroll_y++;
                renderAll();
            }
        } else if (ch == KEY_UP) {
            sel_y--;
            if (sel_y < 0) {
                sel_y = 0;
            }
            if (sel_y - scroll_y < 0) {
                scroll_y--;
                renderAll();
            }
        } else if (ch == KEY_BACKSPACE) {
            // 
        } else if (ch == 'f') {
            setCell(sel_y, sel_x, "qweqqweq");
        }
    }

    void renderColNames() {
        move(2, offset_x);
        clrtoeol();
        attron(COLOR_SELECT);
        for (int i = 0; i < fits; i++) {
            if (i + scroll_x == sel_x) {
                attron(COLOR_NORMAL);
            }
            addstr((pad_center(decToAZ(i + 1 + scroll_x), cell_width)).c_str());
            attron(COLOR_SELECT);
        }
        attron(COLOR_NORMAL);
    }

    void renderStatus() {
        move(0, 0);
        clrtoeol();
        printw("[lohman.csv]: {Sheet 1}    (%s%d)", decToAZ(sel_x + 1).c_str(), sel_y);
        move(1, 0);
        clrtoeol();
        if (sel_y >= data.size() || sel_x >= data[sel_y].size()) {
            return;
        }
        addstr(data[sel_y][sel_x].c_str());
    }

    void renderRowNumbers() {
        attron(COLOR_SELECT);
        int len = std::to_string(scroll_y+cols-offset_y).length();
        for (int i = 0; i < rows - offset_y; i++) {
            if (i + scroll_y == sel_y) {
                attron(COLOR_NORMAL);
            }
            mvprintw(i + offset_y, 0, "%s", pad_left(std::to_string(i+scroll_y), len).c_str());
            attron(COLOR_SELECT);
        }
        attron(COLOR_NORMAL);
    }

    void renderMisc() {
        renderStatus();
        renderColNames();
        renderRowNumbers();
    }

    void render() {
        renderMisc();
        renderCell(sel_y, sel_x);
        renderCell(prev_y, prev_x);
    }

    void renderCell(int y, int x) {
        if (x - scroll_x >= fits || x < scroll_x)return;

        if (x == sel_x && y == sel_y) {
            attron(COLOR_SELECT);
        }
        mvprintw(y + offset_y - scroll_y, (x-scroll_x)*cell_width + offset_x, "%s", cellView(y, x).c_str());
        if (x == sel_x && y == sel_y) {
            attron(COLOR_NORMAL);
        }
    }
 
    void renderAll() {
        renderMisc();
        for (int y = 0; y < rows - offset_y; y++) {
            for (int x = 0; x < fits; x++) {
                renderCell(y, x);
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
    curs_set(0);
    set_escdelay(10);
    init_pair(1, COLOR_WHITE, -1);
    // init_pair(2, COLOR_BLACK, COLOR_WHITE);
    init_pair(2, COLOR_BLACK, COLOR_CYAN);
    init_pair(3, COLOR_WHITE, COLOR_RED);
    init_pair(4, COLOR_BLACK, COLOR_MAGENTA);
    init_pair(5, COLOR_BLACK, COLOR_GREEN);
    init_pair(6, COLOR_BLACK, COLOR_YELLOW);
    init_pair(6, COLOR_BLACK, COLOR_WHITE);
    refresh();
}


void exit() {
    clear();
    endwin();
    std::exit(0);
}