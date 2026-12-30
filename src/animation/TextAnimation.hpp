#pragma once
#include <stdint.h>
#include "animation/Effects.hpp"

/** Plays one Transition from one screen to the next, independent of the display */
class TextAnimation {
  public:
    TextAnimation(uint8_t width, uint8_t height) : width(width), height(height) {}

    void start(const Transition &transition);
    void stop();
    /** Advances by one frame */
    void tick();
    bool isEnded() const;

    /** Writes the current frame to dest, which holds width * height characters */
    void apply(char *dest, const char *from, const char *to) const;

  private:
    Effect effect = nullptr;
    uint16_t remaining = 0;
    uint16_t total = 0;
    uint8_t width;
    uint8_t height;
};
