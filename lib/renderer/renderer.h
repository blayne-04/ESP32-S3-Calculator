#ifndef RENDERER_H
#define RENDERER_H

#include <Arduino.h>
#include <TFT_eSPI.h>
#include <lvgl.h>

struct ColorProfile {
    uint32_t c_bg;
    uint32_t c_text;
    uint32_t c_error;
};

class Renderer {
public:
    Renderer();
    void begin();
    void update();

    void applyTheme(const ColorProfile &theme);
    
    void setBattery(int percent);

    static const ColorProfile THEME_DARK_MODE;
    static const ColorProfile THEME_LIGHT_MODE;
    static const ColorProfile THEME_MATRIX_MODE;

private:
    static TFT_eSPI tft;
    static void my_disp_flush(lv_disp_drv_t *disp, const lv_area_t *area, lv_color_t *color_p);
};

#endif