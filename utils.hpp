#include <string>
#include <cmath>
#include <algorithm>
#include <ncurses.h>
#include <stdlib.h>
#include <locale.h>


std::string decToAZ(int num) {
    std::string res;
    int rem;
    while (num > 0) {
        num -= 1;
        rem = num % 26;
        res += (char) (((int)'A') + rem);
        num = std::floor(num / 26);
    }
    std::reverse(res.begin(), res.end());
    return res;
}


int AZToDec(const std::string& num) {
    int res = 0;
    for (const auto& c: num) {
        res = res * 26 + ((int)c - (int)'A' + 1);
    }
    return res;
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
    init_pair(3, COLOR_WHITE, COLOR_RED);
    init_pair(4, COLOR_BLACK, COLOR_MAGENTA);
    init_pair(5, COLOR_BLACK, COLOR_GREEN);
    init_pair(6, COLOR_BLACK, COLOR_YELLOW);
    init_pair(7, COLOR_BLACK, COLOR_WHITE);
    refresh();
}


void exit() {
    clear();
    endwin();
    std::exit(0);
}