#pragma once
#include <cstdint>

struct ControllerInfomation
{
    // servo
    uint8_t arm_catch : 1;
    uint8_t arm_release : 1;
    uint8_t joint_rotate_foward : 1;
    uint8_t joint_rotate_reverse : 1;
    // dc
    uint8_t left1_rotate_foward : 1;
    uint8_t left1_rotate_reverse : 1;
    uint8_t left2_rotate_foward : 1;
    uint8_t left2_rotate_reverse : 1;
    uint8_t right1_rotate_foward : 1;
    uint8_t right1_rotate_reverse : 1;
    uint8_t right2_rotate_foward : 1;
    uint8_t right2_rotate_reverse : 1;
    uint8_t reserve : 4;
    int8_t stick_right[2]; // 2byte
    int8_t stick_left[2];  // 2byte
} __attribute__((__packed__));

static_assert(sizeof(ControllerInfomation) == 6);
