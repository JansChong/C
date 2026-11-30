#include "lvgl/lvgl.h"

void obj_test(void){

    // 获取当前活跃屏幕
    lv_obj_t * scr = lv_scr_act();

    // 在当前活跃屏幕 创建一个基础对象
    lv_obj_t * obj = lv_obj_create(scr); 

    
    lv_obj_set_align(obj, LV_ALIGN_CENTER);
}