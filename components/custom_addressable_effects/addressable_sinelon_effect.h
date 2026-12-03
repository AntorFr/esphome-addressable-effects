#pragma once

#include <algorithm>

#include "esphome/components/light/addressable_light_effect.h"
#include "esphome/components/light/esp_hsv_color.h"
#include "fastled_math.h"

namespace esphome {
namespace light {

// FastLED's "sinelon" demo: a coloured dot sweeping back and forth, with fading trails.
// Every LED it passes over in one frame is lit, so the trail has no gaps on long strips.
class AddressableSinelonEffect : public AddressableLightEffect {
 public:
  explicit AddressableSinelonEffect(const char *name) : AddressableLightEffect(name) {}

  void start() override {
    auto &it = *this->get_addressable_();
    it.all() = Color::BLACK;
    it.schedule_show();
    this->prev_pos_ = UINT16_MAX;  // first frame: just the dot
  }

  void apply(AddressableLight &it, const Color &current_color) override {
    const uint32_t now = millis();
    if (now - this->last_frame_ < FRAME_MS)
      return;
    this->last_frame_ = now;

    const uint16_t num_leds = it.size();
    for (auto view : it)
      view.fade_to_black(this->fade_);
    uint16_t pos = fx::beatsin16(this->bpm_, 0, num_leds - 1);
    if (this->prev_pos_ >= num_leds)
      this->prev_pos_ = pos;
    Color color = ESPHSVColor(fx::beat8(this->hue_speed_), 220, 255).to_rgb();
    uint16_t from = std::min(pos, this->prev_pos_);
    uint16_t to = std::max(pos, this->prev_pos_);
    for (uint16_t i = from; i <= to; i++)
      it[i] = color;
    this->prev_pos_ = pos;
    it.schedule_show();
  }

  void set_bpm(uint8_t bpm) { this->bpm_ = bpm; }
  void set_fade(uint8_t fade) { this->fade_ = fade; }
  void set_hue_speed(uint8_t bpm) { this->hue_speed_ = bpm; }

 protected:
  static constexpr uint32_t FRAME_MS = 16;
  uint8_t bpm_{15};
  uint8_t fade_{20};
  uint8_t hue_speed_{10};
  uint16_t prev_pos_{0};
  uint32_t last_frame_{0};
};

}  // namespace light
}  // namespace esphome
