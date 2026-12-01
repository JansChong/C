# LVGL Flex 布局笔记（前端开发视角 · LVGL 8.3 版）

> 本文以 CSS Flexbox 为参照，对应 LVGL 8.3 的 Flex 布局 API，方便前端开发者快速上手。
> LVGL 版本：**8.3.x**

---

## 一、基础概念对比

| 概念 | CSS | LVGL 8.3 |
|------|-----|----------|
| 容器 | `display: flex` | `lv_obj_set_flex_flow(obj, LV_FLEX_FLOW_ROW)` |
| 主轴 | main axis | main axis |
| 交叉轴 | cross axis | cross axis |
| 项目 | flex item | flex child |
| 开启 Flex | `display: flex` | 调用 `lv_obj_set_flex_flow()` 自动开启 |

> **注意**：LVGL 8.3 中只要调用 `lv_obj_set_flex_flow()`，就会自动开启 Flex 布局，不需要额外设置 layout。

---

## 二、容器样式属性

### 2.1 主轴方向（flex-direction）

**CSS 写法：**
```css
.container {
  flex-direction: row;            /* 默认，水平，从左到右 */
  flex-direction: row-reverse;    /* 水平，从右到左 */
  flex-direction: column;         /* 垂直，从上到下 */
  flex-direction: column-reverse; /* 垂直，从下到上 */
}
```

**LVGL 8.3 写法：**
```c
// 水平布局（默认方向）
lv_obj_set_flex_flow(cont, LV_FLEX_FLOW_ROW);

// 水平反向
lv_obj_set_flex_flow(cont, LV_FLEX_FLOW_ROW_REVERSE);

// 垂直布局
lv_obj_set_flex_flow(cont, LV_FLEX_FLOW_COLUMN);

// 垂直反向
lv_obj_set_flex_flow(cont, LV_FLEX_FLOW_COLUMN_REVERSE);
```

| CSS 值 | LVGL 8.3 枚举值 | 说明 |
|--------|-----------------|------|
| `row` | `LV_FLEX_FLOW_ROW` | 水平，左 → 右 |
| `row-reverse` | `LV_FLEX_FLOW_ROW_REVERSE` | 水平，右 → 左 |
| `column` | `LV_FLEX_FLOW_COLUMN` | 垂直，上 → 下 |
| `column-reverse` | `LV_FLEX_FLOW_COLUMN_REVERSE` | 垂直，下 → 上 |

---

### 2.2 换行（flex-wrap）

**CSS 写法：**
```css
.container {
  flex-wrap: nowrap;    /* 默认，不换行 */
  flex-wrap: wrap;      /* 换行，从上到下 */
  flex-wrap: wrap-reverse; /* 换行，从下到上 */
}
```

**LVGL 8.3 写法：**

LVGL 8.3 中换行是通过 `_WRAP` 后缀的枚举值直接设置的：

```c
// 不换行（默认）
lv_obj_set_flex_flow(cont, LV_FLEX_FLOW_ROW);

// 换行
lv_obj_set_flex_flow(cont, LV_FLEX_FLOW_ROW_WRAP);

// 换行反向
lv_obj_set_flex_flow(cont, LV_FLEX_FLOW_ROW_WRAP_REVERSE);
```

| CSS 值 | LVGL 8.3 写法 |
|--------|---------------|
| `nowrap` | `LV_FLEX_FLOW_ROW` |
| `wrap` | `LV_FLEX_FLOW_ROW_WRAP` |
| `wrap-reverse` | `LV_FLEX_FLOW_ROW_WRAP_REVERSE` |

垂直方向同理：
```c
lv_obj_set_flex_flow(cont, LV_FLEX_FLOW_COLUMN_WRAP);
lv_obj_set_flex_flow(cont, LV_FLEX_FLOW_COLUMN_WRAP_REVERSE);
```

---

### 2.3 简写（flex-flow）

**CSS 写法：**
```css
.container {
  /* flex-flow: <direction> <wrap> */
  flex-flow: row wrap;
}
```

**LVGL 8.3 写法：**

LVGL 里 `lv_obj_set_flex_flow` 本身就是简写，一个参数同时包含方向和换行：

```c
// 相当于 flex-flow: row wrap
lv_obj_set_flex_flow(cont, LV_FLEX_FLOW_ROW_WRAP);

// 相当于 flex-flow: column nowrap
lv_obj_set_flex_flow(cont, LV_FLEX_FLOW_COLUMN);
```

---

### 2.4 主轴对齐 + 交叉轴对齐 + 多根轴线对齐（核心！）

> **重要**：LVGL 8.3 中三个对齐方式是通过 **同一个函数** 一起设置的，不是分开的三个函数！

**CSS 写法（分开设置）：**
```css
.container {
  justify-content: center;    /* 主轴对齐 */
  align-items: center;        /* 交叉轴对齐 */
  align-content: flex-start;  /* 多根轴线对齐（换行时才生效） */
}
```

**LVGL 8.3 写法（一个函数搞定）：**

```c
// 函数签名
void lv_obj_set_flex_align(lv_obj_t * obj,
                                  lv_flex_align_t main_place,   // 主轴对齐
                                  lv_flex_align_t cross_place,  // 交叉轴对齐
                                  lv_flex_align_t track_place,  // 多根轴线对齐
                                  uint32_t selector);
```

**示例：垂直列 + 水平居中（最常用）**
```c
lv_obj_set_flex_flow(cont, LV_FLEX_FLOW_COLUMN);

// 主轴（垂直）顶部 + 交叉轴（水平）居中 + 多轴线顶部
lv_obj_set_flex_align(cont,
                            LV_FLEX_ALIGN_START,       // 主轴对齐 = justify-content
                            LV_FLEX_ALIGN_CENTER,      // 交叉轴对齐 = align-items  ✅
                            LV_FLEX_ALIGN_START,       // 多根轴线对齐 = align-content
                            0);
```

#### 对齐枚举值（都是 `LV_FLEX_ALIGN_` 前缀）

| CSS 值 | LVGL 8.3 枚举值 | 说明 |
|--------|-----------------|------|
| `flex-start` | `LV_FLEX_ALIGN_START` | 起点对齐 |
| `flex-end` | `LV_FLEX_ALIGN_END` | 终点对齐 |
| `center` | `LV_FLEX_ALIGN_CENTER` | 居中 |
| `space-between` | `LV_FLEX_ALIGN_SPACE_BETWEEN` | 两端对齐，首尾贴边 |
| `space-around` | `LV_FLEX_ALIGN_SPACE_AROUND` | 每个项目两侧间距相等 |
| `space-evenly` | `LV_FLEX_ALIGN_SPACE_EVENLY` | 所有间距完全相等 |

#### 常见组合示例

**水平居中 + 垂直居中（完全居中）：**
```c
lv_obj_set_flex_flow(cont, LV_FLEX_FLOW_ROW);
lv_obj_set_flex_align(cont,
                            LV_FLEX_ALIGN_CENTER,  // 主轴（水平）居中
                            LV_FLEX_ALIGN_CENTER,  // 交叉轴（垂直）居中
                            LV_FLEX_ALIGN_START,
                            0);
```

**两端对齐 + 垂直居中（导航栏）：**
```c
lv_obj_set_flex_flow(cont, LV_FLEX_FLOW_ROW);
lv_obj_set_flex_align(cont,
                            LV_FLEX_ALIGN_SPACE_BETWEEN,  // 主轴两端对齐
                            LV_FLEX_ALIGN_CENTER,         // 交叉轴居中
                            LV_FLEX_ALIGN_START,
                            0);
```

**垂直居中 + 水平居中（登录框）：**
```c
lv_obj_set_flex_flow(cont, LV_FLEX_FLOW_COLUMN);
lv_obj_set_flex_align(cont,
                            LV_FLEX_ALIGN_CENTER,  // 主轴（垂直）居中
                            LV_FLEX_ALIGN_CENTER,  // 交叉轴（水平）居中
                            LV_FLEX_ALIGN_START,
                            0);
```

---

### 2.5 容器属性总结速查表

| CSS 属性 | LVGL 8.3 API | 作用 |
|---------|--------------|------|
| `flex-direction` | `lv_obj_set_flex_flow` | 主轴方向 |
| `flex-wrap` | `_WRAP` 后缀枚举值 | 换行 |
| `flex-flow` | `lv_obj_set_flex_flow` | 方向+换行简写 |
| `justify-content` | `lv_obj_set_flex_align` 第 1 个参数 | 主轴对齐 |
| `align-items` | `lv_obj_set_flex_align` 第 2 个参数 | 交叉轴对齐 |
| `align-content` | `lv_obj_set_flex_align` 第 3 个参数 | 多根轴线对齐 |
| `row-gap` | `lv_obj_set_style_pad_row` | 行间距 |
| `column-gap` | `lv_obj_set_style_pad_column` | 列间距 |

> ⚠️ **常见坑**：LVGL 8.3 没有 `flex_main_place` / `flex_cross_place` / `flex_track_place` 这些分开的函数！那些是 v9 的 API。8.3 统一用 `lv_obj_set_flex_align` 三个参数一起设置。

---

## 三、项目样式属性

### 3.1 顺序（order）

**CSS 写法：**
```css
.item {
  order: 0;  /* 默认，数值越小越靠前 */
}
.item-2 {
  order: -1; /* 排到最前面 */
}
```

**LVGL 8.3 写法：**

```c
// 设置项目的排列顺序（默认 0，数值越小越靠前）
lv_obj_set_style_order(item, -1, 0);
```

| 属性 | 说明 |
|------|------|
| 默认值 | 0 |
| 取值 | 整数，可正可负 |
| 排序规则 | 数值越小，在主轴上越靠前 |

**示例：**
```c
lv_obj_t * btn1 = lv_btn_create(cont);
lv_obj_t * btn2 = lv_btn_create(cont);
lv_obj_t * btn3 = lv_btn_create(cont);

// 让 btn3 排到最前面
lv_obj_set_style_order(btn3, -1, 0);
// 顺序变为：btn3 → btn1 → btn2
```

---

### 3.2 放大（flex-grow）

**CSS 写法：**
```css
.item {
  flex-grow: 0;  /* 默认，不放大 */
}
.item-2 {
  flex-grow: 1;  /* 占满剩余空间 */
}
```

**LVGL 8.3 写法：**

```c
lv_obj_set_style_flex_grow(item, 1, 0);
```

| 属性 | 说明 |
|------|------|
| 默认值 | 0（不放大） |
| 取值 | 非负整数 |
| 作用 | 分配**剩余空间**的比例 |

**示例：两个按钮按 1:2 分配剩余空间**
```c
lv_obj_t * btn1 = lv_btn_create(cont);
lv_obj_t * btn2 = lv_btn_create(cont);

lv_obj_set_style_flex_grow(btn1, 1, 0);  // 占 1 份
lv_obj_set_style_flex_grow(btn2, 2, 0);  // 占 2 份
// btn1 宽度 = 剩余空间 * 1/3
// btn2 宽度 = 剩余空间 * 2/3
```

---

### 3.3 缩小（flex-shrink）

**CSS 写法：**
```css
.item {
  flex-shrink: 1;  /* 默认，空间不足时等比缩小 */
}
.item-2 {
  flex-shrink: 0;  /* 不缩小 */
}
```

**LVGL 8.3 写法：**

```c
lv_obj_set_style_flex_shrink(item, 0, 0);
```

| 属性 | 说明 |
|------|------|
| 默认值 | 1（等比缩小） |
| 取值 | 非负整数 |
| 作用 | 空间不足时的缩小比例 |

---

### 3.4 未缩放时的大小（flex-basis）

**CSS 写法：**
```css
.item {
  flex-basis: auto;  /* 默认，以 width/height 为准 */
  flex-basis: 100px; /* 初始大小 100px */
}
```

**LVGL 8.3 写法：**

```c
// 设置 flex-basis（主轴方向的初始大小）
lv_obj_set_style_flex_basis(item, 100, 0);  // 100 像素
```

| 属性 | 说明 |
|------|------|
| 默认值 | 项目自身的宽度（row 方向）或高度（column 方向） |
| 取值 | 像素值 |
| 作用 | 在 grow/shrink 计算之前的基准大小 |

---

### 3.5 简写（flex）

**CSS 写法：**
```css
.item {
  /* flex: <grow> <shrink> <basis> */
  flex: 0 1 auto;   /* 默认值 */
  flex: 1;          /* 等价于 flex: 1 1 0% */
}
```

**LVGL 8.3 写法：**

LVGL 8.3 **没有单独的 `flex` 简写函数**，需要分开设置：

```c
// 相当于 flex: 1 1 0
lv_obj_set_style_flex_grow(item, 1, 0);
lv_obj_set_style_flex_shrink(item, 1, 0);
lv_obj_set_style_flex_basis(item, 0, 0);
```

| CSS 简写 | LVGL 8.3 写法 |
|---------|---------------|
| `flex: 1` | grow=1, shrink=1, basis=0 |
| `flex: auto` | grow=1, shrink=1, basis=LV_SIZE_CONTENT |
| `flex: none` | grow=0, shrink=0, basis=LV_SIZE_CONTENT |

---

### 3.6 重写交叉轴（align-self）

单独给某个项目设置交叉轴对齐方式，**覆盖容器的 align 设置**。

**CSS 写法：**
```css
.item {
  align-self: auto;         /* 默认，继承容器的 align-items */
  align-self: flex-start;   /* 起点对齐 */
  align-self: flex-end;     /* 终点对齐 */
  align-self: center;       /* 居中 */
  align-self: stretch;      /* 拉伸 */
}
```

**LVGL 8.3 写法：**

```c
lv_obj_set_style_align_self(item, LV_FLEX_ALIGN_SELF_CENTER, 0);
```

| CSS 值 | LVGL 8.3 枚举值 |
|--------|-----------------|
| `auto` | `LV_FLEX_ALIGN_SELF_AUTO` |
| `flex-start` | `LV_FLEX_ALIGN_SELF_START` |
| `flex-end` | `LV_FLEX_ALIGN_SELF_END` |
| `center` | `LV_FLEX_ALIGN_SELF_CENTER` |
| `stretch` | `LV_FLEX_ALIGN_SELF_STRETCH` |

> 注意前缀是 `LV_FLEX_ALIGN_SELF_*`，带 `SELF`。

**示例：**
```c
// 容器设置交叉轴顶部对齐
lv_obj_set_flex_align(cont, LV_FLEX_ALIGN_START, LV_FLEX_ALIGN_START, LV_FLEX_ALIGN_START, 0);

// 但让第 3 个按钮单独居中
lv_obj_set_style_align_self(btn3, LV_FLEX_ALIGN_SELF_CENTER, 0);
```

---

### 3.7 项目属性总结速查表

| CSS 属性 | LVGL 8.3 API | 作用 |
|---------|--------------|------|
| `order` | `lv_obj_set_style_order` | 排列顺序 |
| `flex-grow` | `lv_obj_set_style_flex_grow` | 放大比例 |
| `flex-shrink` | `lv_obj_set_style_flex_shrink` | 缩小比例 |
| `flex-basis` | `lv_obj_set_style_flex_basis` | 基准大小 |
| `flex`（简写） | 没有统一函数，分开设置三个 | grow+shrink+basis |
| `align-self` | `lv_obj_set_style_align_self` | 重写交叉轴对齐 |

---

## 四、常见布局模板

### 4.1 水平居中（标题栏）

**CSS：**
```css
.nav {
  display: flex;
  justify-content: center;
  align-items: center;
}
```

**LVGL 8.3：**
```c
lv_obj_t * nav = lv_obj_create(lv_scr_act());
lv_obj_set_size(nav, LV_PCT(100), 50);
lv_obj_set_flex_flow(nav, LV_FLEX_FLOW_ROW);
lv_obj_set_flex_align(nav,
                            LV_FLEX_ALIGN_CENTER,   // 主轴（水平）居中
                            LV_FLEX_ALIGN_CENTER,   // 交叉轴（垂直）居中
                            LV_FLEX_ALIGN_START,
                            0);

lv_obj_t * title = lv_label_create(nav);
lv_label_set_text(title, "标题");
```

---

### 4.2 两端对齐（左返回 + 右设置）

**CSS：**
```css
.header {
  display: flex;
  justify-content: space-between;
  align-items: center;
}
```

**LVGL 8.3：**
```c
lv_obj_t * header = lv_obj_create(lv_scr_act());
lv_obj_set_size(header, LV_PCT(100), 60);
lv_obj_set_flex_flow(header, LV_FLEX_FLOW_ROW);
lv_obj_set_flex_align(header,
                            LV_FLEX_ALIGN_SPACE_BETWEEN,  // 主轴两端对齐
                            LV_FLEX_ALIGN_CENTER,         // 交叉轴居中
                            LV_FLEX_ALIGN_START,
                            0);
lv_obj_set_style_pad_left(header, 16, 0);
lv_obj_set_style_pad_right(header, 16, 0);

// 左边
lv_obj_t * back = lv_label_create(header);
lv_label_set_text(back, "返回");

// 右边
lv_obj_t * btn = lv_btn_create(header);
lv_obj_t * label = lv_label_create(btn);
lv_label_set_text(label, "设置");
```

---

### 4.3 垂直居中（登录框）

**CSS：**
```css
.container {
  display: flex;
  justify-content: center;
  align-items: center;
  flex-direction: column;
}
```

**LVGL 8.3：**
```c
lv_obj_t * cont = lv_obj_create(lv_scr_act());
lv_obj_set_size(cont, LV_PCT(100), LV_PCT(100));
lv_obj_set_flex_flow(cont, LV_FLEX_FLOW_COLUMN);
lv_obj_set_flex_align(cont,
                            LV_FLEX_ALIGN_CENTER,   // 主轴（垂直）居中
                            LV_FLEX_ALIGN_CENTER,   // 交叉轴（水平）居中
                            LV_FLEX_ALIGN_START,
                            0);
lv_obj_set_style_pad_row(cont, 16, 0);

// 标题
lv_obj_t * title = lv_label_create(cont);
lv_label_set_text(title, "用户登录");

// 输入框
lv_obj_t * input = lv_textarea_create(cont);
lv_obj_set_width(input, 240);

// 按钮
lv_obj_t * btn = lv_btn_create(cont);
lv_obj_set_width(btn, 240);
lv_obj_t * btn_label = lv_label_create(btn);
lv_label_set_text(btn_label, "登录");
```

---

### 4.4 卡片网格（换行）

**CSS：**
```css
.grid {
  display: flex;
  flex-wrap: wrap;
  gap: 10px;
}
.card {
  width: 30%;
}
```

**LVGL 8.3：**
```c
lv_obj_t * grid = lv_obj_create(lv_scr_act());
lv_obj_set_size(grid, 300, 300);
lv_obj_center(grid);
lv_obj_set_flex_flow(grid, LV_FLEX_FLOW_ROW_WRAP);  // 换行
lv_obj_set_style_pad_row(grid, 10, 0);
lv_obj_set_style_pad_column(grid, 10, 0);

// 6 个卡片
for(int i = 0; i < 6; i++) {
    lv_obj_t * card = lv_obj_create(grid);
    lv_obj_set_size(card, 90, 90);
    lv_obj_t * label = lv_label_create(card);
    char buf[8];
    lv_snprintf(buf, sizeof(buf), "卡%d", i+1);
    lv_label_set_text(label, buf);
    lv_obj_center(label);
}
```

---

### 4.5 底部固定按钮栏

**CSS：**
```css
.page {
  display: flex;
  flex-direction: column;
  height: 100vh;
}
.content {
  flex: 1;
}
.bottom-bar {
  flex-shrink: 0;
}
```

**LVGL 8.3：**
```c
// 页面容器（占满全屏）
lv_obj_t * page = lv_obj_create(lv_scr_act());
lv_obj_set_size(page, LV_PCT(100), LV_PCT(100));
lv_obj_set_style_pad_all(page, 0, 0);
lv_obj_set_style_border_width(page, 0, 0);
lv_obj_set_flex_flow(page, LV_FLEX_FLOW_COLUMN);

// 内容区（占满剩余空间）
lv_obj_t * content = lv_obj_create(page);
lv_obj_set_style_flex_grow(content, 1, 0);
lv_obj_set_width(content, LV_PCT(100));
lv_obj_t * txt = lv_label_create(content);
lv_label_set_text(txt, "内容区域");

// 底部按钮栏
lv_obj_t * bottom = lv_obj_create(page);
lv_obj_set_width(bottom, LV_PCT(100));
lv_obj_set_height(bottom, 60);
lv_obj_set_flex_flow(bottom, LV_FLEX_FLOW_ROW);
lv_obj_set_flex_align(bottom,
                            LV_FLEX_ALIGN_SPACE_AROUND,  // 主轴均匀分布
                            LV_FLEX_ALIGN_CENTER,        // 交叉轴居中
                            LV_FLEX_ALIGN_START,
                            0);

// 底部按钮
const char * icons[] = {"首页", "分类", "我的"};
for(int i = 0; i < 3; i++) {
    lv_obj_t * btn = lv_btn_create(bottom);
    lv_obj_t * label = lv_label_create(btn);
    lv_label_set_text(label, icons[i]);
}
```

---

## 五、常见问题与坑点

### Q1：设置了 flex 但子元素不排列？

**A**：确认父容器调用了 `lv_obj_set_flex_flow()`。LVGL 需要显式设置 flex flow 才会启用 flex 布局。

```c
lv_obj_set_flex_flow(cont, LV_FLEX_FLOW_ROW);  // 必须有
```

### Q2：交叉轴居中不生效？（最常见）

**A**：检查以下几点：

1. **API 用错了**：LVGL 8.3 没有 `lv_obj_set_style_flex_cross_place`，要用 `lv_obj_set_flex_align`（三个参数那个）
2. **枚举值用错了**：对齐枚举是 `LV_FLEX_ALIGN_CENTER`（8.3），不是 `LV_FLEX_PLACE_CENTER`（v9）
3. **容器没有确定宽度**：如果容器宽度是内容自适应，交叉轴没有剩余空间，看不出居中效果
4. **子元素宽度和容器一样**：子元素占满了，居中和不居中一样

```c
// 正确写法（LVGL 8.3）
lv_obj_set_flex_flow(cont, LV_FLEX_FLOW_COLUMN);
lv_obj_set_flex_align(cont,
                            LV_FLEX_ALIGN_START,    // 主轴
                            LV_FLEX_ALIGN_CENTER,   // 交叉轴居中 ✅
                            LV_FLEX_ALIGN_START,    // 多轴线
                            0);
```

### Q3：`flex_grow` 不生效？

**A**：检查：
1. 项目是不是在 flex 容器里
2. 容器是不是有确定的尺寸（不能是内容自适应）
3. 项目的主轴方向尺寸是不是被固定死了

### Q4：怎么设置项目之间的间距（gap）？

**A**：用 `pad_row` 和 `pad_column`：

```c
lv_obj_set_style_pad_row(cont, 10, 0);     // 行间距
lv_obj_set_style_pad_column(cont, 10, 0);  // 列间距
```

容器边缘间距用：
```c
lv_obj_set_style_pad_top(cont, 10, 0);
lv_obj_set_style_pad_bottom(cont, 10, 0);
lv_obj_set_style_pad_left(cont, 10, 0);
lv_obj_set_style_pad_right(cont, 10, 0);
```

### Q5：flex 容器内边距怎么设置？

**A**：和普通容器一样：

```c
lv_obj_set_style_pad_all(cont, 16, 0);   // 四边 16px
```

### Q6：LVGL 8.3 和 v9 的 Flex API 有什么区别？

**A**：核心区别是对齐函数的设计：

| 功能 | LVGL 8.3 | LVGL v9 |
|------|----------|---------|
| 设置方向 | `lv_obj_set_flex_flow` | 相同 |
| 主轴对齐 | `lv_obj_set_flex_align` 第1参 | `lv_obj_set_style_flex_main_place` |
| 交叉轴对齐 | `lv_obj_set_flex_align` 第2参 | `lv_obj_set_style_flex_cross_place` |
| 多轴线对齐 | `lv_obj_set_flex_align` 第3参 | `lv_obj_set_style_flex_track_place` |
| 对齐枚举前缀 | `LV_FLEX_ALIGN_*` | `LV_FLEX_PLACE_*` |
| align-self 枚举 | `LV_FLEX_ALIGN_SELF_*` | 相同 |
| flex 简写 | 没有，分开设置 | `lv_obj_set_style_flex` |

---

## 六、完整示例：一个简单的登录页面

```c
#include "lvgl.h"

void flex_demo_login(void)
{
    // 页面容器
    lv_obj_t * page = lv_obj_create(lv_scr_act());
    lv_obj_set_size(page, LV_PCT(100), LV_PCT(100));
    lv_obj_set_style_pad_all(page, 0, 0);
    lv_obj_set_style_border_width(page, 0, 0);

    // flex 布局：垂直方向
    lv_obj_set_flex_flow(page, LV_FLEX_FLOW_COLUMN);

    // 主轴（垂直）居中 + 交叉轴（水平）居中
    lv_obj_set_flex_align(page,
                                LV_FLEX_ALIGN_CENTER,   // 主轴居中
                                LV_FLEX_ALIGN_CENTER,   // 交叉轴居中
                                LV_FLEX_ALIGN_START,
                                0);
    lv_obj_set_style_pad_row(page, 20, 0);

    // 标题
    lv_obj_t * title = lv_label_create(page);
    lv_label_set_text(title, "欢迎使用");
    lv_obj_set_style_text_font(title, &lv_font_montserrat_24, 0);

    // 用户名输入框
    lv_obj_t * user_input = lv_textarea_create(page);
    lv_obj_set_width(user_input, 280);
    lv_textarea_set_placeholder_text(user_input, "请输入用户名");

    // 密码输入框
    lv_obj_t * pwd_input = lv_textarea_create(page);
    lv_obj_set_width(pwd_input, 280);
    lv_textarea_set_placeholder_text(pwd_input, "请输入密码");
    lv_textarea_set_password_mode(pwd_input, true);

    // 登录按钮
    lv_obj_t * login_btn = lv_btn_create(page);
    lv_obj_set_width(login_btn, 280);
    lv_obj_set_height(login_btn, 44);
    lv_obj_t * btn_label = lv_label_create(login_btn);
    lv_label_set_text(btn_label, "登 录");
    lv_obj_center(btn_label);
}
```

---

## 七、CSS Flex ↔ LVGL 8.3 Flex 完整对照表

### 容器属性

| CSS | LVGL 8.3 |
|-----|----------|
| `display: flex` | `lv_obj_set_flex_flow(obj, LV_FLEX_FLOW_ROW)` |
| `flex-direction: row` | `lv_obj_set_flex_flow(obj, LV_FLEX_FLOW_ROW)` |
| `flex-direction: row-reverse` | `lv_obj_set_flex_flow(obj, LV_FLEX_FLOW_ROW_REVERSE)` |
| `flex-direction: column` | `lv_obj_set_flex_flow(obj, LV_FLEX_FLOW_COLUMN)` |
| `flex-direction: column-reverse` | `lv_obj_set_flex_flow(obj, LV_FLEX_FLOW_COLUMN_REVERSE)` |
| `flex-wrap: wrap` | `lv_obj_set_flex_flow(obj, LV_FLEX_FLOW_ROW_WRAP)` |
| `flex-wrap: wrap-reverse` | `lv_obj_set_flex_flow(obj, LV_FLEX_FLOW_ROW_WRAP_REVERSE)` |
| `justify-content: flex-start` | `flex_align` 第1参：`LV_FLEX_ALIGN_START` |
| `justify-content: flex-end` | `flex_align` 第1参：`LV_FLEX_ALIGN_END` |
| `justify-content: center` | `flex_align` 第1参：`LV_FLEX_ALIGN_CENTER` |
| `justify-content: space-between` | `flex_align` 第1参：`LV_FLEX_ALIGN_SPACE_BETWEEN` |
| `justify-content: space-around` | `flex_align` 第1参：`LV_FLEX_ALIGN_SPACE_AROUND` |
| `justify-content: space-evenly` | `flex_align` 第1参：`LV_FLEX_ALIGN_SPACE_EVENLY` |
| `align-items: flex-start` | `flex_align` 第2参：`LV_FLEX_ALIGN_START` |
| `align-items: flex-end` | `flex_align` 第2参：`LV_FLEX_ALIGN_END` |
| `align-items: center` | `flex_align` 第2参：`LV_FLEX_ALIGN_CENTER` |
| `align-content: flex-start` | `flex_align` 第3参：`LV_FLEX_ALIGN_START` |
| `align-content: center` | `flex_align` 第3参：`LV_FLEX_ALIGN_CENTER` |
| `row-gap: 10px` | `lv_obj_set_style_pad_row(obj, 10, 0)` |
| `column-gap: 10px` | `lv_obj_set_style_pad_column(obj, 10, 0)` |

### 项目属性

| CSS | LVGL 8.3 |
|-----|----------|
| `order: 1` | `lv_obj_set_style_order(obj, 1, 0)` |
| `flex-grow: 1` | `lv_obj_set_style_flex_grow(obj, 1, 0)` |
| `flex-shrink: 0` | `lv_obj_set_style_flex_shrink(obj, 0, 0)` |
| `flex-basis: 100px` | `lv_obj_set_style_flex_basis(obj, 100, 0)` |
| `align-self: auto` | `lv_obj_set_style_align_self(obj, LV_FLEX_ALIGN_SELF_AUTO, 0)` |
| `align-self: flex-start` | `lv_obj_set_style_align_self(obj, LV_FLEX_ALIGN_SELF_START, 0)` |
| `align-self: flex-end` | `lv_obj_set_style_align_self(obj, LV_FLEX_ALIGN_SELF_END, 0)` |
| `align-self: center` | `lv_obj_set_style_align_self(obj, LV_FLEX_ALIGN_SELF_CENTER, 0)` |
| `align-self: stretch` | `lv_obj_set_style_align_self(obj, LV_FLEX_ALIGN_SELF_STRETCH, 0)` |

---

> **提示**：如果你之前看的是 v9 的文档或 AI 生成的 v9 代码，注意 8.3 和 v9 的 Flex API 不一样！最核心的区别就是：v9 有三个分开的对齐函数，8.3 只有一个 `lv_obj_set_flex_align` 三合一函数。
