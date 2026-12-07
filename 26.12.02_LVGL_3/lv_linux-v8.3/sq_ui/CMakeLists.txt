SET(SOURCES screens/ui_Screen1.c
    screens/ui_Screen2.c
    ui.c
    components/ui_comp_hook.c
    ui_helpers.c
    images/ui_img_blue_png.c
    images/ui_img_green_png.c
    images/ui_img_orange_png.c
    fonts/ui_font_tingting24.c)

add_library(ui ${SOURCES})
