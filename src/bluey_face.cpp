/**
 * 以 CoreS3 屏幕 320×240 为人头比例，只画眼睛和嘴（无轮廓）
 * 黑底 + 白眼睛白嘴，嘴巴随 openRatio 变化
 */
#include <Arduino.h>
#include "agent_state.h"
#include "bluey_face.h"
#include <lvgl.h>

#ifdef __INTELLISENSE__
extern unsigned long millis(void);
#endif

/* CoreS3 屏幕 = 人头尺寸 */
static const int SCREEN_W = 320;
static const int SCREEN_H = 240;

/* 人头比例：相对屏幕宽高的比例 (0.0~1.0) */
static const float EYE_Y_RATIO   = 0.30f;   /* 眼睛距顶 30% */
static const float EYE_L_X_RATIO = 0.28f;  /* 左眼中心 28% */
static const float EYE_R_X_RATIO = 0.72f;  /* 右眼中心 72% */
static const float EYE_R_RATIO   = 0.034f; /* 眼半径 ≈ 3.4% 屏宽 */
static const float MOUTH_Y_RATIO = 0.68f;  /* 嘴中心距顶 68% */
static const float MOUTH_W_MIN_RATIO = 0.15f;  /* 嘴宽 15%~25% */
static const float MOUTH_W_MAX_RATIO = 0.25f;
static const float MOUTH_H_MIN_RATIO = 0.008f; /* 嘴高 0.8%~5% */
static const float MOUTH_H_MAX_RATIO = 0.05f;

/* 按人头比例算出的像素值 */
static int EYE_R, EYE_Y, EYE_L_X, EYE_R_X;
static int MOUTH_Y, MOUTH_MIN_W, MOUTH_MAX_W, MOUTH_MIN_H, MOUTH_MAX_H;

#define COLOR_EYE_MOUTH  0xFFFFFF  /* 白，在黑底上可见 */
#define COLOR_BG         0x000000  /* 遮罩用黑（与屏幕一致） */

static lv_obj_t* g_area = nullptr;   /* 仅用于分组，透明无轮廓 */
static lv_obj_t* g_eyeL = nullptr;
static lv_obj_t* g_eyeR = nullptr;
static lv_obj_t* g_eyeL_mask = nullptr;
static lv_obj_t* g_eyeR_mask = nullptr;
static lv_obj_t* g_mouth = nullptr;
static face_expression_t g_expression = FACE_NEUTRAL;
static uint32_t g_lastTick = 0;
static float g_mouthOpenRatio = 0.0f;
static bool g_speaking = false;

static int mouthHeight(void) {
    return MOUTH_MIN_H + (int)((MOUTH_MAX_H - MOUTH_MIN_H) * g_mouthOpenRatio);
}
static int mouthWidth(void) {
    return MOUTH_MIN_W + (int)((MOUTH_MAX_W - MOUTH_MIN_W) * (1.0f - g_mouthOpenRatio));
}

static void updateEyes(void) {
    if (!g_eyeL || !g_eyeR) return;
    if (g_expression == FACE_SLEEPY) {
        lv_obj_set_height(g_eyeL, 4);
        lv_obj_set_width(g_eyeL, EYE_R * 2);
        lv_obj_set_style_radius(g_eyeL, 0, 0);
        lv_obj_set_pos(g_eyeL, EYE_L_X - EYE_R, EYE_Y - 2);
        lv_obj_set_height(g_eyeR, 4);
        lv_obj_set_width(g_eyeR, EYE_R * 2);
        lv_obj_set_style_radius(g_eyeR, 0, 0);
        lv_obj_set_pos(g_eyeR, EYE_R_X - EYE_R, EYE_Y - 2);
        if (g_eyeL_mask) lv_obj_add_flag(g_eyeL_mask, LV_OBJ_FLAG_HIDDEN);
        if (g_eyeR_mask) lv_obj_add_flag(g_eyeR_mask, LV_OBJ_FLAG_HIDDEN);
    } else {
        lv_obj_set_size(g_eyeL, EYE_R * 2, EYE_R * 2);
        lv_obj_set_style_radius(g_eyeL, EYE_R, 0);
        lv_obj_set_pos(g_eyeL, EYE_L_X - EYE_R, EYE_Y - EYE_R);
        lv_obj_set_size(g_eyeR, EYE_R * 2, EYE_R * 2);
        lv_obj_set_style_radius(g_eyeR, EYE_R, 0);
        lv_obj_set_pos(g_eyeR, EYE_R_X - EYE_R, EYE_Y - EYE_R);
        if (g_expression == FACE_HAPPY && g_eyeL_mask && g_eyeR_mask) {
            lv_obj_clear_flag(g_eyeL_mask, LV_OBJ_FLAG_HIDDEN);
            lv_obj_clear_flag(g_eyeR_mask, LV_OBJ_FLAG_HIDDEN);
            lv_obj_set_style_bg_color(g_eyeL_mask, lv_color_hex(COLOR_BG), 0);
            lv_obj_set_style_bg_color(g_eyeR_mask, lv_color_hex(COLOR_BG), 0);
            lv_obj_set_pos(g_eyeL_mask, EYE_L_X - EYE_R - 2, EYE_Y);
            lv_obj_set_size(g_eyeL_mask, EYE_R * 2 + 4, EYE_R + 2);
            lv_obj_set_pos(g_eyeR_mask, EYE_R_X - EYE_R - 2, EYE_Y);
            lv_obj_set_size(g_eyeR_mask, EYE_R * 2 + 4, EYE_R + 2);
        } else {
            if (g_eyeL_mask) lv_obj_add_flag(g_eyeL_mask, LV_OBJ_FLAG_HIDDEN);
            if (g_eyeR_mask) lv_obj_add_flag(g_eyeR_mask, LV_OBJ_FLAG_HIDDEN);
        }
    }
}

static void updateMouth(void) {
    if (!g_mouth) return;
    int w = mouthWidth();
    int h = mouthHeight();
    lv_obj_set_size(g_mouth, w, h);
    lv_obj_set_pos(g_mouth, (SCREEN_W - w) / 2, MOUTH_Y - h / 2);
}

void blueyFaceSetExpression(face_expression_t exp) {
    g_expression = exp;
    updateEyes();
    if (!g_speaking) {
        g_mouthOpenRatio = 0.0f;
        updateMouth();
    }
}

void blueyFaceOnSpeakStart(void) {
    g_speaking = true;
    g_mouthOpenRatio = 1.0f;
    updateMouth();
}

void blueyFaceOnSpeakEnd(void) {
    g_speaking = false;
    g_mouthOpenRatio = 0.0f;
    updateMouth();
}

bool blueyFaceTick(void) {
    if (currentState != SPEAKING && currentState != TELLING_STORY) return false;
    if (!g_mouth) return true;
    uint32_t now = millis();
    if (now - g_lastTick >= 180) {
        g_lastTick = now;
        g_mouthOpenRatio = (g_mouthOpenRatio > 0.5f) ? 0.0f : 1.0f;
        updateMouth();
    }
    return true;
}

void createBlueyFace(lv_obj_t* parent) {
    /* 按人头比例算出像素（屏幕 = 人头） */
    EYE_R   = (int)(SCREEN_W * EYE_R_RATIO);
    if (EYE_R < 4) EYE_R = 4;
    EYE_Y   = (int)(SCREEN_H * EYE_Y_RATIO);
    EYE_L_X = (int)(SCREEN_W * EYE_L_X_RATIO);
    EYE_R_X = (int)(SCREEN_W * EYE_R_X_RATIO);
    MOUTH_Y = (int)(SCREEN_H * MOUTH_Y_RATIO);
    MOUTH_MIN_W = (int)(SCREEN_W * MOUTH_W_MIN_RATIO);
    MOUTH_MAX_W = (int)(SCREEN_W * MOUTH_W_MAX_RATIO);
    MOUTH_MIN_H = (int)(SCREEN_H * MOUTH_H_MIN_RATIO);
    if (MOUTH_MIN_H < 2) MOUTH_MIN_H = 2;
    MOUTH_MAX_H = (int)(SCREEN_H * MOUTH_H_MAX_RATIO);

    /* 全屏透明区域 = 人头，无轮廓 */
    g_area = lv_obj_create(parent);
    lv_obj_set_size(g_area, SCREEN_W, SCREEN_H);
    lv_obj_align(g_area, LV_ALIGN_TOP_LEFT, 0, 0);
    lv_obj_set_style_radius(g_area, 0, 0);
    lv_obj_set_style_border_width(g_area, 0, 0);
    lv_obj_set_style_bg_opa(g_area, LV_OPA_TRANSP, 0);
    lv_obj_clear_flag(g_area, LV_OBJ_FLAG_SCROLLABLE | LV_OBJ_FLAG_CLICKABLE);

    g_eyeL = lv_obj_create(g_area);
    lv_obj_set_size(g_eyeL, EYE_R * 2, EYE_R * 2);
    lv_obj_set_pos(g_eyeL, EYE_L_X - EYE_R, EYE_Y - EYE_R);
    lv_obj_set_style_radius(g_eyeL, EYE_R, 0);
    lv_obj_set_style_bg_color(g_eyeL, lv_color_hex(COLOR_EYE_MOUTH), 0);
    lv_obj_set_style_border_width(g_eyeL, 0, 0);
    lv_obj_clear_flag(g_eyeL, LV_OBJ_FLAG_SCROLLABLE | LV_OBJ_FLAG_CLICKABLE);

    g_eyeR = lv_obj_create(g_area);
    lv_obj_set_size(g_eyeR, EYE_R * 2, EYE_R * 2);
    lv_obj_set_pos(g_eyeR, EYE_R_X - EYE_R, EYE_Y - EYE_R);
    lv_obj_set_style_radius(g_eyeR, EYE_R, 0);
    lv_obj_set_style_bg_color(g_eyeR, lv_color_hex(COLOR_EYE_MOUTH), 0);
    lv_obj_set_style_border_width(g_eyeR, 0, 0);
    lv_obj_clear_flag(g_eyeR, LV_OBJ_FLAG_SCROLLABLE | LV_OBJ_FLAG_CLICKABLE);

    g_eyeL_mask = lv_obj_create(g_area);
    lv_obj_set_style_bg_color(g_eyeL_mask, lv_color_hex(COLOR_BG), 0);
    lv_obj_set_style_border_width(g_eyeL_mask, 0, 0);
    lv_obj_set_style_radius(g_eyeL_mask, 0, 0);
    lv_obj_clear_flag(g_eyeL_mask, LV_OBJ_FLAG_SCROLLABLE | LV_OBJ_FLAG_CLICKABLE);
    lv_obj_add_flag(g_eyeL_mask, LV_OBJ_FLAG_HIDDEN);
    g_eyeR_mask = lv_obj_create(g_area);
    lv_obj_set_style_bg_color(g_eyeR_mask, lv_color_hex(COLOR_BG), 0);
    lv_obj_set_style_border_width(g_eyeR_mask, 0, 0);
    lv_obj_set_style_radius(g_eyeR_mask, 0, 0);
    lv_obj_clear_flag(g_eyeR_mask, LV_OBJ_FLAG_SCROLLABLE | LV_OBJ_FLAG_CLICKABLE);
    lv_obj_add_flag(g_eyeR_mask, LV_OBJ_FLAG_HIDDEN);

    g_mouth = lv_obj_create(g_area);
    lv_obj_set_size(g_mouth, MOUTH_MAX_W, MOUTH_MIN_H);
    lv_obj_set_pos(g_mouth, (SCREEN_W - MOUTH_MAX_W) / 2, MOUTH_Y - MOUTH_MIN_H / 2);
    lv_obj_set_style_radius(g_mouth, 0, 0);
    lv_obj_set_style_bg_color(g_mouth, lv_color_hex(COLOR_EYE_MOUTH), 0);
    lv_obj_set_style_border_width(g_mouth, 0, 0);
    lv_obj_clear_flag(g_mouth, LV_OBJ_FLAG_SCROLLABLE | LV_OBJ_FLAG_CLICKABLE);

    updateEyes();
    updateMouth();
}
