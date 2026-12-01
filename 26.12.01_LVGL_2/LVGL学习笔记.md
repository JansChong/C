# LVGL 学习笔记（前端开发者视角）

> 本文从前端开发的视角，将 LVGL（Light and Versatile Graphics Library）与 HTML/CSS/JS 的概念进行类比，帮助前端开发者快速上手 LVGL。
>
> 适用版本：LVGL v8.x / v9.x

---

## 目录

- [一、核心概念速览](#一核心概念速览)
- [二、组件（Widgets）](#二组件widgets)
  - [2.1 基础对象（Base Object）](#21-基础对象base-object)
  - [2.2 容器组件](#22-容器组件)
  - [2.3 文本组件](#23-文本组件)
  - [2.4 按钮组件](#24-按钮组件)
  - [2.5 输入框组件](#25-输入框组件)
  - [2.6 图片组件](#26-图片组件)
  - [2.7 列表组件](#27-列表组件)
  - [2.8 表格组件](#28-表格组件)
  - [2.9 选择器组件](#29-选择器组件)
  - [2.10 进度/指示器组件](#210-进度指示器组件)
  - [2.11 其他组件](#211-其他组件)
- [三、组件状态（States）](#三组件状态states)
  - [3.1 内置状态](#31-内置状态)
  - [3.2 自定义状态](#32-自定义状态)
  - [3.3 状态组合与优先级](#33-状态组合与优先级)
- [四、样式（Styles）](#四样式styles)
  - [4.1 样式基础](#41-样式基础)
  - [4.2 尺寸与位置](#42-尺寸与位置)
  - [4.3 文本样式](#43-文本样式)
  - [4.4 字体样式](#44-字体样式)
  - [4.5 背景样式](#45-背景样式)
  - [4.6 边框样式](#46-边框样式)
  - [4.7 轮廓样式](#47-轮廓样式)
  - [4.8 阴影样式](#48-阴影样式)
  - [4.9 内边距（Padding）](#49-内边距padding)
  - [4.10 外边距（Margin）](#410-外边距margin)
  - [4.11 Flex 布局](#411-flex-布局)
  - [4.12 Grid 布局](#412-grid-布局)
  - [4.13 过渡动画（Transition）](#413-过渡动画transition)
  - [4.14 样式层级与生效规则](#414-样式层级与生效规则)
- [五、事件（Events）](#五事件events)
  - [5.1 事件基础](#51-事件基础)
  - [5.2 输入设备事件（触摸/鼠标）](#52-输入设备事件触摸鼠标)
  - [5.3 点击相关事件](#53-点击相关事件)
  - [5.4 滚动事件](#54-滚动事件)
  - [5.5 手势事件](#55-手势事件)
  - [5.6 键盘事件](#56-键盘事件)
  - [5.7 焦点事件](#57-焦点事件)
  - [5.8 值变化事件](#58-值变化事件)
  - [5.9 绘制事件](#59-绘制事件)
  - [5.10 其他事件](#510-其他事件)
  - [5.11 事件对象（Event Object）](#511-事件对象event-object)
  - [5.12 事件冒泡与捕获](#512-事件冒泡与捕获)
- [六、动画（Animations）](#六动画animations)
- [七、定时器（Timers）](#七定时器timers)
- [八、主题（Themes）](#八主题themes)
- [九、与前端开发的差异总结](#九与前端开发的差异总结)
- [十、常用代码模板](#十常用代码模板)

---

## 一、核心概念速览

| 前端概念 | LVGL 对应 | 说明 |
|---------|----------|------|
| HTML 元素 | `lv_obj_t` | LVGL 中所有组件的基类 |
| CSS 样式 | `lv_style_t` + `lv_style_set_xxx()` | 通过样式对象设置属性 |
| CSS 选择器 | 样式添加到对象的特定状态 | 如 `LV_STATE_PRESSED` 对应 `:active` |
| class 类 | 样式对象（可复用） | 一个样式对象可添加给多个对象 |
| JS 事件监听 | `lv_obj_add_event_cb(obj, callback, event_code, user_data)` | 回调函数机制 |
| DOM 树 | 对象树（父子关系） | 通过 `lv_obj_create(parent)` 建立父子关系 |
| 浏览器渲染 | LVGL 渲染引擎 + 显示驱动 | 每帧刷新，需配合显示驱动 |
| z-index | `lv_obj_set_style_z_index()` | 控制堆叠顺序 |

---

## 二、组件（Widgets）

### 2.1 基础对象（Base Object）

**对应前端**：`<div>`

```c
// 创建一个基础对象（类似 div）
lv_obj_t * obj = lv_obj_create(parent);

// 设置尺寸
lv_obj_set_size(obj, 200, 150);        // width: 200px, height: 150px
lv_obj_set_width(obj, 200);            // 仅宽度
lv_obj_set_height(obj, 150);           // 仅高度

// 设置位置
lv_obj_set_pos(obj, 100, 50);          // left: 100px, top: 50px
lv_obj_set_x(obj, 100);
lv_obj_set_y(obj, 50);

// 对齐方式
lv_obj_center(obj);                    // 水平垂直居中
lv_obj_align(obj, LV_ALIGN_CENTER, 0, 0);  // 对齐 + 偏移
```

**常用对齐方式（LV_ALIGN_xxx）**：

| 对齐常量 | 对应 CSS | 说明 |
|---------|---------|------|
| `LV_ALIGN_TOP_LEFT` | `top:0; left:0` | 左上角 |
| `LV_ALIGN_TOP_MID` | `top:0; left:50%` + translateX(-50%) | 顶部居中 |
| `LV_ALIGN_TOP_RIGHT` | `top:0; right:0` | 右上角 |
| `LV_ALIGN_LEFT_MID` | `left:0; top:50%` + translateY(-50%) | 左侧居中 |
| `LV_ALIGN_CENTER` | `top:50%; left:50%` + translate(-50%,-50%) | 居中 |
| `LV_ALIGN_RIGHT_MID` | `right:0; top:50%` | 右侧居中 |
| `LV_ALIGN_BOTTOM_LEFT` | `bottom:0; left:0` | 左下角 |
| `LV_ALIGN_BOTTOM_MID` | `bottom:0; left:50%` | 底部居中 |
| `LV_ALIGN_BOTTOM_RIGHT` | `bottom:0; right:0` | 右下角 |

---

### 2.2 容器组件

#### 2.2.1 Page（页面容器）

**对应前端**：带滚动的 `<div>` + `overflow: auto`

```c
lv_obj_t * page = lv_page_create(parent);
lv_obj_set_size(page, 200, 150);

// 向页面中添加内容
lv_obj_t * content = lv_obj_create(lv_page_get_scrollable(page));
```

#### 2.2.2 Tabview（标签页）

**对应前端**：`<tabs>` 组件 / tab 切换

```c
lv_obj_t * tabview = lv_tabview_create(parent, LV_DIR_TOP, 50);

// 添加标签页
lv_obj_t * tab1 = lv_tabview_add_tab(tabview, "首页");
lv_obj_t * tab2 = lv_tabview_add_tab(tabview, "设置");
lv_obj_t * tab3 = lv_tabview_add_tab(tabview, "关于");

// 往标签页里加内容
lv_obj_t * label = lv_label_create(tab1);
lv_label_set_text(label, "这是首页");
```

#### 2.2.3 Tileview（瓦片视图）

**对应前端**：Swiper / 滑动分页

```c
lv_obj_t * tileview = lv_tileview_create(parent);

// 创建瓦片（每一页）
lv_obj_t * tile1 = lv_tileview_add_tile(tileview, 0, 0, LV_DIR_HOR);
lv_obj_t * tile2 = lv_tileview_add_tile(tileview, 1, 0, LV_DIR_HOR);
lv_obj_t * tile3 = lv_tileview_add_tile(tileview, 2, 0, LV_DIR_HOR);
```

#### 2.2.4 Panel（面板）

**对应前端**：`<section>` / `<div class="panel">`

```c
// v9.x 中 lv_obj 本身就可以当作 panel 使用
// v8.x 中 lv_cont 已被 lv_obj 取代
```

---

### 2.3 文本组件

#### 2.3.1 Label（标签）

**对应前端**：`<span>` / `<p>`

```c
lv_obj_t * label = lv_label_create(parent);

// 设置文本
lv_label_set_text(label, "Hello LVGL");
lv_label_set_text_fmt(label, "数值: %d", 123);  // 格式化文本

// 文本过长处理
lv_label_set_long_mode(label, LV_LABEL_LONG_WRAP);      // 自动换行
lv_label_set_long_mode(label, LV_LABEL_LONG_SCROLL);    // 滚动
lv_label_set_long_mode(label, LV_LABEL_LONG_DOT);       // 省略号...
lv_label_set_long_mode(label, LV_LABEL_LONG_CLIP);      // 裁剪

// 文本对齐（需配合宽度）
lv_obj_set_width(label, 200);
lv_obj_set_style_text_align(label, LV_TEXT_ALIGN_CENTER, 0);
```

**长文本模式对比**：

| 模式 | 对应 CSS | 效果 |
|------|---------|------|
| `LV_LABEL_LONG_WRAP` | `white-space: normal; word-wrap: break-word` | 自动换行 |
| `LV_LABEL_LONG_DOT` | `text-overflow: ellipsis` | 末尾省略号 |
| `LV_LABEL_LONG_SCROLL` | - | 自动滚动循环 |
| `LV_LABEL_LONG_SCROLL_CIRCULAR` | - | 环形滚动 |
| `LV_LABEL_LONG_CLIP` | `overflow: hidden` | 直接裁剪 |

#### 2.3.2 Span（富文本）

**对应前端**：`<span>` 内联样式组合

```c
lv_obj_t * span = lv_spangroup_create(parent);

// 创建不同样式的 span
lv_span_t * s1 = lv_spangroup_new_span(span, &style1);
lv_span_set_text(s1, "红色加粗 ");

lv_span_t * s2 = lv_spangroup_new_span(span, &style2);
lv_span_set_text(s2, "蓝色普通");
```

---

### 2.4 按钮组件

#### 2.4.1 Button（普通按钮）

**对应前端**：`<button>`

```c
lv_obj_t * btn = lv_btn_create(parent);
lv_obj_set_size(btn, 120, 50);
lv_obj_center(btn);

// 按钮上的文字
lv_obj_t * label = lv_label_create(btn);
lv_label_set_text(label, "点击我");
lv_obj_center(label);

// 添加点击事件
lv_obj_add_event_cb(btn, btn_event_handler, LV_EVENT_CLICKED, NULL);
```

#### 2.4.2 Button Matrix（按钮矩阵）

**对应前端**：计算器键盘 / 九宫格按钮

```c
static const char * btnm_map[] = {"1", "2", "3", "\n",
                                  "4", "5", "6", "\n",
                                  "7", "8", "9", ""};

lv_obj_t * btnm = lv_btnmatrix_create(parent);
lv_btnmatrix_set_map(btnm, btnm_map);
lv_obj_set_size(btnm, 200, 150);
```

#### 2.4.3 Checkbox（复选框）

**对应前端**：`<input type="checkbox">`

```c
lv_obj_t * cb = lv_checkbox_create(parent);
lv_checkbox_set_text(cb, "我同意");

// 获取/设置选中状态
bool checked = lv_obj_has_state(cb, LV_STATE_CHECKED);
lv_obj_add_state(cb, LV_STATE_CHECKED);    // 选中
lv_obj_clear_state(cb, LV_STATE_CHECKED);  // 取消选中
```

#### 2.4.4 Switch（开关）

**对应前端**：`<input type="checkbox">` + toggle 样式 / `<Switch>` 组件

```c
lv_obj_t * sw = lv_switch_create(parent);

// 打开/关闭
lv_obj_add_state(sw, LV_STATE_CHECKED);    // 打开
lv_obj_clear_state(sw, LV_STATE_CHECKED);  // 关闭
```

---

### 2.5 输入框组件

#### Textarea（文本域）

**对应前端**：`<input type="text">` / `<textarea>`

```c
lv_obj_t * ta = lv_textarea_create(parent);
lv_obj_set_size(ta, 200, 80);
lv_textarea_set_placeholder_text(ta, "请输入内容...");
lv_textarea_set_one_line(ta, true);      // 单行模式
lv_textarea_set_password_mode(ta, true); // 密码模式
lv_textarea_set_max_length(ta, 20);      // 最大长度

// 获取内容
const char * text = lv_textarea_get_text(ta);
```

**常用 API**：

| 函数 | 说明 |
|------|------|
| `lv_textarea_add_char()` | 追加字符 |
| `lv_textarea_del_char()` | 删除一个字符（退格） |
| `lv_textarea_set_text()` | 设置全部文本 |
| `lv_textarea_get_text()` | 获取文本 |
| `lv_textarea_set_cursor_pos()` | 设置光标位置 |
| `lv_textarea_set_accepted_chars()` | 设置允许输入的字符 |

---

### 2.6 图片组件

#### Image（图片）

**对应前端**：`<img>`

```c
// 方式1：使用内置/转换好的图片数组
lv_obj_t * img = lv_img_create(parent);
lv_img_set_src(img, &my_img);        // my_img 是 lv_img_dsc_t 类型

// 方式2：使用文件系统路径（需启用文件系统）
lv_img_set_src(img, "S:/image.png");

// 设置图片大小（缩放）
lv_img_set_zoom(img, 256);           // 256 = 100%，512 = 200%

// 设置透明度
lv_obj_set_style_img_opa(img, LV_OPA_50, 0);

// 设置旋转
lv_img_set_angle(img, 900);          // 单位：0.1度，900 = 90度
```

> **注意**：LVGL 的图片需要先用转换工具（LVGL Image Converter）转成 C 数组（`.c` 文件），或者使用文件系统驱动（如 SPIFFS、SD 卡）直接读取图片文件。

#### Image Button（图片按钮）

**对应前端**：`<button>` 里放 `<img>`

```c
// LVGL v9 中直接用 img + 按钮事件即可
// v8 中有 lv_imgbtn_create，v9 已移除
```

---

### 2.7 列表组件

#### List（列表）

**对应前端**：`<ul>` + `<li>`

```c
lv_obj_t * list = lv_list_create(parent);
lv_obj_set_size(list, 200, 250);

// 添加列表项
lv_obj_t * item1 = lv_list_add_text(list, "item 1");
lv_obj_t * item2 = lv_list_add_text(list, "item 2");
lv_obj_t * item3 = lv_list_add_text(list, "item 3");
lv_obj_t * item1 = lv_list_add_btn(list, NULL, "列表项 1");
lv_obj_t * item2 = lv_list_add_btn(list, NULL, "列表项 2");
lv_obj_t * item3 = lv_list_add_btn(list, NULL, "列表项 3");

// 给列表项添加点击事件
lv_obj_add_event_cb(item1, list_item_handler, LV_EVENT_CLICKED, NULL);
```

> **提示**：更灵活的列表可以用 `lv_obj` + flex 布局 + 滚动来自己实现，类似前端的 `div + overflow-y: auto`。

---

### 2.8 表格组件

#### Table（表格）

**对应前端**：`<table>`

```c
lv_obj_t * table = lv_table_create(parent);

// 设置行列数
lv_table_set_row_cnt(table, 4);
lv_table_set_col_cnt(table, 3);

// 设置单元格内容
lv_table_set_cell_value(table, 0, 0, "姓名");
lv_table_set_cell_value(table, 0, 1, "年龄");
lv_table_set_cell_value(table, 0, 2, "城市");

lv_table_set_cell_value(table, 1, 0, "张三");
lv_table_set_cell_value(table, 1, 1, "25");
lv_table_set_cell_value(table, 1, 2, "北京");

// 设置列宽
lv_table_set_col_width(table, 0, 80);
lv_table_set_col_width(table, 1, 60);
lv_table_set_col_width(table, 2, 100);
```

---

### 2.9 选择器组件

#### 2.9.1 Dropdown（下拉选择）

**对应前端**：`<select>`

```c
lv_obj_t * dd = lv_dropdown_create(parent);
lv_dropdown_set_options(dd, "苹果\n香蕉\n橙子\n葡萄");

// 获取选中项
char buf[32];
lv_dropdown_get_selected_str(dd, buf, sizeof(buf));
int idx = lv_dropdown_get_selected(dd);
```

#### 2.9.2 Roller（滚轮选择器）

**对应前端**：iOS 风格的滚轮选择器 / `<select>` 的滚动版

```c
lv_obj_t * roller = lv_roller_create(parent);
lv_roller_set_options(roller, "选项1\n选项2\n选项3\n选项4", LV_ROLLER_MODE_NORMAL);

// 获取选中项
int sel = lv_roller_get_selected(roller);
```

#### 2.9.3 Slider（滑块）

**对应前端**：`<input type="range">`

```c
lv_obj_t * slider = lv_slider_create(parent);
lv_slider_set_range(slider, 0, 100);    // 取值范围
lv_slider_set_value(slider, 50, LV_ANIM_ON);  // 当前值

// 获取值
int val = lv_slider_get_value(slider);
```

#### 2.9.4 Spinbox（数字输入框）

**对应前端**：`<input type="number">` + 上下按钮

```c
lv_obj_t * spinbox = lv_spinbox_create(parent);
lv_spinbox_set_range(spinbox, 0, 100);
lv_spinbox_set_value(spinbox, 50);
lv_spinbox_set_digit_format(spinbox, 3, 0);  // 3位整数，0位小数
```

---

### 2.10 进度/指示器组件

#### 2.10.1 Bar（进度条）

**对应前端**：`<progress>`

```c
lv_obj_t * bar = lv_bar_create(parent);
lv_bar_set_range(bar, 0, 100);
lv_bar_set_value(bar, 60, LV_ANIM_ON);  // 60% 进度，带动画
```

#### 2.10.2 Arc（圆弧进度）

**对应前端**：圆形进度条 / SVG 圆环

```c
lv_obj_t * arc = lv_arc_create(parent);
lv_arc_set_range(arc, 0, 100);
lv_arc_set_value(arc, 75);              // 75%
lv_arc_set_rotation(arc, 135);          // 起始角度
lv_arc_set_bg_angles(arc, 0, 270);      // 背景弧角度范围
```

#### 2.10.3 Line（线条）

**对应前端**：`<hr>` / SVG `<line>`

```c
static lv_point_t line_points[] = {{0, 0}, {100, 50}, {200, 30}};

lv_obj_t * line = lv_line_create(parent);
lv_line_set_points(line, line_points, 3);
```

#### 2.10.4 LED（LED 灯）

**对应前端**：状态指示灯

```c
lv_obj_t * led = lv_led_create(parent);
lv_led_set_color(led, lv_palette_main(LV_PALETTE_GREEN));
lv_led_on(led);     // 亮
lv_led_off(led);    // 灭
```

#### 2.10.5 Spinner（加载动画）

**对应前端**：loading 旋转动画

```c
lv_obj_t * spinner = lv_spinner_create(parent, 1000, 60);
lv_obj_set_size(spinner, 40, 40);
lv_obj_center(spinner);
```

---

### 2.11 其他组件

| 组件 | 说明 | 前端类比 |
|------|------|---------|
| `lv_canvas` | 画布，可自由绘制 | `<canvas>` |
| `lv_gauge` | 仪表盘 | 汽车速度表 |
| `lv_meter` | 仪表（更复杂） | 多功能仪表盘 |
| `lv_qrcode` | 二维码显示 | 二维码组件 |
| `lv_calendar` | 日历 | 日期选择器 |
| `lv_colorwheel` | 色轮 | 颜色选择器 |
| `lv_msgbox` | 消息框 | `alert()` / `confirm()` |
| `lv_keyboard` | 虚拟键盘 | 软键盘 |

---

## 三、组件状态（States）

**对应前端**：CSS 伪类（`:hover`, `:active`, `:focus`, `:disabled` 等）

### 3.1 内置状态

| LVGL 状态 | 对应 CSS | 说明 |
|-----------|---------|------|
| `LV_STATE_DEFAULT` | 默认状态 | 正常状态，无任何交互 |
| `LV_STATE_CHECKED` | `:checked` | 被选中（checkbox、switch、radio） |
| `LV_STATE_FOCUSED` | `:focus` | 获得焦点 |
| `LV_STATE_FOCUS_KEY` | `:focus-visible` | 通过键盘获得焦点 |
| `LV_STATE_EDITED` | `:focus-within` 类似 | 正在编辑（如 textarea） |
| `LV_STATE_HOVERED` | `:hover` | 鼠标悬停（有鼠标的设备） |
| `LV_STATE_PRESSED` | `:active` | 按下状态 |
| `LV_STATE_SCROLLED` | - | 滚动中 |
| `LV_STATE_DISABLED` | `:disabled` | 禁用状态 |
| `LV_STATE_USER_1` ~ `LV_STATE_USER_4` | 自定义 | 4 个用户自定义状态 |

### 3.2 自定义状态

LVGL 提供了 4 个用户自定义状态位，可以像 CSS 自定义 class 一样使用：

```c
// 定义自己的状态
#define MY_STATE_ACTIVE  LV_STATE_USER_1
#define MY_STATE_ERROR   LV_STATE_USER_2

// 给对象添加自定义状态
lv_obj_add_state(obj, MY_STATE_ERROR);

// 给特定状态设置样式
lv_obj_set_style_bg_color(obj, lv_palette_main(LV_PALETTE_RED), MY_STATE_ERROR);
```

### 3.3 状态组合与优先级

状态可以组合使用（位或运算），类似 CSS 的多伪类组合：

```c
// 按下 + 选中 时的样式
lv_obj_set_style_bg_color(obj, lv_color_hex(0xff0000), LV_STATE_PRESSED | LV_STATE_CHECKED);
```

**优先级从低到高**（高优先级覆盖低优先级）：

```
DEFAULT < CHECKED < FOCUSED < HOVERED < PRESSED < DISABLED < USER_*
```

> 类似 CSS 中 `:hover` 要写在 `:active` 前面的规则，LVGL 也有状态优先级，后添加的样式或更高优先级的状态会覆盖低优先级的。

---

## 四、样式（Styles）

### 4.1 样式基础

**对应前端**：CSS 样式规则

#### 方式一：直接设置（类似内联样式）

```c
// 直接在对象上设置样式属性
lv_obj_set_style_bg_color(obj, lv_color_hex(0x3498db), 0);
lv_obj_set_style_radius(obj, 10, 0);
```

#### 方式二：样式对象（类似 class 类）

```c
// 1. 定义样式对象（可复用）
static lv_style_t style_btn;

// 2. 初始化样式
lv_style_init(&style_btn);

// 3. 设置样式属性
lv_style_set_bg_color(&style_btn, lv_palette_main(LV_PALETTE_BLUE));
lv_style_set_bg_opa(&style_btn, LV_OPA_COVER);
lv_style_set_radius(&style_btn, 8);
lv_style_set_text_color(&style_btn, lv_color_white());
lv_style_set_pad_all(&style_btn, 12);

// 4. 添加到对象（可添加多个样式）
lv_obj_add_style(btn, &style_btn, 0);               // 默认状态
lv_obj_add_style(btn, &style_btn_pressed, LV_STATE_PRESSED);  // 按下状态
```

> **提示**：`lv_obj_set_style_xxx()` 是"内联样式"，优先级高于通过 `lv_obj_add_style()` 添加的样式对象（类似 CSS 的 inline style > class）。

### 4.2 尺寸与位置

| LVGL API | CSS 对应 | 说明 |
|----------|---------|------|
| `lv_obj_set_width(obj, w)` | `width` | 宽度 |
| `lv_obj_set_height(obj, h)` | `height` | 高度 |
| `lv_obj_set_size(obj, w, h)` | `width + height` | 宽高 |
| `lv_obj_set_x(obj, x)` | `left` | X 坐标 |
| `lv_obj_set_y(obj, y)` | `top` | Y 坐标 |
| `lv_obj_set_pos(obj, x, y)` | `left + top` | 位置 |
| `lv_obj_set_align(obj, align)` | `position + 定位` | 对齐方式 |
| `lv_obj_set_style_min_width(obj, v, state)` | `min-width` | 最小宽度 |
| `lv_obj_set_style_max_width(obj, v, state)` | `max-width` | 最大宽度 |
| `lv_obj_set_style_min_height(obj, v, state)` | `min-height` | 最小高度 |
| `lv_obj_set_style_max_height(obj, v, state)` | `max-height` | 最大高度 |

**百分比单位**：

```c
lv_obj_set_width(obj, lv_pct(50));    // width: 50% （相对于父容器）
lv_obj_set_height(obj, lv_pct(100));  // height: 100%
```

**内容自适应**：

```c
lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);  // 类似 width: fit-content
```

### 4.3 文本样式

| LVGL API | CSS 对应 | 说明 |
|----------|---------|------|
| `lv_obj_set_style_text_color(obj, color, state)` | `color` | 文字颜色 |
| `lv_obj_set_style_text_opa(obj, opa, state)` | `opacity`（文字） | 文字透明度 |
| `lv_obj_set_style_text_font(obj, font, state)` | `font-family + font-size` | 字体 |
| `lv_obj_set_style_text_align(obj, align, state)` | `text-align` | 文字对齐 |
| `lv_obj_set_style_text_decor(obj, decor, state)` | `text-decoration` | 文字装饰 |
| `lv_obj_set_style_text_letter_space(obj, v, state)` | `letter-spacing` | 字间距 |
| `lv_obj_set_style_text_line_space(obj, v, state)` | `line-height` | 行间距 |

**文字对齐取值**：
- `LV_TEXT_ALIGN_LEFT` → `text-align: left`
- `LV_TEXT_ALIGN_CENTER` → `text-align: center`
- `LV_TEXT_ALIGN_RIGHT` → `text-align: right`
- `LV_TEXT_ALIGN_AUTO` → `text-align: start`

**文字装饰取值**：
- `LV_TEXT_DECOR_NONE` → `text-decoration: none`
- `LV_TEXT_DECOR_UNDERLINE` → `text-decoration: underline`
- `LV_TEXT_DECOR_STRIKETHROUGH` → `text-decoration: line-through`

### 4.4 字体样式

LVGL 的字体需要预先生成（C 数组格式），不能像 CSS 那样直接用系统字体。

```c
// 使用内置字体（lv_font_montserrat_14, 16, 18, 20, 22, 24, 28, 32, 48...）
lv_obj_set_style_text_font(label, &lv_font_montserrat_24, 0);

// 使用自定义字体（需用 LVGL 字体转换工具生成）
LV_FONT_DECLARE(my_font);  // 声明外部字体
lv_obj_set_style_text_font(label, &my_font, 0);
```

> **字体生成工具**：LVGL 官网提供在线字体转换器，上传 TTF/OTF 字体，选择字号和需要的字符，生成 `.c` 文件。

### 4.5 背景样式

| LVGL API | CSS 对应 | 说明 |
|----------|---------|------|
| `lv_obj_set_style_bg_color(obj, color, state)` | `background-color` | 背景色 |
| `lv_obj_set_style_bg_opa(obj, opa, state)` | `background-color` 的 alpha | 背景透明度 |
| `lv_obj_set_style_bg_grad_color(obj, color, state)` | `background: linear-gradient()` 第二色 | 渐变颜色 |
| `lv_obj_set_style_bg_grad_dir(obj, dir, state)` | `linear-gradient` 方向 | 渐变方向 |
| `lv_obj_set_style_bg_main_stop(obj, v, state)` | `gradient-stop` 主色停止位置 | 主色停止点 |
| `lv_obj_set_style_bg_grad_stop(obj, v, state)` | `gradient-stop` 渐变色停止位置 | 渐变色停止点 |
| `lv_obj_set_style_bg_img_src(obj, src, state)` | `background-image` | 背景图片 |
| `lv_obj_set_style_bg_img_opa(obj, opa, state)` | `background-image` 透明度 | 背景图透明度 |
| `lv_obj_set_style_bg_img_tiled(obj, en, state)` | `background-repeat: repeat` | 背景平铺 |

**渐变方向取值**：
- `LV_GRAD_DIR_NONE` → 无渐变
- `LV_GRAD_DIR_VER` → 垂直渐变（从上到下）
- `LV_GRAD_DIR_HOR` → 水平渐变（从左到右）

```c
// 示例：蓝色渐变按钮
lv_obj_set_style_bg_color(btn, lv_color_hex(0x3498db), 0);
lv_obj_set_style_bg_grad_color(btn, lv_color_hex(0x2980b9), 0);
lv_obj_set_style_bg_grad_dir(btn, LV_GRAD_DIR_VER, 0);
```

### 4.6 边框样式

| LVGL API | CSS 对应 | 说明 |
|----------|---------|------|
| `lv_obj_set_style_border_color(obj, color, state)` | `border-color` | 边框颜色 |
| `lv_obj_set_style_border_opa(obj, opa, state)` | `border-color` 的 alpha | 边框透明度 |
| `lv_obj_set_style_border_width(obj, w, state)` | `border-width` | 边框宽度 |
| `lv_obj_set_style_border_side(obj, side, state)` | `border-top/right/bottom/left` | 边框显示哪几边 |
| `lv_obj_set_style_border_post(obj, en, state)` | - | 边框在子元素之上绘制 |

**边框边取值**（可组合）：
- `LV_BORDER_SIDE_NONE` → 无边框
- `LV_BORDER_SIDE_TOP` → 上边框
- `LV_BORDER_SIDE_BOTTOM` → 下边框
- `LV_BORDER_SIDE_LEFT` → 左边框
- `LV_BORDER_SIDE_RIGHT` → 右边框
- `LV_BORDER_SIDE_FULL` → 全边框

```c
// 示例：只有底部边框
lv_obj_set_style_border_width(obj, 2, 0);
lv_obj_set_style_border_color(obj, lv_palette_main(LV_PALETTE_BLUE), 0);
lv_obj_set_style_border_side(obj, LV_BORDER_SIDE_BOTTOM, 0);
```

### 4.7 轮廓样式

**对应前端**：`outline`（不占空间，画在 border 外面）

| LVGL API | CSS 对应 | 说明 |
|----------|---------|------|
| `lv_obj_set_style_outline_color(obj, color, state)` | `outline-color` | 轮廓颜色 |
| `lv_obj_set_style_outline_opa(obj, opa, state)` | `outline-color` 的 alpha | 轮廓透明度 |
| `lv_obj_set_style_outline_width(obj, w, state)` | `outline-width` | 轮廓宽度 |
| `lv_obj_set_style_outline_pad(obj, pad, state)` | `outline-offset` | 轮廓与边框的距离 |

```c
// 示例：按下时显示外轮廓（类似 focus ring）
lv_obj_set_style_outline_color(btn, lv_palette_lighten(LV_PALETTE_BLUE, 2), LV_STATE_PRESSED);
lv_obj_set_style_outline_width(btn, 3, LV_STATE_PRESSED);
lv_obj_set_style_outline_pad(btn, 2, LV_STATE_PRESSED);
```

### 4.8 阴影样式

| LVGL API | CSS 对应 | 说明 |
|----------|---------|------|
| `lv_obj_set_style_shadow_color(obj, color, state)` | `box-shadow` 颜色 | 阴影颜色 |
| `lv_obj_set_style_shadow_opa(obj, opa, state)` | `box-shadow` 透明度 | 阴影透明度 |
| `lv_obj_set_style_shadow_width(obj, w, state)` | `box-shadow` 模糊半径 | 阴影宽度（模糊） |
| `lv_obj_set_style_shadow_ofs_x(obj, v, state)` | `box-shadow` X 偏移 | 阴影 X 偏移 |
| `lv_obj_set_style_shadow_ofs_y(obj, v, state)` | `box-shadow` Y 偏移 | 阴影 Y 偏移 |
| `lv_obj_set_style_shadow_spread(obj, v, state)` | `box-shadow` spread | 阴影扩展 |

```c
// 示例：卡片阴影
lv_obj_set_style_shadow_color(card, lv_color_hex(0x000000), 0);
lv_obj_set_style_shadow_opa(card, LV_OPA_30, 0);
lv_obj_set_style_shadow_width(card, 20, 0);
lv_obj_set_style_shadow_ofs_x(card, 0, 0);
lv_obj_set_style_shadow_ofs_y(card, 4, 0);
lv_obj_set_style_shadow_spread(card, 0, 0);
```

### 4.9 内边距（Padding）

| LVGL API | CSS 对应 | 说明 |
|----------|---------|------|
| `lv_obj_set_style_pad_top(obj, v, state)` | `padding-top` | 上内边距 |
| `lv_obj_set_style_pad_bottom(obj, v, state)` | `padding-bottom` | 下内边距 |
| `lv_obj_set_style_pad_left(obj, v, state)` | `padding-left` | 左内边距 |
| `lv_obj_set_style_pad_right(obj, v, state)` | `padding-right` | 右内边距 |
| `lv_obj_set_style_pad_all(obj, v, state)` | `padding: v` | 四边相同 |
| `lv_obj_set_style_pad_hor(obj, v, state)` | `padding-left + padding-right` | 左右内边距 |
| `lv_obj_set_style_pad_ver(obj, v, state)` | `padding-top + padding-bottom` | 上下内边距 |
| `lv_obj_set_style_pad_row(obj, v, state)` | `row-gap` | 行间距（flex/grid） |
| `lv_obj_set_style_pad_column(obj, v, state)` | `column-gap` | 列间距（flex/grid） |

### 4.10 外边距（Margin）

| LVGL API | CSS 对应 | 说明 |
|----------|---------|------|
| `lv_obj_set_style_margin_top(obj, v, state)` | `margin-top` | 上外边距 |
| `lv_obj_set_style_margin_bottom(obj, v, state)` | `margin-bottom` | 下外边距 |
| `lv_obj_set_style_margin_left(obj, v, state)` | `margin-left` | 左外边距 |
| `lv_obj_set_style_margin_right(obj, v, state)` | `margin-right` | 右外边距 |

> **注意**：LVGL 的 margin 只在 flex 和 grid 布局中有效，普通绝对定位下 margin 不生效（类似 CSS 中 position: absolute 的元素 margin 不影响其他元素）。

### 4.11 Flex 布局

**对应前端**：CSS Flexbox

#### 开启 Flex 布局

```c
// 父容器设置为 flex 布局
lv_obj_set_flex_flow(parent, LV_FLEX_FLOW_ROW);
```

#### Flex 方向（flex-direction）

| LVGL 常量 | CSS 对应 | 说明 |
|-----------|---------|------|
| `LV_FLEX_FLOW_ROW` | `flex-direction: row` | 水平排列（默认） |
| `LV_FLEX_FLOW_COLUMN` | `flex-direction: column` | 垂直排列 |
| `LV_FLEX_FLOW_ROW_WRAP` | `flex-flow: row wrap` | 水平换行 |
| `LV_FLEX_FLOW_COLUMN_WRAP` | `flex-flow: column wrap` | 垂直换行 |
| `LV_FLEX_FLOW_ROW_REVERSE` | `flex-direction: row-reverse` | 水平反向 |
| `LV_FLEX_FLOW_COLUMN_REVERSE` | `flex-direction: column-reverse` | 垂直反向 |

#### 主轴对齐（justify-content）

```c
lv_obj_set_flex_align(parent, flex_main_place, flex_cross_place, flex_track_place);
```

| LVGL 常量 | CSS 对应 |
|-----------|---------|
| `LV_FLEX_ALIGN_START` | `justify-content: flex-start` |
| `LV_FLEX_ALIGN_END` | `justify-content: flex-end` |
| `LV_FLEX_ALIGN_CENTER` | `justify-content: center` |
| `LV_FLEX_ALIGN_SPACE_EVENLY` | `justify-content: space-evenly` |
| `LV_FLEX_ALIGN_SPACE_AROUND` | `justify-content: space-around` |
| `LV_FLEX_ALIGN_SPACE_BETWEEN` | `justify-content: space-between` |

#### 交叉轴对齐（align-items）

第二个参数 `flex_cross_place` 对应 `align-items`。

#### 多线对齐（align-content）

第三个参数 `flex_track_place` 对应 `align-content`（多行时才有效）。

#### 子元素 flex-grow

```c
// 类似 flex: 1，占满剩余空间
lv_obj_set_style_flex_grow(child, 1, 0);
```

#### Flex 完整示例

```c
// 父容器：水平排列，两端对齐，居中
lv_obj_t * flex_row = lv_obj_create(parent);
lv_obj_set_size(flex_row, 400, 60);
lv_obj_set_flex_flow(flex_row, LV_FLEX_FLOW_ROW);
lv_obj_set_flex_align(flex_row, LV_FLEX_ALIGN_SPACE_BETWEEN, LV_FLEX_ALIGN_CENTER, 0);
lv_obj_set_style_pad_all(flex_row, 10, 0);

// 子元素
lv_obj_t * item1 = lv_btn_create(flex_row);
lv_obj_t * item2 = lv_btn_create(flex_row);
lv_obj_t * item3 = lv_btn_create(flex_row);
```

### 4.12 Grid 布局

**对应前端**：CSS Grid

#### 开启 Grid 布局

```c
// 定义列描述（每列宽度）
static lv_coord_t col_dsc[] = {80, 80, 80, LV_GRID_TEMPLATE_LAST};
// 定义行描述（每行高度）
static lv_coord_t row_dsc[] = {40, 40, 40, LV_GRID_TEMPLATE_LAST};

// 父容器设置 grid
lv_obj_set_grid_dsc_array(parent, col_dsc, row_dsc);
```

#### 单元格对齐

```c
// 整个 grid 的行列对齐
lv_obj_set_style_grid_column_align(parent, LV_GRID_ALIGN_START, 0);
lv_obj_set_style_grid_row_align(parent, LV_GRID_ALIGN_START, 0);

// 子元素在单元格内的对齐
lv_obj_set_style_grid_cell_x_align(child, LV_GRID_ALIGN_CENTER, 0);
lv_obj_set_style_grid_cell_y_align(child, LV_GRID_ALIGN_CENTER, 0);
```

#### 子元素位置和跨格

```c
// 放在第 1 行第 2 列
lv_obj_set_grid_cell(child, LV_GRID_ALIGN_STRETCH, 1, 1,   // 列位置 + 跨列数
                           LV_GRID_ALIGN_STRETCH, 0, 1);  // 行位置 + 跨行数
```

**参数说明**：
1. 列对齐方式
2. 起始列索引
3. 跨列数（colspan）
4. 行对齐方式
5. 起始行索引
6. 跨行数（rowspan）

#### Grid 完整示例

```c
static lv_coord_t col_dsc[] = {100, 100, 100, LV_GRID_TEMPLATE_LAST};
static lv_coord_t row_dsc[] = {50, 50, 50, LV_GRID_TEMPLATE_LAST};

lv_obj_t * grid = lv_obj_create(parent);
lv_obj_set_size(grid, 320, 170);
lv_obj_set_grid_dsc_array(grid, col_dsc, row_dsc);
lv_obj_set_style_pad_all(grid, 10, 0);

// 3x3 共 9 个格子
for(int r = 0; r < 3; r++) {
    for(int c = 0; c < 3; c++) {
        lv_obj_t * cell = lv_obj_create(grid);
        lv_obj_set_grid_cell(cell, LV_GRID_ALIGN_STRETCH, c, 1,
                                   LV_GRID_ALIGN_STRETCH, r, 1);
    }
}
```

### 4.13 过渡动画（Transition）

**对应前端**：`transition`

```c
// 设置过渡动画：当状态变化时，属性平滑过渡
lv_style_transition_dsc_t trans;

// 要过渡的属性列表
static lv_style_prop_t props[] = {
    LV_STYLE_BG_COLOR,
    LV_STYLE_BG_OPA,
    LV_STYLE_TRANSFORM_WIDTH,
    LV_STYLE_PROP_INV,  // 必须以此结尾
};

// 初始化过渡：属性列表 + 时长 + 缓动函数 + 延迟
lv_style_transition_dsc_init(&trans, props, lv_anim_path_ease_in_out, 300, 0, NULL);

// 添加到样式
lv_style_set_transition(&style, &trans);
```

**常用缓动函数**：
- `lv_anim_path_linear` → 线性
- `lv_anim_path_ease_in` → 缓入
- `lv_anim_path_ease_out` → 缓出
- `lv_anim_path_ease_in_out` → 缓入缓出
- `lv_anim_path_overshoot` → 回弹
- `lv_anim_path_bounce` → 弹跳

### 4.14 样式层级与生效规则

类似 CSS 的优先级，LVGL 样式也有优先级，从低到高：

```
1. 主题样式（Theme）
2. 父级继承的样式
3. 通过 lv_obj_add_style() 添加的样式对象（后添加的覆盖先添加的）
4. 通过 lv_obj_set_style_xxx() 设置的局部样式（内联样式）
5. 更高优先级的状态（如 PRESSED > DEFAULT）
```

> **记忆口诀**：主题 < 继承 < class（style对象）< 内联（局部设置），状态优先级高的覆盖低的。

---

## 五、事件（Events）

### 5.1 事件基础

**对应前端**：`addEventListener()`

#### 添加事件回调

```c
// 给对象添加事件回调
lv_obj_add_event_cb(obj, my_event_handler, LV_EVENT_CLICKED, NULL);

// 事件回调函数
static void my_event_handler(lv_event_t * e)
{
    lv_obj_t * obj = lv_event_get_target(e);  // 获取触发事件的对象（类似 e.target）
    lv_event_code_t code = lv_event_get_code(e); // 获取事件类型（类似 e.type）

    if(code == LV_EVENT_CLICKED) {
        printf("按钮被点击了\n");
    }
}
```

#### 事件类型一览

| 事件分类 | 事件码 |
|---------|-------|
| 输入设备 | `LV_EVENT_PRESSED`, `LV_EVENT_PRESSING`, `LV_EVENT_RELEASED`, `LV_EVENT_PRESS_LOST` |
| 点击 | `LV_EVENT_CLICKED`, `LV_EVENT_SHORT_CLICKED`, `LV_EVENT_LONG_PRESSED`, `LV_EVENT_LONG_PRESSED_REPEAT` |
| 滚动 | `LV_EVENT_SCROLL_BEGIN`, `LV_EVENT_SCROLL_END`, `LV_EVENT_SCROLL`, `LV_EVENT_SCROLL_THROW_BEGIN` |
| 手势 | `LV_EVENT_GESTURE` |
| 键盘 | `LV_EVENT_KEY`, `LV_EVENT_READY`, `LV_EVENT_CANCEL` |
| 焦点 | `LV_EVENT_FOCUSED`, `LV_EVENT_DEFOCUSED` |
| 悬停 | `LV_EVENT_HOVER_OVER`, `LV_EVENT_HOVER_LEAVE` |
| 值变化 | `LV_EVENT_VALUE_CHANGED`, `LV_EVENT_INSERT`, `LV_EVENT_REFRESH` |
| 绘制 | `LV_EVENT_DRAW_PART_BEGIN`, `LV_EVENT_DRAW_PART_END`, `LV_EVENT_DRAW_MAIN_BEGIN`, `LV_EVENT_DRAW_MAIN_END` |
| 生命周期 | `LV_EVENT_DELETE`, `LV_EVENT_CHILD_CHANGED`, `LV_EVENT_CHILD_CREATED`, `LV_EVENT_CHILD_DELETED` |
| 其他 | `LV_EVENT_ALL`（监听所有事件） |

### 5.2 输入设备事件（触摸/鼠标）

#### LV_EVENT_PRESSED（按下）

**对应前端**：`mousedown` / `touchstart`

手指/鼠标按下的瞬间触发一次。

```c
lv_obj_add_event_cb(obj, handler, LV_EVENT_PRESSED, NULL);
```

#### LV_EVENT_PRESSING（按住中）

**对应前端**：没有直接对应，类似 `mousedown` 后持续触发

按下期间每隔一段时间触发一次（可配置间隔）。

#### LV_EVENT_RELEASED（松开）

**对应前端**：`mouseup` / `touchend`

手指/鼠标松开时触发。

#### LV_EVENT_PRESS_LOST（按下丢失）

手指按在对象上，然后滑出对象范围时触发。

### 5.3 点击相关事件

#### LV_EVENT_CLICKED（点击）

**对应前端**：`click`

按下并在同一对象上松开，才算一次点击。如果按下后滑走了再松开，不会触发。

#### LV_EVENT_SHORT_CLICKED（短按）

按下时间较短的点击（长按不会触发）。

#### LV_EVENT_LONG_PRESSED（长按）

**对应前端**：`contextmenu`（右键）/ 长按

按下持续一段时间后触发，只触发一次。

#### LV_EVENT_LONG_PRESSED_REPEAT（长按重复）

长按触发后，每隔一段时间重复触发（类似键盘长按重复输入）。

```c
// 示例：长按事件
static void btn_event_handler(lv_event_t * e)
{
    lv_event_code_t code = lv_event_get_code(e);

    if(code == LV_EVENT_CLICKED) {
        printf("单击\n");
    }
    else if(code == LV_EVENT_LONG_PRESSED) {
        printf("长按开始\n");
    }
    else if(code == LV_EVENT_LONG_PRESSED_REPEAT) {
        printf("长按重复\n");
    }
    else if(code == LV_EVENT_SHORT_CLICKED) {
        printf("短按\n");
    }
}
```

### 5.4 滚动事件

| 事件 | 对应前端 | 说明 |
|------|---------|------|
| `LV_EVENT_SCROLL_BEGIN` | `scrollstart` | 滚动开始 |
| `LV_EVENT_SCROLL` | `scroll` | 滚动中（持续触发） |
| `LV_EVENT_SCROLL_END` | `scrollend` | 滚动结束 |
| `LV_EVENT_SCROLL_THROW_BEGIN` | - | 甩动开始（惯性滚动） |

```c
static void scroll_event_handler(lv_event_t * e)
{
    lv_event_code_t code = lv_event_get_code(e);
    lv_obj_t * obj = lv_event_get_target(e);

    if(code == LV_EVENT_SCROLL_END) {
        lv_coord_t scroll_x = lv_obj_get_scroll_x(obj);
        lv_coord_t scroll_y = lv_obj_get_scroll_y(obj);
        printf("滚动结束，位置: x=%d, y=%d\n", scroll_x, scroll_y);
    }
}
```

### 5.5 手势事件

#### LV_EVENT_GESTURE（手势）

**对应前端**：`touchmove` / 手势识别

支持的手势方向：
- `LV_GESTURE_DIR_TOP` → 向上滑
- `LV_GESTURE_DIR_BOTTOM` → 向下滑
- `LV_GESTURE_DIR_LEFT` → 向左滑
- `LV_GESTURE_DIR_RIGHT` → 向右滑

```c
static void gesture_event_handler(lv_event_t * e)
{
    lv_dir_t dir = lv_indev_get_gesture_dir(lv_indev_get_act());

    switch(dir) {
        case LV_GESTURE_DIR_UP:    printf("上滑\n"); break;
        case LV_GESTURE_DIR_DOWN:  printf("下滑\n"); break;
        case LV_GESTURE_DIR_LEFT:  printf("左滑\n"); break;
        case LV_GESTURE_DIR_RIGHT: printf("右滑\n"); break;
        default: break;
    }
}
```

### 5.6 键盘事件

#### LV_EVENT_KEY（按键）

**对应前端**：`keydown` / `keypress`

```c
static void key_event_handler(lv_event_t * e)
{
    uint32_t key = lv_event_get_key(e);

    switch(key) {
        case LV_KEY_UP:    printf("上键\n"); break;
        case LV_KEY_DOWN:  printf("下键\n"); break;
        case LV_KEY_LEFT:  printf("左键\n"); break;
        case LV_KEY_RIGHT: printf("右键\n"); break;
        case LV_KEY_ENTER: printf("确认键\n"); break;
        case LV_KEY_ESC:   printf("返回键\n"); break;
        case LV_KEY_BACKSPACE: printf("退格键\n"); break;
        default:
            if(key >= 32 && key <= 126) {  // 可打印字符
                printf("按键: %c\n", (char)key);
            }
            break;
    }
}
```

### 5.7 焦点事件

| 事件 | 对应前端 | 说明 |
|------|---------|------|
| `LV_EVENT_FOCUSED` | `focusin` / `focus` | 获得焦点 |
| `LV_EVENT_DEFOCUSED` | `focusout` / `blur` | 失去焦点 |
| `LV_EVENT_LEAVE` | `mouseleave` | 指针离开 |
| `LV_EVENT_HOVER_OVER` | `mouseenter` | 指针悬停进入（v9） |
| `LV_EVENT_HOVER_LEAVE` | `mouseleave` | 指针悬停离开（v9） |

### 5.8 值变化事件

| 事件 | 对应前端 | 说明 |
|------|---------|------|
| `LV_EVENT_VALUE_CHANGED` | `input` / `change` | 值发生变化 |
| `LV_EVENT_INSERT` | `beforeinput` | 内容即将插入（textarea） |
| `LV_EVENT_REFRESH` | - | 请求刷新值 |
| `LV_EVENT_READY` | `change` + 确认 | 编辑完成（如 textarea 失去焦点确认） |
| `LV_EVENT_CANCEL` | `cancel` | 取消编辑 |

```c
// 滑块值变化示例
static void slider_event_handler(lv_event_t * e)
{
    lv_obj_t * slider = lv_event_get_target(e);
    int value = lv_slider_get_value(slider);
    printf("滑块值: %d\n", value);
}

lv_obj_add_event_cb(slider, slider_event_handler, LV_EVENT_VALUE_CHANGED, NULL);
```

### 5.9 绘制事件

**对应前端**：没有直接对应，类似 Canvas 的绘制钩子

| 事件 | 说明 |
|------|------|
| `LV_EVENT_DRAW_PART_BEGIN` | 某个部分开始绘制前 |
| `LV_EVENT_DRAW_PART_END` | 某个部分绘制完成后 |
| `LV_EVENT_DRAW_MAIN_BEGIN` | 主绘制开始前 |
| `LV_EVENT_DRAW_MAIN_END` | 主绘制完成后 |
| `LV_EVENT_DRAW_POST_BEGIN` | 后处理绘制开始前 |
| `LV_EVENT_DRAW_POST_END` | 后处理绘制完成后 |

通过绘制事件可以自定义绘制内容，比如给组件加装饰、画额外的图形等。

### 5.10 其他事件

| 事件 | 说明 |
|------|------|
| `LV_EVENT_DELETE` | 对象被删除时触发（类似 `beforeunmount`） |
| `LV_EVENT_CHILD_CHANGED` | 子元素变化 |
| `LV_EVENT_CHILD_CREATED` | 子元素被创建 |
| `LV_EVENT_CHILD_DELETED` | 子元素被删除 |
| `LV_EVENT_SCREEN_LOAD_START` | 屏幕加载开始（v9） |
| `LV_EVENT_SCREEN_LOAD_END` | 屏幕加载完成（v9） |
| `LV_EVENT_SCREEN_UNLOAD_START` | 屏幕卸载开始（v9） |
| `LV_EVENT_SCREEN_UNLOAD_END` | 屏幕卸载完成（v9） |
| `LV_EVENT_SIZE_CHANGED` | 尺寸变化 |
| `LV_EVENT_STYLE_CHANGED` | 样式变化 |
| `LV_EVENT_LAYOUT_CHANGED` | 布局变化 |

### 5.11 事件对象（Event Object）

**对应前端**：`event` 对象（`e` / `evt`）

| LVGL 函数 | 前端对应 | 说明 |
|-----------|---------|------|
| `lv_event_get_target(e)` | `e.target` | 获取事件源（触发事件的对象） |
| `lv_event_get_current_target(e)` | `e.currentTarget` | 获取当前处理事件的对象（冒泡中） |
| `lv_event_get_code(e)` | `e.type` | 获取事件类型 |
| `lv_event_get_user_data(e)` | 自定义 data | 获取注册事件时传入的用户数据 |
| `lv_event_get_param(e)` | `e.detail` | 获取事件参数（不同事件不同） |
| `lv_event_get_key(e)` | `e.key` | 获取按键值（键盘事件） |
| `lv_event_get_scroll_anim(e)` | - | 获取滚动动画 |
| `lv_event_get_indev(e)` | `e.touches[0]` | 获取输入设备 |

#### 事件参数的使用

```c
// 注册事件时传入自定义数据
int my_data = 42;
lv_obj_add_event_cb(btn, handler, LV_EVENT_CLICKED, &my_data);

// 在回调中获取
static void handler(lv_event_t * e)
{
    int * data = (int *)lv_event_get_user_data(e);
    printf("用户数据: %d\n", *data);  // 42
}
```

### 5.12 事件冒泡与捕获

**对应前端**：事件冒泡（event bubbling）

LVGL 的事件默认会向上冒泡到父对象，类似 DOM 事件冒泡。可以用以下方式阻止冒泡：

```c
// 阻止事件继续冒泡
lv_event_stop_bubbling(e);

// 检查是否已停止冒泡
bool stopped = lv_event_is_stopped(e);
```

---

## 六、动画（Animations）

**对应前端**：CSS `animation` / JS `requestAnimationFrame`

### 基础动画

```c
// 定义动画
lv_anim_t a;
lv_anim_init(&a);

// 设置动画目标对象和属性设置函数
lv_anim_set_var(&a, obj);
lv_anim_set_exec_cb(&a, (lv_anim_exec_xcb_t)lv_obj_set_x);

// 设置起始值和结束值
lv_anim_set_values(&a, 0, 200);  // x 从 0 移动到 200

// 设置时长和延迟
lv_anim_set_time(&a, 500);       // 500ms
lv_anim_set_delay(&a, 200);      // 延迟 200ms 开始

// 设置缓动函数
lv_anim_set_path_cb(&a, lv_anim_path_ease_out);

// 设置重复次数和是否往返
lv_anim_set_repeat_count(&a, LV_ANIM_REPEAT_INFINITE);  // 无限重复
lv_anim_set_playback_time(&a, 300);                     // 往返动画

// 启动动画
lv_anim_start(&a);
```

### 常用动画属性

可以动画化的属性包括但不限于：
- 位置：`lv_obj_set_x`, `lv_obj_set_y`
- 尺寸：`lv_obj_set_width`, `lv_obj_set_height`
- 透明度：`lv_obj_set_style_bg_opa`, `lv_obj_set_style_text_opa`
- 颜色：`lv_obj_set_style_bg_color`（需用 `lv_anim_set_values` 配合颜色插值）
- 缩放：`lv_obj_set_style_transform_scale`
- 旋转：`lv_obj_set_style_transform_rotation`
- 位移：`lv_obj_set_style_translate_x/y`

### 关键帧动画（v9）

```c
// v9 支持关键帧动画
lv_anim_timeline_t * tl = lv_anim_timeline_create();

lv_anim_t a1;
lv_anim_init(&a1);
lv_anim_set_var(&a1, obj);
lv_anim_set_exec_cb(&a1, (lv_anim_exec_xcb_t)lv_obj_set_x);
lv_anim_set_values(&a1, 0, 100);
lv_anim_set_time(&a1, 500);
lv_anim_timeline_add(tl, 0, &a1);  // 在时间轴 0ms 处添加

lv_anim_t a2;
lv_anim_init(&a2);
lv_anim_set_var(&a2, obj);
lv_anim_set_exec_cb(&a2, (lv_anim_exec_xcb_t)lv_obj_set_y);
lv_anim_set_values(&a2, 0, 100);
lv_anim_set_time(&a2, 500);
lv_anim_timeline_add(tl, 300, &a2);  // 在时间轴 300ms 处添加

lv_anim_timeline_start(tl);
```

---

## 七、定时器（Timers）

**对应前端**：`setTimeout` / `setInterval`

### 周期性定时器

```c
// 创建定时器（每 1000ms 调用一次）
lv_timer_t * timer = lv_timer_create(timer_callback, 1000, NULL);

// 回调函数
static void timer_callback(lv_timer_t * timer)
{
    static int count = 0;
    count++;
    printf("定时器触发: %d\n", count);
}

// 暂停定时器
lv_timer_pause(timer);

// 恢复定时器
lv_timer_resume(timer);

// 修改间隔
lv_timer_set_period(timer, 2000);

// 删除定时器
lv_timer_del(timer);
```

### 延迟执行（类似 setTimeout）

```c
// 创建一个只执行一次的定时器
static void my_timeout_cb(lv_timer_t * timer)
{
    printf("延迟 2 秒后执行\n");
    lv_timer_del(timer);  // 执行完删除
}

lv_timer_create(my_timeout_cb, 2000, NULL);
```

---

## 八、主题（Themes）

**对应前端**：CSS 变量 + 主题切换 / 暗黑模式

### LVGL 内置主题

| 主题 | 说明 |
|------|------|
| `lv_theme_default` | 默认主题（亮色） |
| `lv_theme_mono` | 单色主题（黑白/灰度屏用） |
| 自定义主题 | 可以完全自定义 |

### 修改主题颜色

```c
// 设置主题主色调为蓝色
lv_theme_default_init(NULL, 
                      lv_palette_main(LV_PALETTE_BLUE),   // 主色
                      lv_palette_main(LV_PALETTE_RED),    // 辅色
                      false,                               // 是否暗色模式
                      &lv_font_montserrat_14);            // 默认字体
```

### 调色板（Palette）

LVGL 内置了一套 Material Design 风格的调色板：

```c
lv_palette_main(LV_PALETTE_RED)        // 红色主色
lv_palette_lighten(LV_PALETTE_BLUE, 2) // 蓝色，提亮 2 级
lv_palette_darken(LV_PALETTE_GREEN, 3) // 绿色，加深 3 级
```

可用的调色板颜色：
`RED`, `PINK`, `PURPLE`, `DEEP_PURPLE`, `INDIGO`, `BLUE`, `LIGHT_BLUE`, `CYAN`, `TEAL`, `GREEN`, `LIGHT_GREEN`, `LIME`, `YELLOW`, `AMBER`, `ORANGE`, `DEEP_ORANGE`, `BROWN`, `BLUE_GREY`, `GREY`

每种颜色有 10 个亮度等级（0 最亮，9 最暗），主色是第 5 级。

---

## 九、与前端开发的差异总结

### 9.1 思维方式差异

| 前端 | LVGL | 说明 |
|------|------|------|
| 声明式（HTML + CSS） | 命令式（C 语言调用 API） | LVGL 所有 UI 都用代码创建 |
| 自动布局为主 | 需手动设置或启用 flex/grid | 默认是绝对定位 |
| 像素单位 + rem/em/vw/vh | 主要是像素（lv_coord_t） | 嵌入式屏幕尺寸固定，用像素最直接 |
| 浏览器自动刷新 | 需手动刷新/有刷新机制 | LVGL 有自己的渲染循环 |
| CSS 选择器灵活 | 状态 + 样式对象 | 没有 CSS 那样强大的选择器 |
| DOM 操作方便 | 对象树操作 | 父子关系类似 DOM |
| 事件模型丰富 | 事件模型相对简单 | 但嵌入式常用事件都有 |

### 9.2 性能注意事项

1. **尽量减少对象数量**：嵌入式资源有限，不要创建太多对象
2. **样式对象复用**：相同样式用同一个 `lv_style_t`，不要每个对象都单独设置
3. **避免频繁创建删除对象**：用隐藏/显示代替创建/删除
4. **图片要预转换**：运行时解码 PNG/JPEG 很耗性能，提前转成 C 数组
5. **合理使用动画**：动画太复杂会影响帧率
6. **局部刷新**：LVGL 会自动计算脏矩形，只刷新变化的区域

### 9.3 常用开发工具

| 工具 | 用途 |
|------|------|
| LVGL Simulator | PC 端模拟器，先在 PC 上调试再上板 |
| LVGL Image Converter | 图片转 C 数组 |
| LVGL Font Converter | 字体转 C 数组 |
| SquareLine Studio | 可视化 UI 编辑器（类似 Figma） |
| LVGL VSCode Extension | VSCode 插件 |

---

## 十、常用代码模板

### 10.1 创建一个带文字的按钮

```c
lv_obj_t * create_button(lv_obj_t * parent, const char * text, lv_event_cb_t cb)
{
    lv_obj_t * btn = lv_btn_create(parent);
    lv_obj_set_size(btn, 120, 50);

    lv_obj_t * label = lv_label_create(btn);
    lv_label_set_text(label, text);
    lv_obj_center(label);

    if(cb) {
        lv_obj_add_event_cb(btn, cb, LV_EVENT_CLICKED, NULL);
    }

    return btn;
}
```

### 10.2 创建一个卡片容器

```c
lv_obj_t * create_card(lv_obj_t * parent, lv_coord_t w, lv_coord_t h)
{
    lv_obj_t * card = lv_obj_create(parent);
    lv_obj_set_size(card, w, h);
    lv_obj_set_style_radius(card, 12, 0);
    lv_obj_set_style_bg_color(card, lv_color_white(), 0);
    lv_obj_set_style_shadow_color(card, lv_color_hex(0x000000), 0);
    lv_obj_set_style_shadow_opa(card, LV_OPA_20, 0);
    lv_obj_set_style_shadow_width(card, 15, 0);
    lv_obj_set_style_shadow_ofs_y(card, 3, 0);
    lv_obj_set_style_border_width(card, 0, 0);
    return card;
}
```

### 10.3 Flex 水平居中布局

```c
lv_obj_t * create_hbox(lv_obj_t * parent)
{
    lv_obj_t * box = lv_obj_create(parent);
    lv_obj_set_width(box, lv_pct(100));
    lv_obj_set_height(box, LV_SIZE_CONTENT);
    lv_obj_set_flex_flow(box, LV_FLEX_FLOW_ROW);
    lv_obj_set_flex_align(box, LV_FLEX_ALIGN_CENTER, LV_FLEX_ALIGN_CENTER, 0);
    lv_obj_set_style_pad_all(box, 10, 0);
    lv_obj_set_style_pad_row(box, 10, 0);
    lv_obj_set_style_pad_column(box, 10, 0);
    lv_obj_set_style_border_width(box, 0, 0);
    return box;
}
```

### 10.4 页面切换动画

```c
void switch_screen(lv_obj_t * new_screen, lv_anim_enable_t anim)
{
    if(anim) {
        // 从右向左滑入
        lv_screen_load_anim(new_screen, LV_SCR_LOAD_ANIM_MOVE_LEFT, 300, 0, true);
    } else {
        lv_screen_load(new_screen);
    }
}
```

### 10.5 防抖按钮

```c
static uint32_t last_click_time = 0;

static void btn_debounced_handler(lv_event_t * e)
{
    uint32_t now = lv_tick_get();
    if(now - last_click_time < 500) return;  // 500ms 内重复点击无效
    last_click_time = now;

    // 真正的点击逻辑
    printf("按钮点击（已防抖）\n");
}
```

---

## 附录：LVGL 常用头文件

```c
#include "lvgl.h"                    // 总头文件，一般包含这个就够了

// 常用组件头文件（lvgl.h 已经包含了这些）
#include "lvgl/lv_widgets/lv_btn.h"
#include "lvgl/lv_widgets/lv_label.h"
#include "lvgl/lv_widgets/lv_slider.h"
#include "lvgl/lv_widgets/lv_textarea.h"
#include "lvgl/lv_widgets/lv_list.h"
// ...
```

---

> **提示**：本文基于 LVGL v8.x/v9.x 整理，不同版本 API 可能略有差异，具体以官方文档为准。
>
> 官方文档：https://docs.lvgl.io/
