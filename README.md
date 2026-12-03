# ESPHome Custom Addressable Effects

A collection of custom addressable LED effects for ESPHome.

## Installation

Add the following to your ESPHome configuration:

```yaml
external_components:
  - source:
      type: git
      url: https://github.com/AntorFr/esphome-addressable-effects
      ref: main
    components: [custom_addressable_effects]

custom_addressable_effects:
```

Then add the effects to your light configuration:

```yaml
light:
  - platform: neopixelbus  # or esp32_rmt_led_strip, fastled_clockless, etc.
    # ... your light config ...
    effects:
      - addressable_twinklefox:
          name: "TwinkleFox"
      - addressable_color_twinkles:
          name: "Color Twinkles"
      - addressable_stars:
          name: "Stars"
      - addressable_christmas:
          name: "Christmas"
      - addressable_eyes:
          name: "Eyes"
      - addressable_lightning:
          name: "Lightning"
      - addressable_confetti:
          name: "Confetti"
      - addressable_pride:
          name: "Pride"
      - addressable_sinelon:
          name: "Sinelon"
```

## Available Effects

### TwinkleFox

A twinkling effect inspired by the FastLED TwinkleFox pattern. LEDs randomly twinkle with colors from a selected palette.

```yaml
- addressable_twinklefox:
    name: "TwinkleFox"
    palette: party_colors      # Color palette (see below)
    twinkle_speed: 4           # Speed of twinkle animation (1-8, default: 4)
    twinkle_density: 5         # How many LEDs twinkle at once (1-8, default: 5)
    cool_like_incandescent: true  # Fade to warm colors like incandescent bulbs (default: true)
    auto_background: false     # Automatically set background from palette (default: false)
    color:                     # Background color (when auto_background is false)
      red: 0%
      green: 0%
      blue: 0%
```

#### Available Palettes

| Palette | Description |
|---------|-------------|
| `party_colors` | Vibrant party colors (default) |
| `rainbow_colors` | Full rainbow spectrum |
| `ocean_colors` | Blues and greens |
| `lava_colors` | Reds, oranges, and yellows |
| `forest_colors` | Greens and earth tones |
| `snow_colors` | Whites and light blues |
| `holly_colors` | Christmas red and green |
| `ice_colors` | Cool whites and blues |
| `fairy_light` | Warm white incandescent look |
| `retro_c9` | Classic C9 Christmas bulb colors |
| `halloween_colors` | Pumpkin orange, witch purple, a touch of toxic green |
| `red_green_white` | Mostly red, green and a little white (FastLED TwinkleFOX) |
| `red_white` | Red and white candy cane stripes (FastLED TwinkleFOX) |
| `blue_white` | Mostly blue with white accents (FastLED TwinkleFOX) |
| `heat_colors` | Black through red, orange, yellow to white (FastLED `HeatColors_p`) |
| `cloud_colors` | Dark blues with sky blue and white (FastLED `CloudColors_p`) |

### Color Twinkles

LEDs twinkle with colors from a selected palette, smoothly fading in and out.

```yaml
- addressable_color_twinkles:
    name: "Color Twinkles"
    palette: rainbow_colors    # Color palette (see below)
    starting_brightness: 64    # Initial brightness when a twinkle starts (0-255, default: 64)
    fade_in_speed: 32          # Speed of fade in (0-255, default: 32)
    fade_out_speed: 20         # Speed of fade out (0-255, default: 20)
    density: 255               # Probability of new twinkles (0-255, default: 255)
    glitter: 0                 # Chance per frame (25/s) that one LED flashes white (0-255, default: 0)
```

#### Available Palettes

| Palette | Description |
|---------|-------------|
| `rainbow_colors` | Full rainbow spectrum (default) |
| `cloud_colors` | Blues and whites, like clouds |
| `snow_colors` | Whites and light blues |
| `incandescent` | Warm incandescent colors |
| `party_colors` | Vibrant party colors |
| `ocean_colors` | Ocean blues and greens |
| `forest_colors` | Forest greens |
| `lava_colors` | Lava reds and oranges |
| `halloween_colors` | Pumpkin orange, witch purple, a touch of toxic green |

### Stars

LEDs randomly light up and fade like twinkling stars.

```yaml
- addressable_stars:
    name: "Stars"
    stars_probability: 10%     # Probability of a new star appearing (default: 10%)
    color:                     # Star color (uses light color if all zeros)
      red: 0%
      green: 0%
      blue: 0%
      white: 0%
```

### Christmas

Static alternating red and green pattern, perfect for Christmas decorations.

```yaml
- addressable_christmas:
    name: "Christmas"
    bit_size: 1                # Number of consecutive LEDs per color (default: 1)
    blank_size: 0              # Number of blank LEDs between colors (default: 0)
```

#### Examples

```yaml
# Single LED alternating: R G R G R G
- addressable_christmas:
    name: "Christmas Classic"
    bit_size: 1
    blank_size: 0

# Two LEDs per color: RR GG RR GG
- addressable_christmas:
    name: "Christmas Double"
    bit_size: 2
    blank_size: 0

# With spacing: R _ G _ R _ G _
- addressable_christmas:
    name: "Christmas Spaced"
    bit_size: 1
    blank_size: 1
```

### Eyes

Pairs of eyes open at random in the dark: they fade in, stare for 1.5 to 4 seconds
(sometimes blinking once), then fade out. Each pair is two pixels separated by
`eye_gap` unlit pixels; pairs never touch each other. The rest of the strip shows the
light's own colour, dimmed to `background_level`. One pair opens as soon as the effect
starts.

```yaml
- addressable_eyes:
    name: "Eyes"
    max_eyes: 2                # Pairs visible at the same time (1-4, default: 2)
    spawn_probability: 40%     # Chance per second that a new pair opens (default: 40%)
    eye_gap: 1                 # Unlit pixels between the two eyes (0-4, default: 1)
    background_level: 15%      # Light colour level behind the eyes (default: 15%, 0% = black)
    color:                     # Eye colour (default: orange; all zeros = the light's colour)
      red: 100%
      green: 40%
      blue: 0%
```

Tip: the light's brightness scales the whole strip, eyes included. Keep the
background low and the brightness high enough for the eyes to stand out.

### Lightning

Storm lightning: a burst of 1 to `max_flashes` quick flashes that fade out, then
darkness until the next burst. The first burst fires the moment the effect starts,
so a strike is visible even when the effect only runs for half a second (e.g. as
touch feedback).

```yaml
- addressable_lightning:
    name: "Lightning"
    min_interval: 2s           # Shortest pause between two bursts (default: 2s)
    max_interval: 8s           # Longest pause between two bursts (default: 8s)
    max_flashes: 3             # Flashes per burst, picked at random (1-5, default: 3)
    color:                     # Flash colour (default: all zeros = the light's colour)
      red: 80%
      green: 85%
      blue: 100%
```

### Confetti

FastLED's "confetti" demo: random coloured speckles that blink in and fade smoothly, their
hue drifting slowly around the colour wheel. Runs at ~60 frames per second.

```yaml
- addressable_confetti:
    name: "Confetti"
    fade: 10                   # How much every LED fades each frame (1-255, default: 10)
    hue_speed: 10              # Hue drift, in turns of the colour wheel per minute (default: 10)
```

### Pride

Mark Kriegsman's "Pride2015" (FastLED demo): ever-changing rainbow waves whose hue
spread, saturation and brightness ripples drift at their own slow tempos. No options.

```yaml
- addressable_pride:
    name: "Pride"
```

### Sinelon

FastLED's "sinelon" demo: a coloured dot sweeping back and forth with a fading trail.

```yaml
- addressable_sinelon:
    name: "Sinelon"
    bpm: 15                    # Sweeps per minute (default: 15)
    fade: 20                   # How much the trail fades each frame (1-255, default: 20)
    hue_speed: 10              # Hue drift, in turns of the colour wheel per minute (default: 10)
```

## Development

`tests/test_effects.yaml` declares every effect on a WS2812 strip. Compile it against
the latest ESPHome before publishing:

```bash
python3 -m venv .venv && .venv/bin/pip install -U esphome
.venv/bin/esphome compile tests/test_effects.yaml
```

## Full Example

```yaml
esphome:
  name: led-strip

esp32:
  board: esp32dev
  framework:
    type: arduino

wifi:
  ssid: !secret wifi_ssid
  password: !secret wifi_password

logger:
api:
ota:
  platform: esphome

external_components:
  - source:
      type: git
      url: https://github.com/AntorFr/esphome-addressable-effects
      ref: main
    components: [custom_addressable_effects]

custom_addressable_effects:

light:
  - platform: neopixelbus
    type: GRB
    variant: WS2812
    pin: GPIO16
    num_leds: 60
    name: "LED Strip"
    effects:
      - addressable_twinklefox:
          name: "TwinkleFox Party"
          palette: party_colors
      - addressable_twinklefox:
          name: "TwinkleFox Snow"
          palette: snow_colors
          twinkle_speed: 3
      - addressable_twinklefox:
          name: "TwinkleFox Fairy"
          palette: fairy_light
          cool_like_incandescent: true
      - addressable_color_twinkles:
          name: "Color Twinkles Forest"
          palette: forest_colors
      - addressable_color_twinkles:
          name: "Color Twinkles Lava"
          palette: lava_colors
          fade_in_speed: 12
          fade_out_speed: 6
      - addressable_stars:
          name: "Stars"
          stars_probability: 15%
      - addressable_christmas:
          name: "Christmas"
          bit_size: 2
```

## Compatibility

- ESPHome 2025.11.0 and later (last compiled with 2026.11.2, on ESP32 and ESP8266)
- Works with all addressable LED platforms (neopixelbus, fastled_clockless, esp32_rmt_led_strip, etc.)
- Tested on ESP8266 and ESP32

## License

MIT License - See [LICENSE](LICENSE) file for details.
