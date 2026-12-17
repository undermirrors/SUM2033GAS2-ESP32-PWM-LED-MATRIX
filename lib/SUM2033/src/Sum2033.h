#pragma once

#include <SumPanel.h>

// SUM2033GAS2 panel config (default SUM20xx settings).
struct Sum2033Config : SumConfig {
  Sum2033Config() { chip = SumChip::SUM2033; }
};

using Sum2033 = SumPanel;
