#include "agent_state.h"
#include "bluey_face.h"
#include <lvgl.h>

static lv_obj_t* g_face = nullptr;
static lv_obj_t* g_mouth = nullptr;
static lv_obj_t* g_paw = nullptr;
static uint32_t g_lastTick = 0;
static bool g_mouthOpen = false;
static int g_pawOffset = 0;

void updateMouth(bool open) {
    if (!g_mouth) return;
    if (open)
        lv_arc_set_angles(g_mouth, 200, 340);
    else
        lv_arc_set_angles(g_mouth, 180, 360);
    if (g_paw) {
        g_pawOffset = g_pawOffset ? 0 : 4;
        lv_obj_set_y(g_paw, 100 + g_pawOffset);
    }
}

void blueyFaceOnSpeakStart(void) {
    if (g_paw) lv_obj_clear_flag(g_paw, LV_OBJ_FLAG_HIDDEN);
    g_mouthOpen = true;
    updateMouth(true);
}

void blueyFaceOnSpeakEnd(void) {
    updateMouth(false);
    if (g_paw) lv_obj_add_flag(g_paw, LV_OBJ_FLAG_HIDDEN);
}

bool blueyFaceTick(void) {
    if (currentState != SPEAKING && currentState != TELLING_STORY) return false;
    if (!g_mouth) return true;
    uint32_t now = millis();
    if (now - g_lastTick >= 180) {
        g_lastTick = now;
        g_mouthOpen = !g_mouthOpen;
        updateMouth(g_mouthOpen);
    }
    return true;
}

void createBlueyFace(lv_obj_t* parent) {
    const int faceSize = 100;
    const int top = 58;
    g_face = lv_obj_create(parent);
    lv_obj_set_size(g_face, faceSize, faceSize);
    lv_obj_align(g_face, LV_ALIGN_TOP_MID, 0, top);
    lv_obj_set_style_radius(g_face, faceSize / 2, 0);
    lv_obj_set_style_bg_color(g_face, lv_color_hex(0x4A90E2), 0);
    lv_obj_set_style_border_width(g_face, 0, 0);
    lv_obj_clear_flag(g_face, LV_OBJ_FLAG_SCROLLABLE);

    lv_obj_t* eyeL = lv_obj_create(g_face);
    lv_obj_set_size(eyeL, 12, 12);
    lv_obj_set_pos(eyeL, 22, 28);
    lv_obj_set_style_radius(eyeL, 6, 0);
    lv_obj_set_style_bg_color(eyeL, lv_color_hex(0x1a1a1a), 0);
    lv_obj_set_style_border_width(eyeL, 0, 0);
    lv_obj_clear_flag(eyeL, LV_OBJ_FLAG_SCROLLABLE);

    lv_obj_t* eyeR = lv_obj_create(g_face);
    lv_obj_set_size(eyeR, 12, 12);
    lv_obj_set_pos(eyeR, 66, 28);
    lv_obj_set_style_radius(eyeR, 6, 0);
    lv_obj_set_style_bg_color(eyeR, lv_color_hex(0x1a1a1a), 0);
    lv_obj_set_style_border_width(eyeR, 0, 0);
    lv_obj_clear_flag(eyeR, LV_OBJ_FLAG_SCROLLABLE);

    g_mouth = lv_arc_create(g_face);
    lv_obj_set_size(g_mouth, 44, 44);
    lv_obj_set_pos(g_mouth, 28, 52);
    lv_arc_set_rotation(g_mouth, 0);
    lv_arc_set_angles(g_mouth, 180, 360);
    lv_obj_set_style_arc_width(g_mouth, 5, LV_PART_MAIN);
    lv_obj_set_style_arc_color(g_mouth, lv_color_hex(0x2d2d2d), LV_PART_MAIN);
    lv_obj_set_style_arc_width(g_mouth, 0, LV_PART_INDICATOR);
    lv_obj_remove_style(g_mouth, NULL, LV_PART_KNOB);
    lv_obj_clear_flag(g_mouth, LV_OBJ_FLAG_CLICKABLE);

    g_paw = lv_obj_create(parent);
    lv_obj_set_size(g_paw, 18, 18);
    lv_obj_set_pos(g_paw, 248, 100);
    lv_obj_set_style_radius(g_paw, 9, 0);
    lv_obj_set_style_bg_color(g_paw, lv_color_hex(0x6B9BD1), 0);
    lv_obj_set_style_border_width(g_paw, 0, 0);
    lv_obj_clear_flag(g_paw, LV_OBJ_FLAG_CLICKABLE);
    lv_obj_add_flag(g_paw, LV_OBJ_FLAG_HIDDEN);
}
