#pragma once

#include "esphome/core/component.h"
#include "esphome/core/hal.h"
#include "esphome/core/helpers.h"
#include "esphome/components/light/light_state.h"
#include "esphome/components/light/addressable_light.h"
#include "esphome/components/light/addressable_light_effect.h"

namespace esphome {
namespace light {

struct AddressableLightningEffectColor {
  uint8_t r, g, b, w;
};

// Storm lightning: a burst of 1 to `max_flashes` quick flashes that fade out,
// then darkness until the next burst. The first burst fires the moment the
// effect starts, so even a half-second gesture feedback shows a full strike.
class AddressableLightningEffect : public AddressableLightEffect {
 public:
  explicit AddressableLightningEffect(const char *name) : AddressableLightEffect(name) {}

  void start() override { this->start_burst_(millis()); }

  void apply(AddressableLight &it, const Color &current_color) override {
    const uint32_t now = millis();
    this->step_(now);

    uint8_t level = 0;
    if (this->phase_ == FLASH) {
      level = this->peak_;
    } else if (this->phase_ == DECAY) {
      const uint32_t left = this->phase_end_ - now;
      level = static_cast<uint8_t>(this->peak_ * left / this->decay_ms_);
    }
    const Color flash = this->color_.is_on() ? this->color_ : current_color;
    it.all() = flash * level;
    it.schedule_show();
  }

  void set_min_interval(uint32_t ms) { this->min_interval_ = ms; }
  void set_max_interval(uint32_t ms) { this->max_interval_ = ms; }
  void set_max_flashes(uint8_t flashes) { this->max_flashes_ = flashes; }
  void set_color(const AddressableLightningEffectColor &color) { this->color_ = Color(color.r, color.g, color.b, color.w); }

 protected:
  enum Phase : uint8_t { IDLE, FLASH, DECAY, GAP };

  void start_burst_(uint32_t now) {
    this->flashes_left_ = 1 + random_uint32() % this->max_flashes_;
    this->first_flash_ = true;
    this->begin_flash_(now);
  }

  void begin_flash_(uint32_t now) {
    this->phase_ = FLASH;
    this->peak_ = this->first_flash_ ? 255 : 150 + random_uint32() % 106;
    this->first_flash_ = false;
    this->phase_end_ = now + 40 + random_uint32() % 50;
  }

  void step_(uint32_t now) {
    // int32_t cast keeps the comparison right across the millis() rollover
    if (static_cast<int32_t>(now - this->phase_end_) < 0)
      return;
    switch (this->phase_) {
      case FLASH:
        this->phase_ = DECAY;
        this->decay_ms_ = 100 + random_uint32() % 80;
        this->phase_end_ = now + this->decay_ms_;
        break;
      case DECAY:
        if (--this->flashes_left_ > 0) {
          this->phase_ = GAP;
          this->phase_end_ = now + 60 + random_uint32() % 120;
        } else {
          this->phase_ = IDLE;
          const uint32_t spread = this->max_interval_ > this->min_interval_ ? this->max_interval_ - this->min_interval_ : 0;
          this->phase_end_ = now + this->min_interval_ + (spread ? random_uint32() % spread : 0);
        }
        break;
      case GAP:
        this->begin_flash_(now);
        break;
      case IDLE:
        this->start_burst_(now);
        break;
    }
  }

  Phase phase_{IDLE};
  uint32_t phase_end_{0};
  uint32_t decay_ms_{120};
  uint8_t peak_{255};
  uint8_t flashes_left_{0};
  bool first_flash_{true};
  uint32_t min_interval_{2000};
  uint32_t max_interval_{8000};
  uint8_t max_flashes_{3};
  Color color_;
};

}  // namespace light
}  // namespace esphome
