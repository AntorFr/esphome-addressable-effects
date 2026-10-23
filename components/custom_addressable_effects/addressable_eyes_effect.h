#pragma once

#include "esphome/core/component.h"
#include "esphome/core/hal.h"
#include "esphome/core/helpers.h"
#include "esphome/components/light/light_state.h"
#include "esphome/components/light/addressable_light.h"
#include "esphome/components/light/addressable_light_effect.h"

namespace esphome {
namespace light {

struct AddressableEyesEffectColor {
  uint8_t r, g, b, w;
};

// Pairs of eyes appear at random in the dark: they fade in, stay open for a few
// seconds (sometimes blinking once), then fade out. Each pair is two pixels
// separated by `eye_gap` unlit pixels. The rest of the strip shows the light's
// own colour dimmed to `background_level`.
class AddressableEyesEffect : public AddressableLightEffect {
 public:
  explicit AddressableEyesEffect(const char *name) : AddressableLightEffect(name) {}

  void start() override {
    for (auto &eye : this->eyes_)
      eye.phase = IDLE;
    this->last_ms_ = millis();
    // Open one pair right away so the effect is never blank when it starts.
    this->pending_first_ = true;
  }

  void apply(AddressableLight &it, const Color &current_color) override {
    const uint32_t now = millis();
    const uint32_t dt = now - this->last_ms_;
    this->last_ms_ = now;
    const int size = it.size();

    for (uint8_t i = 0; i < this->max_eyes_; i++)
      this->advance_(this->eyes_[i], dt);

    // spawn_probability_ is a chance per second, scaled to this frame
    if (this->pending_first_ || random_float() * 1000.0f < this->spawn_probability_ * dt) {
      if (this->spawn_(size))
        this->pending_first_ = false;
    }

    const Color eye_color = this->color_.is_on() ? this->color_ : current_color;
    const Color background = current_color * this->background_level_;
    it.all() = background;
    for (uint8_t i = 0; i < this->max_eyes_; i++) {
      const Eye &eye = this->eyes_[i];
      if (eye.phase == IDLE)
        continue;
      const uint8_t level = this->level_(eye);
      const Color c = background.gradient(eye_color, level);
      it[eye.pos] = c;
      it[eye.pos + this->eye_gap_ + 1] = c;
    }
    it.schedule_show();
  }

  void set_max_eyes(uint8_t max_eyes) { this->max_eyes_ = max_eyes > MAX_EYES ? MAX_EYES : max_eyes; }
  void set_spawn_probability(float probability) { this->spawn_probability_ = probability; }
  void set_eye_gap(uint8_t gap) { this->eye_gap_ = gap; }
  void set_background_level(float level) { this->background_level_ = static_cast<uint8_t>(level * 255); }
  void set_color(const AddressableEyesEffectColor &color) { this->color_ = Color(color.r, color.g, color.b, color.w); }

 protected:
  static constexpr uint8_t MAX_EYES = 4;
  static constexpr uint32_t OPEN_FADE_MS = 400;
  static constexpr uint32_t CLOSE_FADE_MS = 300;
  static constexpr uint32_t BLINK_MS = 120;

  enum Phase : uint8_t { IDLE, OPENING, OPEN, CLOSING };

  struct Eye {
    Phase phase{IDLE};
    uint16_t pos{0};
    uint32_t elapsed{0};
    uint32_t open_ms{0};
    uint32_t blink_at{0};  // 0 = no blink during this stare
  };

  void advance_(Eye &eye, uint32_t dt) {
    if (eye.phase == IDLE)
      return;
    eye.elapsed += dt;
    if (eye.phase == OPENING && eye.elapsed >= OPEN_FADE_MS) {
      eye.phase = OPEN;
      eye.elapsed = 0;
    } else if (eye.phase == OPEN && eye.elapsed >= eye.open_ms) {
      eye.phase = CLOSING;
      eye.elapsed = 0;
    } else if (eye.phase == CLOSING && eye.elapsed >= CLOSE_FADE_MS) {
      eye.phase = IDLE;
    }
  }

  uint8_t level_(const Eye &eye) const {
    switch (eye.phase) {
      case OPENING:
        return static_cast<uint8_t>(255 * eye.elapsed / OPEN_FADE_MS);
      case OPEN:
        if (eye.blink_at != 0 && eye.elapsed >= eye.blink_at && eye.elapsed < eye.blink_at + BLINK_MS)
          return 0;
        return 255;
      case CLOSING:
        return static_cast<uint8_t>(255 - 255 * eye.elapsed / CLOSE_FADE_MS);
      default:
        return 0;
    }
  }

  // Place a new pair on a free spot. Returns false when no slot or no room.
  bool spawn_(int size) {
    const int span = this->eye_gap_ + 2;
    if (size < span)
      return false;
    Eye *slot = nullptr;
    for (uint8_t i = 0; i < this->max_eyes_; i++) {
      if (this->eyes_[i].phase == IDLE) {
        slot = &this->eyes_[i];
        break;
      }
    }
    if (slot == nullptr)
      return false;
    for (uint8_t attempt = 0; attempt < 8; attempt++) {
      const int pos = random_uint32() % (size - span + 1);
      if (!this->overlaps_(pos, span)) {
        slot->pos = pos;
        slot->phase = OPENING;
        slot->elapsed = 0;
        slot->open_ms = 1500 + random_uint32() % 2500;
        slot->blink_at = (random_uint32() & 1) ? 300 + random_uint32() % (slot->open_ms - 600) : 0;
        return true;
      }
    }
    return false;
  }

  // Keep at least one dark pixel between two pairs.
  bool overlaps_(int pos, int span) const {
    for (uint8_t i = 0; i < this->max_eyes_; i++) {
      const Eye &eye = this->eyes_[i];
      if (eye.phase == IDLE)
        continue;
      if (pos < eye.pos + span + 1 && eye.pos < pos + span + 1)
        return true;
    }
    return false;
  }

  Eye eyes_[MAX_EYES];
  uint8_t max_eyes_{2};
  float spawn_probability_{0.4f};
  uint8_t eye_gap_{1};
  uint8_t background_level_{38};  // ~15 %
  Color color_;
  uint32_t last_ms_{0};
  bool pending_first_{false};
};

}  // namespace light
}  // namespace esphome
