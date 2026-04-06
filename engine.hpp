#pragma once
#include <locale.h>
#include <ncursesw/curses.h>
#include <stdlib.h>
#include <string>
#include <vector>
#include <cmath>


const char FILL_CHAR = ' ';


class Table {
private:
    std::vector<std::vector<std::string>> data = {{""}};
    int max_width = 0;
public:
    int rows, cols;
    int selected_y = 0;
    int selected_x = 0;
    Table() {getmaxyx(stdscr, rows, cols);}

    std::string getCell(int y, int x) {
        return data[y][x];
    }

    std::string pad_right(const std::string& s, const int& len) {
        return s + std::string(len - s.length(), FILL_CHAR);
    }

    std::string repeatChar(const char& c, const int& times) {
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
        if (value.length() > max_width)
            max_width = value.length();
    }

    void render() {
        for (const auto& row: data) {
            std::string seg = repeatString("─", max_width);
            int fits = std::floor(cols / (max_width + 1));
            addstr("┼");
            for (int i = 0; i < fits; i++) {
                addstr(seg.c_str());
                addstr("┼");
            }
            addstr(repeatString("─", cols - fits * (max_width + 1) - 1).c_str());
            // addstr("\n");
            addstr("│");

            int i = 0;
            for (const auto& cell: row) {
                if (i >= fits) break;
                addstr(pad_right(cell, max_width).c_str());
                addstr("│");
                i++;
            }
            int val = (fits - 1 - row.size());
            if (!((fits * (max_width + 1)) == cols)) val++;
            for (int i = 0; i < val; i++) {
                addstr(repeatChar(FILL_CHAR, max_width).c_str());
                addstr("│");
            }
            if (row.size() <= fits) {
                addstr(repeatChar(FILL_CHAR, cols - fits * (max_width + 1) - 1).c_str());
            } else {
                addstr(pad_right(row[fits], max_width).substr(0, cols - fits * (max_width + 1) - 1).c_str());
            }
            // addstr("┼");
            // for (int i = 0; i < fits; i++) {
            //     addstr(repeatString("─", max_width).c_str());
            //     addstr("┼");
            // }
            // addstr("\n");
        }
        // std::string seg = repeatString("─", max_width);
        // int fits = std::floor(cols / (max_width + 1));
        // addstr("└");
        // for (int i = 0; i < fits; i++) {
        //     addstr(seg.c_str());
        //     addstr("┴");
        // }
        // addstr(repeatString("─", cols - fits * (max_width + 1) - 1).c_str());
    }

    void updateMaxWidth() {
        int w = 0;
        for (const auto& row: data) {
            for (const auto& cell: row) {
                if (w < cell.length())
                    w = cell.length();
            }
        }
        max_width = w;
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