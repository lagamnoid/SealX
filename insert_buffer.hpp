#include <string>


class InsertBuffer {
public:
    std::string content = "";
    int cursor = 0;

    InsertBuffer() {}

    void right() {
        if (cursor < content.length()) cursor++;
    }

    void left() {
        if (cursor > 0)  cursor--;
    }

    void typeChar(char c) {
        content.insert(content.begin() + cursor, c);
        cursor++;
    }

    void deleteBefore() {
        if (cursor == 0) return;
        content.erase(cursor - 1, 1);
        cursor--;
    }

    void deleteAfter() {
        if (cursor == content.size()) return;
        content.erase(cursor, 1);
    }

    void reset() {
        content = "";
        cursor = 0;
    }






};

