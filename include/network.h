/**
 * 网络与显示初始化：WiFi、M5 屏幕
 * WiFi 凭证优先从 NVS 读取；若无则需在开机时通过 UI 输入并保存。
 */
#ifndef BLUE_DOG_NETWORK_H
#define BLUE_DOG_NETWORK_H

#include <Arduino.h>

void setupDisplay(void);

/** 从 NVS 读取已保存的 WiFi，返回是否有效（两者均非空） */
bool networkLoadCredentials(String* ssid, String* pass);

/** 将 SSID/密码写入 NVS，后续开机自动使用 */
void networkSaveCredentials(const char* ssid, const char* pass);

/** 使用给定凭证连接 WiFi（阻塞至连接成功或超时） */
void networkConnect(const char* ssid, const char* pass);

/** 首次无凭证时：在保存并连接后调用，用于结束“等待设置”循环 */
void networkMarkSetupDone(void);

/** 是否已完成 WiFi 设置（用户已点保存或已有保存的凭证并连接） */
bool networkSetupComplete(void);

/** 若 NVS 有凭证则连接；无则直接返回，由主流程显示 WiFi 设置界面 */
void setupNetwork(void);

#endif /* BLUE_DOG_NETWORK_H */
