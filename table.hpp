#pragma once
#include <ncursesw/curses.h>
#include <string>
#include <vector>
#include <cmath>
#include <numeric>
#include <unordered_map>
#include <functional>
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


enum Mode {
    NORMAL,
    INSERT,
    COMMAND
};


class Table {
private:
    std::vector<std::vector<std::string>> data = {{""}};
    int rows, cols;
    int sel_y = 0;
    int sel_x = 0;
    int prev_x = sel_x;
    int prev_y = sel_y;
    int offset_y = 3;
    int offset_x = 5;
    int scroll_y = 0;
    int scroll_x = 0;
    int ins_cursor = 0;
    std::string ins_content = "";
    int fits = std::floor((cols - offset_x)/ cell_width) - 1;
    enum Mode mode = NORMAL;
    bool redraw = false;
    std::unordered_map<enum Mode, std::unordered_map<int, std::function<void()>>> keybinds = {
        {NORMAL, 
            {
                {KEY_RIGHT, [this]() {this->arrow_right(); }},
                {KEY_LEFT, [this]() {this->arrow_left(); }},
                {KEY_UP, [this]() {this->arrow_up(); }},
                {KEY_DOWN, [this]() {this->arrow_down(); }},
                {'i', [this]() {this->mode = INSERT; ins_content = inBounds(sel_y, sel_x) ? data[sel_y][sel_x] : "";}},
                {27, []() {exit(); }},
                {KEY_ENTER, [this]() {this->arrow_down(); }},
                {'0', [this]() {this->sel_x = 0; arrow_left();}},
                {'$', [this]() {this->sel_x = fits + scroll_x - 1; }},
                {'|', [this]() {this->mode = INSERT; }},
                {'|', [this]() {this->mode = INSERT; }},
                {'|', [this]() {this->mode = INSERT; }},
                {'|', [this]() {this->mode = INSERT; }},
                {'|', [this]() {this->mode = INSERT; }},
                {'|', [this]() {this->mode = INSERT; }}
            }
        },
        {INSERT,
            {
                {KEY_RIGHT, [this]() {this->ins_right(); }},
                {KEY_LEFT, [this]() {this->ins_left(); }},
                {KEY_UP, [this]() {this->confirmInsert(); arrow_up(); }},
                {KEY_DOWN, [this]() {this->confirmInsert(); arrow_down(); }},
                {27, [this]() {this->confirmInsert(); }},
                {KEY_ENTER, [this]() {this->confirmInsert(); }},
                {'|', [this]() {this->mode = INSERT; }},
                {'|', [this]() {this->mode = INSERT; }},
                {'|', [this]() {this->mode = INSERT; }},
                {'|', [this]() {this->mode = INSERT; }},
                {'|', [this]() {this->mode = INSERT; }},
                {'|', [this]() {this->mode = INSERT; }},
                {'|', [this]() {this->mode = INSERT; }},
                {'|', [this]() {this->mode = INSERT; }}
            }
        }
    };
public:

    Table() {getmaxyx(stdscr, rows, cols);}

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

    void setCell(int y, int x, std::string value) {
        while (y >= data.size()) {
            data.push_back(std::vector<std::string> {});
        }
        while (x >= data[y].size()) {
            data[y].push_back("");
        }
        data[y][x] = value;
    }

    bool inBounds(int y, int x) {
        return (y >= data.size() || x >= data[y].size());
    }

    std::string cellView(int y, int x) {
        if ((inBounds(y, x)) && (mode != INSERT)) {
            return repeatChar(' ', cell_width);
        }
        std::string text;
        if (mode == INSERT) {
            text = ins_content;
        } else {
            text = data[y][x];
        }
        if (text.length() > cell_width) {
            return repeatChar('.', cell_width);
        }
        return pad_right(text, cell_width);
    }

    void update() {
        prev_x = sel_x;
        prev_y = sel_y;
        fits = std::floor((cols - offset_x)/ cell_width);
    }

    void arrow_right() {
        sel_x++;
    }

    void arrow_left() {
        if (sel_x > 0) sel_x--;
    }

    void arrow_up() {
        if (sel_y > 0) sel_y--;
    }

    void arrow_down() {
        sel_y++;
    }

    void updateScroll() {
        if (sel_x - scroll_x >= fits) {
            scroll_x -= fits - (sel_x - scroll_x) - 1;
            redraw = true;
        }
        if (sel_x - scroll_x < 0) {
            scroll_x -= 0 - (sel_x - scroll_x);
            redraw = true;
        }
        if (sel_y - scroll_y < 0) {
            scroll_y -= 0 - (sel_y - scroll_y);
            redraw = true;
        }
        if (sel_y - scroll_y >= rows - offset_y) {
            scroll_y -= rows - offset_y - (sel_y - scroll_y) - 1;
            redraw = true;
        }
    }

    void ins_right() {
        ins_cursor++;
        if (ins_cursor > ins_content.length() - 1) {
            ins_cursor = ins_content.length() - 1;
        }
    }

    void ins_left() {
        ins_cursor--;
        if (ins_cursor < 0) {
            ins_cursor = 0;
        }
    }

    void typeChar(char c) {
        ins_content.insert(ins_content.begin() + ins_cursor, c);
        ins_cursor++;
    }

    void confirmInsert() {
        setCell(sel_y, sel_x, ins_content);
        ins_content = "";
        ins_cursor = 0; 
        mode = NORMAL;
    }

    void readInput(int ch) {
        if (keybinds[mode].count(ch)) {
            keybinds[mode][ch]();
        } else {
            if (mode == INSERT) {
                typeChar((char)ch);
            }
        }
        // } else if (ch == 'f') {
        //     setCell(sel_y, sel_x, "qweqqweq");
        // }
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
        printw("[Project 1]: {sheet1.csv}    (%s%d)", decToAZ(sel_x + 1).c_str(), sel_y);
        move(1, 0);
        clrtoeol();
        if (mode == INSERT) {
            addstr(ins_content.c_str());
            return;
        } 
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
        if (redraw) {
            renderAll();
            redraw = false;
            return;
        }
        renderMisc();
        renderCell(sel_y, sel_x);
        renderCell(prev_y, prev_x);
    }

    void renderCell(int y, int x) {
        if (x - scroll_x >= fits || x < scroll_x)return;

        if (x == sel_x && y == sel_y) {
            attron(COLOR_SELECT);
        }
        move(y + offset_y - scroll_y, (x-scroll_x)*cell_width + offset_x);
        addstr(cellView(y, x).c_str());
        if (x == sel_x && y == sel_y) {
            attron(COLOR_NORMAL);
            if (mode == INSERT) {
                move(y + offset_y - scroll_y, (x-scroll_x)*cell_width + offset_x + ins_cursor);
                curs_set(1);
            } else curs_set(0);
        }
    }
 
    void renderAll() {
        renderMisc();
        for (int y = 0; y < rows - offset_y; y++) {
            for (int x = 0; x < fits; x++) {
                renderCell(scroll_y + y, scroll_x + x);
            }
            addstr("\n");
        }
    }

};
