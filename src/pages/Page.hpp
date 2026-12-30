#pragma once
#include <stddef.h>
#include <time.h>

#include "animation/Effects.hpp"
#include "input/Buttons.hpp"
#include "lcd_text_clock_config.hpp"

/**
 * A function of the clock, shown as one page. To add one, derive from this class, implement text() and list an
 * instance in Setup.cpp. A page knows nothing about the display, the animation or the pins.
 */
class Page {
  public:
    virtual ~Page() = default;

    /** Writes the text to show now (UTF-8, at most size bytes). It is called in every loop: keep it quick. */
    virtual void text(const tm &now, char *out, size_t size) = 0;

    /** How a change of the text is animated */
    virtual Transition textChange() const { return { ANIMATION_TEXT_CHANGE_TYPE, ANIMATION_TEXT_CHANGE_FRAMES }; }

    /** A button while this page is shown. Return true to keep the event from the bindings in Setup.cpp. */
    virtual bool onButton(const ButtonEvent &event) { return false; }

    /** Buttons whose long press this page uses, see buttonBit() */
    virtual uint8_t longPressButtons() const { return 0; }
};
