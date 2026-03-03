/**
 * 布鲁伊脸部与嘴巴动画、挥手爪
 */
#ifndef BLUE_DOG_BLUEY_FACE_H
#define BLUE_DOG_BLUEY_FACE_H

#include <lvgl.h>

void createBlueyFace(lv_obj_t* parent);

/** 开始说话时调用：显示爪子、张嘴 */
void blueyFaceOnSpeakStart(void);
/** 说完时调用：闭嘴、隐藏爪子 */
void blueyFaceOnSpeakEnd(void);
/** 说话过程中每帧调用：嘴型切换、挥手（返回是否正在说话） */
bool blueyFaceTick(void);

#endif /* BLUE_DOG_BLUEY_FACE_H */
