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
#include "pointer.hpp"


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


enum class Mode {
    NORMAL,
    INSERT,
    COMMAND,
    VISUAL
};


class Table {
private:
    std::string filename = "";
    std::string message;
    bool error = false;
    std::vector<std::vector<std::string>> data = {{""}};
    std::vector<int> widths;
    std::map<std::pair<int, int>, std::string> expressions;
    int rows, cols;
    // int pointer.y = 0;
    // int sel_x = 0;
    // int prev_x = sel_x;
    // int prev_y = pointer.y;
    // int scroll_y = 0;
    // int scroll_x = 0;
    Pointer pointer;
    int offset_y = 3;
    int offset_x = 5;
    int fits = 0;
    Mode mode = Mode::NORMAL;
    InsertBuffer ins_buf;
    bool redraw = false;
    std::unordered_map<Mode, std::unordered_map<int, std::function<void()>>> keybinds = {
        {Mode::NORMAL, 
            {
                {KEY_RESIZE, [this]() {this->resize(); }},
                {KEY_RIGHT, [this]() {this->pointer.right(); }},
                {KEY_LEFT, [this]() {this->pointer.left(); }},
                {KEY_UP, [this]() {this->pointer.up(); }},
                {KEY_DOWN, [this]() {this->pointer.down(); }},
                {'l', [this]() {this->pointer.right(); }},
                {'h', [this]() {this->pointer.left(); }},
                {'k', [this]() {this->pointer.up(); }},
                {'j', [this]() {this->pointer.down(); }},
                {'i', [this]() {this->modeToInsert(); }},
                {'I', [this]() {this->modeToInsert(); if (expressions.count({pointer.y, pointer.x})) expressions.erase({pointer.y, pointer.x}); ins_buf.reset(); }},
                // {27, []() {exit(); }},
                {10, [this]() {this->pointer.down(); }},
                {'\t', [this]() {this->pointer.right(); }},
                {'0', [this]() {this->pointer.x = 0; pointer.left(); }},
                {'$', [this]() {this->pointer.x = fits + pointer.scroll_x - 1; }},
                {'#', [this]() {this->pointer.y = 0; pointer.up(); }},
                {'@', [this]() {this->pointer.y = rows - offset_y - 1; }},
                {'+', [this]() {this->expandExpression(); }},
                {'[', [this]() {this->decWidth(pointer.x); redraw = true; }},
                {']', [this]() {this->incWidth(pointer.x); redraw = true; }},
                {':', [this]() {this->modeToCommand(); }}
            }
        },
        {Mode::INSERT,
            {
                {KEY_RESIZE, [this]() {this->resize(); }},
                {KEY_RIGHT, [this]() {this->ins_buf.right(); }},
                {KEY_LEFT, [this]() {this->ins_buf.left(); }},
                {KEY_UP, [this]() {this->confirmInsert(); pointer.up(); }},
                {KEY_DOWN, [this]() {this->confirmInsert(); pointer.down(); }},
                {27, [this]() {this->confirmInsert(); }},
                {10, [this]() {this->confirmInsert(); }},
                {KEY_BACKSPACE, [this]() {this->ins_buf.deleteBefore(); }},
                {KEY_DC, [this]() {this->ins_buf.deleteAfter(); }},
                {KEY_ENTER, [this]() {this->confirmInsert(); }},
                {'\t', [this]() {this->confirmInsert(); pointer.right(); }},
                {'|', [this]() {this->mode = Mode::INSERT; }},
                {'|', [this]() {this->mode = Mode::INSERT; }},
                {'|', [this]() {this->mode = Mode::INSERT; }},
                {'|', [this]() {this->mode = Mode::INSERT; }}
            }
        },
        {Mode::COMMAND, 
            {
                {KEY_RESIZE, [this]() {this->resize(); }},
                {KEY_RIGHT, [this]() {this->ins_buf.right(); }},
                {KEY_LEFT, [this]() {this->ins_buf.left(); }},
                {KEY_UP, []() {}},
                {KEY_DOWN, []() {}},
                {27, [this]() {this->ins_buf.reset(); mode = Mode::NORMAL;}},
                {10, [this]() {this->confirmCommand(); }},
                {KEY_BACKSPACE, [this]() {this->ins_buf.deleteBefore(); }},
                {KEY_DC, [this]() {this->ins_buf.deleteAfter(); }},
                {KEY_ENTER, [this]() {this->confirmCommand(); }},
                {'\t', []() {}},
                {'|', [this]() {this->mode = Mode::INSERT; }},
                {'|', [this]() {this->mode = Mode::INSERT; }},
                {'|', [this]() {this->mode = Mode::INSERT; }},
                {'|', [this]() {this->mode = Mode::INSERT; }}
            }
        }
    };
    std::unordered_map<std::string, std::function<void(const std::vector<std::string>&)>> commands = {
        {":q", [](const std::vector<std::string>& args) {exit(); }},
        {":q!", [](const std::vector<std::string>& args) {exit(); }},
        {":echo", [this](const std::vector<std::string>& args) {this->echo(args.at(1)); }},
        {":w", [this](const std::vector<std::string>& args) {this->write(args); }},
        {":e", [this](const std::vector<std::string>& args) {this->load(args); }},
        {":wq", [this](const std::vector<std::string>& args) {this->write(args); exit(); }},
    };
    std::unordered_map<std::string, ExprFunction> funcs = {
        {"sin", {1, [](const std::vector<double>& args) -> double {return std::sin(args[0]); }}},
        {"cos", {1, [](const std::vector<double>& args) -> double {return std::cos(args[0]); }}},
        {"tan", {1, [](const std::vector<double>& args) -> double {return std::tan(args[0]); }}},
        {"max", {2, [](const std::vector<double>& args) -> double {return std::max(args[0], args[1]); }}},
        {"min", {3, [](const std::vector<double>& args) -> double {return std::min(args[0], args[1]); }}}
    };
    Parser parser{funcs};
public:

    Table() {getmaxyx(stdscr, rows, cols); updateBefore(); }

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
        if (!(inBounds(y, x)) && (mode != Mode::INSERT)) {
            return repeatChar(' ', widthOf(x));
        }
        std::string text;
        if (mode == Mode::INSERT) {
            text = ins_buf.content;
        } else {
            text = data[y][x];
        }
        if (text.length() > widthOf(x)) {
            return text.substr(0, widthOf(x) - 3) + repeatChar('.', 3);
        }
        return pad_right(text, widthOf(x));
    }

    void updateBefore() {
        pointer.savePrev();
        offset_x = std::to_string(pointer.scroll_y+cols-offset_y).length();
        int i = 0;
        int sum = 0;
        while (sum < cols - offset_x) {
            sum += widthOf(i + pointer.scroll_x);
            i++;
        }
        sum -= widthOf(i + pointer.scroll_x);
        i--;
        fits = i;
    }

    void updateAfter() {
        pointer.updateScroll(rows, offset_y, fits);
        redraw = redraw || pointer.need_redraw;
    }

    // void updateScroll() {
    //     if (sel_x - scroll_x >= fits) {
    //         scroll_x -= fits - (sel_x - scroll_x) - 1;
    //         redraw = true;
    //     }
    //     if (sel_x - scroll_x < 0) {
    //         scroll_x -= 0 - (sel_x - scroll_x);
    //         redraw = true;
    //     }
    //     if (pointer.y - scroll_y < 0) {
    //         scroll_y -= 0 - (pointer.y - scroll_y);
    //         redraw = true;
    //     }
    //     if (pointer.y - scroll_y >= rows - offset_y) {
    //         scroll_y -= rows - offset_y - (pointer.y - scroll_y) - 1;
    //         redraw = true;
    //     }
    // }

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

    void resetMessage() {
        message = "";
        parser.error = "";
        error = false;
    }

    void modeToInsert() {
        mode = Mode::INSERT;
        resetMessage();
        if (inBounds(pointer.y, pointer.x)) {
            if (expressions.count({pointer.y, pointer.x})) {
                ins_buf.content = expressions[{pointer.y, pointer.x}];
                ins_buf.cursor = ins_buf.content.length();
            } else {
                ins_buf.content = data[pointer.y][pointer.x];
                ins_buf.cursor = ins_buf.content.length();
            }
        } else {
            ins_buf.reset();
        }
    }

    void modeToCommand() {
        mode = Mode::COMMAND;
        resetMessage();
        ins_buf.reset();
        ins_buf.typeChar(':');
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
                        _y = pointer.y;
                    }
                    if (inBounds(_y, _x) && data[_y][_x] != "") {
                        t.type = TokenType::NUMBER;
                        // message = data[_y][_x];
                        t.value = data[_y][_x];
                    } else {
                        expressions[{pointer.y, pointer.x}] = ins_buf.content;
                        parser.error = "Error: cell " + t.value + " is empty";
                        ins_buf.reset();
                        mode = Mode::NORMAL;
                        return;
                    }
                }
            }   
            auto parsed = parser.parse(tokens);
            double res = parser.evaluate(parsed);
            if (parser.error.length()) {
                raise(parser.error);
            } else {
                expressions[{pointer.y, pointer.x}] = ins_buf.content;
                setCell(pointer.y, pointer.x, normalizeNumber(std::to_string(res)));
            }
        } else {
            setCell(pointer.y, pointer.x, ins_buf.content);
        }
        ins_buf.reset();
        mode = Mode::NORMAL;
    }

    void confirmCommand() {
        if (ins_buf.content.size() > 1 && ins_buf.content[0] == ':') {
            const auto args = split(ins_buf.content, ' ');
            if (commands.count(args[0])) {
                commands[args[0]](args);
            } else {
                raise("Unknown command '" + ins_buf.content + "'");
            }
        }
        mode = Mode::NORMAL;
    }

    void expandExpression() {
        std::string expr = expressions[{pointer.y, pointer.x}];
        // while (inBounds(pointer.y, pointer.x)) {
        //     pointer.y++;
        //     ins_buf.content = expr;
        //     confirmInsert();
        // }
        for (int i = 0; i < 3; i++) {
            pointer.y++;
            ins_buf.content = expr;
            confirmInsert();
        }
        redraw = true;
    }

    void echo(const std::string& str) {
        message = str;
        error = false;
    }

    void raise(const std::string& str) {
        message = str;
        error = true;
    }

    void write(const std::vector<std::string>& args) {
        if (args.size() == 1) {
            if (filename.length() != 0) {
                saveCSV(filename, data);
                echo("Saved as " + filename);
            } else {
                raise("Error: no filename specified");
            }
        } else {
            saveCSV(args.at(1), data);
            echo("Saved as " + args.at(1));
        }
    }

    void load(const std::vector<std::string>& args) {
        if (args.size() != 2) {
            raise("Error: invalid arguments");
            return;
        }
        loadCSV(args.at(1), data);
        filename = args.at(1);
        redraw = true;
        echo("Editing " + args.at(1));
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
            if ((mode == Mode::INSERT || mode == Mode::COMMAND) && (ch >= 32 && ch <= 127)) {
                ins_buf.typeChar((char)ch);
            }
        }
    }

    void renderColNames() {
        move(2, offset_x);
        clrtoeol();
        attron(COLOR_SELECT);
        for (int i = 0; i < fits; i++) {
            if (i + pointer.scroll_x == pointer.x) {
                attron(COLOR_NORMAL);
            }
            addstr((pad_center(decToAZ(i + 1 + pointer.scroll_x), widthOf(i + pointer.scroll_x))).c_str());
            attron(COLOR_SELECT);
        }
        attron(COLOR_NORMAL);
    }

    void renderStatus() {
        move(0, 0);
        clrtoeol();
        attron(COLOR_ALT);
        if (filename.length() != 0) 
            printw("[%s]", filename.c_str());
        else 
            addstr("[No name]");
        attron(COLOR_NORMAL);
        printw("    (%s%d) -> ", decToAZ(pointer.x + 1).c_str(), pointer.y);

        if (mode == Mode::INSERT) {
            addstr(ins_buf.content.c_str());
        } else if (inBounds(pointer.y, pointer.x)) {
            addstr(data[pointer.y][pointer.x].c_str());
        }
        if (expressions.count({pointer.y, pointer.x})) {
            printw("    [%s]", expressions[{pointer.y, pointer.x}].c_str());
        }
        move(1, 0);
        clrtoeol();
            if (mode == Mode::COMMAND) {
            addstr(ins_buf.content.c_str());
        } else {
            if (error)
                attron(COLOR_ERROR);
            else
                attron(COLOR_MESSAGE);
            addstr(message.c_str());
            attron(COLOR_NORMAL);
        }
    }

    void renderRowNumbers() {
        attron(COLOR_SELECT);
        for (int i = 0; i < rows - offset_y; i++) {
            if (i + pointer.scroll_y == pointer.y) {
                attron(COLOR_NORMAL);
            }
            mvprintw(i + offset_y, 0, "%s", pad_left(std::to_string(i+pointer.scroll_y), offset_x).c_str());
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
            // updateBefore();
            renderAll();
            redraw = false;
            return;
        }
        renderMisc();
        renderCell(pointer.y, pointer.x);
        renderCell(pointer.prev_y, pointer.prev_x);
    }

    int cellPos(int x) {
        int loh = 0;
        for (int i = 0; i < x; i++) {
            loh += widthOf(i);
        }
        return loh;
    }

    void renderCell(int y, int x) {
        if (x - pointer.scroll_x >= fits || x < pointer.scroll_x) return;

        if (x == pointer.x && y == pointer.y) {
            attron(COLOR_SELECT);
        }
        move(y + offset_y - pointer.scroll_y, cellPos(x) - cellPos(pointer.scroll_x) + offset_x);
        addstr(cellView(y, x).c_str());
        // addstr(repeatChar(' ', widths[x + scroll_x]).c_str());
        if (x == pointer.x && y == pointer.y) {
            attron(COLOR_NORMAL);
            if (mode == Mode::INSERT) {
                int rel_c_pos = ins_buf.cursor <= widthOf(x) ? ins_buf.cursor: widthOf(x);
                move(y + offset_y - pointer.scroll_y, cellPos(x) - cellPos(pointer.scroll_x) + offset_x + rel_c_pos);
                curs_set(1);
            } else if (mode == Mode::COMMAND) {
                move(1, ins_buf.cursor);
                curs_set(1);
            } else curs_set(0);
        }
    }
 
    void renderAll() {
        renderMisc();
        for (int y = 0; y < rows - offset_y; y++) {
            for (int x = 0; x < fits; x++) {
                renderCell(pointer.scroll_y + y, pointer.scroll_x + x);
            }
            addstr("\n");
        }
    }

};
