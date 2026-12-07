#include "lvgl/lvgl.h"
#include "lvgl/demos/lv_demos.h"
#include "lv_drivers/display/fbdev.h"
#include "lv_drivers/indev/evdev.h"
#include <unistd.h>
#include <pthread.h>
#include <time.h>
#include <sys/time.h>

#define DISP_BUF_SIZE (600 * 1024)
// 声明内置宋体
// LV_FONT_DECLARE(lv_font_simsun_16_cjk);
LV_FONT_DECLARE(tingting); // 微软惊鸿字体

// 导入图片
LV_IMG_DECLARE(beijing);
LV_IMG_DECLARE(chengdu);
LV_IMG_DECLARE(shanwei);
LV_IMG_DECLARE(chongqing);

// 图片容器
lv_obj_t * img_component;
// 图片路径数组
// const lv_img_dsc_t * pics[4] = {&beijing, &chengdu, &shanwei, &chongqing};

// 路径A:/ 即为开发板的 根路径
const char * pics[4] = {"A:/mycode/images/汕尾海丰.bmp", "A:/mycode/images/重庆魁星楼.bmp",
                        "A:/mycode/images/北京飞广州.bmp", "A:/mycode/images/成都熊猫基地.bmp"};

// 图片索引
int img_idx = 0;

// 按钮点击事件 传递的参数 类型
typedef struct
{
    char * label;         // 文本
    lv_obj_t * box;       // 屏幕中心的容器
    lv_obj_t * box_label; // 容器的内容
    lv_color_t color;     // 容器的颜色

    int idx;

} evt_obj, *evt_obj_p;

// 按钮点击事件的 回调函数
static void event_handler(lv_event_t * e)
{

    // printf("%s\n", e->user_data); // 传输纯文本参数
    // printf("%s\n", lv_event_get_user_data(e)); // 等价于上面

    // 获取到事件参数
    evt_obj_p param = (evt_obj_p)lv_event_get_user_data(e);
    if(param == NULL) {
        printf("没有获取到数据\n");
        return;
    }
    // printf("%s\n", param->label);                           // 输出描述
    // lv_obj_set_style_bg_color(param->box, param->color, 0); // 设置盒子的背景颜色
    // lv_label_set_text(param->box_label, param->label);      // 设置盒子的文本内容

    // 切换图片
    if(param->idx == -1) {
        img_idx = --img_idx < 0 ? 3 : img_idx;
    } else {
        img_idx = ++img_idx % 4;
    }
    // 切换图片
    lv_img_set_src(img_component, pics[img_idx]);
    printf("当前显示第 %d 张图片: %s\n", img_idx + 1, pics[img_idx]);

    // 测试文件能否打开
    lv_fs_file_t f;
    lv_fs_res_t res = lv_fs_open(&f, "A:/mycode/images/beijing.bmp", LV_FS_MODE_RD);
    // if(res == LV_FS_RES_OK) {
    //     printf("文件打开成功！\n");
    //     lv_fs_close(&f);
    // } else {
    //     printf("文件打开失败，错误码: %d\n", res);
    // }

    lv_event_code_t code = lv_event_get_code(e);
    if(code == LV_EVENT_CLICKED) {
        LV_LOG_USER("Clicked");
    } else if(code == LV_EVENT_VALUE_CHANGED) {
        LV_LOG_USER("Toggled");
    }
}

// 列表项点击事件的回调函数
static void list_item_click(lv_event_t * e)
{
    // 获取到事件参数
    evt_obj_p param = (evt_obj_p)lv_event_get_user_data(e);
    if(param == NULL) {
        printf("没有获取到数据\n");
        return;
    }

    printf("%d\n", param);
}

int main(void)
{
    /*LittlevGL init*/ // 初始化内核
    lv_init();

    // jc 指定整个界面的字体为宋体
    lv_theme_t * th = lv_theme_default_init(NULL, lv_palette_main(LV_PALETTE_BLUE), lv_palette_main(LV_PALETTE_RED),
                                            false, &tingting); // 在这里指定默认字体
    // 验证字体是否设置生效
    // if(th) {
    //     printf("当前主题字体指针: %p\n", th->font_small);
    //     printf("你的字体指针: %p\n", &tingting);
    // }

    /*Linux frame buffer device init*/ // 初始化显示设备 （打开显示设备、内存映射、初始化显示缓冲区）
    fbdev_init();

    /*A small buffer for LittlevGL to draw the screen's content*/
    static lv_color_t buf[DISP_BUF_SIZE];

    /*Initialize a descriptor for the buffer*/ // 准备绘图缓冲区
    static lv_disp_draw_buf_t disp_buf;
    lv_disp_draw_buf_init(&disp_buf, buf, NULL, DISP_BUF_SIZE);

    /*Initialize and register a display driver*/ // 初始化并注册显示驱动程序
    static lv_disp_drv_t disp_drv;
    lv_disp_drv_init(&disp_drv);
    disp_drv.draw_buf = &disp_buf;
    disp_drv.flush_cb = fbdev_flush;
    disp_drv.hor_res  = 1024;
    disp_drv.ver_res  = 600;
    lv_disp_drv_register(&disp_drv);

    evdev_init(); // 初始化输入设备 触摸屏  -- TODO  event10 -> event6
    static lv_indev_drv_t indev_drv_1;
    lv_indev_drv_init(&indev_drv_1); /*Basic initialization*/
    indev_drv_1.type = LV_INDEV_TYPE_POINTER;

    /*This function will be called periodically (by the library) to get the mouse position and state*/
    indev_drv_1.read_cb      = evdev_read;
    lv_indev_t * mouse_indev = lv_indev_drv_register(&indev_drv_1);

    /*为鼠标设置光标*/
    // LV_IMG_DECLARE(mouse_cursor_icon)
    // lv_obj_t * cursor_obj = lv_img_create(lv_scr_act()); /*为光标创建图像对象 */
    // lv_img_set_src(cursor_obj, &mouse_cursor_icon);      /*设置图像源*/
    // lv_indev_set_cursor(mouse_indev, cursor_obj);        /*将图像对象连接到驱动程序*/

    // 设置屏幕的字体为tingting, 让其所有子元素继承
    lv_obj_set_style_text_font(lv_scr_act(), &tingting, 0);

    /*Create a Demo*/

    /* 3. 依次创建 4 个图片控件 */
    // pics[4] = {&beijing, &chengdu, &shanwei, &chongqing};
    // for (int i = 0; i < 4; i++) {
    //     lv_obj_t * img = lv_img_create(cont);
    //     lv_img_set_src(img, pics[i]);
    // }

#if 0 
   

    // 在活跃屏幕 创建 新对象 box
    // lv_obj_t * box = lv_obj_create(lv_scr_act());
    // lv_obj_set_size(box, 300, 300);
    // lv_obj_set_style_bg_color(box, lv_color_hex(0xffffff), 0);
    // lv_obj_align(box, LV_ALIGN_CENTER, 0, 0);

    // 创建标签(label)组件
    // 在box中创建 label
    // lv_obj_t * box_label = lv_label_create(box);
    // lv_label_set_long_mode(box_label, LV_LABEL_LONG_SCROLL); // 设置长文本模式
    // lv_obj_set_size(box_label, 300, 16);
    // // lv_obj_set_pos()
    // lv_obj_set_style_text_font(box_label, &lv_font_montserrat_16, 0); // 设置标签字体
    // lv_label_set_text(box_label, "");                                 // 设置文本内容
    // lv_obj_center(box_label);                                         // 文本居中

   


    // 创建列表组件
    lv_obj_t * list = lv_list_create(lv_scr_act());

    lv_obj_set_size(list, 200, 400);
    // 添加文本
    // lv_list_add_text(list, "item 1");
    // lv_list_add_text(list, "item 2");

    // 添加列表按钮
    lv_obj_t * btn;
    btn = lv_list_add_btn(list, LV_SYMBOL_FILE, "汕尾海丰");
    lv_obj_set_style_text_font(btn, &lv_font_simsun_16_cjk, 0); // 设置标签字体
    lv_obj_add_event_cb(btn, list_item_click, LV_EVENT_CLICKED, 1);

    btn = lv_list_add_btn(list, LV_SYMBOL_FILE, "重庆魁星楼");
    lv_obj_set_style_text_font(btn, &lv_font_simsun_16_cjk, 0); // 设置标签字体
    lv_obj_add_event_cb(btn, list_item_click, LV_EVENT_CLICKED, 2);

    btn = lv_list_add_btn(list, LV_SYMBOL_FILE, "北京飞广州");
    lv_obj_set_style_text_font(btn, &lv_font_simsun_16_cjk, 0); // 设置标签字体
    lv_obj_add_event_cb(btn, list_item_click, LV_EVENT_CLICKED, 3);

    btn = lv_list_add_btn(list, LV_SYMBOL_FILE, "成都熊猫基地");
    lv_obj_set_style_text_font(btn, &lv_font_simsun_16_cjk, 0); // 设置标签字体
    lv_obj_add_event_cb(btn, list_item_click, LV_EVENT_CLICKED, 4);


    // 文本输入框
    lv_obj_t * ta = lv_textarea_create(lv_scr_act());
    lv_obj_set_size(ta, 200, 200); // 大小
    lv_textarea_set_placeholder_text(ta, "Please enter content...");
    lv_textarea_set_text(ta, "AI If this trend continues, within two months, humanity will enter 2027  --  2026.12.01");
    lv_textarea_set_one_line(ta, true);      // 单行模式
    // lv_textarea_set_password_mode(ta, true); // 密码模式
    lv_textarea_set_max_length(ta, 120);      // 最大长度
    lv_obj_set_style_text_font(ta, &lv_font_montserrat_48, 0); // 设置标签字体
    lv_obj_center(ta);
#endif

    // 设置tabview
    lv_obj_t * tabview = lv_tabview_create(lv_scr_act(), LV_DIR_LEFT, 80);
    lv_obj_set_size(tabview, 1024, 600);
    lv_obj_center(tabview);

    // 创建tab
    lv_obj_t * tabbar_login = lv_tabview_add_tab(tabview, "登录");
    lv_obj_t * tabbar_img   = lv_tabview_add_tab(tabview, "图片");
    lv_obj_t * tabbar_demo  = lv_tabview_add_tab(tabview, "演示");
    lv_obj_t * tabbar_mine  = lv_tabview_add_tab(tabview, "我的");

    // 在演示页创建label
    lv_obj_t * label_3 = lv_label_create(tabbar_demo);
    // 给label设置文本 加入到演示页
    lv_label_set_text(label_3, "这是第一个选项卡\n\n"
                               "如果选项卡的\n"
                               "内容\n"
                               "也变得\n"
                               "比\n"
                               "容器\n"
                               "更长\n"
                               "然后它\n"
                               "会自动地\n"
                               "变成\n"
                               "可滚动。\n"
                               "\n"
                               "\n"
                               "\n"
                               "你能看到吗？");
    lv_obj_center(label_3);

    // 在登录页 创建表单容器： 账号登录注册
    lv_obj_t * form_container = lv_obj_create(tabbar_login);
    lv_obj_set_size(form_container, 944, 600);
    lv_obj_center(form_container);
    // 开启flex布局
    lv_obj_set_flex_flow(form_container, LV_FLEX_FLOW_COLUMN);
    // 这里的交叉轴和多根轴线在单根轴线时交叉轴不生效, 暂时设置多根轴线和交叉轴对齐方式一致则生效
    lv_obj_set_flex_align(form_container, LV_FLEX_ALIGN_CENTER, LV_FLEX_ALIGN_CENTER, LV_FLEX_ALIGN_CENTER);

    // 账号
    lv_obj_t * account_textarea = lv_textarea_create(form_container);
    lv_textarea_set_placeholder_text(account_textarea, "请输入账号");
    lv_obj_set_style_width(account_textarea, 300, 0);

    // 密码
    lv_obj_t * password_textarea = lv_textarea_create(form_container);
    lv_textarea_set_placeholder_text(password_textarea, "请输入密码");
    lv_obj_set_style_width(password_textarea, 300, 0);

    // 登录按钮
    lv_obj_t * login_btn = lv_btn_create(form_container);
    lv_obj_set_size(login_btn, 300, 50);
    lv_obj_set_style_bg_color(login_btn, lv_color_hex(0x177bff), 0);
    lv_obj_t * login_label = lv_label_create(login_btn);
    lv_label_set_text(login_label, "登录");
    lv_obj_center(login_label);

    // 注册按钮
    lv_obj_t * register_btn = lv_btn_create(form_container);
    lv_obj_set_size(register_btn, 300, 50);
    lv_obj_set_style_bg_color(register_btn, lv_color_hex(0x177bff), 0);
    lv_obj_t * register_label = lv_label_create(register_btn);
    lv_label_set_text(register_label, "注册");
    lv_obj_set_style_text_font(register_btn, &tingting, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_center(register_label);

    // 在图片页面 创建图片组件
    img_component = lv_img_create(tabbar_img);
    // 设置图片显示数据
    lv_img_set_src(img_component, pics[img_idx]);
    lv_obj_set_size(img_component, 944, 600);

    // 创建按钮组件
    lv_obj_t * default_btn = lv_btn_create(img_component); // img_component 获取当前屏幕对象
    lv_obj_set_size(default_btn, 140, 50);                 // 设置按钮大小
    lv_obj_set_style_bg_color(default_btn, lv_color_hex(0x177bff), LV_STATE_DEFAULT);
    lv_obj_align(default_btn, LV_ALIGN_LEFT_MID, 0, 0); // 居中对齐
    // lv_obj_set_pos(default_btn, -20, 0);
    lv_obj_t * label1 = lv_label_create(default_btn); // 创建按钮标签
    lv_label_set_text(label1, "上一张");              // 设置按钮标签文本
    lv_obj_center(label1);                            // 居中按钮标签

    lv_obj_t * warning_btn = lv_btn_create(img_component);
    lv_obj_set_size(warning_btn, 140, 50);
    lv_obj_set_style_bg_color(warning_btn, lv_color_hex(0xff0000), LV_STATE_DEFAULT);
    lv_obj_align(warning_btn, LV_ALIGN_RIGHT_MID, -10, 0);
    // lv_obj_set_pos(warning_btn, 20, 0);
    lv_obj_t * label2 = lv_label_create(warning_btn); // 创建按钮标签
    lv_label_set_text(label2, "下一张");              // 设置按钮标签文本
    lv_obj_center(label2);                            // 居中按钮标签

    static evt_obj param1;
    // param1.label = "1The left button is pressed1The left button is pressed1The left button is pressed1The left button
    // is pressed"; param1.box       = box; param1.box_label = box_label; param1.color     = lv_color_hex(0x177bff);
    param1.idx = -1;

    static evt_obj param2;
    // param2.label = "2The button on the right is pressed2The button on the right is pressed2The button on the right is
    // pressed"; param2.box       = box; param2.box_label = box_label; param2.color     = lv_color_hex(0xff0000);
    param2.idx = 1;

    // 给按钮添加事件
    lv_obj_add_event_cb(default_btn, event_handler, LV_EVENT_PRESSED, &param1);
    lv_obj_add_event_cb(warning_btn, event_handler, LV_EVENT_PRESSED, &param2);

    /** LVGL的时基函数本质是一个虚拟时间计数器 */
    /*Handle LitlevGL tasks (tickless mode)*/
    while(1) {
        lv_timer_handler();
        usleep(5000);
    }
    return 0;
}

/*Set in lv_conf.h as `LV_TICK_CUSTOM_SYS_TIME_EXPR`*/
uint32_t custom_tick_get(void)
{
    static uint64_t start_ms = 0;
    if(start_ms == 0) {
        struct timeval tv_start;
        gettimeofday(&tv_start, NULL);
        start_ms = (tv_start.tv_sec * 1000000 + tv_start.tv_usec) / 1000;
    }

    struct timeval tv_now;
    gettimeofday(&tv_now, NULL);
    uint64_t now_ms;
    now_ms = (tv_now.tv_sec * 1000000 + tv_now.tv_usec) / 1000;

    uint32_t time_ms = now_ms - start_ms;
    return time_ms;
}
