//
// Created by Fir on 2024/1/25.
// Modified for ESP32 + Arduino + U8g2
//

#pragma once
#ifndef ASTRA_CORE_SRC_SYSTEM_H_
#define ASTRA_CORE_SRC_SYSTEM_H_

// ✅ 改动点：把原来的 STM32 专用 u8g2.h 换成 Arduino 的 U8g2lib
// 原来是：#include "../../hal/hal_dreamCore/components/oled/graph_lib/u8g2/u8g2.h"
#include <U8g2lib.h>

namespace astra {

/**
 * @brief astra UI 的所有配置参数都在这里
 * 你可以修改这些数值来调整 UI 的外观和动画速度
 */
struct config {
  // ── 动画速度 ──────────────────────────────────────────────
  // 数值越大 = 动画越快（范围建议 0~100）
  float tileAnimationSpeed = 70;
  float listAnimationSpeed = 70;
  float selectorYAnimationSpeed = 60;
  float selectorXAnimationSpeed = 70;
  float selectorWidthAnimationSpeed = 70;
  float selectorHeightAnimationSpeed = 55;
  float windowAnimationSpeed = 25;
  float sideBarAnimationSpeed = 15;
  float fadeAnimationSpeed = 100;
  float cameraAnimationSpeed = 80;
  float logoAnimationSpeed = 70;

  // ── 菜单行为 ──────────────────────────────────────────────
  bool tileUnfold = true;   // 图标页是否有展开动画
  bool listUnfold = true;   // 列表页是否有展开动画
  bool menuLoop = true;     // 菜单是否循环滚动

  // ── 外观 ─────────────────────────────────────────────────
  bool backgroundBlur = true;  // 背景模糊效果
  bool lightMode = false;      // false=黑底白字, true=白底黑字

  // ── 列表页布局尺寸（单位：像素）─────────────────────────
  float listBarWeight = 5;
  float listTextHeight = 8;
  float listTextMargin = 4;
  float listLineHeight = 16;
  float selectorRadius = 0.5f;
  float selectorMargin = 4;
  float selectorTopMargin = 2;

  // ── 图标页布局尺寸 ────────────────────────────────────────
  float tilePicWidth = 30;
  float tilePicHeight = 30;
  float tilePicMargin = 8;
  float tilePicTopMargin = 8;
  float tileArrowWidth = 6;
  float tileArrowMargin = 4;
  float tileDottedLineBottomMargin = 18;
  float tileArrowBottomMargin = 8;
  float tileTextBottomMargin = 12;
  float tileBarHeight = 2;
  float tileSelectBoxLineLength = 5;
  float tileSelectBoxMargin = 3;
  float tileSelectBoxWidth = tileSelectBoxMargin * 2 + tilePicWidth;
  float tileSelectBoxHeight = tileSelectBoxMargin * 2 + tilePicHeight;
  float tileTitleHeight = 8;
  float tileBtnMargin = 16;

  // ── 弹窗 ─────────────────────────────────────────────────
  float popMargin = 4;
  float popRadius = 2;
  float popSpeed = 90;

  // ── 开机 Logo 动画 ────────────────────────────────────────
  float logoStarLength = 2;
  float logoTextHeight = 14;
  float logoCopyRightHeight = 8;
  unsigned char logoStarNum = 16;

  // ── 字体设置 ──────────────────────────────────────────────
  // ✅ 改动点：使用 U8g2 内置的标准字体
  //    u8g2_font_wqy12_t_chinese2 → 支持中文的 12px 字体
  //    u8g2_font_logisoso16_tr    → 开机 Logo 大标题用的英文字体
  //
  //    如果你想换字体，可以去这里查找：
  //    https://github.com/olikraus/u8g2/wiki/fntlistall
  const unsigned char *logoTitleFont    = u8g2_font_logisoso16_tr;
  const unsigned char *logoCopyRightFont = u8g2_font_wqy12_t_chinese2;
  const unsigned char *mainFont         = u8g2_font_wqy12_t_chinese2;

  // ── 控件（Widget）尺寸 ────────────────────────────────────
  float checkBoxWidth = 8;
  float checkBoxHeight = 8;
  float checkBoxTopMargin = 4;
  float checkBoxRightMargin = 10;
  float checkBoxRadius = 1;
};

// 获取全局唯一的 UI 配置实例（单例模式）
static config &getUIConfig() {
  static config astraConfig;
  return astraConfig;
}

} // namespace astra

#endif //ASTRA_CORE_SRC_SYSTEM_H_
