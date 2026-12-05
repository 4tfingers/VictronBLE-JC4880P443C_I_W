#pragma once
#include <math.h>
#include <lvgl.h>
#include "VictronBLE.h"
#include "config.h"

lv_obj_t *arc_soc, *lbl_soc, *lbl_batt_v, *lbl_batt_a, *lbl_ttg;
lv_obj_t *lbl_solar_w, *lbl_solar_yield, *lbl_solar_state, *bar_solar;
lv_obj_t *lbl_orion_in, *lbl_orion_out, *lbl_orion_state;
lv_obj_t *lbl_ac_out, *lbl_ac_w, *lbl_ac_state;

inline const char* getChargeStateText(uint8_t state) {
    switch (state) {
        case CHARGER_OFF:        return "OFF";
        case CHARGER_LOW_POWER:  return "LOW POWER";
        case CHARGER_FAULT:      return "FAULT";
        case CHARGER_BULK:       return "BULK";
        case CHARGER_ABSORPTION: return "ABSORPTION";
        case CHARGER_FLOAT:      return "FLOAT";
        case CHARGER_STORAGE:    return "STORAGE";
        default:                 return "ACTIVE";
    }
}

inline void buildMainTile(lv_obj_t *tile_main) {
    // Left Panel: VanMainBMV (BMV-712)
    lv_obj_t *pnl_batt = lv_obj_create(tile_main);
    lv_obj_set_size(pnl_batt, 310, 460);
    lv_obj_align(pnl_batt, LV_ALIGN_LEFT_MID, 10, 0);
    lv_obj_set_style_bg_color(pnl_batt, lv_color_hex(0x1B2430), 0);
    lv_obj_set_style_border_width(pnl_batt, 0, 0);
    lv_obj_remove_flag(pnl_batt, LV_OBJ_FLAG_SCROLLABLE);

    lv_obj_t *title_bmv = lv_label_create(pnl_batt);
    lv_label_set_text(title_bmv, "MAIN BMV-712");
    lv_obj_set_style_text_color(title_bmv, lv_color_hex(0x4DA6FF), 0);
    lv_obj_align(title_bmv, LV_ALIGN_TOP_LEFT, 2, -2);

    arc_soc = lv_arc_create(pnl_batt);
    lv_obj_set_size(arc_soc, 195, 195);
    lv_arc_set_rotation(arc_soc, 135);
    lv_arc_set_bg_angles(arc_soc, 0, 270);
    lv_arc_set_range(arc_soc, 0, 100);
    lv_obj_remove_style(arc_soc, NULL, LV_PART_KNOB);
    lv_obj_remove_flag(arc_soc, LV_OBJ_FLAG_CLICKABLE);
    lv_obj_align(arc_soc, LV_ALIGN_TOP_MID, 0, 32);

    lbl_soc = lv_label_create(arc_soc);
    lv_label_set_text(lbl_soc, "--%");
    lv_obj_set_style_text_font(lbl_soc, &lv_font_montserrat_36, 0);
    lv_obj_set_style_text_color(lbl_soc, lv_color_white(), 0);
    lv_obj_center(lbl_soc);

    lbl_batt_v = lv_label_create(pnl_batt);
    lv_label_set_text(lbl_batt_v, "--.-- V");
    lv_obj_set_style_text_font(lbl_batt_v, &lv_font_montserrat_28, 0);
    lv_obj_set_style_text_color(lbl_batt_v, lv_color_hex(0x4DA6FF), 0);
    lv_obj_align(lbl_batt_v, LV_ALIGN_BOTTOM_LEFT, 8, -68);

    lbl_batt_a = lv_label_create(pnl_batt);
    lv_label_set_text(lbl_batt_a, "--.- A");
    lv_obj_set_style_text_font(lbl_batt_a, &lv_font_montserrat_28, 0);
    lv_obj_align(lbl_batt_a, LV_ALIGN_BOTTOM_RIGHT, -8, -68);

    lbl_ttg = lv_label_create(pnl_batt);
    lv_label_set_text(lbl_ttg, "TTG: --h --m");
    lv_obj_set_style_text_color(lbl_ttg, lv_color_hex(0x9BAEC8), 0);
    lv_obj_align(lbl_ttg, LV_ALIGN_BOTTOM_MID, 0, -18);

    // Top Right: VanMainSolar (MPPT 100/30)
    lv_obj_t *pnl_solar = lv_obj_create(tile_main);
    lv_obj_set_size(pnl_solar, 460, 146);
    lv_obj_align(pnl_solar, LV_ALIGN_TOP_RIGHT, -10, 10);
    lv_obj_set_style_bg_color(pnl_solar, lv_color_hex(0x1B2430), 0);
    lv_obj_set_style_border_width(pnl_solar, 0, 0);
    lv_obj_remove_flag(pnl_solar, LV_OBJ_FLAG_SCROLLABLE);

    lv_obj_t *title_solar = lv_label_create(pnl_solar);
    lv_label_set_text(title_solar, "MAIN MPPT 100/30");
    lv_obj_set_style_text_color(title_solar, lv_color_hex(0xFFB84D), 0);
    lv_obj_align(title_solar, LV_ALIGN_TOP_LEFT, 2, -2);

    lbl_solar_state = lv_label_create(pnl_solar);
    lv_label_set_text(lbl_solar_state, "OFF");
    lv_obj_set_style_text_color(lbl_solar_state, lv_color_white(), 0);
    lv_obj_align(lbl_solar_state, LV_ALIGN_TOP_RIGHT, -2, -2);

    lbl_solar_w = lv_label_create(pnl_solar);
    lv_label_set_text(lbl_solar_w, "--- W");
    lv_obj_set_style_text_font(lbl_solar_w, &lv_font_montserrat_28, 0);
    lv_obj_set_style_text_color(lbl_solar_w, lv_color_white(), 0);
    lv_obj_align(lbl_solar_w, LV_ALIGN_LEFT_MID, 2, 0);

    lbl_solar_yield = lv_label_create(pnl_solar);
    lv_label_set_text(lbl_solar_yield, "Today: --- Wh");
    lv_obj_set_style_text_color(lbl_solar_yield, lv_color_hex(0x9BAEC8), 0);
    lv_obj_align(lbl_solar_yield, LV_ALIGN_RIGHT_MID, -2, 0);

    bar_solar = lv_bar_create(pnl_solar);
    lv_obj_set_size(bar_solar, 420, 12);
    lv_bar_set_range(bar_solar, 0, 440);
    lv_obj_align(bar_solar, LV_ALIGN_BOTTOM_MID, 0, -4);

    // Mid Right: VanMainOrion (Orion Smart 12|12-30A)
    lv_obj_t *pnl_orion = lv_obj_create(tile_main);
    lv_obj_set_size(pnl_orion, 460, 146);
    lv_obj_align(pnl_orion, LV_ALIGN_RIGHT_MID, -10, 0);
    lv_obj_set_style_bg_color(pnl_orion, lv_color_hex(0x1B2430), 0);
    lv_obj_set_style_border_width(pnl_orion, 0, 0);
    lv_obj_remove_flag(pnl_orion, LV_OBJ_FLAG_SCROLLABLE);

    lv_obj_t *title_orion = lv_label_create(pnl_orion);
    lv_label_set_text(title_orion, "ORION SMART 12|12-30A");
    lv_obj_set_style_text_color(title_orion, lv_color_hex(0x4DFFB8), 0);
    lv_obj_align(title_orion, LV_ALIGN_TOP_LEFT, 2, -2);

    lbl_orion_state = lv_label_create(pnl_orion);
    lv_label_set_text(lbl_orion_state, "OFF");
    lv_obj_set_style_text_color(lbl_orion_state, lv_color_white(), 0);
    lv_obj_align(lbl_orion_state, LV_ALIGN_TOP_RIGHT, -2, -2);

    lbl_orion_in = lv_label_create(pnl_orion);
    lv_label_set_text(lbl_orion_in, "Starter: --.-- V");
    lv_obj_set_style_text_color(lbl_orion_in, lv_color_hex(0x9BAEC8), 0);
    lv_obj_align(lbl_orion_in, LV_ALIGN_LEFT_MID, 2, 2);

    lbl_orion_out = lv_label_create(pnl_orion);
    lv_label_set_text(lbl_orion_out, "Out: --.-- V | --.- A");
    lv_obj_set_style_text_font(lbl_orion_out, &lv_font_montserrat_24, 0);
    lv_obj_set_style_text_color(lbl_orion_out, lv_color_white(), 0);
    lv_obj_align(lbl_orion_out, LV_ALIGN_BOTTOM_LEFT, 2, -4);

    // Bottom Right: VanMainCharger15A (Blue Smart IP65 12/15)
    lv_obj_t *pnl_ac = lv_obj_create(tile_main);
    lv_obj_set_size(pnl_ac, 460, 146);
    lv_obj_align(pnl_ac, LV_ALIGN_BOTTOM_RIGHT, -10, -10);
    lv_obj_set_style_bg_color(pnl_ac, lv_color_hex(0x1B2430), 0);
    lv_obj_set_style_border_width(pnl_ac, 0, 0);
    lv_obj_remove_flag(pnl_ac, LV_OBJ_FLAG_SCROLLABLE);

    lv_obj_t *title_ac = lv_label_create(pnl_ac);
    lv_label_set_text(title_ac, "BLUE SMART IP65 12/15");
    lv_obj_set_style_text_color(title_ac, lv_color_hex(0x66B2FF), 0);
    lv_obj_align(title_ac, LV_ALIGN_TOP_LEFT, 2, -2);

    lbl_ac_state = lv_label_create(pnl_ac);
    lv_label_set_text(lbl_ac_state, "OFF");
    lv_obj_set_style_text_color(lbl_ac_state, lv_color_white(), 0);
    lv_obj_align(lbl_ac_state, LV_ALIGN_TOP_RIGHT, -2, -2);

    lbl_ac_out = lv_label_create(pnl_ac);
    lv_label_set_text(lbl_ac_out, "Out: --.-- V | --.- A");
    lv_obj_set_style_text_font(lbl_ac_out, &lv_font_montserrat_24, 0);
    lv_obj_set_style_text_color(lbl_ac_out, lv_color_white(), 0);
    lv_obj_align(lbl_ac_out, LV_ALIGN_BOTTOM_LEFT, 2, -4);

    lbl_ac_w = lv_label_create(pnl_ac);
    lv_label_set_text(lbl_ac_w, "--- W");
    lv_obj_set_style_text_color(lbl_ac_w, lv_color_hex(0x9BAEC8), 0);
    lv_obj_align(lbl_ac_w, LV_ALIGN_RIGHT_MID, -2, 2);
}

inline void refreshMainTile() {
    if (sys.shuntUpdated) {
        sys.shuntUpdated = false;
        lv_arc_set_value(arc_soc, (int)sys.battSOC);
        lv_label_set_text_fmt(lbl_soc, "%.0f%%", sys.battSOC);
        lv_label_set_text_fmt(lbl_batt_v, "%.2f V", sys.battV);
        lv_label_set_text_fmt(lbl_batt_a, "%+.1f A", sys.battA);
        lv_obj_set_style_text_color(lbl_batt_a,
            sys.battA >= 0 ? lv_color_hex(0x4DFFB8) : lv_color_hex(0xFF704D), 0);

        if (sys.timeRemaining == 0xFFFF || sys.battA >= 0) {
            lv_label_set_text(lbl_ttg, "TTG: Charging / Infinite");
        } else {
            lv_label_set_text_fmt(lbl_ttg, "TTG: %dh %02dm", sys.timeRemaining / 60, sys.timeRemaining % 60);
        }
    }

    if (sys.solarUpdated) {
        sys.solarUpdated = false;
        lv_label_set_text_fmt(lbl_solar_w, "%.0f W", sys.solarW);
        lv_label_set_text_fmt(lbl_solar_yield, "Today: %u Wh", sys.solarYieldWh);
        lv_label_set_text(lbl_solar_state, getChargeStateText(sys.solarState));
        lv_bar_set_value(bar_solar, (int)sys.solarW, LV_ANIM_ON);
    }


    if (sys.orionUpdated) {
        sys.orionUpdated = false;
        bool inValid  = !isnan(sys.orionInV)  && (sys.orionInV < 300.0f);
        bool outValid = !isnan(sys.orionOutV) && (sys.orionOutV < 300.0f);
        float outA    = (!isnan(sys.orionOutA) && fabsf(sys.orionOutA) < 300.0f) ? sys.orionOutA : 0.0f;

        if (inValid) {
            lv_label_set_text_fmt(lbl_orion_in, "Starter: %.2f V", sys.orionInV);
        } else {
            lv_label_set_text(lbl_orion_in, "Starter: --.-- V");
        }

        if (!outValid) {
            lv_label_set_text(lbl_orion_out, "Out: Standby");
        } else {
            lv_label_set_text_fmt(lbl_orion_out, "Out: %.2f V | %.1f A", sys.orionOutV, outA);
        }
        lv_label_set_text(lbl_orion_state, getChargeStateText(sys.orionState));
    }



    if (sys.acUpdated) {
        sys.acUpdated = false;
        float acV = isnan(sys.acV) ? 0.0f : sys.acV;
        float acA = isnan(sys.acA) ? 0.0f : sys.acA;
        if (isnan(sys.acV)) {
            lv_label_set_text(lbl_ac_out, "Out: Standby");
            lv_label_set_text(lbl_ac_w, "0 W");
        } else {
            lv_label_set_text_fmt(lbl_ac_out, "Out: %.2f V | %.1f A", acV, acA);
            lv_label_set_text_fmt(lbl_ac_w, "%.0f W", acV * acA);
        }
        lv_label_set_text(lbl_ac_state, getChargeStateText(sys.acState));
    }
}
