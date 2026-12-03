#pragma once

#include "esphome/components/light/addressable_light_effect.h"
#include "esphome/components/light/esp_hsv_color.h"
#include "fastled_math.h"

namespace esphome {
namespace light {

// FastLED's "confetti" demo: random coloured speckles that blink in and fade smoothly,
// their hue drifting slowly around the colour wheel.
class AddressableConfettiEffect : public AddressableLightEffect {
 public:
  explicit AddressableConfettiEffect(const char *name) : AddressableLightEffect(name) {}

  void start() override {
    auto &it = *this->get_addressable_();
    it.all() = Color::BLACK;
    it.schedule_show();
  }

  void apply(AddressableLight &it, const Color &current_color) override {
    const uint32_t now = millis();
    if (now - this->last_frame_ < FRAME_MS)
      return;
    this->last_frame_ = now;

    for (auto view : it)
      view.fade_to_black(this->fade_);
    uint8_t hue = fx::beat8(this->hue_speed_) + fx::random8(64);
    auto view = it[fx::random16(it.size())];
    view = view.get() + ESPHSVColor(hue, 200, 255).to_rgb();
    it.schedule_show();
  }

  void set_fade(uint8_t fade) { this->fade_ = fade; }
  void set_hue_speed(uint8_t bpm) { this->hue_speed_ = bpm; }

 protected:
  static constexpr uint32_t FRAME_MS = 16;  // ~60 frames per second, as in the FastLED demo
  uint8_t fade_{10};
  uint8_t hue_speed_{10};
  uint32_t last_frame_{0};
};

}  // namespace light
}  // namespace esphome
