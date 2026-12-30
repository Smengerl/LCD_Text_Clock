#pragma once
#include <stdint.h>

#define BUTTON_COUNT 4
/** Time in ms after which a held button counts as a long press */
#define BUTTON_LONG_PRESS_MS 800

enum class Button : uint8_t { B1, B2, B3, B4 };
enum class Press : uint8_t { Short, Long };

struct ButtonEvent {
  Button button;
  Press press;
};

/** Bit of a button in the masks */
constexpr uint8_t buttonBit(Button button) { return 1 << static_cast<uint8_t>(button); }

/** Turns the state of the buttons into events, independent of the hardware */
class Buttons {
  public:
    /**
     * @param down     bits of the buttons held down now
     * @param now      time in ms
     * @param longMask bits of the buttons that have a long press: their short press is reported on release,
     *                 all others at once when pressed
     * @param events   receives the events
     * @return number of events
     */
    uint8_t update(uint8_t down, uint32_t now, uint8_t longMask, ButtonEvent events[BUTTON_COUNT]);

  private:
    uint8_t held = 0;
    uint8_t waiting = 0;  // pressed, neither short nor long reported yet
    uint32_t since[BUTTON_COUNT] = {};
};
