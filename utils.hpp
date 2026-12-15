#pragma once
#include <string>
#include <cmath>
#include <algorithm>
#include <ncurses.h>
#include <stdlib.h>
#include <locale.h>
#include <fstream>


const char FILL_CHAR = ' ';


std::vector<std::string> parseLine(const std::string& line) {
    int pos = 0;
    std::string temp = "";
    std::vector<std::string> res;
    while (pos < line.length()) {
        if (line[pos] == ';') {
            res.push_back(temp);
            temp = "";
        } else {
            temp += line[pos];
        }
        pos++;
    }
    return res;
}


void loadCSV(const std::string& filename, std::vector<std::vector<std::string>>& data) {
    data.clear();
    std::ifstream file(filename);
    std::string line;
    while (std::getline(file, line)) {
        data.push_back(parseLine(line));
    }
    file.close();
}


void saveCSV(const std::string& filename, std::vector<std::vector<std::string>>& data) {
    std::ofstream file(filename);
    std::string line;
    for (const auto& row: data) {
        line = "";
        for (const auto& el: row) {
            line += el + ";";
        }
        file << line << "\n";
    }
    file.close();
}

std::vector<std::string> split(std::string str, char sep) {
    std::vector<std::string> res = {};
    int i = 0;
    std::string s = "";
    while (i < str.length()) {
        if (str[i] != sep) {
            s += str[i];
        } else {
            res.push_back(s);
            s = "";
        }
        i++;
    }
    if (s != "") {
        res.push_back(s);
    }
    return res;
}

bool isDigit(char ch) {
    return 48 <= ch && ch <= 57 ? true: false;
}


bool isName(char ch) {
    return 65 <= ch && ch <= 90 ||
           97 <= ch && ch <= 122 ? true: false;
}


std::string normalizeNumber(const std::string& s) {
    if (s.empty()) return s;

    size_t pp = s.find('.');
    if (pp == std::string::npos) return s;
    
    size_t pos = s.length() - 1;
    while (pos > pp && s[pos] == '0') {
        pos--;
    }
    if (pos == pp) {
        return s.substr(0, pp);
    }
    return s.substr(0, pos + 1);
}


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
    init_pair(2, COLOR_BLACK, COLOR_BLUE);
    // init_pair(2, COLOR_BLACK, COLOR_MAGENTA);
    // init_pair(2, COLOR_BLACK, COLOR_GREEN);
    // init_pair(2, COLOR_BLACK, COLOR_YELLOW);
    // init_pair(2, COLOR_BLACK, COLOR_WHITE);
    init_pair(3, COLOR_WHITE, COLOR_RED);
    init_pair(4, COLOR_MAGENTA, -1);
    init_pair(5, COLOR_GREEN, -1);
    init_pair(6, COLOR_YELLOW, -1);
    init_pair(7, COLOR_BLACK, COLOR_WHITE);
    init_pair(8, COLOR_BLACK, COLOR_GREEN);

    refresh();
}


void exit() {
    clear();
    endwin();
    std::exit(0);
}
