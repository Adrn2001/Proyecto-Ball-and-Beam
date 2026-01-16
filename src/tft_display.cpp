#include "tft_display.h"
#include <Adafruit_GFX.h>
#include <Adafruit_ST7789.h>
#include <SPI.h>

#define TFT_CS   5
#define TFT_DC   2
#define TFT_RST  4

Adafruit_ST7789 tft = Adafruit_ST7789(TFT_CS, TFT_DC, TFT_RST);

void tft_init()
{
    tft.init(240, 240);
    tft.setRotation(2);
    tft.fillScreen(ST77XX_BLACK);
}

void tft_update(float pos, float sp, float time_est)
{
    tft.fillRect(0,0,240,60,ST77XX_BLACK);

    tft.setCursor(0,0);
    tft.setTextColor(ST77XX_WHITE);
    tft.setTextSize(2);

    tft.print("Pos: ");
    tft.print(pos,1);
    tft.println(" cm");

    tft.print("SP: ");
    tft.print(sp,1);
    tft.println(" cm");

    tft.print("ETA: ");
    tft.print(time_est,1);
    tft.println(" s");
}