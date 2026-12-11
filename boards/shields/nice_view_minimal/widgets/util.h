/*
 * nice-view-minimal - drawing helpers
 * Based on ZMK's nice_view shield (MIT, The ZMK Contributors)
 * SPDX-License-Identifier: MIT
 */

#pragma once

#include <lvgl.h>
#include <zmk/endpoints.h>

/* The panel is 160x68 landscape. We draw in portrait 68x68 blocks and rotate. */
#define NVM_CANVAS_SIZE 68

#define NVM_BG (IS_ENABLED(CONFIG_NICE_VIEW_MINIMAL_INVERTED) ? lv_color_black() : lv_color_white())
#define NVM_FG (IS_ENABLED(CONFIG_NICE_VIEW_MINIMAL_INVERTED) ? lv_color_white() : lv_color_black())

void nvm_rotate_canvas(lv_obj_t *canvas, lv_color_t cbuf[]);
void nvm_fill(lv_obj_t *canvas, int x, int y, int w, int h, lv_color_t color);
void nvm_box(lv_obj_t *canvas, int x, int y, int w, int h);
void nvm_dashed_box(lv_obj_t *canvas, int x, int y, int w, int h);
void nvm_hline(lv_obj_t *canvas, int x, int y, int w);
void nvm_bar(lv_obj_t *canvas, int x, int y, int w, int h, uint8_t percent);
void nvm_text(lv_obj_t *canvas, int x, int y, int w, const lv_font_t *font,
              lv_text_align_t align, lv_color_t color, const char *text);
