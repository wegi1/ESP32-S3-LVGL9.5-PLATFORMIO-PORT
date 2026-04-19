#ifndef _ARDUINO_GFX_LIBRARIES_H_
#define _ARDUINO_GFX_LIBRARIES_H_
#include "Arduino.h"
#include "Arduino_DataBus.h"
#include "databus/Arduino_ESP32RGBPanel.h"
#include "display/Arduino_RPi_DPI_RGBPanel.h"
#include "Arduino_GFX.h"

#include <lvgl.h>
#include <demos/lv_demos.h>
// #include "font/u8g2.h"

#if !defined(LITTLE_FOOT_PRINT)
#include "canvas/Arduino_Canvas.h"
#include "canvas/Arduino_Canvas_Indexed.h"
#include "canvas/Arduino_Canvas_3bit.h"
#include "canvas/Arduino_Canvas_Mono.h"
#endif // !defined(LITTLE_FOOT_PRINT)

#define TFT_BL 2
static const uint16_t screenWidth = 800;
static const uint16_t screenHeight = 480;
static uint32_t buf_size = 800 * 480 * 2; // 800 * 480 * 2 / 10

/*
 * Touch support ( added by Proteus )
 */
#include "TAMC_GT911.h"
//---
static const char green_scr[] = {"\033[92m"};
//---

TAMC_GT911 Touch = TAMC_GT911(TOUCH_SDA, TOUCH_SCL, TOUCH_INT, TOUCH_RST, TOUCH_WIDTH, TOUCH_HEIGHT);

/*End Touch support */

Arduino_ESP32RGBPanel *bus = new Arduino_ESP32RGBPanel(
    GFX_NOT_DEFINED /* CS */,
    GFX_NOT_DEFINED /* SCK */,
    GFX_NOT_DEFINED /* SDA */,
    41 /* DE */,
    40 /* VSYNC */,
    39 /* HSYNC */,
    42 /* PCLK */,
    14 /* R0 */,
    21 /* R1 */,
    47 /* R2 */,
    48 /* R3 */,
    45 /* R4 */,
    9 /* G0 */,
    46 /* G1 */,
    3 /* G2 */,
    8 /* G3 */,
    16 /* G4 */,
    1 /* G5 */,
    15 /* B0 */,
    7 /* B1 */,
    6 /* B2 */,
    5 /* B3 */,
    4 /* B4 */
);
Arduino_RPi_DPI_RGBPanel *Screen = new Arduino_RPi_DPI_RGBPanel(
    bus,
    800 /* width */,
    0 /* hsync_polarity */,
    88 /* hsync_front_porch */,
    48 /* hsync_pulse_width */,
    40 /* hsync_back_porch */,
    480 /* height */,
    0 /* vsync_polarity */,
    30 /* vsync_front_porch */,
    6 /* vsync_pulse_width */,
    26 /* vsync_back_porch */,
    1 /* pclk_active_neg */,
    13500000 /* prefer_speed */,
    true /* auto_flush */);
//===============================================================================================================================================
static uint32_t my_tick_cb(void)
{
  return millis();
}
/* Display flushing */
void my_disp_flush(lv_display_t *display, const lv_area_t *area, uint8_t *data)
{

  uint32_t w = lv_area_get_width(area);
  uint32_t h = lv_area_get_height(area);

  Screen->draw16bitRGBBitmap(area->x1, area->y1, (uint16_t *)data, w, h);
  lv_display_flush_ready(display);
}

/*Read the touchpad*/
void my_touchpad_read(lv_indev_t *indev_driver, lv_indev_data_t *data)
{
  if (Touch.touch_has_signal())
  {
    if (Touch.touch_touched())
    {
      data->state = LV_INDEV_STATE_PR;
      data->point.x = Touch.touch_last_x;
      data->point.y = Touch.touch_last_y;
      // Serial.printf("pressed : X = %d  Y = %d\n\r", data->point.x, data->point.y);
    }

    else if (Touch.touch_released())
    {
      data->state = LV_INDEV_STATE_REL;
    }
  }
  else
  {
    data->state = LV_INDEV_STATE_REL;
  }
}

 

/**
 * Inicjalizacja ekranu oraz dotyku.
 *
 * @param screenON Czy ekran ma być włączony przy starcie.
 * @param backlight jasność podświetlenia 0-255.
 *
 * @note inicjalizuje obiekty [Screen] [Touch] orav [LVGL]
 */
void BoardInit(bool screenON, uint8_t bakcligth)
{

  Screen->begin();
  Screen->displayOff();
  if (screenON)
  {
    Screen->displayOn();
    Screen->setBackLight(60);
  }
  uint32_t FRAME_BUFFER = (uint32_t)Screen->getFramebuffer();

  Touch.begin();
  Touch.setRotation(1);
  Serial.begin(115200);
  Serial.print(green_scr);

  lv_init();
  lv_tick_set_cb(my_tick_cb);

  static lv_display_t *disp = lv_display_create(screenWidth, screenHeight);
  lv_display_set_flush_cb(disp, my_disp_flush);

  lv_color_t *buf1 = NULL;
  lv_color_t *buf2 = NULL;

  buf1 = (lv_color_t *)ps_malloc((size_t)buf_size);

  if (buf1 == NULL)
  {
    Serial.print("buf1 not initialized !!!\n\r");
    return;
  }
  Serial.printf("buf1  initialized successfully at : 0x%08X length : 0x%08X\n\r", buf1, buf_size);

  buf2 = (lv_color_t *)ps_malloc((size_t)buf_size);
  if (buf2 == NULL)
  {
    Serial.print("buf2 not initialized !!!\n\r");
    return;
  }
  Serial.printf("buf2  initialized successfully at : 0x%08X length : 0x%08X\n\r", buf2, buf_size);

  // LV_DISPLAY_RENDER_MODE_PARTIAL
  lv_display_set_buffers(disp, buf1, buf2, buf_size, LV_DISPLAY_RENDER_MODE_PARTIAL);

  /*Initialize the display*/
  lv_indev_t *indev = lv_indev_create();
  lv_indev_set_type(indev, LV_INDEV_TYPE_POINTER);
  lv_indev_set_read_cb(indev, my_touchpad_read);

  lv_demo_benchmark();
  // lv_demo_widgets();
}

#endif // _ARDUINO_GFX_LIBRARIES_H_
