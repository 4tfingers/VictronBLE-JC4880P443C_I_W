#pragma once
#include <lvgl.h>
#include "ui_main.h"

lv_obj_t *lbl_minor_batt_v, *lbl_minor_batt_a, *lbl_minor_state;
lv_obj_t *lbl_minor_w, *lbl_minor_yield, *bar_minor_solar;

inline void buildMinorTile(lv_obj_t *tile_minor) {
    // Header Banner
    lv_obj_t *pnl_minor_hdr = lv_obj_create(tile_minor);
    lv_obj_set_size(pnl_minor_hdr, 780, 64);
    lv_obj_align(pnl_minor_hdr, LV_ALIGN_TOP_MID, 0, 10);
    lv_obj_set_style_bg_color(pnl_minor_hdr, lv_color_hex(0x1B2430), 0);
    lv_obj_set_style_border_width(pnl_minor_hdr, 0, 0);
    lv_obj_remove_flag(pnl_minor_hdr, LV_OBJ_FLAG_SCROLLABLE);

    lv_obj_t *title_minor = lv_label_create(pnl_minor_hdr);
    lv_label_set_text(title_minor, "< SWIPE   |   SECONDARY ISOLATED SYSTEM (MPPT 75/15)");
    lv_obj_set_style_text_color(title_minor, lv_color_hex(0xFFB84D), 0);
    lv_obj_align(title_minor, LV_ALIGN_LEFT_MID, 10, 0);

    lbl_minor_state = lv_label_create(pnl_minor_hdr);
    lv_label_set_text(lbl_minor_state, "OFF");
    lv_obj_set_style_text_font(lbl_minor_state, &lv_font_montserrat_24, 0);
    lv_obj_set_style_text_color(lbl_minor_state, lv_color_white(), 0);
    lv_obj_align(lbl_minor_state, LV_ALIGN_RIGHT_MID, -10, 0);

    // Left Card: Isolated Battery Voltage & Charge Current
    lv_obj_t *pnl_minor_batt = lv_obj_create(tile_minor);
    lv_obj_set_size(pnl_minor_batt, 380, 380);
    lv_obj_align(pnl_minor_batt, LV_ALIGN_BOTTOM_LEFT, 10, -10);
    lv_obj_set_style_bg_color(pnl_minor_batt, lv_color_hex(0x1B2430), 0);
    lv_obj_set_style_border_width(pnl_minor_batt, 0, 0);
    lv_obj_remove_flag(pnl_minor_batt, LV_OBJ_FLAG_SCROLLABLE);

    lv_obj_t *lbl_mb_hdr = lv_label_create(pnl_minor_batt);
    lv_label_set_text(lbl_mb_hdr, "ISOLATED BATTERY");
    lv_obj_set_style_text_color(lbl_mb_hdr, lv_color_hex(0x4DA6FF), 0);
    lv_obj_align(lbl_mb_hdr, LV_ALIGN_TOP_LEFT, 10, 10);

    lbl_minor_batt_v = lv_label_create(pnl_minor_batt);
    lv_label_set_text(lbl_minor_batt_v, "--.-- V");
    lv_obj_set_style_text_font(lbl_minor_batt_v, &lv_font_montserrat_36, 0);
    lv_obj_set_style_text_color(lbl_minor_batt_v, lv_color_hex(0x4DA6FF), 0);
    lv_obj_align(lbl_minor_batt_v, LV_ALIGN_CENTER, 0, -35);

    lbl_minor_batt_a = lv_label_create(pnl_minor_batt);
    lv_label_set_text(lbl_minor_batt_a, "+0.0 A");
    lv_obj_set_style_text_font(lbl_minor_batt_a, &lv_font_montserrat_36, 0);
    lv_obj_set_style_text_color(lbl_minor_batt_a, lv_color_hex(0x4DFFB8), 0);
    lv_obj_align(lbl_minor_batt_a, LV_ALIGN_CENTER, 0, 45);

    // Right Card: MPPT 75/15 Solar Power & Daily Yield
    lv_obj_t *pnl_minor_pv = lv_obj_create(tile_minor);
    lv_obj_set_size(pnl_minor_pv, 380, 380);
    lv_obj_align(pnl_minor_pv, LV_ALIGN_BOTTOM_RIGHT, -10, -10);
    lv_obj_set_style_bg_color(pnl_minor_pv, lv_color_hex(0x1B2430), 0);
    lv_obj_set_style_border_width(pnl_minor_pv, 0, 0);
    lv_obj_remove_flag(pnl_minor_pv, LV_OBJ_FLAG_SCROLLABLE);

    lv_obj_t *lbl_mpv_hdr = lv_label_create(pnl_minor_pv);
    lv_label_set_text(lbl_mpv_hdr, "SOLAR INPUT & YIELD");
    lv_obj_set_style_text_color(lbl_mpv_hdr, lv_color_hex(0xFFB84D), 0);
    lv_obj_align(lbl_mpv_hdr, LV_ALIGN_TOP_LEFT, 10, 10);

    lbl_minor_w = lv_label_create(pnl_minor_pv);
    lv_label_set_text(lbl_minor_w, "--- W");
    lv_obj_set_style_text_font(lbl_minor_w, &lv_font_montserrat_36, 0);
    lv_obj_set_style_text_color(lbl_minor_w, lv_color_white(), 0);
    lv_obj_align(lbl_minor_w, LV_ALIGN_CENTER, 0, -45);

    lbl_minor_yield = lv_label_create(pnl_minor_pv);
    lv_label_set_text(lbl_minor_yield, "Today: --- Wh");
    lv_obj_set_style_text_font(lbl_minor_yield, &lv_font_montserrat_24, 0);
    lv_obj_set_style_text_color(lbl_minor_yield, lv_color_hex(0x9BAEC8), 0);
    lv_obj_align(lbl_minor_yield, LV_ALIGN_CENTER, 0, 25);

    bar_minor_solar = lv_bar_create(pnl_minor_pv);
    lv_obj_set_size(bar_minor_solar, 320, 20);
    lv_bar_set_range(bar_minor_solar, 0, 220);
    lv_obj_align(bar_minor_solar, LV_ALIGN_BOTTOM_MID, 0, -35);
}

inline void refreshMinorTile() {
    if (sys.minorUpdated) {
        sys.minorUpdated = false;
        lv_label_set_text_fmt(lbl_minor_batt_v, "%.2f V", sys.minorBattV);
        lv_label_set_text_fmt(lbl_minor_batt_a, "%+.1f A", sys.minorBattA);
        lv_label_set_text_fmt(lbl_minor_w, "%.0f W", sys.minorSolarW);
        lv_label_set_text_fmt(lbl_minor_yield, "Today: %u Wh", sys.minorYieldWh);
        lv_label_set_text(lbl_minor_state, getChargeStateText(sys.minorState));
        lv_bar_set_value(bar_minor_solar, (int)sys.minorSolarW, LV_ANIM_ON);
    }
}
