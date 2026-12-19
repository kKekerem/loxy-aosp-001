/*
 * Copyright (C) 2026 The Loxy OS Project
 *
 * Licensed under the Apache License, Version 2.0 (the "License");
 * you may not use this file except in compliance with the License.
 * You may obtain a copy of the License at
 *
 *      http://www.apache.org/licenses/LICENSE-2.0
 *
 * Unless required by applicable law or agreed to in writing, software
 * distributed under the License is distributed on an "AS IS" BASIS,
 * WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 * See the License for the specific language governing permissions and
 * limitations under the License.
 */

#include "recovery_ui/loxy_ui.h"

#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#include <algorithm>
#include <string>
#include <vector>

#include <android-base/file.h>
#include <android-base/logging.h>
#include <android-base/strings.h>
#include <minui/minui.h>

LoxyRecoveryUI::LoxyRecoveryUI() : ScreenRecoveryUI(false) {
  touch_screen_allowed_ = true;
  fastbootd_logo_enabled_ = true;
}

bool LoxyRecoveryUI::Init(const std::string& locale) {
  if (!ScreenRecoveryUI::Init(locale)) {
    return false;
  }

  show_text = true;
  show_text_ever = true;

  // Initialize 8 Touch Cards
  cards_.clear();
  cards_.push_back({ 0, "YUKLE", "Flash ROM & ZIP", "[+]", 0, 0, 0, 0, 0, 229, 255, false });
  cards_.push_back({ 1, "TEMIZLE", "Factory Data Reset", "[X]", 0, 0, 0, 0, 255, 82, 82, false });
  cards_.push_back({ 2, "YEDEKLE", "Partition Backup", "[#]", 0, 0, 0, 0, 168, 85, 247, false });
  cards_.push_back({ 3, "GERI YUKLE", "Restore Partitions", "[^]", 0, 0, 0, 0, 99, 102, 241, false });
  cards_.push_back({ 4, "BAGLA", "Mount System/Vendor", "[/]", 0, 0, 0, 0, 20, 184, 166, false });
  cards_.push_back({ 5, "AYARLAR", "Display & Locale", "[*]", 0, 0, 0, 0, 245, 158, 11, false });
  cards_.push_back({ 6, "GELISMIS", "Terminal & Recovery Log", "[>]", 0, 0, 0, 0, 16, 185, 129, false });
  cards_.push_back({ 7, "REBOOT", "System & Bootloader", "[!]", 0, 0, 0, 0, 244, 63, 94, false });

  UpdateLayout();
  return true;
}

void LoxyRecoveryUI::UpdateLayout() {
  screen_w_ = ScreenWidth();
  screen_h_ = ScreenHeight();

  if (screen_w_ <= 0 || screen_h_ <= 0) return;

  header_h_ = std::max(120, screen_h_ / 16);
  bottom_h_ = std::max(60, screen_h_ / 24);

  int margin_x = screen_w_ * 4 / 100;
  int spacing_x = screen_w_ * 3 / 100;
  int start_y = header_h_ + 24;
  int spacing_y = 16;

  int usable_h = screen_h_ - start_y - bottom_h_ - 24;
  int card_w = (screen_w_ - 2 * margin_x - spacing_x) / 2;
  int card_h = (usable_h - 3 * spacing_y) / 4;

  for (size_t i = 0; i < cards_.size() && i < 8; ++i) {
    int col = i % 2;
    int row = i / 2;
    cards_[i].x1 = margin_x + col * (card_w + spacing_x);
    cards_[i].y1 = start_y + row * (card_h + spacing_y);
    cards_[i].x2 = cards_[i].x1 + card_w;
    cards_[i].y2 = cards_[i].y1 + card_h;
  }

  // Slider layout
  int slider_margin = screen_w_ * 6 / 100;
  slider_x1_ = slider_margin;
  slider_x2_ = screen_w_ - slider_margin;
  slider_y2_ = screen_h_ - bottom_h_ - 40;
  slider_y1_ = slider_y2_ - 70;
  slider_knob_w_ = 140;
  slider_knob_x_ = slider_x1_;

  // Cancel button
  cancel_btn_x1_ = slider_x1_;
  cancel_btn_x2_ = slider_x2_;
  cancel_btn_y2_ = slider_y1_ - 20;
  cancel_btn_y1_ = cancel_btn_y2_ - 55;
}

void LoxyRecoveryUI::DrawBorderedRect(int x1, int y1, int x2, int y2, uint8_t br, uint8_t bg,
                                     uint8_t bb, uint8_t fr, uint8_t fg, uint8_t fb,
                                     int border_width) {
  gr_color(br, bg, bb, 255);
  gr_fill(x1, y1, x2, y2);
  gr_color(fr, fg, fb, 255);
  gr_fill(x1 + border_width, y1 + border_width, x2 - border_width, y2 - border_width);
}

int LoxyRecoveryUI::GetBatteryPercent() {
  std::string content;
  if (android::base::ReadFileToString("/sys/class/power_supply/battery/capacity", &content)) {
    return atoi(android::base::Trim(content).c_str());
  }
  return 85;
}

std::string LoxyRecoveryUI::GetCurrentTimeStr() {
  time_t now = time(nullptr);
  struct tm* tm_info = localtime(&now);
  char buf[32];
  if (tm_info) {
    strftime(buf, sizeof(buf), "%H:%M", tm_info);
    return std::string(buf);
  }
  return "12:00";
}

void LoxyRecoveryUI::DrawHeader() {
  const GRFont* font = gr_sys_font();
  if (!font) return;

  // Header background
  gr_color(18, 22, 31, 255);
  gr_fill(0, 0, screen_w_, header_h_);

  // Top Neon Accent Bar
  gr_color(124, 58, 237, 255);
  gr_fill(0, 0, screen_w_, 5);

  // Bottom Header Line
  gr_color(39, 47, 64, 255);
  gr_fill(0, header_h_ - 2, screen_w_, header_h_);

  int text_y = 20;
  int text_x = screen_w_ * 4 / 100;

  // Brand Name
  gr_color(255, 255, 255, 255);
  gr_text(font, text_x, text_y, "LOXY RECOVERY", true);

  // Version Badge
  int badge_x = text_x + 190;
  gr_color(0, 229, 255, 255);
  gr_text(font, badge_x, text_y, "[v3.0 TOUCH]", false);

  // Subtitle (Device & OS)
  gr_color(148, 163, 184, 255);
  gr_text(font, text_x, text_y + font->char_height + 8, "Begonia | MT6785 | AOSP 17 Baklava", false);

  // Battery Indicator
  int bat = GetBatteryPercent();
  char bat_str[32];
  snprintf(bat_str, sizeof(bat_str), "BAT: %d%%", bat);
  int bat_w = gr_measure(font, bat_str);
  int bat_x = screen_w_ - bat_w - (screen_w_ * 4 / 100);

  gr_color(bat > 20 ? 52 : 239, bat > 20 ? 211 : 68, 68, 255);
  gr_text(font, bat_x, text_y, bat_str, true);

  // Clock
  std::string time_str = GetCurrentTimeStr();
  int time_w = gr_measure(font, time_str.c_str());
  int time_x = screen_w_ - time_w - (screen_w_ * 4 / 100);
  gr_color(203, 213, 225, 255);
  gr_text(font, time_x, text_y + font->char_height + 8, time_str.c_str(), false);
}

void LoxyRecoveryUI::DrawCards() {
  const GRFont* font = gr_sys_font();
  if (!font) return;

  for (size_t i = 0; i < cards_.size(); ++i) {
    const auto& c = cards_[i];
    bool is_sel = (selected_card_ == static_cast<int>(i));

    uint8_t br, bg, bb, fr, fg, fb;
    int border_width = 2;

    if (c.pressed) {
      br = 168; bg = 85; bb = 247;
      fr = 124; fg = 58; fb = 237;
    } else if (is_sel) {
      br = 168; bg = 85; bb = 247;
      fr = 38;  fg = 28; fb = 58;
      border_width = 3;
    } else {
      br = 45;  bg = 53; bb = 69;
      fr = 24;  fg = 29; fb = 40;
    }

    DrawBorderedRect(c.x1, c.y1, c.x2, c.y2, br, bg, bb, fr, fg, fb, border_width);

    // Left Accent Strip
    gr_color(c.r, c.g, c.b, 255);
    gr_fill(c.x1 + border_width, c.y1 + border_width, c.x1 + border_width + 6, c.y2 - border_width);

    int content_x = c.x1 + border_width + 18;
    int content_y = c.y1 + ((c.y2 - c.y1) / 2) - font->char_height;

    // Tag / Icon
    gr_color(c.r, c.g, c.b, 255);
    gr_text(font, content_x, content_y, c.tag.c_str(), true);

    // Title
    int title_x = content_x + gr_measure(font, c.tag.c_str()) + 10;
    gr_color(255, 255, 255, 255);
    gr_text(font, title_x, content_y, c.title.c_str(), true);

    // Subtitle
    gr_color(148, 163, 184, 255);
    gr_text(font, content_x, content_y + font->char_height + 6, c.subtitle.c_str(), false);
  }
}

void LoxyRecoveryUI::DrawSlider() {
  const GRFont* font = gr_sys_font();
  if (!font) return;

  // Dark Semi-transparent Overlay
  gr_color(10, 12, 16, 220);
  gr_fill(0, header_h_, screen_w_, screen_h_ - bottom_h_);

  // Warning Header
  int prompt_y = header_h_ + 80;
  const char* warn_title = "ONAY GEREKLI / ACTION CONFIRMATION";
  int tw = gr_measure(font, warn_title);
  gr_color(255, 82, 82, 255);
  gr_text(font, (screen_w_ - tw) / 2, prompt_y, warn_title, true);

  const char* warn_sub = "Bu islem secilen verileri silecek veya yazacaktir.";
  int sw = gr_measure(font, warn_sub);
  gr_color(203, 213, 225, 255);
  gr_text(font, (screen_w_ - sw) / 2, prompt_y + font->char_height + 12, warn_sub, false);

  // Cancel Button
  DrawBorderedRect(cancel_btn_x1_, cancel_btn_y1_, cancel_btn_x2_, cancel_btn_y2_, 71, 85, 105, 30,
                   41, 59, 2);
  const char* cancel_text = "[ IPTAL / CANCEL ]";
  int cw = gr_measure(font, cancel_text);
  int cy = cancel_btn_y1_ + ((cancel_btn_y2_ - cancel_btn_y1_) / 2) - (font->char_height / 2);
  gr_color(255, 255, 255, 255);
  gr_text(font, (screen_w_ - cw) / 2, cy, cancel_text, true);

  // Slider Track
  DrawBorderedRect(slider_x1_, slider_y1_, slider_x2_, slider_y2_, 99, 102, 241, 20, 24, 34, 2);

  // Slider Text inside track
  const char* slide_text = ">>> KAYDIRARAK ONAYLA >>>";
  int stw = gr_measure(font, slide_text);
  int sty = slider_y1_ + ((slider_y2_ - slider_y1_) / 2) - (font->char_height / 2);
  gr_color(148, 163, 184, 255);
  gr_text(font, (screen_w_ - stw) / 2, sty, slide_text, false);

  // Draggable Knob
  int knob_x1 = std::max(slider_x1_, std::min(slider_knob_x_, slider_x2_ - slider_knob_w_));
  int knob_x2 = knob_x1 + slider_knob_w_;
  DrawBorderedRect(knob_x1, slider_y1_ + 3, knob_x2, slider_y2_ - 3, 168, 85, 247, 124, 58, 237,
                   2);

  const char* knob_text = ">>>";
  int kw = gr_measure(font, knob_text);
  gr_color(255, 255, 255, 255);
  gr_text(font, knob_x1 + ((slider_knob_w_ - kw) / 2), sty, knob_text, true);
}

void LoxyRecoveryUI::DrawConsole() {
  const GRFont* font = gr_sys_font();
  if (!font) return;

  // Bottom Status Bar
  gr_color(18, 22, 31, 255);
  gr_fill(0, screen_h_ - bottom_h_, screen_w_, screen_h_);

  gr_color(39, 47, 64, 255);
  gr_fill(0, screen_h_ - bottom_h_, screen_w_, screen_h_ - bottom_h_ + 2);

  char status_buf[128];
  snprintf(status_buf, sizeof(status_buf), "LOXY ENGINE READY | CARD [%d: %s] | TOUCH: ACTIVE",
           selected_card_, (selected_card_ < 8 ? cards_[selected_card_].title.c_str() : ""));

  int tx = screen_w_ * 4 / 100;
  int ty = screen_h_ - bottom_h_ + ((bottom_h_ - font->char_height) / 2);
  gr_color(148, 163, 184, 255);
  gr_text(font, tx, ty, status_buf, false);
}

void LoxyRecoveryUI::draw_screen_locked() {
  if (screen_w_ != ScreenWidth() || screen_h_ != ScreenHeight()) {
    UpdateLayout();
  }

  // Deep Space Dark Background
  gr_color(12, 14, 20, 255);
  gr_clear();

  DrawHeader();

  if (slider_active_) {
    DrawSlider();
  } else if (menu_) {
    DrawCards();
  } else {
    // Fallback: draw text buffer if log view is active
    draw_menu_and_text_buffer_locked(GetMenuHelpMessage());
  }

  DrawConsole();
}

void LoxyRecoveryUI::draw_background_locked() {
  draw_screen_locked();
}

void LoxyRecoveryUI::draw_foreground_locked() {
  // Handled in draw_screen_locked
}

void LoxyRecoveryUI::OnTouchTap(int x, int y) {
  if (slider_active_) {
    // Check if Cancel tapped
    if (x >= cancel_btn_x1_ && x <= cancel_btn_x2_ && y >= cancel_btn_y1_ && y <= cancel_btn_y2_) {
      slider_active_ = false;
      SelectMenu(0);
      EnqueueKey(KEY_ENTER);
      Redraw();
      return;
    }
  } else {
    // Check cards
    for (size_t i = 0; i < cards_.size(); ++i) {
      if (x >= cards_[i].x1 && x <= cards_[i].x2 && y >= cards_[i].y1 && y <= cards_[i].y2) {
        selected_card_ = static_cast<int>(i);
        SelectMenu(selected_card_);
        EnqueueKey(KEY_ENTER);
        Redraw();
        return;
      }
    }
  }
}

void LoxyRecoveryUI::OnTouchDown(int x, int y) {
  if (slider_active_) {
    if (x >= slider_knob_x_ && x <= slider_knob_x_ + slider_knob_w_ && y >= slider_y1_ &&
        y <= slider_y2_) {
      slider_dragging_ = true;
    }
  } else {
    for (size_t i = 0; i < cards_.size(); ++i) {
      if (x >= cards_[i].x1 && x <= cards_[i].x2 && y >= cards_[i].y1 && y <= cards_[i].y2) {
        cards_[i].pressed = true;
      } else {
        cards_[i].pressed = false;
      }
    }
  }
  Redraw();
}

void LoxyRecoveryUI::OnTouchUp(int /* x */, int /* y */) {
  for (size_t i = 0; i < cards_.size(); ++i) {
    cards_[i].pressed = false;
  }

  if (slider_active_ && slider_dragging_) {
    slider_dragging_ = false;
    // Check if dragged past 75%
    if (slider_knob_x_ >= slider_x1_ + ((slider_x2_ - slider_x1_ - slider_knob_w_) * 3 / 4)) {
      slider_active_ = false;
      SelectMenu(1);  // Confirm item
      EnqueueKey(KEY_ENTER);
    } else {
      slider_knob_x_ = slider_x1_;  // Reset knob
    }
  }

  Redraw();
}

void LoxyRecoveryUI::OnTouchMotion(int x, int /* y */) {
  if (slider_active_ && slider_dragging_) {
    slider_knob_x_ = std::max(slider_x1_, std::min(x - (slider_knob_w_ / 2), slider_x2_ - slider_knob_w_));
    Redraw();
  }
}

size_t LoxyRecoveryUI::ShowPromptWipeDataConfirmationMenu(
    const std::vector<std::string>& backup_headers, const std::vector<std::string>& backup_items,
    const std::function<int(int, bool)>& key_handler) {
  slider_active_ = true;
  slider_dragging_ = false;
  slider_knob_x_ = slider_x1_;

  size_t result = ScreenRecoveryUI::ShowPromptWipeDataConfirmationMenu(backup_headers, backup_items,
                                                                      key_handler);

  slider_active_ = false;
  return result;
}
