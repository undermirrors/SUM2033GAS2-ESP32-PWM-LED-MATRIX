#pragma once

#include <SumPanel.h>

// SUM2030GAS2 panel config. Same driver as SUM2033, with SUM2030-safe defaults
// (REG2 scan field default, x8 GCLK max).
struct Sum2030Config : SumConfig {
  Sum2030Config() {
    chip = SumChip::SUM2030;
    gclkMultiplier = 8;  // SUM2030 max is x8 (datasheet)
  }
};

using Sum2030 = SumPanel;
