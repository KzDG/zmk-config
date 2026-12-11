/*
 * nice-view-minimal - left (central) screen
 * SPDX-License-Identifier: MIT
 */

#pragma once

#include <lvgl.h>
#include <zephyr/kernel.h>
#include "util.h"

#define NVM_MAX_PROFILES 5

struct nvm_central_state {
    uint8_t battery;
    bool charging;
    uint8_t peripheral_battery;
    bool peripheral_battery_valid;
    struct zmk_endpoint_instance selected_endpoint;
    int active_profile_index;
    bool active_profile_connected;
    bool active_profile_bonded;
    bool profiles_bonded[NVM_MAX_PROFILES];
    uint8_t layer_index;
    const char *layer_label;
    uint8_t mods;
    uint8_t wpm;
};

struct zmk_widget_status {
    sys_snode_t node;
    lv_obj_t *obj;
    lv_color_t cbuf[NVM_CANVAS_SIZE * NVM_CANVAS_SIZE];
    lv_color_t cbuf2[NVM_CANVAS_SIZE * NVM_CANVAS_SIZE];
    lv_color_t cbuf3[NVM_CANVAS_SIZE * NVM_CANVAS_SIZE];
    struct nvm_central_state state;
};

int zmk_widget_status_init(struct zmk_widget_status *widget, lv_obj_t *parent);
lv_obj_t *zmk_widget_status_obj(struct zmk_widget_status *widget);
