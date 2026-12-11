/*
 * nice-view-minimal - left (central) screen
 *
 * Portrait layout, 68 x 160 px, drawn as three 68x68 blocks:
 *   top    (y 0-67)   : Bluetooth profile boxes, profile name, left battery
 *   middle (y 68-135) : right battery, layer name
 *   bottom (y 136-159): modifiers C S A G, words per minute
 *
 * Based on ZMK's nice_view shield (MIT, The ZMK Contributors)
 * SPDX-License-Identifier: MIT
 */

#include <ctype.h>
#include <stdio.h>
#include <string.h>
#include <zephyr/kernel.h>

#include <zephyr/logging/log.h>
LOG_MODULE_DECLARE(zmk, CONFIG_ZMK_LOG_LEVEL);

#include <zmk/battery.h>
#include <zmk/display.h>
#include <zmk/event_manager.h>
#include <zmk/events/battery_state_changed.h>
#include <zmk/events/ble_active_profile_changed.h>
#include <zmk/events/endpoint_changed.h>
#include <zmk/events/keycode_state_changed.h>
#include <zmk/events/layer_state_changed.h>
#include <zmk/events/usb_conn_state_changed.h>
#include <zmk/keys.h>
#include <zmk/usb.h>
#include <zmk/ble.h>
#include <zmk/endpoints.h>
#include <zmk/keymap.h>

#if IS_ENABLED(CONFIG_NICE_VIEW_MINIMAL_SHOW_WPM)
#include <zmk/events/wpm_state_changed.h>
#include <zmk/wpm.h>
#endif

#if IS_ENABLED(CONFIG_ZMK_SPLIT_BLE_CENTRAL_BATTERY_LEVEL_FETCHING)
#include <zmk/split/central.h>
#endif

#include "status.h"

static sys_slist_t widgets = SYS_SLIST_STATIC_INIT(&widgets);

static const char *profile_names[NVM_MAX_PROFILES] = {
    CONFIG_NICE_VIEW_MINIMAL_PROFILE_1_NAME, CONFIG_NICE_VIEW_MINIMAL_PROFILE_2_NAME,
    CONFIG_NICE_VIEW_MINIMAL_PROFILE_3_NAME, CONFIG_NICE_VIEW_MINIMAL_PROFILE_4_NAME,
    CONFIG_NICE_VIEW_MINIMAL_PROFILE_5_NAME,
};

/* ---------- drawing ---------- */

static void draw_battery_row(lv_obj_t *canvas, int y, const char *label, uint8_t level,
                             bool valid, bool charging) {
    char text[8];
    char name[4];

    snprintf(name, sizeof(name), "%s%s", label, charging ? "+" : "");
    nvm_text(canvas, 4, y + 4, 24, &lv_font_unscii_8, LV_TEXT_ALIGN_LEFT, NVM_FG, name);

    if (valid) {
        snprintf(text, sizeof(text), "%u%%", level);
    } else {
        strcpy(text, "--");
    }
    nvm_text(canvas, 4, y, 60, &lv_font_montserrat_14, LV_TEXT_ALIGN_RIGHT, NVM_FG, text);
    nvm_bar(canvas, 4, y + 18, 60, 4, valid ? level : 0);
}

static void draw_top(lv_obj_t *widget, lv_color_t cbuf[], const struct nvm_central_state *state) {
    lv_obj_t *canvas = lv_obj_get_child(widget, 0);
    nvm_fill(canvas, 0, 0, NVM_CANVAS_SIZE, NVM_CANVAS_SIZE, NVM_BG);

    /* Profile boxes */
    const int count = CONFIG_NICE_VIEW_MINIMAL_PROFILE_COUNT;
    const int gap = 3;
    const int box_w = (60 - (count - 1) * gap) / count;
    const bool usb = state->selected_endpoint.transport == ZMK_TRANSPORT_USB;
    const lv_font_t *digit_font = count > 3 ? &lv_font_unscii_8 : &lv_font_montserrat_14;
    const int digit_y = count > 3 ? 8 : 4;

    for (int i = 0; i < count; i++) {
        int x = 4 + i * (box_w + gap);
        bool active = !usb && i == state->active_profile_index;
        char digit[2] = {(char)('1' + i), '\0'};

        if (active) {
            nvm_fill(canvas, x, 3, box_w, 18, NVM_FG);
        } else if (state->profiles_bonded[i]) {
            nvm_box(canvas, x, 3, box_w, 18);
        } else {
            nvm_dashed_box(canvas, x, 3, box_w, 18);
        }
        nvm_text(canvas, x, digit_y, box_w, digit_font, LV_TEXT_ALIGN_CENTER,
                 active ? NVM_BG : NVM_FG, digit);
    }

    /* Name of the active device, or what the link is doing */
    char name[12];
    if (usb) {
        strcpy(name, "USB");
    } else if (!state->active_profile_bonded) {
        strcpy(name, "PAIRING");
    } else {
        int idx = CLAMP(state->active_profile_index, 0, NVM_MAX_PROFILES - 1);
        snprintf(name, sizeof(name), "%.8s%s", profile_names[idx],
                 state->active_profile_connected ? "" : " ?");
    }
    nvm_text(canvas, 0, 26, NVM_CANVAS_SIZE, &lv_font_unscii_8, LV_TEXT_ALIGN_CENTER, NVM_FG,
             name);

    nvm_hline(canvas, 4, 38, 60);

    /* Left half battery */
    draw_battery_row(canvas, 42, "L", state->battery, true, state->charging);

    nvm_rotate_canvas(canvas, cbuf);
}

static void draw_middle(lv_obj_t *widget, lv_color_t cbuf[],
                        const struct nvm_central_state *state) {
    lv_obj_t *canvas = lv_obj_get_child(widget, 1);
    nvm_fill(canvas, 0, 0, NVM_CANVAS_SIZE, NVM_CANVAS_SIZE, NVM_BG);

    /* Right half battery (reported over the split link) */
    draw_battery_row(canvas, 2, "R", state->peripheral_battery, state->peripheral_battery_valid,
                     false);

    nvm_hline(canvas, 4, 29, 60);

    /* Layer name in a filled block */
    char label[11];
    if (state->layer_label == NULL || state->layer_label[0] == '\0') {
        snprintf(label, sizeof(label), "LAYER %u", state->layer_index);
    } else {
        int i = 0;
        for (; i < (int)sizeof(label) - 1 && state->layer_label[i] != '\0'; i++) {
            label[i] = (char)toupper((unsigned char)state->layer_label[i]);
        }
        label[i] = '\0';
    }
    nvm_fill(canvas, 4, 35, 60, 24, NVM_FG);
    nvm_text(canvas, 4, 38, 60, &lv_font_montserrat_16, LV_TEXT_ALIGN_CENTER, NVM_BG, label);

    nvm_rotate_canvas(canvas, cbuf);
}

static void draw_bottom(lv_obj_t *widget, lv_color_t cbuf[],
                        const struct nvm_central_state *state) {
    lv_obj_t *canvas = lv_obj_get_child(widget, 2);
    nvm_fill(canvas, 0, 0, NVM_CANVAS_SIZE, NVM_CANVAS_SIZE, NVM_BG);

    /* Modifiers: Ctrl, Shift, Alt, GUI (left or right) */
    static const char letters[4] = {'C', 'S', 'A', 'G'};
    for (int i = 0; i < 4; i++) {
        uint8_t mask = (uint8_t)((1 << i) | (1 << (i + 4)));
        bool on = (state->mods & mask) != 0;
        int x = 4 + i * 16;
        char letter[2] = {letters[i], '\0'};
        if (on) {
            nvm_fill(canvas, x, 1, 12, 11, NVM_FG);
        }
        nvm_text(canvas, x, 3, 12, &lv_font_unscii_8, LV_TEXT_ALIGN_CENTER, on ? NVM_BG : NVM_FG,
                 letter);
    }

#if IS_ENABLED(CONFIG_NICE_VIEW_MINIMAL_SHOW_WPM)
    char wpm[10];
    snprintf(wpm, sizeof(wpm), "%u wpm", state->wpm);
    nvm_text(canvas, 4, 15, 60, &lv_font_unscii_8, LV_TEXT_ALIGN_RIGHT, NVM_FG, wpm);
#endif

    nvm_rotate_canvas(canvas, cbuf);
}

/* ---------- left battery ---------- */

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

/* ---------- right battery (needs CONFIG_ZMK_SPLIT_BLE_CENTRAL_BATTERY_LEVEL_FETCHING) ---------- */

#if IS_ENABLED(CONFIG_ZMK_SPLIT_BLE_CENTRAL_BATTERY_LEVEL_FETCHING)

struct nvm_peripheral_battery_state {
    uint8_t level;
    bool valid;
};

static void peripheral_battery_update_cb(struct nvm_peripheral_battery_state state) {
    struct zmk_widget_status *widget;
    SYS_SLIST_FOR_EACH_CONTAINER(&widgets, widget, node) {
        widget->state.peripheral_battery = state.level;
        widget->state.peripheral_battery_valid = state.valid;
        draw_middle(widget->obj, widget->cbuf2, &widget->state);
    }
}

static struct nvm_peripheral_battery_state peripheral_battery_get_state(const zmk_event_t *eh) {
    const struct zmk_peripheral_battery_state_changed *ev =
        as_zmk_peripheral_battery_state_changed(eh);
    if (ev != NULL) {
        return (struct nvm_peripheral_battery_state){.level = ev->state_of_charge, .valid = true};
    }
    uint8_t level = 0;
    int rc = zmk_split_central_get_peripheral_battery_level(0, &level);
    return (struct nvm_peripheral_battery_state){.level = level, .valid = rc == 0 && level > 0};
}

ZMK_DISPLAY_WIDGET_LISTENER(widget_nvm_peripheral_battery, struct nvm_peripheral_battery_state,
                            peripheral_battery_update_cb, peripheral_battery_get_state)
ZMK_SUBSCRIPTION(widget_nvm_peripheral_battery, zmk_peripheral_battery_state_changed);

#endif

/* ---------- Bluetooth profile / USB output ---------- */

struct nvm_output_state {
    struct zmk_endpoint_instance selected_endpoint;
    int active_profile_index;
    bool active_profile_connected;
    bool active_profile_bonded;
    bool profiles_bonded[NVM_MAX_PROFILES];
};

static void output_update_cb(struct nvm_output_state state) {
    struct zmk_widget_status *widget;
    SYS_SLIST_FOR_EACH_CONTAINER(&widgets, widget, node) {
        widget->state.selected_endpoint = state.selected_endpoint;
        widget->state.active_profile_index = state.active_profile_index;
        widget->state.active_profile_connected = state.active_profile_connected;
        widget->state.active_profile_bonded = state.active_profile_bonded;
        for (int i = 0; i < NVM_MAX_PROFILES; i++) {
            widget->state.profiles_bonded[i] = state.profiles_bonded[i];
        }
        draw_top(widget->obj, widget->cbuf, &widget->state);
    }
}

static struct nvm_output_state output_get_state(const zmk_event_t *_eh) {
    struct nvm_output_state state = {
        .selected_endpoint = zmk_endpoints_selected(),
    };
#if IS_ENABLED(CONFIG_ZMK_BLE)
    state.active_profile_index = zmk_ble_active_profile_index();
    state.active_profile_connected = zmk_ble_active_profile_is_connected();
    state.active_profile_bonded = !zmk_ble_active_profile_is_open();
    for (int i = 0; i < MIN(NVM_MAX_PROFILES, ZMK_BLE_PROFILE_COUNT); i++) {
        state.profiles_bonded[i] = !zmk_ble_profile_is_open(i);
    }
#endif
    return state;
}

ZMK_DISPLAY_WIDGET_LISTENER(widget_nvm_output, struct nvm_output_state, output_update_cb,
                            output_get_state)
ZMK_SUBSCRIPTION(widget_nvm_output, zmk_endpoint_changed);
#if IS_ENABLED(CONFIG_USB_DEVICE_STACK)
ZMK_SUBSCRIPTION(widget_nvm_output, zmk_usb_conn_state_changed);
#endif
#if IS_ENABLED(CONFIG_ZMK_BLE)
ZMK_SUBSCRIPTION(widget_nvm_output, zmk_ble_active_profile_changed);
#endif

/* ---------- layer ---------- */

struct nvm_layer_state {
    zmk_keymap_layer_index_t index;
    const char *label;
};

static void layer_update_cb(struct nvm_layer_state state) {
    struct zmk_widget_status *widget;
    SYS_SLIST_FOR_EACH_CONTAINER(&widgets, widget, node) {
        widget->state.layer_index = state.index;
        widget->state.layer_label = state.label;
        draw_middle(widget->obj, widget->cbuf2, &widget->state);
    }
}

static struct nvm_layer_state layer_get_state(const zmk_event_t *eh) {
    zmk_keymap_layer_index_t index = zmk_keymap_highest_layer_active();
    return (struct nvm_layer_state){
        .index = index, .label = zmk_keymap_layer_name(zmk_keymap_layer_index_to_id(index))};
}

ZMK_DISPLAY_WIDGET_LISTENER(widget_nvm_layer, struct nvm_layer_state, layer_update_cb,
                            layer_get_state)
ZMK_SUBSCRIPTION(widget_nvm_layer, zmk_layer_state_changed);

/* ---------- modifiers ---------- */

/* Tracked from key events, so it doesn't depend on listener order. */
static uint8_t nvm_held_mods;

struct nvm_mods_state {
    uint8_t mods;
};

static void mods_update_cb(struct nvm_mods_state state) {
    struct zmk_widget_status *widget;
    SYS_SLIST_FOR_EACH_CONTAINER(&widgets, widget, node) {
        if (widget->state.mods == state.mods) {
            continue; /* skip redraws on ordinary keys */
        }
        widget->state.mods = state.mods;
        draw_bottom(widget->obj, widget->cbuf3, &widget->state);
    }
}

static struct nvm_mods_state mods_get_state(const zmk_event_t *eh) {
    const struct zmk_keycode_state_changed *ev = as_zmk_keycode_state_changed(eh);
    if (ev != NULL && is_mod(ev->usage_page, ev->keycode)) {
        uint8_t bit = (uint8_t)(1 << (ev->keycode - HID_USAGE_KEY_KEYBOARD_LEFTCONTROL));
        if (ev->state) {
            nvm_held_mods |= bit;
        } else {
            nvm_held_mods &= (uint8_t)~bit;
        }
    }
    return (struct nvm_mods_state){.mods = nvm_held_mods};
}

ZMK_DISPLAY_WIDGET_LISTENER(widget_nvm_mods, struct nvm_mods_state, mods_update_cb,
                            mods_get_state)
ZMK_SUBSCRIPTION(widget_nvm_mods, zmk_keycode_state_changed);

/* ---------- words per minute ---------- */

#if IS_ENABLED(CONFIG_NICE_VIEW_MINIMAL_SHOW_WPM)

struct nvm_wpm_state {
    uint8_t wpm;
};

static void wpm_update_cb(struct nvm_wpm_state state) {
    struct zmk_widget_status *widget;
    SYS_SLIST_FOR_EACH_CONTAINER(&widgets, widget, node) {
        widget->state.wpm = state.wpm;
        draw_bottom(widget->obj, widget->cbuf3, &widget->state);
    }
}

static struct nvm_wpm_state wpm_get_state(const zmk_event_t *eh) {
    return (struct nvm_wpm_state){.wpm = zmk_wpm_get_state()};
}

ZMK_DISPLAY_WIDGET_LISTENER(widget_nvm_wpm, struct nvm_wpm_state, wpm_update_cb, wpm_get_state)
ZMK_SUBSCRIPTION(widget_nvm_wpm, zmk_wpm_state_changed);

#endif

/* ---------- setup ---------- */

int zmk_widget_status_init(struct zmk_widget_status *widget, lv_obj_t *parent) {
    widget->obj = lv_obj_create(parent);
    lv_obj_set_size(widget->obj, 160, 68);

    lv_obj_t *top = lv_canvas_create(widget->obj);
    lv_obj_align(top, LV_ALIGN_TOP_RIGHT, 0, 0);
    lv_canvas_set_buffer(top, widget->cbuf, NVM_CANVAS_SIZE, NVM_CANVAS_SIZE,
                         LV_IMG_CF_TRUE_COLOR);

    lv_obj_t *middle = lv_canvas_create(widget->obj);
    lv_obj_align(middle, LV_ALIGN_TOP_LEFT, 24, 0);
    lv_canvas_set_buffer(middle, widget->cbuf2, NVM_CANVAS_SIZE, NVM_CANVAS_SIZE,
                         LV_IMG_CF_TRUE_COLOR);

    lv_obj_t *bottom = lv_canvas_create(widget->obj);
    lv_obj_align(bottom, LV_ALIGN_TOP_LEFT, -44, 0);
    lv_canvas_set_buffer(bottom, widget->cbuf3, NVM_CANVAS_SIZE, NVM_CANVAS_SIZE,
                         LV_IMG_CF_TRUE_COLOR);

    /* Start with the mods row drawn even before the first key press */
    widget->state.mods = 0xFF;

    sys_slist_append(&widgets, &widget->node);
    widget_nvm_battery_init();
#if IS_ENABLED(CONFIG_ZMK_SPLIT_BLE_CENTRAL_BATTERY_LEVEL_FETCHING)
    widget_nvm_peripheral_battery_init();
#else
    draw_middle(widget->obj, widget->cbuf2, &widget->state);
#endif
    widget_nvm_output_init();
    widget_nvm_layer_init();
    widget_nvm_mods_init();
#if IS_ENABLED(CONFIG_NICE_VIEW_MINIMAL_SHOW_WPM)
    widget_nvm_wpm_init();
#endif

    return 0;
}

lv_obj_t *zmk_widget_status_obj(struct zmk_widget_status *widget) { return widget->obj; }
