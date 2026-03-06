#include "config.h"
#include "i18n.h"
#include "ui.h"
#include "bluey_face.h"
#include <M5CoreS3.h>
#include <lvgl.h>

static lv_disp_draw_buf_t draw_buf;
static lv_color_t buf1[320 * 10];
static lv_color_t buf2[320 * 10];
static lv_obj_t* g_statusLabel = nullptr;

static void (*s_storyCb)(void) = nullptr;
static void (*s_musicPlayCb)(String) = nullptr;
static void (*s_chatSubmitCb)(String) = nullptr;
static void (*s_voiceClickCb)(void) = nullptr;
static WifiSetupSavedFn s_wifiSetupCb = nullptr;

void uiUpdateState(String state) {
    if (g_statusLabel) lv_label_set_text(g_statusLabel, state.c_str());
    Serial.println("State: " + state);
}

void uiShowMusicControl(const char* songName) {
    uiUpdateState(String(i18n_play_label(nullptr)) + String(songName));
}

void uiSetStoryCallback(void (*cb)(void)) { s_storyCb = cb; }
void uiSetMusicPlayCallback(void (*cb)(String)) { s_musicPlayCb = cb; }
void uiSetChatSubmitCallback(void (*cb)(String)) { s_chatSubmitCb = cb; }
void uiSetVoiceClickCallback(void (*cb)(void)) { s_voiceClickCb = cb; }
void uiSetWifiSetupCallback(WifiSetupSavedFn cb) { s_wifiSetupCb = cb; }

static void my_disp_flush(lv_disp_drv_t* disp, const lv_area_t* area, lv_color_t* color_p) {
    uint32_t w = area->x2 - area->x1 + 1;
    uint32_t h = area->y2 - area->y1 + 1;
    M5.Lcd.startWrite();
    M5.Lcd.setAddrWindow(area->x1, area->y1, w, h);
    M5.Lcd.pushPixels((const uint16_t*)color_p, (int32_t)(w * h), true);
    M5.Lcd.endWrite();
    lv_disp_flush_ready(disp);
}

static void my_touchpad_read(lv_indev_drv_t* indev, lv_indev_data_t* data) {
    M5.update();
    if (M5.Touch.getCount() > 0) {
        const m5::Touch_Class::touch_detail_t& t = M5.Touch.getDetail(0);
        data->point.x = t.x;
        data->point.y = t.y;
        data->state = t.isPressed() ? LV_INDEV_STATE_PRESSED : LV_INDEV_STATE_RELEASED;
    } else {
        data->state = LV_INDEV_STATE_RELEASED;
    }
}

void uiSetupLVGL(void) {
    lv_init();
    lv_disp_draw_buf_init(&draw_buf, buf1, buf2, 320 * 10);
    static lv_disp_drv_t disp_drv;
    lv_disp_drv_init(&disp_drv);
    disp_drv.hor_res = 320;
    disp_drv.ver_res = 240;
    disp_drv.flush_cb = my_disp_flush;
    disp_drv.draw_buf = &draw_buf;
    lv_disp_drv_register(&disp_drv);
    static lv_indev_drv_t indev_drv;
    lv_indev_drv_init(&indev_drv);
    indev_drv.type = LV_INDEV_TYPE_POINTER;
    indev_drv.read_cb = my_touchpad_read;
    lv_indev_drv_register(&indev_drv);
    lv_theme_t* th = lv_theme_default_init(NULL, lv_color_hex(0x4A90E2), lv_color_hex(0xFFD700), true, LV_FONT_DEFAULT);
    lv_disp_set_theme(NULL, th);
}

static void music_ok_cb(lv_event_t* e) {
    lv_obj_t* modal = (lv_obj_t*)lv_event_get_user_data(e);
    lv_obj_t* ta = lv_obj_get_child(modal, 0);
    const char* txt = lv_textarea_get_text(ta);
    String song = (txt && strlen(txt) > 0) ? String(txt) : String(LANG_ZH ? "热门歌曲" : "Popular");
    lv_obj_del(modal);
    if (s_musicPlayCb) s_musicPlayCb(song);
}

static void chat_ok_cb(lv_event_t* e) {
    lv_obj_t* modal = (lv_obj_t*)lv_event_get_user_data(e);
    lv_obj_t* ta = lv_obj_get_child(modal, 0);
    const char* txt = lv_textarea_get_text(ta);
    String input = (txt && strlen(txt) > 0) ? String(txt) : String("");
    lv_obj_del(modal);
    if (input.length() > 0 && s_chatSubmitCb) s_chatSubmitCb(input);
}

static void wifi_setup_save_cb(lv_event_t* e) {
    lv_obj_t* panel = (lv_obj_t*)lv_event_get_user_data(e);
    lv_obj_t* ta_ssid = lv_obj_get_child(panel, 1);
    lv_obj_t* ta_pass = lv_obj_get_child(panel, 2);
    const char* ssid = ta_ssid ? lv_textarea_get_text(ta_ssid) : "";
    const char* pass = ta_pass ? lv_textarea_get_text(ta_pass) : "";
    if (s_wifiSetupCb) s_wifiSetupCb(ssid ? ssid : "", pass ? pass : "");
    lv_obj_del(panel);
}

void uiShowWifiSetupScreen(void) {
    lv_obj_t* scr = lv_scr_act();
    lv_obj_t* panel = lv_obj_create(scr);
    lv_obj_set_size(panel, 300, 200);
    lv_obj_align(panel, LV_ALIGN_CENTER, 0, 0);
    lv_obj_set_style_radius(panel, 8, 0);
    lv_obj_move_foreground(panel);
    lv_obj_t* title = lv_label_create(panel);
    lv_label_set_text(title, i18n_wifi_setup_title());
    lv_obj_set_style_text_font(title, &lv_font_montserrat_14, 0);
    lv_obj_align(title, LV_ALIGN_TOP_MID, 0, 8);
    lv_obj_t* ta_ssid = lv_textarea_create(panel);
    lv_textarea_set_one_line(ta_ssid, true);
    lv_textarea_set_placeholder_text(ta_ssid, i18n_wifi_ssid_hint());
    lv_textarea_set_text(ta_ssid, WIFI_SSID);
    lv_obj_set_size(ta_ssid, 260, 36);
    lv_obj_align(ta_ssid, LV_ALIGN_TOP_MID, 0, 36);
    lv_obj_t* ta_pass = lv_textarea_create(panel);
    lv_textarea_set_one_line(ta_pass, true);
    lv_textarea_set_placeholder_text(ta_pass, i18n_wifi_pass_hint());
    lv_textarea_set_password_mode(ta_pass, true);
    lv_textarea_set_text(ta_pass, WIFI_PASS);
    lv_obj_set_size(ta_pass, 260, 36);
    lv_obj_align(ta_pass, LV_ALIGN_TOP_MID, 0, 80);
    lv_obj_t* btn = lv_btn_create(panel);
    lv_obj_set_size(btn, 160, 48);
    lv_obj_align(btn, LV_ALIGN_BOTTOM_MID, 0, -10);
    lv_obj_t* lbl = lv_label_create(btn);
    lv_label_set_text(lbl, i18n_wifi_save_btn());
    lv_obj_center(lbl);
    lv_obj_add_flag(lbl, LV_OBJ_FLAG_EVENT_BUBBLE);
    lv_obj_add_event_cb(btn, wifi_setup_save_cb, LV_EVENT_CLICKED, panel);
}


void uiShowMusicInput(void) {
    lv_obj_t* scr = lv_scr_act();
    lv_obj_t* modal = lv_obj_create(scr);
    lv_obj_set_size(modal, 280, 140);
    lv_obj_align(modal, LV_ALIGN_CENTER, 0, 0);
    lv_obj_set_style_radius(modal, 8, 0);
    lv_obj_move_foreground(modal);
    lv_obj_t* ta = lv_textarea_create(modal);
    lv_textarea_set_one_line(ta, true);
    lv_textarea_set_placeholder_text(ta, i18n_placeholder_music());
    lv_obj_set_size(ta, 240, 40);
    lv_obj_align(ta, LV_ALIGN_TOP_MID, 0, 12);
    lv_obj_t* btn = lv_btn_create(modal);
    lv_obj_set_size(btn, 120, 44);
    lv_obj_align(btn, LV_ALIGN_BOTTOM_MID, 0, -10);
    lv_obj_t* lbl = lv_label_create(btn);
    lv_label_set_text(lbl, i18n_btn_play());
    lv_obj_center(lbl);
    lv_obj_add_flag(lbl, LV_OBJ_FLAG_EVENT_BUBBLE);
    lv_obj_add_event_cb(btn, music_ok_cb, LV_EVENT_CLICKED, modal);
}

void uiShowChatInput(void) {
    lv_obj_t* scr = lv_scr_act();
    lv_obj_t* modal = lv_obj_create(scr);
    lv_obj_set_size(modal, 280, 140);
    lv_obj_align(modal, LV_ALIGN_CENTER, 0, 0);
    lv_obj_set_style_radius(modal, 8, 0);
    lv_obj_move_foreground(modal);
    lv_obj_t* ta = lv_textarea_create(modal);
    lv_textarea_set_one_line(ta, true);
    lv_textarea_set_placeholder_text(ta, i18n_placeholder_chat());
    lv_obj_set_size(ta, 240, 40);
    lv_obj_align(ta, LV_ALIGN_TOP_MID, 0, 12);
    lv_obj_t* btn = lv_btn_create(modal);
    lv_obj_set_size(btn, 120, 44);
    lv_obj_align(btn, LV_ALIGN_BOTTOM_MID, 0, -10);
    lv_obj_t* lbl = lv_label_create(btn);
    lv_label_set_text(lbl, i18n_btn_send());
    lv_obj_center(lbl);
    lv_obj_add_flag(lbl, LV_OBJ_FLAG_EVENT_BUBBLE);
    lv_obj_add_event_cb(btn, chat_ok_cb, LV_EVENT_CLICKED, modal);
}

void uiCreate(void) {
    lv_obj_t* scr = lv_scr_act();
    lv_obj_set_style_bg_color(scr, lv_color_hex(0x000000), 0);  /* 待机屏纯黑底 */
    createBlueyFace(scr);
    /* 待机屏仅眼睛+嘴巴，无标题/状态/按钮；功能仍可通过语音等回调触发 */
}
