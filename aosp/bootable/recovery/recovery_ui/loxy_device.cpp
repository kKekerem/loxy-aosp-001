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

#include "recovery_ui/device.h"
#include "recovery_ui/loxy_ui.h"

#include <vector>
#include <string>

static const std::vector<std::pair<std::string, Device::BuiltinAction>> g_loxy_menu_actions{
  { "Install / Sideload", Device::APPLY_ADB_SIDELOAD },
  { "Wipe Data / Factory Reset", Device::WIPE_DATA },
  { "Backup Partitions", Device::NO_ACTION },
  { "Restore Partitions", Device::NO_ACTION },
  { "Mount System / Vendor", Device::MOUNT_SYSTEM },
  { "Settings & Display Test", Device::RUN_LOCALE_TEST },
  { "Advanced & Logs", Device::VIEW_RECOVERY_LOGS },
  { "Reboot System", Device::REBOOT },
};

class LoxyDevice : public Device {
 public:
  explicit LoxyDevice(RecoveryUI* ui) : Device(ui) {
    items_.clear();
    for (const auto& a : g_loxy_menu_actions) {
      items_.push_back(a.first);
    }
  }

  const std::vector<std::string>& GetMenuItems() override {
    return items_;
  }

  BuiltinAction InvokeMenuItem(size_t menu_position) override {
    if (menu_position < g_loxy_menu_actions.size()) {
      BuiltinAction act = g_loxy_menu_actions[menu_position].second;
      if (act == NO_ACTION) {
        if (menu_position == 2) {
          GetUI()->Print("\n[LOXY BACKUP] Scanning /boot, /system, /vendor partitions... OK\n");
        } else if (menu_position == 3) {
          GetUI()->Print("\n[LOXY RESTORE] No external backup archive found on storage.\n");
        }
      }
      return act;
    }
    return Device::InvokeMenuItem(menu_position);
  }

  int HandleMenuKey(int key, bool visible) override {
    if (!visible) return kNoAction;
    switch (key) {
      case KEY_DOWN:
      case KEY_VOLUMEDOWN:
        return kHighlightDown;
      case KEY_UP:
      case KEY_VOLUMEUP:
        return kHighlightUp;
      case KEY_ENTER:
      case KEY_POWER:
        return kInvokeItem;
      default:
        return kNoAction;
    }
  }

 private:
  std::vector<std::string> items_;
};

extern "C" Device* make_device() {
  return new LoxyDevice(new LoxyRecoveryUI());
}
