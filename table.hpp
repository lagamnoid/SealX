#pragma once
#include <ncursesw/curses.h>
#include <string>
#include <vector>
#include <cmath>
#include <numeric>
#include <unordered_map>
#include <map>
#include <functional>
#include <utility>
#include "utils.hpp"
#include "insert_buffer.hpp"
#include "parser.hpp"


const int MIN_WIDTH = 5;
const int MAX_WIDTH = 30;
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
    COMMAND,
    VISUAL
};


class Table {
private:
    std::string message;
    std::vector<std::vector<std::string>> data = {{""}};
    // std::vector<int> widths = {10, 15, 20, 15, 10, 20, 10, 10, 15, 20, 15, 10, 20, 10};
    std::vector<int> widths;
    std::map<std::pair<int, int>, std::string> expressions;
    // std::vector<int> widths = {10, 10, 10, 10, 10, 10, 10, 10, 10, 10, 10, 10, 10, 10};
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
    enum Mode mode = NORMAL;
    InsertBuffer ins_buf;
    bool redraw = false;
    std::unordered_map<enum Mode, std::unordered_map<int, std::function<void()>>> keybinds = {
        {NORMAL, 
            {
                {KEY_RESIZE, [this]() {this->resize(); }},
                {KEY_RIGHT, [this]() {this->arrow_right(); }},
                {KEY_LEFT, [this]() {this->arrow_left(); }},
                {KEY_UP, [this]() {this->arrow_up(); }},
                {KEY_DOWN, [this]() {this->arrow_down(); }},
                {'l', [this]() {this->arrow_right(); }},
                {'h', [this]() {this->arrow_left(); }},
                {'k', [this]() {this->arrow_up(); }},
                {'j', [this]() {this->arrow_down(); }},
                {'i', [this]() {this->modeToInsert(); }},
                {'I', [this]() {this->modeToInsert(); ins_buf.reset(); }},
                {27, []() {exit(); }},
                {10, [this]() {this->arrow_down(); }},
                {'\t', [this]() {this->arrow_right(); }},
                {'0', [this]() {this->sel_x = 0; arrow_left(); }},
                {'$', [this]() {this->sel_x = fits + scroll_x - 1; }},
                {'#', [this]() {this->sel_y = 0; arrow_up(); }},
                {'@', [this]() {this->sel_y = rows - offset_y - 1; }},
                {'+', [this]() {this->expandExpression(); }},
                {'[', [this]() {this->decWidth(sel_x); redraw = true; }},
                {']', [this]() {this->incWidth(sel_x); redraw = true; }},
                {'|', [this]() {this->mode = INSERT; }}
            }
        },
        {INSERT,
            {
                {KEY_RESIZE, [this]() {this->resize(); }},
                {KEY_RIGHT, [this]() {this->ins_buf.right(); }},
                {KEY_LEFT, [this]() {this->ins_buf.left(); }},
                {KEY_UP, [this]() {this->confirmInsert(); arrow_up(); }},
                {KEY_DOWN, [this]() {this->confirmInsert(); arrow_down(); }},
                {27, [this]() {this->confirmInsert(); }},
                {10, [this]() {this->confirmInsert(); }},
                {KEY_BACKSPACE, [this]() {this->ins_buf.deleteBefore(); }},
                {KEY_DC, [this]() {this->ins_buf.deleteAfter(); }},
                {KEY_ENTER, [this]() {this->confirmInsert(); }},
                {'\t', [this]() {this->confirmInsert(); arrow_right(); }},
                {'|', [this]() {this->mode = INSERT; }},
                {'|', [this]() {this->mode = INSERT; }},
                {'|', [this]() {this->mode = INSERT; }},
                {'|', [this]() {this->mode = INSERT; }}
            }
        }
    };
    std::unordered_map<std::string, ExprFunction> funcs = {
        {"sin", {1, [](const std::vector<double>& args) -> double {return std::sin(args[0]);}}}
    };
    Parser parser{funcs};
public:

    Table() {getmaxyx(stdscr, rows, cols);}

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
        return !(y >= data.size() || x >= data[y].size());
    }

    int widthOf(int x) {
        if (x >= widths.size()) {
            return cell_width;
        } else {
            return widths[x];
        }
    }
    
    std::string cellView(int y, int x) {
        if (!(inBounds(y, x)) && (mode != INSERT)) {
            return repeatChar(' ', widthOf(x));
        }
        std::string text;
        if (mode == INSERT) {
            text = ins_buf.content;
        } else {
            text = data[y][x];
        }
        if (text.length() > widthOf(x)) {
            return repeatChar('.', widthOf(x));
        }
        return pad_right(text, widthOf(x));
    }

    void update() {
        prev_x = sel_x;
        prev_y = sel_y;
        // fits = std::floor((cols - offset_x)/ cell_width);
        offset_x = std::to_string(scroll_y+cols-offset_y).length();
        int i = 0;
        int sum = 0;
        while (sum < cols - offset_x) {
            sum += widthOf(i + scroll_x);
            i++;
        }
        sum -= widthOf(i + scroll_x);
        i--;
        fits = i;
    }

    void arrow_right() {sel_x++;}

    void arrow_left() {if (sel_x > 0) sel_x--;}

    void arrow_up() {if (sel_y > 0) sel_y--;}

    void arrow_down() {sel_y++;}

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

    void resize() {
        clear();
        endwin();
        refresh();
        clear();
        getmaxyx(stdscr, rows, cols);
        redraw = true;
        renderAll();
        refresh();
    }

    void modeToInsert() {
        mode = INSERT;
        message = "";
        parser.error = "";
        if (inBounds(sel_y, sel_x)) {
            if (expressions.count({sel_y, sel_x})) {
                ins_buf.content = expressions[{sel_y, sel_x}];
                ins_buf.cursor = ins_buf.content.length();
            } else {
                ins_buf.content = data[sel_y][sel_x];
                ins_buf.cursor = ins_buf.content.length();
            }
        } else {
            ins_buf.content = "";
            ins_buf.cursor = 0;
        }
    }

    void getYXfromIdent(const std::string ident, int& y, int& x) {
        int pos = 0;

        while (pos < ident.length() && isName(ident[pos])) {
            pos++;
        }

        x = AZToDec(ident.substr(0, pos)) - 1;
        if (pos == ident.length()) {
            y = -1;
            return;
        }
        int start = pos;
        while (pos < ident.length() && isDigit(ident[pos])) {
            pos++;
        }
        
        if (pos != ident.length()) {
            parser.error = "Error: invalid cell address: " + ident;
            x = -1;
            return;
        }
        y = std::stoi(ident.substr(start, pos));
    }

    void confirmInsert() {
        if (ins_buf.content.size() > 1 && ins_buf.content[0] == '=') {
            std::string expression = ins_buf.content.substr(1);
            auto tokens = parser.tokenize(expression);
            int _y, _x;
            for (Token& t: tokens) {
                if (t.type == TokenType::IDENT) {
                    getYXfromIdent(t.value, _y, _x);
                    if (_y == -1 && _x == -1) continue;
                    if (_y == -1) {
                        _y = sel_y;
                    }
                    if (inBounds(_y, _x) && data[_y][_x] != "") {
                        t.type = TokenType::NUMBER;
                        message = data[_y][_x];
                        t.value = data[_y][_x];
                    } else {
                        parser.error = "Error: cell " + t.value + " is empty";
                    }
                }
            }   
            auto parsed = parser.parse(tokens);
            double res = parser.evaluate(parsed);
            if (parser.error.length()) {
                message = parser.error;
            } else {
                expressions[{sel_y, sel_x}] = ins_buf.content;
                setCell(sel_y, sel_x, normalizeNumber(std::to_string(res)));
            }
        } else {
            setCell(sel_y, sel_x, ins_buf.content);
        }
        ins_buf.reset(); 
        mode = NORMAL;
    }

    void expandExpression() {
        std::string expr = expressions[{sel_y, sel_x}];
        // while (inBounds(sel_y, sel_x)) {
        //     sel_y++;
        //     ins_buf.content = expr;
        //     confirmInsert();
        // }
        for (int i = 0; i < 3; i++) {
            sel_y++;
            ins_buf.content = expr;
            confirmInsert();
        }
        redraw = true;
    }

    void incWidth(int x) {
        while (x >= widths.size()) {
            widths.push_back(cell_width);
        }
        if (widths[x] < MAX_WIDTH) widths[x]++;
    }

    void decWidth(int x) {
        while (x >= widths.size()) {
            widths.push_back(cell_width);
        }
        if (widths[x] > MIN_WIDTH) widths[x]--;
    }

    void readInput(int ch) {
        if (keybinds[mode].count(ch)) {
            keybinds[mode][ch]();
        } else {
            if (mode == INSERT && (ch >= 32 && ch <= 127)) {
                ins_buf.typeChar((char)ch);
            }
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
            addstr((pad_center(decToAZ(i + 1 + scroll_x), widthOf(i + scroll_x))).c_str());
            attron(COLOR_SELECT);
        }
        attron(COLOR_NORMAL);
    }

    void renderStatus() {
        move(0, 0);
        clrtoeol();
        attron(COLOR_ALT);
        // printw("[Project 1]: {sheet1.csv}    (%s%d)", decToAZ(sel_x + 1).c_str(), sel_y);
        printw("%s", "[Project 1]: ");
        attron(COLOR_ALT_ALT);
        printw("%s", "{sheet1.csv}");
        attron(COLOR_NORMAL);
        printw("    (%s%d) -> ", decToAZ(sel_x + 1).c_str(), sel_y);

        if (mode == INSERT) {
            addstr(ins_buf.content.c_str());
        } else if (inBounds(sel_y, sel_x)) {
            addstr(data[sel_y][sel_x].c_str());
        }
        if (expressions.count({sel_y, sel_x})) {
            printw("    [%s]", expressions[{sel_y, sel_x}].c_str());
        }
        move(1, 0);
        clrtoeol();
        addstr(message.c_str());
    }

    void renderRowNumbers() {
        attron(COLOR_SELECT);
        for (int i = 0; i < rows - offset_y; i++) {
            if (i + scroll_y == sel_y) {
                attron(COLOR_NORMAL);
            }
            mvprintw(i + offset_y, 0, "%s", pad_left(std::to_string(i+scroll_y), offset_x).c_str());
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
            update();
            renderAll();
            redraw = false;
            return;
        }
        renderMisc();
        renderCell(sel_y, sel_x);
        renderCell(prev_y, prev_x);
    }

    int cellPos(int x) {
        // return 20;
        int loh = 0;
        for (int i = 0; i < x; i++) {
            loh += widthOf(i);
        }
        return loh;
    }

    void renderCell(int y, int x) {
        if (x - scroll_x >= fits || x < scroll_x) return;

        if (x == sel_x && y == sel_y) {
            attron(COLOR_SELECT);
        }
        move(y + offset_y - scroll_y, cellPos(x) - cellPos(scroll_x) + offset_x);
        addstr(cellView(y, x).c_str());
        // addstr(repeatChar(' ', widths[x + scroll_x]).c_str());
        if (x == sel_x && y == sel_y) {
            attron(COLOR_NORMAL);
            if (mode == INSERT) {
                int rel_c_pos = ins_buf.cursor <= widthOf(x) ? ins_buf.cursor: widthOf(x);
                move(y + offset_y - scroll_y, cellPos(x) - cellPos(scroll_x) + offset_x + rel_c_pos);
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
