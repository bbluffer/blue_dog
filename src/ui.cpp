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

static void my_disp_flush(lv_disp_drv_t* disp, const lv_area_t* area, lv_color_t* color_p) {
    uint32_t w = area->x2 - area->x1 + 1;
    uint32_t h = area->y2 - area->y1 + 1;
    M5.Lcd.startWrite();
    M5.Lcd.setAddrWindow(area->x1, area->y1, w, h);
    M5.Lcd.pushColors((uint16_t*)color_p, w * h, true);
    M5.Lcd.endWrite();
    lv_disp_flush_ready(disp);
}

static void my_touchpad_read(lv_indev_drv_t* indev, lv_indev_data_t* data) {
    TouchPoint_t pos = M5.Touch.getPressPoint();
    if (pos.x != -1 && pos.y != -1) {
        data->point.x = pos.x;
        data->point.y = pos.y;
        data->state = LV_INDEV_STATE_PRESSED;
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

void uiShowMusicInput(void) {
    lv_obj_t* scr = lv_scr_act();
    lv_obj_t* modal = lv_obj_create(scr);
    lv_obj_set_size(modal, 280, 140);
    lv_obj_align(modal, LV_ALIGN_CENTER, 0, 0);
    lv_obj_set_style_radius(modal, 8, 0);
    lv_obj_t* ta = lv_textarea_create(modal);
    lv_textarea_set_one_line(ta, true);
    lv_textarea_set_placeholder_text(ta, i18n_placeholder_music());
    lv_obj_set_size(ta, 240, 40);
    lv_obj_align(ta, LV_ALIGN_TOP_MID, 0, 12);
    lv_obj_t* btn = lv_btn_create(modal);
    lv_obj_set_size(btn, 100, 36);
    lv_obj_align(btn, LV_ALIGN_BOTTOM_MID, 0, -12);
    lv_obj_t* lbl = lv_label_create(btn);
    lv_label_set_text(lbl, i18n_btn_play());
    lv_obj_center(lbl);
    lv_obj_add_event_cb(btn, music_ok_cb, LV_EVENT_CLICKED, modal);
}

void uiShowChatInput(void) {
    lv_obj_t* scr = lv_scr_act();
    lv_obj_t* modal = lv_obj_create(scr);
    lv_obj_set_size(modal, 280, 140);
    lv_obj_align(modal, LV_ALIGN_CENTER, 0, 0);
    lv_obj_set_style_radius(modal, 8, 0);
    lv_obj_t* ta = lv_textarea_create(modal);
    lv_textarea_set_one_line(ta, true);
    lv_textarea_set_placeholder_text(ta, i18n_placeholder_chat());
    lv_obj_set_size(ta, 240, 40);
    lv_obj_align(ta, LV_ALIGN_TOP_MID, 0, 12);
    lv_obj_t* btn = lv_btn_create(modal);
    lv_obj_set_size(btn, 100, 36);
    lv_obj_align(btn, LV_ALIGN_BOTTOM_MID, 0, -12);
    lv_obj_t* lbl = lv_label_create(btn);
    lv_label_set_text(lbl, i18n_btn_send());
    lv_obj_center(lbl);
    lv_obj_add_event_cb(btn, chat_ok_cb, LV_EVENT_CLICKED, modal);
}

void uiCreate(void) {
    lv_obj_t* scr = lv_scr_act();
    lv_obj_t* title = lv_label_create(scr);
    lv_label_set_text(title, i18n_title());
    lv_obj_set_style_text_font(title, &lv_font_montserrat_24, 0);
    lv_obj_align(title, LV_ALIGN_TOP_MID, 0, 10);
    createBlueyFace(scr);
    g_statusLabel = lv_label_create(scr);
    lv_label_set_text(g_statusLabel, i18n_idle());
    lv_obj_set_style_text_color(g_statusLabel, lv_color_hex(0xFFFFFF), 0);
    lv_obj_align(g_statusLabel, LV_ALIGN_TOP_MID, 0, 168);

    lv_obj_t* btnStory = lv_btn_create(scr);
    lv_obj_set_size(btnStory, 80, 60);
    lv_obj_align(btnStory, LV_ALIGN_BOTTOM_LEFT, 20, -20);
    lv_obj_t* lblStory = lv_label_create(btnStory);
    lv_label_set_text(lblStory, i18n_btn_story());
    lv_obj_center(lblStory);
    lv_obj_add_event_cb(btnStory, [](lv_event_t* e) { if (s_storyCb) s_storyCb(); }, LV_EVENT_CLICKED, NULL);

    lv_obj_t* btnMusic = lv_btn_create(scr);
    lv_obj_set_size(btnMusic, 80, 60);
    lv_obj_align(btnMusic, LV_ALIGN_BOTTOM_MID, 0, -20);
    lv_obj_t* lblMusic = lv_label_create(btnMusic);
    lv_label_set_text(lblMusic, i18n_btn_music());
    lv_obj_center(lblMusic);
    lv_obj_add_event_cb(btnMusic, [](lv_event_t* e) { uiShowMusicInput(); }, LV_EVENT_CLICKED, NULL);

    lv_obj_t* btnChat = lv_btn_create(scr);
    lv_obj_set_size(btnChat, 80, 60);
    lv_obj_align(btnChat, LV_ALIGN_BOTTOM_RIGHT, -20, -20);
    lv_obj_t* lblChat = lv_label_create(btnChat);
    lv_label_set_text(lblChat, i18n_btn_chat());
    lv_obj_center(lblChat);
    lv_obj_add_event_cb(btnChat, [](lv_event_t* e) { uiShowChatInput(); }, LV_EVENT_CLICKED, NULL);
}
