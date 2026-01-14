#include "renderer.h"

// Memory Allocation
TFT_eSPI Renderer::tft = TFT_eSPI();

//Buffer Allocation
static const uint32_t screenWidth  = 320;
static const uint32_t screenHeight = 240;
static lv_disp_draw_buf_t draw_buf;
static lv_color_t buf[ screenWidth * screenHeight / 10 ];

//Driver Logic
Renderer::Renderer() {}

//Flush the Display
void Renderer::my_disp_flush(lv_disp_drv_t *disp, const lv_area_t *area, lv_color_t *color_p) {
    uint32_t w = (area->x2 - area->x1 + 1);
    uint32_t h = (area->y2 - area->y1 + 1);

    tft.startWrite();
    tft.setAddrWindow(area->x1, area->y1, w, h);
    tft.pushColors((uint16_t *)&color_p->full, w * h, true);
    tft.endWrite();

    lv_disp_flush_ready(disp);
}

//Instantiates the UI
void Renderer::begin() {
    // A. Init Hardware
    tft.init();
    tft.setRotation(1);

    // B. Init LVGL
    lv_init();
    lv_disp_draw_buf_init(&draw_buf, buf, NULL, screenWidth * screenHeight / 10);

    // C. Register Driver
    static lv_disp_drv_t disp_drv;
    lv_disp_drv_init(&disp_drv);
    disp_drv.hor_res = screenWidth;
    disp_drv.ver_res = screenHeight;
    disp_drv.flush_cb = my_disp_flush;
    disp_drv.draw_buf = &draw_buf;
    lv_disp_drv_register(&disp_drv);

    
    // E. Default to Dark Theme
    applyTheme(THEME_DARK_MODE);
}

//Keeps Refreshing the UI
void Renderer::update() {
    lv_timer_handler();
}

