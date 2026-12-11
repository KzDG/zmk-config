/*
 * nice-view-minimal - drawing helpers
 * Based on ZMK's nice_view shield (MIT, The ZMK Contributors)
 * SPDX-License-Identifier: MIT
 */

#include <string.h>
#include <zephyr/kernel.h>
#include "util.h"

void nvm_rotate_canvas(lv_obj_t *canvas, lv_color_t cbuf[]) {
    static lv_color_t cbuf_tmp[NVM_CANVAS_SIZE * NVM_CANVAS_SIZE];
    memcpy(cbuf_tmp, cbuf, sizeof(cbuf_tmp));
    lv_img_dsc_t img;
    img.data = (void *)cbuf_tmp;
    img.header.cf = LV_IMG_CF_TRUE_COLOR;
    img.header.w = NVM_CANVAS_SIZE;
    img.header.h = NVM_CANVAS_SIZE;

    lv_canvas_fill_bg(canvas, NVM_BG, LV_OPA_COVER);
    lv_canvas_transform(canvas, &img, 900, LV_IMG_ZOOM_NONE, -1, 0, NVM_CANVAS_SIZE / 2,
                        NVM_CANVAS_SIZE / 2, true);
}

void nvm_fill(lv_obj_t *canvas, int x, int y, int w, int h, lv_color_t color) {
    if (w <= 0 || h <= 0) {
        return;
    }
    lv_draw_rect_dsc_t dsc;
    lv_draw_rect_dsc_init(&dsc);
    dsc.bg_color = color;
    lv_canvas_draw_rect(canvas, x, y, w, h, &dsc);
}

void nvm_box(lv_obj_t *canvas, int x, int y, int w, int h) {
    nvm_fill(canvas, x, y, w, h, NVM_FG);
    nvm_fill(canvas, x + 1, y + 1, w - 2, h - 2, NVM_BG);
}

void nvm_dashed_box(lv_obj_t *canvas, int x, int y, int w, int h) {
    for (int i = 0; i < w; i += 4) {
        int len = MIN(2, w - i);
        nvm_fill(canvas, x + i, y, len, 1, NVM_FG);
        nvm_fill(canvas, x + i, y + h - 1, len, 1, NVM_FG);
    }
    for (int i = 0; i < h; i += 4) {
        int len = MIN(2, h - i);
        nvm_fill(canvas, x, y + i, 1, len, NVM_FG);
        nvm_fill(canvas, x + w - 1, y + i, 1, len, NVM_FG);
    }
}

void nvm_hline(lv_obj_t *canvas, int x, int y, int w) { nvm_fill(canvas, x, y, w, 1, NVM_FG); }

void nvm_bar(lv_obj_t *canvas, int x, int y, int w, int h, uint8_t percent) {
    nvm_box(canvas, x, y, w, h);
    int inner = (w - 2) * MIN(percent, 100) / 100;
    nvm_fill(canvas, x + 1, y + 1, inner, h - 2, NVM_FG);
}

void nvm_text(lv_obj_t *canvas, int x, int y, int w, const lv_font_t *font,
              lv_text_align_t align, lv_color_t color, const char *text) {
    lv_draw_label_dsc_t dsc;
    lv_draw_label_dsc_init(&dsc);
    dsc.color = color;
    dsc.font = font;
    dsc.align = align;
    lv_canvas_draw_text(canvas, x, y, w, &dsc, text);
}
