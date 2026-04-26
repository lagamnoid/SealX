struct Pointer {
    int x = 0;
    int y = 0;
    int prev_x = 0;
    int prev_y = 0;
    int scroll_y = 0;
    int scroll_x = 0;
    bool need_redraw = false;

    void right() {x++;}

    void left() {if (x > 0) x--;}

    void up() {if (y > 0) y--;}

    void down() {y++;}

    void savePrev() {
        prev_x = x;
        prev_y = y;
    }

    void updateScroll(int rows, int offset_y, int fits) {
        need_redraw = false;
        if (x - scroll_x >= fits) {
            scroll_x -= fits - (x - scroll_x) - 1;
            need_redraw = true;
        }
        if (x - scroll_x < 0) {
            scroll_x -= 0 - (x - scroll_x);
            need_redraw = true;
        }
        if (y - scroll_y < 0) {
            scroll_y -= 0 - (y - scroll_y);
            need_redraw = true;
        }
        if (y - scroll_y >= rows - offset_y) {
            scroll_y -= rows - offset_y - (y - scroll_y) - 1;
            need_redraw = true;
        }
    }
};