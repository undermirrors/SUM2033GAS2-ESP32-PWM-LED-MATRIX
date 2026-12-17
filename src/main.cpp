#include <Arduino.h>

// ---------------------------------------------------------------------------
// Panel selection: change PANEL_IC to match your LED panel driver IC.
//   PANEL_SUM2033 -> SUM2033GAS2
//   PANEL_SUM2030 -> SUM2030GAS2
// ---------------------------------------------------------------------------
#define PANEL_SUM2033 1
#define PANEL_SUM2030 2
#define PANEL_IC PANEL_SUM2033

#if PANEL_IC == PANEL_SUM2033
#include <Sum2033Display.h>
using PanelConfig = Sum2033Config;
using PanelDisplay = Sum2033Display;
#elif PANEL_IC == PANEL_SUM2030
#include <Sum2030Display.h>
using PanelConfig = Sum2030Config;
using PanelDisplay = Sum2030Display;
#else
#error "Unsupported PANEL_IC (use PANEL_SUM2033 or PANEL_SUM2030)"
#endif

// Wiring: Seengreat / Waveshare-style RGB Matrix Adapter Board (E), rev2.2,
// ESP32-S3-DevKitC-1 (V2.x S3 pin mapping).
static PanelConfig panelConfig() {
  PanelConfig cfg;  // chip-specific defaults are already set by PanelConfig

  // --- Pins (adjust to your wiring) -----------------------------------------
  cfg.pins.r1 = 18; cfg.pins.g1 = 8;  cfg.pins.b1 = 17;
  cfg.pins.r2 = 16; cfg.pins.g2 = 1;  cfg.pins.b2 = 15;
  cfg.pins.a = 7;   cfg.pins.b = 48; cfg.pins.c = 6; cfg.pins.d = 47; cfg.pins.e = 2;
  cfg.pins.clk = 5; cfg.pins.lat = 21; cfg.pins.oe = 4;  // OE = GCLK

  // --- Panel geometry -------------------------------------------------------
  cfg.width = 32;  // pixels wide (16 per chip)
  cfg.scan = 16;   // row addresses; panel height = 2 * scan

  // --- Signal / quality -----------------------------------------------------
  cfg.brightness = 16;     // 0-63
  cfg.colorBits = 13;      // 10-13
  cfg.clockHz = 10000000;  // lower if you see random speckles

  // --- Chip-specific overrides (optional) -----------------------------------
  // SUM2033 defaults: gclkMultiplier=16, scanField=auto (scan-1)
  // SUM2030 defaults: gclkMultiplier=8,  scanField=auto (15)
  // cfg.gclkMultiplier = 8;
  // cfg.scanField = 15;   // SUM2030: confirm with examples/sum2030_diagnostic/

  return cfg;
}

static PanelDisplay display(32, 32);

static void showTestGradient() {
  auto gamma16 = [](float v) { return uint16_t(powf(v / 65535.0f, 2.4f) * 65535.0f); };
  const float xStep = 65535.0f / (display.width() - 1);
  const float yStep = 65535.0f / (display.height() - 1);
  display.panel().render([&](int x, int y) -> sum::Rgb16 {
    return {gamma16(x * xStep), gamma16(y * yStep), 0};
  });
}

static uint8_t sinTable[256];

static void drawPlasma(uint32_t t) {
  for (int y = 0; y < display.height(); y++) {
    for (int x = 0; x < display.width(); x++) {
      uint8_t v = sinTable[uint8_t(x * 4 + t)] / 4 + sinTable[uint8_t(y * 5 - t * 2)] / 4 +
                  sinTable[uint8_t((x + y) * 3 + t)] / 4 + sinTable[uint8_t(x * y / 8 - t)] / 4;
      display.setPixel(x, y, sinTable[uint8_t(v + t)], sinTable[uint8_t(v + 85)],
                       sinTable[uint8_t(v + 170 - t)]);
    }
  }
}

void setup() {
  Serial.begin(115200);
  for (int i = 0; i < 256; i++) sinTable[i] = uint8_t(127.5f + 127.5f * sinf(i * 2 * PI / 256));

  if (!display.begin(panelConfig())) {
    while (true) {
      Serial.println("Panel init failed (bad config or not enough internal RAM)");
      delay(1000);
    }
  }

  Serial.printf("SUM panel: %dx%d, CLK %u Hz, refresh %.1f Hz, DMA memory %u bytes\n",
                display.width(), display.height(), unsigned(display.panel().clockHz()),
                display.panel().refreshRate(), unsigned(display.panel().memoryUsage()));

  showTestGradient();
  delay(2000);
}

void loop() {
  static uint32_t t = 0;
  drawPlasma(t++);
  display.flip();
}
