#pragma once
#include <lvgl.h>
#include "lvgl_port_v9.h"
#include "ui_main.h"
#include "ui_minor.h"

inline void buildDashboardUI() {
    lv_obj_t *scr = lv_screen_active();
    lv_obj_set_style_bg_color(scr, lv_color_hex(0x11161D), 0);

    lv_obj_t *tv = lv_tileview_create(scr);
    lv_obj_set_size(tv, 800, 480);
    lv_obj_set_style_bg_color(tv, lv_color_hex(0x11161D), 0);
    lv_obj_set_scrollbar_mode(tv, LV_SCROLLBAR_MODE_OFF);

    lv_obj_t *tile_main  = lv_tileview_add_tile(tv, 0, 0, LV_DIR_RIGHT);
    lv_obj_t *tile_minor = lv_tileview_add_tile(tv, 1, 0, LV_DIR_LEFT);

    buildMainTile(tile_main);
    buildMinorTile(tile_minor);
}

inline void initDisplayAndLVGL() {
    lvgl_sw_rotation_main();

    if (lvgl_port_lock(-1)) {
        buildDashboardUI();
        lvgl_port_unlock();
    }
}

inline void refreshUI() {
    if (!sys.shuntUpdated && !sys.solarUpdated && !sys.orionUpdated && !sys.acUpdated && !sys.minorUpdated) {
        // ADD A DEBUG CONSOLE
        // Serial.printf("\n=== refreshUI fail DEBUG ===\n");
        return;
    }

    if (lvgl_port_lock(50)) {
        refreshMainTile();
        refreshMinorTile();
        lvgl_port_unlock();
    }
}

