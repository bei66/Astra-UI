//
// hal_esp32.h
// ESP32 硬件抽象层（HAL）实现
// 基于 U8g2 Arduino 库 + SSD1306 I2C OLED
//
// 接线方式：
//   OLED VCC → ESP32 3.3V
//   OLED GND → ESP32 GND
//   OLED SCL → ESP32 GPIO 22
//   OLED SDA → ESP32 GPIO 21
//   按键0    → ESP32 GPIO 0  （另一端接 GND）
//   按键1    → ESP32 GPIO 35 （另一端接 GND）
//

#pragma once
#ifndef HAL_ESP32_H
#define HAL_ESP32_H

#include <Arduino.h>
#include <U8g2lib.h>
#include <Wire.h>
#include "hal.h"   // HAL 父类

// ─────────────────────────────────────────────────────────────────
// 📌 按键引脚配置 — 如果你的按键接在其他引脚，只改这里
// ─────────────────────────────────────────────────────────────────
#define KEY_0_PIN  32    // 上一项 / 返回
#define KEY_1_PIN  35   // 下一项 / 确认

// ─────────────────────────────────────────────────────────────────
// 📌 OLED 屏幕对象
//    U8G2_SSD1306_128X64_NONAME_F_HW_I2C：
//      SSD1306 = 屏幕驱动芯片型号
//      128X64  = 分辨率
//      F       = Full buffer 全缓冲模式（astra UI 需要访问缓冲区）
//      HW_I2C  = 硬件 I2C（使用 GPIO21=SDA, GPIO22=SCL）
// ─────────────────────────────────────────────────────────────────
// static U8G2_SSD1306_128X64_NONAME_F_HW_I2C
//     u8g2(U8G2_R0, /* reset= */ U8X8_PIN_NONE);


// ─────────────────────────────────────────────────────────────────
//  HALEsp32 类 — 继承自 HAL 父类，重写所有硬件相关函数
//
//  【关键概念】继承（inheritance）：
//  HAL 是父类，定义了一套接口（虚函数）。
//  HALEsp32 是子类，负责把这些接口用 ESP32 的方式实现出来。
//  就像"插座标准"和"具体的插座"的关系。
// ─────────────────────────────────────────────────────────────────
class HALEsp32 : public HAL {
public:
  HALEsp32() = default;

  // ── 类型标识 ────────────────────────────────────────────────
  std::string type() override { return "ESP32"; }

  // ── 初始化：HAL::inject() 会自动调用这个函数 ───────────────
  void init() override {
    Wire.begin(21, 22);
    _gpio_init();   // 初始化按键引脚
    _u8g2_init();   // 初始化 OLED 屏幕
  }

private:
  // ────────────────────────────────────────────────────────────
  // 私有初始化函数（只在 init() 里调用一次）
  // ────────────────────────────────────────────────────────────
  // u8g2 对象作为类的成员变量，确保全局唯一
  U8G2_SSD1306_128X64_NONAME_F_HW_I2C u8g2{U8G2_R0, U8X8_PIN_NONE};
  void _gpio_init() {
    // INPUT_PULLUP = 内部上拉，按键未按下时引脚为高电平 HIGH
    // 按键按下时引脚拉低到 LOW，所以后面读到 LOW 就是被按下了
    pinMode(KEY_0_PIN, INPUT_PULLUP);
    pinMode(KEY_1_PIN, INPUT_PULLUP);
  }

  void _u8g2_init() {
    u8g2.setBusClock(800000);
    u8g2.begin();
    u8g2.enableUTF8Print();       // 开启 UTF8 支持（中文必须）
    u8g2.setFontMode(0);          // 0 = 不透明背景（覆盖绘制）
    u8g2.setDrawColor(1);         // 默认白色前景
    u8g2.setFont(u8g2_font_wqy12_t_chinese2); // 默认字体
    u8g2.clearBuffer();
    u8g2.sendBuffer();
  }


  // ────────────────────────────────────────────────────────────
  // 屏幕缓冲区相关
  // ────────────────────────────────────────────────────────────
public:
  // 返回内存缓冲区指针（astra UI 的特效动画需要直接操作内存）
  void* _getCanvasBuffer() override {
    return u8g2.getBufferPtr();
  }

  // 返回缓冲区高度（以 tile 为单位，1 tile = 8 像素）
  // 128x64 屏幕 → 高度 = 64/8 = 8 tiles
  unsigned char _getBufferTileHeight() override {
    return u8g2.getBufferTileHeight();
  }

  // 返回缓冲区宽度（以 tile 为单位，1 tile = 8 像素）
  // 128x64 屏幕 → 宽度 = 128/8 = 16 tiles
  unsigned char _getBufferTileWidth() override {
    return u8g2.getBufferTileWidth();
  }

  // 把内存缓冲区的内容刷新到 OLED 屏幕上（每帧调用一次）
  void _canvasUpdate() override {
    u8g2.sendBuffer();
  }

  // 清空内存缓冲区（全部填 0 = 黑屏）
  void _canvasClear() override {
    u8g2.clearBuffer();
  }


  // ────────────────────────────────────────────────────────────
  // 字体相关
  // ────────────────────────────────────────────────────────────

  void _setFont(const unsigned char* _font) override {
    u8g2.setFont(_font);
  }

  // 获取一段文字的像素宽度
  unsigned char _getFontWidth(std::string& _text) override {
    return (unsigned char)u8g2.getUTF8Width(_text.c_str());
  }

  // 获取当前字体的像素高度
  unsigned char _getFontHeight() override {
    return u8g2.getMaxCharHeight();
  }

  // 设置绘制模式：
  //   1 = 正常（白色前景，画白色像素）
  //   2 = XOR 异或模式（用于反色高亮，实现选择框效果）
  void _setDrawType(unsigned char _type) override {
    if (_type == 1) u8g2.setDrawColor(1);
    else            u8g2.setDrawColor(2); // XOR 模式
  }


  // ────────────────────────────────────────────────────────────
  // 基本图形绘制
  //
  // 【坐标系说明】左上角是 (0, 0)，向右 X 增大，向下 Y 增大
  // ────────────────────────────────────────────────────────────

  // 画一个像素点
  void _drawPixel(float _x, float _y) override {
    u8g2.drawPixel((int16_t)round(_x), (int16_t)round(_y));
  }

  // 绘制英文字符串（_x, _y 是字符左下角坐标）
  void _drawEnglish(float _x, float _y, const std::string& _text) override {
    u8g2.drawStr((int16_t)round(_x), (int16_t)round(_y), _text.c_str());
  }

  // 绘制中文字符串（使用 UTF8 编码）
  void _drawChinese(float _x, float _y, const std::string& _text) override {
    u8g2.drawUTF8((int16_t)round(_x), (int16_t)round(_y), _text.c_str());
  }

  // 竖向虚线（每 8 个像素跳过 3 个，形成虚线效果）
  void _drawVDottedLine(float _x, float _y, float _h) override {
    for (int i = 0; i < (int)round(_h); i++) {
      if (i % 8 == 0 || (i-1) % 8 == 0 || (i-2) % 8 == 0) continue;
      u8g2.drawPixel((int16_t)round(_x), (int16_t)round(_y) + i);
    }
  }

  // 横向虚线
  void _drawHDottedLine(float _x, float _y, float _l) override {
    for (int i = 0; i < (int)round(_l); i++) {
      if (i % 8 == 0 || (i-1) % 8 == 0 || (i-2) % 8 == 0) continue;
      u8g2.drawPixel((int16_t)round(_x) + i, (int16_t)round(_y));
    }
  }

  // 竖线
  void _drawVLine(float _x, float _y, float _h) override {
    u8g2.drawVLine((int16_t)round(_x), (int16_t)round(_y), (int16_t)round(_h));
  }

  // 横线
  void _drawHLine(float _x, float _y, float _l) override {
    u8g2.drawHLine((int16_t)round(_x), (int16_t)round(_y), (int16_t)round(_l));
  }

  // 实心矩形（填充）
  void _drawBox(float _x, float _y, float _w, float _h) override {
    u8g2.drawBox((int16_t)round(_x), (int16_t)round(_y),
                 (int16_t)round(_w), (int16_t)round(_h));
  }

  // 实心圆角矩形
  void _drawRBox(float _x, float _y, float _w, float _h, float _r) override {
    u8g2.drawRBox((int16_t)round(_x), (int16_t)round(_y),
                  (int16_t)round(_w), (int16_t)round(_h),
                  (int16_t)round(_r));
  }

  // 空心矩形（只画边框）
  void _drawFrame(float _x, float _y, float _w, float _h) override {
    u8g2.drawFrame((int16_t)round(_x), (int16_t)round(_y),
                   (int16_t)round(_w), (int16_t)round(_h));
  }

  // 空心圆角矩形
  void _drawRFrame(float _x, float _y, float _w, float _h, float _r) override {
    u8g2.drawRFrame((int16_t)round(_x), (int16_t)round(_y),
                    (int16_t)round(_w), (int16_t)round(_h),
                    (int16_t)round(_r));
  }

  // 绘制位图图标（XBM 格式）
  void _drawBMP(float _x, float _y, float _w, float _h, const unsigned char* _bitMap) override {
    // 计算每行占用的字节数：(宽度 + 7) / 8
    int16_t bytes_per_line = (int16_t)ceil(_w / 8.0);

    // 将 drawXBMP 换成 drawBitmap
    // 注意参数略有不同：它需要传入每行的字节步长
    u8g2.drawBitmap(
      (int16_t)round(_x),
      (int16_t)round(_y),
      bytes_per_line,
      (int16_t)round(_h),
      _bitMap
    );
  }


  // ────────────────────────────────────────────────────────────
  // 时间函数
  // ────────────────────────────────────────────────────────────


  void _delay(unsigned long _mill) override
  {
    ::delay(_mill);
    // 加上 ::，显式调用 Arduino 全局 delay()
  }

  // 返回开机到现在的毫秒数
  unsigned long _millis() override
  {
    return ::millis(); // 加上 ::，显式调用 Arduino 全局 millis()
  }

  unsigned long _getTick() override
  {
    return ::millis(); // 加上 ::
  }

  // 随机数种子（用于开机动画星星位置）
  // ESP32 有硬件随机数生成器，直接用
  unsigned long _getRandomSeed() override {
    return (unsigned long)esp_random();
  }


  // ────────────────────────────────────────────────────────────
  // 按键读取
  //
  // 【KEY_INDEX 说明】
  //   KEY_0 = 上一项 / 返回  （接 GPIO 0）
  //   KEY_1 = 下一项 / 确认  （接 GPIO 35）
  //
  // 因为使用了 INPUT_PULLUP（内部上拉），
  // 按键未按下 = HIGH (true)，按键按下 = LOW (false)
  // 所以 "LOW == 被按下"，取反后返回 true 表示按下
  // ────────────────────────────────────────────────────────────
  void _keyScan() override {
    // 1. 先执行父类的物理按键扫描（如果你接了真实按键，它们依然有效）
    HAL::_keyScan();

    // 2. 检查是否有串口命令输入
    while (Serial.available() > 0) {
      char c = Serial.read();

      // 忽略换行符或空格
      if (c == '\r' || c == '\n') continue;

      // 3. 根据输入的字符，直接向 astra UI 的按键标志位注入状态
      switch (c) {
        case 'w': case 'a': case 'W': case 'A':
          // 模拟：KEY_0 单击 (去到上一项)
          key[key::KEY_0] = key::CLICK;
          keyFlag = key::KEY_PRESSED;
          break;

        case 's': case 'd': case 'S': case 'D':
          // 模拟：KEY_1 单击 (去到下一项)
          key[key::KEY_1] = key::CLICK;
          keyFlag = key::KEY_PRESSED;
          break;

        case 'q': case 'Q':
          // 模拟：KEY_0 长按 (退出/返回上一级)
          key[key::KEY_0] = key::PRESS;
          keyFlag = key::KEY_PRESSED;
          break;

        case 'e': case 'E': case ' ':
          // 模拟：KEY_1 长按 (确认/进入)
          key[key::KEY_1] = key::PRESS;
          keyFlag = key::KEY_PRESSED;
          break;
      }
    }
  }
  // ────────────────────────────────────────────────────────────
  // 屏幕开关
  // ────────────────────────────────────────────────────────────
  void _screenOn() override  { u8g2.setPowerSave(0); }
  void _screenOff() override { u8g2.setPowerSave(1); }
};

#endif // HAL_ESP32_H
