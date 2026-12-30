#pragma once
#include <functional>

/** WiFi and time: connect once, fetch the time, switch the radio off again */
namespace network {
  void disableBluetooth();
  /** Connects to the saved WiFi or opens the configuration portal. show() displays what to do. */
  void connect(const std::function<void(const char *)> &show);
  void syncTime();
  void disconnect();
}
