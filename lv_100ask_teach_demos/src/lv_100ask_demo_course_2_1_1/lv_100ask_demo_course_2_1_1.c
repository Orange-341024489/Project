/**
 ******************************************************************************
 * @file    lv_100ask_demo_course_2_1_1.c
 * @author  鐧鹃棶绉戞妧
 * @version V1.0
 * @date    2021-12-02
 * @brief	2_1_1璇剧殑璇惧爞浠ｇ爜
 ******************************************************************************
 * Change Logs:
 * Date           Author          Notes
 * 2021-12-02     zhouyuebiao     First version
 ******************************************************************************
 * @attention
 *
 * Copyright (C) 2008-2021 娣卞湷鐧鹃棶缃戠?戞妧鏈夐檺鍏?鍙?<https://www.100ask.net/>
 * All rights reserved
 *
 ******************************************************************************
 */


/*********************
 *      INCLUDES
 *********************/
#include "../../lv_100ask_teach_demos.h"

#if LV_USE_100ASK_DEMO_COURSE_2_1_1

#include "lv_100ask_demo_course_2_1_1.h"


/*********************
 *      DEFINES--基础对象(lv_obj)，"Hello, LVGL!"
 *********************/


/**********************
 *  STATIC VARIABLES--基础对象(lv_obj)，"Hello, LVGL!"
 **********************/

void lv_100ask_demo_course_2_1_1(void)
{
    /* 1. 创建一个对象，命名为square */
   lv_obj_t* square = lv_obj_create(lv_scr_act());
   /*2.设置对象的大小*/
   lv_obj_set_size(square, 512, 512);
   /*3.设置对象的位置*/
   lv_obj_set_pos(square,lv_pct(25),lv_pct(20));
   /*4.设置样式*/
   // 设置背景颜色
    lv_obj_set_style_bg_color(square, lv_color_hex(0x000000), 0);
    // 设置背景不透明度
    //lv_obj_set_style_bg_opa(square, LV_OPA_100, 0);
}

#endif /* LV_USE_100ASK_DEMO_COURSE_2_1_1 */
