#pragma once
// Status screen on the 0.96" TFT.
namespace Display {
  void begin();
  void loop();
  void wake();   // backlight on, restart the idle timer
}
