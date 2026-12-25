bool Route::private_clip_line(float& x0, float& y0, float& x1, float& y1) const {
    float left = view_left;
    float right = bar_left;
    float bottom = view_bottom;
    float top = view_top;
    for (int step = 0; step < 8; step++) {
        int c0 = 0;
        int c1 = 0;
        if (x0 < left) {
            c0 |= 1;
        }
        if (x0 > right) {
            c0 |= 2;
        }
        if (y0 < bottom) {
            c0 |= 4;
        }
        if (y0 > top) {
            c0 |= 8;
        }
        if (x1 < left) {
            c1 |= 1;
        }
        if (x1 > right) {
            c1 |= 2;
        }
        if (y1 < bottom) {
            c1 |= 4;
        }
        if (y1 > top) {
            c1 |= 8;
        }
        if ((c0 | c1) == 0) {
            return true;
        }
        if ((c0 & c1) != 0) {
            return false;
        }
        int out = c0 != 0 ? c0 : c1;
        float x = x0;
        float y = y0;
        float dx = x1 - x0;
        float dy = y1 - y0;
        if ((out & 8) != 0 && dy != 0.0f) {
            x = x0 + dx * (top - y0) / dy;
            y = top;
        } else if ((out & 4) != 0 && dy != 0.0f) {
            x = x0 + dx * (bottom - y0) / dy;
            y = bottom;
        } else if ((out & 2) != 0 && dx != 0.0f) {
            y = y0 + dy * (right - x0) / dx;
            x = right;
        } else if (dx != 0.0f) {
            y = y0 + dy * (left - x0) / dx;
            x = left;
        } else {
            return false;
        }
        if (out == c0) {
            x0 = x;
            y0 = y;
        } else {
            x1 = x;
            y1 = y;
        }
    }
    return false;
}
