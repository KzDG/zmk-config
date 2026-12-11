/*
 * nice-view-minimal - right (peripheral) screen
 * SPDX-License-Identifier: MIT
 */

#pragma once

#include <lvgl.h>
#include <zephyr/kernel.h>
#include "util.h"

struct nvm_peripheral_state {
    uint8_t battery;
    bool charging;
    bool connected;
};

struct zmk_widget_status {
    sys_snode_t node;
    lv_obj_t *obj;
    lv_color_t cbuf[NVM_CANVAS_SIZE * NVM_CANVAS_SIZE];
    struct nvm_peripheral_state state;
};

int zmk_widget_status_init(struct zmk_widget_status *widget, lv_obj_t *parent);
lv_obj_t *zmk_widget_status_obj(struct zmk_widget_status *widget);
