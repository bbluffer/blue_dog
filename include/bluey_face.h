/**
 * 首页机器人脸（参考 Stack-chan：两圆点眼睛 + 一条线嘴巴）
 * 支持表情与说话时嘴巴动画
 */
#ifndef BLUE_DOG_BLUEY_FACE_H
#define BLUE_DOG_BLUEY_FACE_H

#include <lvgl.h>

/** 表情（参考 stack-chan/m5stack-avatar Expression） */
typedef enum {
    FACE_NEUTRAL,
    FACE_HAPPY,
    FACE_SAD,
    FACE_SLEEPY,
    FACE_ANGRY
} face_expression_t;

void createBlueyFace(lv_obj_t* parent);

/** 设置表情 */
void blueyFaceSetExpression(face_expression_t exp);

/** 开始说话：嘴巴开合动画 */
void blueyFaceOnSpeakStart(void);
/** 说完：恢复闭嘴 */
void blueyFaceOnSpeakEnd(void);
/** 说话过程中每帧调用，返回是否正在说话 */
bool blueyFaceTick(void);

#endif /* BLUE_DOG_BLUEY_FACE_H */
