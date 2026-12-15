// MiraculousCharm.ino
// Tap-to-switch charm for the Waveshare ESP32-S3-Touch-LCD-1.46.
// Only the screen, touch and power button are used. The pictures and
// tap-to-switch code live in BadgeGallery_UI.ino.

#include "Display_SPD2010.h"
#include "LVGL_Driver.h"
#include "PWR_Key.h"

void BadgeGallery_Create();

// Watches the PWR button (hold it to turn off when running on battery)
void Power_Loop(void *parameter)
{
  while (1) {
    PWR_Loop();
    vTaskDelay(pdMS_TO_TICKS(100));
  }
}

void setup()
{
  PWR_Init();               // keeps the board on when powered by battery
  I2C_Init();
  TCA9554PWR_Init(0x00);
  Backlight_Init();
  Set_Backlight(50);        // screen brightness 0-100

  LCD_Init();               // screen + touch
  Lvgl_Init();

  BadgeGallery_Create();    // show the first picture

  xTaskCreatePinnedToCore(Power_Loop, "Power button", 2048, NULL, 3, NULL, 0);
}

void loop()
{
  Lvgl_Loop();
  vTaskDelay(pdMS_TO_TICKS(5));
}
