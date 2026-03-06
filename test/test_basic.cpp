/**
 * Bluey Agent - 最小单元测试
 * 仅用于满足 PlatformIO Test Runner「有测试可运行」的要求
 */
#include <Arduino.h>
#include <unity.h>

void setUp(void) {}
void tearDown(void) {}

void test_placeholder(void) {
    TEST_ASSERT_TRUE(1);
}

void setup() {
    delay(2000);
    UNITY_BEGIN();
    RUN_TEST(test_placeholder);
    UNITY_END();
}

void loop() {}
