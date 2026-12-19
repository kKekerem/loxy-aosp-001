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

#ifndef LOXY_RECOVERY_UI_H
#define LOXY_RECOVERY_UI_H

#include <string>
#include <vector>

#include "recovery_ui/screen_ui.h"

struct LoxyCard {
  int id;
  std::string title;
  std::string subtitle;
  std::string tag;
  int x1, y1, x2, y2;
  uint8_t r, g, b;  // Accent RGB
  bool pressed;
};

class LoxyRecoveryUI : public ScreenRecoveryUI {
 public:
  LoxyRecoveryUI();
  ~LoxyRecoveryUI() override = default;

  bool Init(const std::string& locale) override;

  size_t ShowPromptWipeDataConfirmationMenu(
      const std::vector<std::string>& backup_headers, const std::vector<std::string>& backup_items,
      const std::function<int(int, bool)>& key_handler) override;

 protected:
  void draw_screen_locked() override;
  void draw_background_locked() override;
  void draw_foreground_locked() override;

  // Touch event callbacks
  void OnTouchTap(int x, int y) override;
  void OnTouchDown(int x, int y) override;
  void OnTouchUp(int x, int y) override;
  void OnTouchMotion(int x, int y) override;

 private:
  void DrawHeader();
  void DrawCards();
  void DrawSlider();
  void DrawConsole();
  void UpdateLayout();
  void DrawBorderedRect(int x1, int y1, int x2, int y2, uint8_t br, uint8_t bg, uint8_t bb,
                        uint8_t fr, uint8_t fg, uint8_t fb, int border_width);

  int GetBatteryPercent();
  std::string GetCurrentTimeStr();

  std::vector<LoxyCard> cards_;
  int selected_card_{ 0 };

  // Confirmation slider state
  bool slider_active_{ false };
  bool slider_dragging_{ false };
  int slider_x1_{ 0 }, slider_y1_{ 0 }, slider_x2_{ 0 }, slider_y2_{ 0 };
  int slider_knob_x_{ 0 };
  int slider_knob_w_{ 140 };
  int cancel_btn_x1_{ 0 }, cancel_btn_y1_{ 0 }, cancel_btn_x2_{ 0 }, cancel_btn_y2_{ 0 };

  int screen_w_{ 0 };
  int screen_h_{ 0 };
  int header_h_{ 140 };
  int bottom_h_{ 80 };
};

#endif  // LOXY_RECOVERY_UI_H
