#include "PanelInputs.h"

void PanelInputs::begin() {
  _main.begin(cfg::PIN_SW_MAIN, cfg::DEBOUNCE_MS);
  for (uint8_t i = 0; i < cfg::NUM_CH; i++)
    _ch[i].begin(cfg::SWITCH_PINS[i], cfg::DEBOUNCE_MS);
}

void PanelInputs::poll(BoardController& controller) {
  if (_main.update()) controller.setMain(_main.isActive());
  for (uint8_t i = 0; i < cfg::NUM_CH; i++)
    if (_ch[i].update()) controller.setChannel(i, _ch[i].isActive());
}
