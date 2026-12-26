#include <Adafruit_GFX.h>
#include <Adafruit_ILI9341.h>
#include <XPT2046_Touchscreen.h>
#include <SPI.h>

// ピン定義
#define TFT_CS    8
#define TFT_DC    10
#define TFT_RST   9
#define TOUCH_CS  4
#define TOUCH_IRQ 2

Adafruit_ILI9341 tft = Adafruit_ILI9341(TFT_CS, TFT_DC, TFT_RST);
XPT2046_Touchscreen ts(TOUCH_CS, TOUCH_IRQ);

// 画面サイズ（横向き）
#define SCREEN_W 320
#define SCREEN_H 240

// タッチ座標→液晶座標のマッピング（要キャリブレーション）
#define TOUCH_X_MIN  300
#define TOUCH_X_MAX  3800
#define TOUCH_Y_MIN  300
#define TOUCH_Y_MAX  3800


// タッチ座標を液晶のピクセル座標に変換
int mapTouch(int val, int minVal, int maxVal, int screenSize) {
  return map(val, minVal, maxVal, 0, screenSize);
}



void setup() {
  tft.begin();
  tft.setRotation(3);
  ts.begin();
  ts.setRotation(1);
  tft.fillRoundRect(0,0,60,60,8,ILI9341_YELLOW);
  tft.fillRoundRect(60,0,60,60,8,ILI9341_BLUE);
  //tft.fillScreen(ILI9341_WHITE);
}

void loop() {
  if (!ts.touched()) return;

  TS_Point p = ts.getPoint();

  // 生座標 → 液晶ピクセル座標に変換
  int px = mapTouch(p.x, TOUCH_X_MIN, TOUCH_X_MAX, SCREEN_W);
  int py = mapTouch(p.y, TOUCH_Y_MIN, TOUCH_Y_MAX, SCREEN_H);
  
  if(px>=0 && px<=60 && py>=0 && py<=60){
    tft.fillRect(100,100,100,100,ILI9341_YELLOW);
  }
    if(px>=60 && px<=120 && py>=0 && py<=60){
    tft.fillRect(100,100,100,100,ILI9341_BLUE);
  }

}
