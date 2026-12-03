#pragma once

#include "esphome/components/light/addressable_light_effect.h"
#include "esphome/components/light/esp_hsv_color.h"
#include "fastled_math.h"

namespace esphome {
namespace light {

// Mark Kriegsman's "Pride2015" (FastLED demo): ever-changing rainbow waves whose hue
// spread, saturation and brightness ripples all drift at their own slow tempos.
class AddressablePrideEffect : public AddressableLightEffect {
 public:
  explicit AddressablePrideEffect(const char *name) : AddressableLightEffect(name) {}

  void start() override {
    auto &it = *this->get_addressable_();
    it.all() = Color::BLACK;
    it.schedule_show();
    this->last_millis_ = millis();
  }

  void apply(AddressableLight &it, const Color &current_color) override {
    const uint32_t now = millis();
    if (now - this->last_frame_ < FRAME_MS)
      return;
    this->last_frame_ = now;

    uint8_t sat8 = fx::beatsin88(87, 220, 250);
    uint8_t brightdepth = fx::beatsin88(341, 96, 224);
    uint16_t brightnessthetainc16 = fx::beatsin88(203, 25 * 256, 40 * 256);
    uint8_t msmultiplier = fx::beatsin88(147, 23, 60);

    uint16_t hue16 = this->hue16_;
    uint16_t hueinc16 = fx::beatsin88(113, 1, 3000);

    uint16_t ms = now;
    uint16_t deltams = ms - this->last_millis_;
    this->last_millis_ = ms;
    this->pseudotime_ += deltams * msmultiplier;
    this->hue16_ += deltams * fx::beatsin88(400, 5, 9);
    uint16_t brightnesstheta16 = this->pseudotime_;

    const uint16_t num_leds = it.size();
    for (uint16_t i = 0; i < num_leds; i++) {
      hue16 += hueinc16;
      uint8_t hue8 = hue16 / 256;

      brightnesstheta16 += brightnessthetainc16;
      uint16_t b16 = fx::sin16(brightnesstheta16) + 32768;
      uint16_t bri16 = (uint32_t(b16) * uint32_t(b16)) / 65536;
      uint8_t bri8 = (uint32_t(bri16) * brightdepth) / 65536;
      bri8 += (255 - brightdepth);

      Color target = ESPHSVColor(hue8, sat8, bri8).to_rgb();
      auto view = it[num_leds - 1 - i];
      view = view.get().gradient(target, 64);
    }
    it.schedule_show();
  }

 protected:
  static constexpr uint32_t FRAME_MS = 16;
  uint16_t pseudotime_{0};
  uint16_t last_millis_{0};
  uint16_t hue16_{0};
  uint32_t last_frame_{0};
};

}  // namespace light
}  // namespace esphome
