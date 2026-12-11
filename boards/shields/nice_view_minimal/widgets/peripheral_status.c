/*
 * nice-view-minimal - right (peripheral) screen
 *
 * Portrait layout, 68 x 160 px:
 *   top (y 0-67)    : battery percentage, bar, link to the left half
 *   below (y 68-159): your 1-bit picture (widgets/art.c, made by tools/make_art.py)
 *
 * Based on ZMK's nice_view shield (MIT, The ZMK Contributors)
 * SPDX-License-Identifier: MIT
 */

#include <stdio.h>
#include <zephyr/kernel.h>

#include <zephyr/logging/log.h>
LOG_MODULE_DECLARE(zmk, CONFIG_ZMK_LOG_LEVEL);

#include <zmk/battery.h>
#include <zmk/display.h>
#include <zmk/event_manager.h>
#include <zmk/events/battery_state_changed.h>
#include <zmk/events/split_peripheral_status_changed.h>
#include <zmk/events/usb_conn_state_changed.h>
#include <zmk/split/bluetooth/peripheral.h>
#include <zmk/usb.h>
#include <zmk/ble.h>

#include "peripheral_status.h"

LV_IMG_DECLARE(nvm_art);

static sys_slist_t widgets = SYS_SLIST_STATIC_INIT(&widgets);

static void draw_top(lv_obj_t *widget, lv_color_t cbuf[],
                     const struct nvm_peripheral_state *state) {
    lv_obj_t *canvas = lv_obj_get_child(widget, 1); /* child 0 is the picture */
    nvm_fill(canvas, 0, 0, NVM_CANVAS_SIZE, NVM_CANVAS_SIZE, NVM_BG);

    char text[8];
    snprintf(text, sizeof(text), "%u%%%s", state->battery, state->charging ? "+" : "");
    nvm_text(canvas, 0, 8, NVM_CANVAS_SIZE, &lv_font_montserrat_18, LV_TEXT_ALIGN_CENTER, NVM_FG,
             text);
    nvm_bar(canvas, 14, 32, 40, 4, state->battery);
    nvm_text(canvas, 0, 44, NVM_CANVAS_SIZE, &lv_font_unscii_8, LV_TEXT_ALIGN_CENTER, NVM_FG,
             state->connected ? "LINKED" : "NO LINK");

    nvm_rotate_canvas(canvas, cbuf);
}

/* ---------- battery ---------- */

struct nvm_battery_state {
    uint8_t level;
    bool usb_present;
};

static void battery_update_cb(struct nvm_battery_state state) {
    struct zmk_widget_status *widget;
    SYS_SLIST_FOR_EACH_CONTAINER(&widgets, widget, node) {
        widget->state.battery = state.level;
        widget->state.charging = state.usb_present;
        draw_top(widget->obj, widget->cbuf, &widget->state);
    }
}

static struct nvm_battery_state battery_get_state(const zmk_event_t *eh) {
    const struct zmk_battery_state_changed *ev = as_zmk_battery_state_changed(eh);
    return (struct nvm_battery_state){
        .level = (ev != NULL) ? ev->state_of_charge : zmk_battery_state_of_charge(),
#if IS_ENABLED(CONFIG_USB_DEVICE_STACK)
        .usb_present = zmk_usb_is_powered(),
#endif
    };
}

ZMK_DISPLAY_WIDGET_LISTENER(widget_nvm_battery, struct nvm_battery_state, battery_update_cb,
                            battery_get_state)
ZMK_SUBSCRIPTION(widget_nvm_battery, zmk_battery_state_changed);
#if IS_ENABLED(CONFIG_USB_DEVICE_STACK)
ZMK_SUBSCRIPTION(widget_nvm_battery, zmk_usb_conn_state_changed);
#endif

/* ---------- link to the left half ---------- */

struct nvm_link_state {
    bool connected;
};

static void link_update_cb(struct nvm_link_state state) {
    struct zmk_widget_status *widget;
    SYS_SLIST_FOR_EACH_CONTAINER(&widgets, widget, node) {
        widget->state.connected = state.connected;
        draw_top(widget->obj, widget->cbuf, &widget->state);
    }
}

static struct nvm_link_state link_get_state(const zmk_event_t *_eh) {
    return (struct nvm_link_state){.connected = zmk_split_bt_peripheral_is_connected()};
}

ZMK_DISPLAY_WIDGET_LISTENER(widget_nvm_link, struct nvm_link_state, link_update_cb,
                            link_get_state)
ZMK_SUBSCRIPTION(widget_nvm_link, zmk_split_peripheral_status_changed);

/* ---------- setup ---------- */

int zmk_widget_status_init(struct zmk_widget_status *widget, lv_obj_t *parent) {
    widget->obj = lv_obj_create(parent);
    lv_obj_set_size(widget->obj, 160, 68);

    /* Picture first, so the status block draws on top of it */
    lv_obj_t *art = lv_img_create(widget->obj);
    lv_img_set_src(art, &nvm_art);
    lv_obj_align(art, LV_ALIGN_TOP_LEFT, 0, 0);

    lv_obj_t *top = lv_canvas_create(widget->obj);
    lv_obj_align(top, LV_ALIGN_TOP_RIGHT, 0, 0);
    lv_canvas_set_buffer(top, widget->cbuf, NVM_CANVAS_SIZE, NVM_CANVAS_SIZE,
                         LV_IMG_CF_TRUE_COLOR);

    sys_slist_append(&widgets, &widget->node);
    widget_nvm_battery_init();
    widget_nvm_link_init();

    return 0;
}

lv_obj_t *zmk_widget_status_obj(struct zmk_widget_status *widget) { return widget->obj; }
