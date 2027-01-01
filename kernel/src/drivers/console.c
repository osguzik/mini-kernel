#include "console.h"
#include "font.h"
#include "framebuffer.h"

#include <stdint.h>

static uint32_t cursor_x;
static uint32_t cursor_y;
static uint32_t console_cols;
static uint32_t console_rows;
static uint32_t fg_color;
static uint32_t bg_color;

static void console_newline(void) {
    cursor_x = 0;
    cursor_y++;
    if (cursor_y >= console_rows) {
        fb_scroll(FONT_HEIGHT, bg_color);
        cursor_y = console_rows - 1;
    }
}

void console_init(void) {
    console_cols = fb_width() / FONT_WIDTH;
    console_rows = fb_height() / FONT_HEIGHT;
    fg_color = fb_rgb(255, 255, 255);
    bg_color = fb_rgb(0, 0, 0);
    console_clear();
}

void console_clear(void) {
    cursor_x = 0;
    cursor_y = 0;
    fb_fillrect(0, 0, fb_width(), fb_height(), bg_color);
}

void console_putc(char c) {
    if (c == '\n') {
        console_newline();
    } else if (c == '\b') {
        if (cursor_x > 0) {
            cursor_x--;
            fb_drawchar(' ', cursor_x * FONT_WIDTH, cursor_y * FONT_HEIGHT, fg_color, bg_color);
        }
    } else {
        fb_drawchar(c, cursor_x * FONT_WIDTH, cursor_y * FONT_HEIGHT, fg_color, bg_color);
        cursor_x++;
        if (cursor_x >= console_cols) {
            console_newline();
        }
    }
}

void console_puts(const char *s) {
    for (uint32_t i = 0; s[i] != '\0'; i++) {
        console_putc(s[i]);
    }
}
